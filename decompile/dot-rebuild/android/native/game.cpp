// The Android host: one engine thread between SurfaceView and the shared core.
#include "text.hpp"
#include "../../rebuild_host/touch_input.hpp"
#include <android/log.h>
#include <android/native_window_jni.h>
#include <condition_variable>
#include <mutex>
#include <pthread.h>
#include <cstring>

namespace {
namespace ui=nfh::rebuild::ui;
namespace host=nfh::rebuild::host;
using host::presentationClockMs;
constexpr auto tag="NFH";
JavaVM* vm=nullptr;

class Game final: host::Shell {
public:
    struct Start {std::filesystem::path data,profile;std::uint32_t doubleMs;bool hints;};
private:
    enum class Kind { down, move, up, cancel, back, woody, pause, resume };
    struct Event {Kind kind;ui::Point at;std::uint32_t time;};
    Start start_;
    jobject view_,painter_; // global references
    std::mutex guard_;
    std::condition_variable wake_,done_;
    std::vector<Event> events_;
    ANativeWindow* incoming_=nullptr;
    bool windowChanged_=false,closing_=false;
    // Engine thread only.
    ANativeWindow* window_=nullptr;
    JNIEnv* env_=nullptr;
    bool dirty_=true,resumed_=true,quit_=false;
    nfh::android::Glyphs glyphs_;
    nfh::android::Canvas canvas_{glyphs_};
    std::unique_ptr<host::Core> core_;
    std::unique_ptr<host::Touch> touch_;
    std::string iconName_;
    std::optional<nfh::b84::tga::Image> icon_;
    pthread_t worker_{};
    bool started_=false;

    void invalidate() override {dirty_=true;}
    void presentNow() override {if(dirty_)present();}
    void quit() override {quit_=true;}
    bool visible() const override {return resumed_ && window_;}
    bool active() const override {return visible();}
    bool inspects() const override {return false;}
    std::uint32_t tickMs() const override {return presentationClockMs();}
    std::uint32_t doubleClickMs() const override {return start_.doubleMs;}

    void call(const char* name,const char* signature,jobject arg=nullptr) {
        const auto type=env_->GetObjectClass(view_);
        const auto id=env_->GetMethodID(type,name,signature);
        if(id){
            if(arg)env_->CallVoidMethod(view_,id,arg);
            else env_->CallVoidMethod(view_,id);
        }
        if(env_->ExceptionCheck())env_->ExceptionClear();
        env_->DeleteLocalRef(type);
    }
    void fail(const char* what) {
        __android_log_print(ANDROID_LOG_ERROR,tag,"%s",what);
        const auto bytes=env_->NewByteArray(static_cast<jsize>(std::strlen(what)));
        if(bytes){
            env_->SetByteArrayRegion(bytes,0,static_cast<jsize>(std::strlen(what)),reinterpret_cast<const jbyte*>(what));
            call("onEngineError","([B)V",bytes);
            env_->DeleteLocalRef(bytes);
        }
    }
    void open() {
        core_=std::make_unique<host::Core>();
        auto& c=*core_;
        c.shell=this;
        c.data=start_.data;
        c.rebuiltProfile=start_.profile;
        c.session=std::make_unique<nfh::rebuild::RunSession>(c.data,true,c.rebuiltProfile);
        try {
            if(const auto saved=ui::SettingsFile::load(*c.rebuiltProfile))c.ui.settings.initialize(*saved);
        }catch(const std::exception& e){c.problem=L"Using default settings. "+host::wide(e.what());}
        c.art=std::make_unique<nfh::rebuild::SceneAssets>(c.data,c.graphics);
        c.screen=std::make_unique<ui::Screen>(c.session->data().levelData(),*c.art);
        const auto& catalog=c.session->data().catalog();
        for(std::size_t i=0;i<catalog.levels.size();++i)
            if(ui::allowed(catalog,catalog.levels[i])){c.ui.selected=i;break;}
        touch_=std::make_unique<host::Touch>(c,start_.doubleMs);
        c.startTheater(ui::Page::splash);
        c.menuMusic();
    }
    // The carried item rides above the finger that hides its target.
    void stampCarried() {
        const auto& name=touch_->carried();
        if(name.empty()){icon_.reset();iconName_.clear();return;}
        if(name!=iconName_){
            iconName_=name;
            icon_.reset();
            try {
                const auto* bindings=core_->session->bindings();
                if(const auto path=bindings?bindings->inventoryImage(name,nfh84::assets::State::normal):std::nullopt)
                    if(auto image=core_->art->sprite(*path))icon_.emplace(std::move(image.image));
            }catch(const std::exception&){}
        }
        if(!icon_)return;
        const int w=icon_->width,h=icon_->height,left=touch_->at().x-w/2,top=touch_->at().y-h-24;
        auto& out=canvas_.pixels();
        for(int y=std::max(0,-top);y<h && top+y<ui::height;++y)for(int x=std::max(0,-left);x<w && left+x<ui::width;++x){
            const auto* in=icon_->rgba.data()+(static_cast<std::size_t>(y)*w+x)*4;
            auto* to=out.data()+(static_cast<std::size_t>(top+y)*ui::width+left+x)*4;
            for(int c=0;c<3;++c)to[c]=static_cast<std::uint8_t>(to[c]+(in[2-c]-to[c])*in[3]/255);
        }
    }
    void present() {
        dirty_=false;
        if(!window_ || !core_ || !core_->screen)return;
        (void)core_->compose(canvas_,start_.hints && touch_?touch_->pointer():std::nullopt);
        if(touch_)stampCarried();
        ANativeWindow_Buffer out{};
        if(ANativeWindow_lock(window_,&out,nullptr)!=0)return;
        const auto* from=reinterpret_cast<const std::uint32_t*>(canvas_.pixels().data());
        const int columns=std::min(out.width,ui::width),rows=std::min(out.height,ui::height);
        for(int y=0;y<rows;++y,from+=ui::width){
            auto* to=static_cast<std::uint32_t*>(out.bits)+static_cast<std::size_t>(y)*out.stride;
            for(int x=0;x<columns;++x){ // BGRA -> RGBX
                const auto p=from[x];
                to[x]=0xff000000u|(p&0xff00u)|((p>>16)&0xffu)|((p&0xffu)<<16);
            }
        }
        ANativeWindow_unlockAndPost(window_);
    }
    void handle(const Event& e) {
        auto& c=*core_;
        switch(e.kind){
        case Kind::down:touch_->down(e.at,e.time);break;
        case Kind::move:touch_->move(e.at);break;
        case Kind::up:touch_->up(e.at,e.time);break;
        case Kind::cancel:touch_->cancel();break;
        case Kind::back:
            touch_->cancel();
            if(c.ui.page==ui::Page::episodeIntro)c.stepEpisodeIntro(true);
            else c.back();
            break;
        case Kind::woody:
            if(c.ui.page==ui::Page::play && !c.ui.confirmation)
                (void)nfh::rebuild::cameraKey(c.camera,c.cameraFocus,*c.session,0x24,false,true);
            break;
        case Kind::pause:
            touch_->cancel();
            resumed_=false;
            c.background(true);
            break;
        case Kind::resume:
            if(!resumed_){resumed_=true;c.background(false);}
            break;
        }
    }
    void loop() {
        std::vector<Event> batch;
        while(!quit_){
            {
                std::unique_lock<std::mutex> lock(guard_);
                const auto ready=[&]{return closing_ || windowChanged_ || !events_.empty();};
                std::optional<std::uint32_t> delay;
                if(dirty_ && window_)delay=0;
                else if(resumed_ && window_)delay=core_->nextDeadline();
                if(delay){if(*delay)wake_.wait_for(lock,std::chrono::milliseconds(*delay),ready);}
                else wake_.wait(lock,ready);
                if(closing_)return;
                if(windowChanged_){
                    if(window_)ANativeWindow_release(window_);
                    window_=incoming_;
                    incoming_=nullptr;
                    windowChanged_=false;
                    if(window_)ANativeWindow_setBuffersGeometry(window_,ui::width,ui::height,WINDOW_FORMAT_RGBX_8888);
                    dirty_=true;
                    done_.notify_all();
                }
                batch.swap(events_);
            }
            for(const auto& e:batch){
                handle(e);
                core_->takePendingOpen();
                if(quit_)break;
            }
            batch.clear();
            if(quit_)break;
            core_->pumpUiAnimation();
            core_->pumpGameplay();
            if(dirty_)present();
        }
    }
    void run() {
        JavaVMAttachArgs args{JNI_VERSION_1_6,"nfh-engine",nullptr};
        if(vm->AttachCurrentThread(&env_,&args)!=JNI_OK)return;
        glyphs_.bind(env_,painter_);
        bool finished=true;
        try {
            open();
            loop();
        }catch(const std::exception& e){finished=false;fail(e.what());}
        touch_.reset();
        core_.reset(); // sound and archives end on the thread that made them
        {
            std::lock_guard<std::mutex> lock(guard_);
            if(window_)ANativeWindow_release(window_);
            window_=nullptr;
            dead_=true;
        }
        done_.notify_all();
        if(finished && quit_)call("onEngineQuit","()V");
        vm->DetachCurrentThread();
    }
    bool dead_=false;
public:
    Game(JNIEnv* env,jobject view,jobject painter,Start start):start_(std::move(start)),
        view_(env->NewGlobalRef(view)),painter_(env->NewGlobalRef(painter)) {
        // The Windows build links with an 8 MB stack; the default here is 1 MB.
        pthread_attr_t attributes;
        pthread_attr_init(&attributes);
        pthread_attr_setstacksize(&attributes,8u<<20);
        started_=pthread_create(&worker_,&attributes,[](void* self)->void*{
            static_cast<Game*>(self)->run();
            return nullptr;
        },this)==0;
        pthread_attr_destroy(&attributes);
        if(!started_)dead_=true;
    }
    void post(Kind kind,ui::Point at={},std::uint32_t time=0) {
        {
            std::lock_guard<std::mutex> lock(guard_);
            if(dead_)return;
            // Moves between two frames are one move.
            if(kind==Kind::move && !events_.empty() && events_.back().kind==Kind::move)events_.back()={kind,at,time};
            else if(events_.size()<256)events_.push_back({kind,at,time});
        }
        wake_.notify_one();
    }
    void touch(int action,int x,int y) {
        post(action==0?Kind::down:action==1?Kind::up:action==2?Kind::move:Kind::cancel,{x,y},presentationClockMs());
    }
    void command(int what){post(what==0?Kind::back:what==1?Kind::woody:what==2?Kind::pause:Kind::resume);}
    // Returns when the engine no longer draws to the previous surface.
    void surface(JNIEnv* env,jobject surface) {
        auto* next=surface?ANativeWindow_fromSurface(env,surface):nullptr;
        std::unique_lock<std::mutex> lock(guard_);
        if(dead_){if(next)ANativeWindow_release(next);return;}
        if(incoming_)ANativeWindow_release(incoming_);
        incoming_=next;
        windowChanged_=true;
        wake_.notify_one();
        if(!next)done_.wait(lock,[&]{return !windowChanged_ || dead_;});
    }
    void close(JNIEnv* env) {
        {std::lock_guard<std::mutex> lock(guard_);closing_=true;}
        wake_.notify_one();
        if(started_)pthread_join(worker_,nullptr);
        if(incoming_)ANativeWindow_release(incoming_);
        env->DeleteGlobalRef(view_);
        env->DeleteGlobalRef(painter_);
    }
};
Game* from(jlong handle){return reinterpret_cast<Game*>(handle);}
std::string utf8(JNIEnv* env,jstring s) {
    const auto size=env->GetStringLength(s);
    std::u16string raw(static_cast<std::size_t>(size),u'\0');
    env->GetStringRegion(s,0,size,reinterpret_cast<jchar*>(raw.data()));
    std::string out;
    for(std::size_t i=0;i<raw.size();++i){
        std::uint32_t c=raw[i];
        if(c>=0xd800 && c<0xdc00 && i+1<raw.size())c=0x10000+((c-0xd800)<<10)+(raw[++i]-0xdc00u);
        out+=host::narrow(std::wstring(1,static_cast<wchar_t>(c)));
    }
    return out;
}
}

extern "C" {
JNIEXPORT jint JNI_OnLoad(JavaVM* loaded,void*){vm=loaded;return JNI_VERSION_1_6;}
JNIEXPORT jlong JNICALL Java_org_nfh_player_GameView_nativeStart(JNIEnv* env,jobject self,jobject painter,
        jstring data,jstring profile,jint doubleMs,jboolean hints) {
    return reinterpret_cast<jlong>(new Game(env,self,painter,
        {utf8(env,data),utf8(env,profile),static_cast<std::uint32_t>(doubleMs),hints!=JNI_FALSE}));
}
JNIEXPORT void JNICALL Java_org_nfh_player_GameView_nativeSurface(JNIEnv* env,jclass,jlong game,jobject surface) {
    from(game)->surface(env,surface);
}
JNIEXPORT void JNICALL Java_org_nfh_player_GameView_nativeTouch(JNIEnv*,jclass,jlong game,jint action,jint x,jint y) {
    from(game)->touch(action,x,y);
}
JNIEXPORT void JNICALL Java_org_nfh_player_GameView_nativeCommand(JNIEnv*,jclass,jlong game,jint what) {
    from(game)->command(what);
}
JNIEXPORT void JNICALL Java_org_nfh_player_GameView_nativeStop(JNIEnv* env,jclass,jlong game) {
    from(game)->close(env);
    delete from(game);
}
}
