#pragma once
// Included inside namespace Layers99, after native layer/list helpers.
namespace Render {
struct Size { int width,height; };
struct Bits { BYTE* data; int pitch; };
struct Rect { int left,top,right,bottom; };
using Draw=void (__thiscall*)(void*,const Rect*,void*);
using HardwareDraw=void (__thiscall*)(void*,const Rect*,void*,void*);
using SourceMode=int (__cdecl*)(void*);
static LayerConfig::Settings settings;
static bool enabled;
static bool ready;
static bool reportedWaiting,reportedContext,reportedActive;
static BYTE* game;
static SourceMode sourceMode;
static Unary originalPaint;
template<class T> T method(void* object,unsigned slot) {
    return reinterpret_cast<T>((*static_cast<void***>(object))[slot]);
}
static int format(void* surface) { return method<int (__thiscall*)(void*)>(surface,5)(surface); }
static Size dimensions(void* surface) {
    Size s{}; method<Size* (__thiscall*)(void*,Size*)>(surface,4)(surface,&s); return s;
}
struct Lock {
    void* surface; Bits bits{};
    explicit Lock(void* s):surface(s) { method<void (__thiscall*)(void*,Bits*)>(s,6)(s,&bits); }
    ~Lock(){ method<Unary>(surface,7)(surface); }
};
static bool valid(Bits b,Size s) {
    return b.data && s.width>0 && s.height>0 && s.width<=8192 && s.height<=8192
        && b.pitch>=s.width*4 && uint64_t(b.pitch)*s.height<=256*1024*1024;
}
struct Capture {
    std::vector<uint32_t> pixels;
    void* target=nullptr;
    Size size{};
    Rect dirty{};
    LayerConfig::Setting setting{};
    unsigned layer=0;
    bool active=false;
    bool warned=false;
    void finish(bool fallback=false) {
        if(!target) return;
        {
        Lock output(target);
        if(valid(output.bits,size)) {
            for(int y=dirty.top;y<dirty.bottom;y++) {
                auto dst=reinterpret_cast<uint32_t*>(output.bits.data+y*output.bits.pitch);
                auto src=pixels.data()+size_t(y)*size.width;
                for(int x=dirty.left;x<dirty.right;x++) if(src[x]>>24) {
                    dst[x]=LayerBlend::compositeOpaque(dst[x],src[x],
                        fallback?LayerBlend::Mode::Normal:setting.mode,
                        fallback?1.0f:setting.opacity,unsigned(x),unsigned(y),layer);
                }
            }
        } else if(!warned) {
            warned=true; log("BLEND TARGET LOST: final surface lock failed; captured layer could not be presented this frame.");
        }
        }
        method<Unary>(target,1)(target); target=nullptr;
    }
    void fail() {
        finish(true); active=false;
        if(!warned) { warned=true; log("BLEND FALLBACK: unsupported surface/path or allocation failure; this layer uses Normal."); }
    }
    void begin(unsigned id) {
        layer=id; setting=settings[id];
        active=setting.mode!=LayerBlend::Mode::Normal || setting.opacity!=1.0f;
    }
    bool draw(void* painter,const Rect* clip,void* output) {
        if(!active) return false;
        if(setting.opacity==0.0f) return true;
        auto fields=static_cast<void**>(painter);
        void* source=fields[2];
        if(!source || !output || !clip || !fields[1]) { fail(); return false; }
        int sf=format(source), df=format(output);
        // These are the engine's verified software 32-bit paths. Other formats
        // return to native rendering, never reinterpret 16-bit data as pixels.
        if((sf!=1 && sf!=3) || (df!=1 && df!=3)) { fail(); return false; }
        Size s=dimensions(source), d=dimensions(output);
        if(target && target!=output) { fail(); return false; }
        const int* pos=static_cast<const int*>(fields[1])+6;
        int64_t px=pos[0],py=pos[1];
        int64_t left=std::max<int64_t>({0,clip->left,px}),top=std::max<int64_t>({0,clip->top,py});
        int64_t right=std::min<int64_t>({d.width,clip->right,px+s.width});
        int64_t bottom=std::min<int64_t>({d.height,clip->bottom,py+s.height});
        if(left>=right || top>=bottom) return true;
        bool straight=sf==3 || (sourceMode && sourceMode(painter)==1);
        Lock input(source);
        if(!valid(input.bits,s) || d.width<=0 || d.height<=0 || d.width>8192 || d.height>8192
            || uint64_t(d.width)*d.height>8*1024*1024) { fail(); return false; }
        if(!target) {
            { Lock test(output); if(!valid(test.bits,d)) { fail(); return false; } }
            try {
                if(d.width!=size.width || d.height!=size.height || pixels.empty())
                    pixels.assign(size_t(d.width)*d.height,0);
                else for(int y=dirty.top;y<dirty.bottom;y++)
                    std::fill(pixels.begin()+size_t(y)*d.width+dirty.left,
                        pixels.begin()+size_t(y)*d.width+dirty.right,0);
            }
            catch(...) { fail(); return false; }
            target=output; method<Unary>(target,0)(target); size=d;
            dirty={d.width,d.height,0,0};
        }
        dirty.left=std::min(dirty.left,int(left)); dirty.top=std::min(dirty.top,int(top));
        dirty.right=std::max(dirty.right,int(right)); dirty.bottom=std::max(dirty.bottom,int(bottom));
        const Effects::Effect* fx=Effects::current&&!Effects::current->identity?Effects::current:nullptr;
        static unsigned blendedReports;
        if(fx&&blendedReports<3) {
            ++blendedReports;
            char line[200];
            sprintf_s(line,"EFFECT IN BLENDED LAYER %u: source format %d, straight %d, sprite %dx%d.",layer,sf,straight?1:0,s.width,s.height);
            log(line);
        }
        for(int64_t y=top;y<bottom;y++) {
            auto src=reinterpret_cast<const uint32_t*>(input.bits.data+(y-py)*input.bits.pitch);
            auto dst=pixels.data()+size_t(y)*size.width;
            for(int64_t x=left;x<right;x++) {
                uint32_t p=src[x-px]; if(sf==3) p|=0xff000000;
                if(fx&&fx->crop.kind&&!fx->crop.inside(int(x-px),int(y-py),s.width,s.height)) continue;
                if(fx) dst[x]=LayerPixels::over(fx->apply(straight?premultiply(p):p),dst[x],false);   // an object effect inside a blended layer
                else dst[x]=LayerPixels::over(p,dst[x],straight);
            }
        }
        return true;
    }
    static uint32_t premultiply(uint32_t p) {
        const unsigned a=p>>24;
        if(a==255||!a) return a?p:0;
        uint32_t out=a<<24;
        for(unsigned s=0;s<24;s+=8) out|=((((p>>s)&255)*a+127)/255)<<s;
        return out;
    }
};
// One object with an effect, drawn straight into the frame (its layer is not blended).
static bool reportedEffectFallback;
static void effectFallback() {
    if(!reportedEffectFallback) { reportedEffectFallback=true; log("EFFECT FALLBACK: unsupported surface/path; this object is drawn without its effect."); }
}
static bool effectDraw(const Effects::Effect& fx,void* painter,const Rect* clip,void* output) {
    auto fields=static_cast<void**>(painter);
    void* source=fields[2];
    if(!source || !output || !clip || !fields[1]) { effectFallback(); return false; }
    const int sf=format(source), df=format(output);
    if((sf!=1 && sf!=3) || (df!=1 && df!=3)) { effectFallback(); return false; }
    const Size s=dimensions(source), d=dimensions(output);
    // For scale/rotation later: is the clip the whole frame every time (no dirty rectangles)?
    static unsigned clipReports;
    if(clipReports<3) {
        ++clipReports;
        char line[160];
        sprintf_s(line,"EFFECT CLIP %d %d %d %d on a %dx%d frame (sprite %dx%d).",clip->left,clip->top,clip->right,clip->bottom,d.width,d.height,s.width,s.height);
        log(line);
    }
    const int* pos=static_cast<const int*>(fields[1])+6;
    const int64_t px=pos[0],py=pos[1];
    const int64_t left=std::max<int64_t>({0,clip->left,px}),top=std::max<int64_t>({0,clip->top,py});
    const int64_t right=std::min<int64_t>({d.width,clip->right,px+s.width});
    const int64_t bottom=std::min<int64_t>({d.height,clip->bottom,py+s.height});
    const bool xfOn=fx.xf.count&&!fx.xf.identity();
    if(!xfOn&&(left>=right || top>=bottom)) return true;
    if(fx.k==0) return true;                                  // fully transparent
    const bool straight=sf==3 || (sourceMode && sourceMode(painter)==1);
    Lock input(source);
    if(!valid(input.bits,s)) { effectFallback(); return false; }
    Lock out(output);
    if(!valid(out.bits,d)) { effectFallback(); return false; }
    const uint32_t seed=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Effects::currentObject));
    if(xfOn) {
        // Flip / scale / rotation: every destination pixel of the transformed box looks up the picture (bilinear).
        const LayerXf::Rect rect{float(px),float(py),float(s.width),float(s.height)};
        const LayerXf::Box box=LayerXf::bounds(fx.xf,rect);
        const int64_t bl=std::max<int64_t>({0,clip->left,box.left}),bt=std::max<int64_t>({0,clip->top,box.top});
        const int64_t br=std::min<int64_t>({d.width,clip->right,box.right}),bb=std::min<int64_t>({d.height,clip->bottom,box.bottom});
        auto fetch=[&](int ix,int iy)->uint32_t {
            uint32_t p=reinterpret_cast<const uint32_t*>(input.bits.data+size_t(iy)*input.bits.pitch)[ix];
            if(sf==3) p|=0xff000000;
            return straight?Capture::premultiply(p):p;
        };
        for(int64_t y=bt;y<bb;y++) {
            auto dst=reinterpret_cast<uint32_t*>(out.bits.data+y*out.bits.pitch);
            for(int64_t x=bl;x<br;x++) {
                LayerXf::Pt at{};
                if(!LayerXf::inverseChain(fx.xf,rect,{float(x)+0.5f,float(y)+0.5f},at)) return true;   // a scale of zero: nothing to draw
                const float u=at.x-float(px),v=at.y-float(py);
                if(u<-0.5f||v<-0.5f||u>float(s.width)+0.5f||v>float(s.height)+0.5f) continue;
                if(fx.crop.kind) {
                    const int ix=std::min(s.width-1,std::max(0,int(std::floor(u)))),iy=std::min(s.height-1,std::max(0,int(std::floor(v))));
                    if(!fx.crop.inside(ix,iy,s.width,s.height)) continue;
                }
                uint32_t p=fx.apply(LayerXf::sample(u,v,s.width,s.height,fetch));
                if(!(p>>24)) continue;
                const uint32_t backdrop=dst[x]|0xff000000;
                dst[x]=fx.blend==LayerBlend::Mode::Normal?LayerPixels::over(p,backdrop,false)
                    :LayerBlend::compositeOpaque(backdrop,p,fx.blend,1.0f,unsigned(x),unsigned(y),seed);
            }
        }
        return true;
    }
    // Diagnostics for the first draws: formats, alpha mode and one opaque-ish pixel before/after.
    static unsigned pixelReports;
    if(pixelReports<6) {
        ++pixelReports;
        uint32_t sample=0,before=0;int64_t sx=-1,sy=-1;
        for(int64_t y=top;y<bottom&&sx<0;y++) {
            auto src=reinterpret_cast<const uint32_t*>(input.bits.data+(y-py)*input.bits.pitch);
            for(int64_t x=left;x<right;x++) if((src[x-px]>>24)>=0xc0) { sample=src[x-px];sx=x;sy=y;break; }
        }
        if(sx<0) { sx=left;sy=top;sample=reinterpret_cast<const uint32_t*>(input.bits.data+(top-py)*input.bits.pitch)[left-px]; }
        before=reinterpret_cast<uint32_t*>(out.bits.data+sy*out.bits.pitch)[sx];
        uint32_t p=sample; if(sf==3) p|=0xff000000;
        const uint32_t applied=fx.apply(straight?Capture::premultiply(p):p);
        char line[300];
        sprintf_s(line,"EFFECT PIXEL source format %d, frame format %d, straight %d, mode %d; src %08x dst %08x -> fx %08x out %08x; k %u m %u %u %u; sprite %dx%d at %lld,%lld",
            sf,df,straight?1:0,sourceMode?sourceMode(painter):-1,sample,before,applied,LayerPixels::over(applied,before|0xff000000,false),
            fx.k,fx.m[0],fx.m[1],fx.m[2],s.width,s.height,px,py);
        log(line);
    }
    for(int64_t y=top;y<bottom;y++) {
        auto src=reinterpret_cast<const uint32_t*>(input.bits.data+(y-py)*input.bits.pitch);
        auto dst=reinterpret_cast<uint32_t*>(out.bits.data+y*out.bits.pitch);
        for(int64_t x=left;x<right;x++) {
            if(fx.crop.kind&&!fx.crop.inside(int(x-px),int(y-py),s.width,s.height)) continue;
            uint32_t p=src[x-px]; if(sf==3) p|=0xff000000;
            p=fx.apply(straight?Capture::premultiply(p):p);
            if(!(p>>24)) continue;
            // The frame is XRGB (its alpha byte is 0 and means nothing): it is an opaque backdrop.
            const uint32_t backdrop=dst[x]|0xff000000;
            dst[x]=fx.blend==LayerBlend::Mode::Normal?LayerPixels::over(p,backdrop,false)
                :LayerBlend::compositeOpaque(backdrop,p,fx.blend,1.0f,unsigned(x),unsigned(y),seed);
        }
    }
    return true;
}
static thread_local Capture capture;
struct PainterProxy { void** vtable; void* context; void* source; void* original; };
static void __fastcall captureDraw(void* p,void*,const Rect* clip,void* target) {
    auto real=static_cast<PainterProxy*>(p)->original;
    if(capture.active) { if(!capture.draw(real,clip,target)) method<Draw>(real,A->drawSlot)(real,clip,target); return; }
    if(Effects::current&&effectDraw(*Effects::current,real,clip,target)) return;
    method<Draw>(real,A->drawSlot)(real,clip,target);
}
static void __fastcall hardwareDraw(void* p,void*,const Rect* clip,void* region,void* target) {
    auto real=static_cast<PainterProxy*>(p)->original;
    if(capture.active) capture.fail(); else effectFallback();
    method<HardwareDraw>(real,A->hardwareSlot)(real,clip,region,target);
}
static void __fastcall paintHook(void* painter,void*) {
    if(!capture.active&&!(Effects::current&&!Effects::current->identity)) { originalPaint(painter); return; }
    void* table[10]; memcpy(table,*static_cast<void***>(painter),sizeof(table));
    table[A->drawSlot]=reinterpret_cast<void*>(&captureDraw); table[A->hardwareSlot]=reinterpret_cast<void*>(&hardwareDraw);
    auto fields=static_cast<void**>(painter);
    PainterProxy proxy{table,fields[1],fields[2],painter};
    // Native dispatch retains its clipping/refcount logic. Only the temporary
    // proxy redirects drawing; cached painters and their vtables are untouched.
    originalPaint(&proxy);
}
using Update=void (__thiscall*)(void*,void*,DWORD,char,void*);
using Begin=void (__thiscall*)(void*,void*);
using ObjectDraw=void (__thiscall*)(void*,void*,void*,void*,char);
static Update originalUpdate;
static ObjectDraw drawObject;
struct Frame {
    void* engine;
    void* context;
    void** originalTable;
    void* rtti=nullptr;
    void* table[29]{};
    Node* heads[5]{};
    bool hidden=false;
    char animate;
    void restore() {
        if(!hidden) return;
        for(int i=0;i<5;i++) list(engine,i).head=heads[i];
        hidden=false;
    }
    ~Frame() {
        restore(); capture.active=false;
        if(capture.target) { method<Unary>(capture.target,1)(capture.target); capture.target=nullptr; }
        *static_cast<void***>(context)=originalTable;
    }
};
static_assert(offsetof(Frame,table)==offsetof(Frame,rtti)+sizeof(void*),"preserve vtable[-1] RTTI");
static thread_local Frame* frame;
static void restoreLists() { if(frame) frame->restore(); }
static void renderLayers(Frame& f) {
    State* state=stateFor(f.engine);
    Effects::resolve(f.engine);
    const POINT jolt=Camera::beforePass(f.engine);
    int* view=Camera::offset(f.engine);
    view[0]+=jolt.x;view[1]+=jolt.y;
    struct Unshake { int* v;POINT j; ~Unshake(){ v[0]-=j.x;v[1]-=j.y; } } unshake{view,jolt};
    for(int i=0;i<5;i++) {
        Node* head=list(f.engine,i).head;
        if(!head) continue;
        int group=-1;
        for(Node* node=head->next;node!=head;node=node->next) {
            int id=i<4?i:layer(state,node);
            if(group!=id) { capture.finish(); capture.begin(unsigned(id)); group=id; }
            Effects::NodeScope effect(Effects::any()?node->object:nullptr);
            if(Effects::current) Effects::noteDrawn(node->object,i<4?i:id);
            drawObject(static_cast<BYTE*>(f.engine)+0x6c,node->object,f.engine,
                static_cast<void**>(f.engine)[0x18],f.animate);
        }
        capture.finish(); capture.active=false;
    }
    // The native bucket loop contains no callbacks when its heads are null.
    // Any later overlay mutation restores the real heads through our mutator hooks.
    for(int i=0;i<5;i++) { f.heads[i]=list(f.engine,i).head; list(f.engine,i).head=nullptr; }
    f.hidden=true;
}
static void __fastcall beginHook(void* context,void*,void* viewport) {
    Frame& f=*frame;
    // Loading messages also enter this context to render temporary surfaces.
    // Only the verified main-frame call site owns the engine's layer lists.
    reinterpret_cast<Begin>(f.originalTable[11])(context,viewport);
    if(_ReturnAddress()==base+A->updateReturnBegin) renderLayers(f);
}
static void __fastcall endHook(void* context,void*) {
    Frame& f=*frame;
    if(_ReturnAddress()==base+A->updateReturnEnd) f.restore();
    reinterpret_cast<Unary>(f.originalTable[12])(context);
}
static void __fastcall updateHook(void* engine,void*,void* queue,DWORD time,char animate,void* extra) {
    std::lock_guard<std::recursive_mutex> lock(mutex);
    // The frame path runs for blended layers or while a script has object effects.
    if(!enabled&&!Effects::any()&&!((Camera::held||Camera::shake>0)&&engine==Camera::scene)) { originalUpdate(engine,queue,time,animate,extra); return; }
    if(frame) {
        restoreLists(); capture.fail();
        struct NativeContext {
            Frame* parent;
            void** previous;
            explicit NativeContext(Frame* f):parent(f),previous(*static_cast<void***>(f->context)) {
                *static_cast<void***>(parent->context)=parent->originalTable;
            }
            ~NativeContext(){ *static_cast<void***>(parent->context)=previous; }
        } native(frame);
        originalUpdate(engine,queue,time,animate,extra); return;
    }
    if(!sourceMode) {
        auto alpha=GetModuleHandleW(L"WindowAlphaFixmod.dll");
        if(alpha) sourceMode=reinterpret_cast<SourceMode>(GetProcAddress(alpha,"WindowAlphaFixSourceMode"));
    }
    if(!sourceMode || !sourceMode(nullptr)) {
        if(!reportedWaiting) { reportedWaiting=true; log("BLEND WAITING: updated WindowAlphaFixmod.dll must be active; using native drawing."); }
        originalUpdate(engine,queue,time,animate,extra); return;
    }
    void* context=static_cast<void**>(engine)[2];
    auto table=*static_cast<void***>(context);
    // The supported DirectDraw1Context has 29 methods through its deleting
    // destructor (+0x70). Other context implementations retain native rendering.
    if((table!=reinterpret_cast<void**>(game+A->gameTableA) && table!=reinterpret_cast<void**>(game+A->gameTableB))
        || table[11]!=game+A->beginFn || table[12]!=game+A->endFn) {
        if(!reportedContext) { reportedContext=true; log("BLEND FALLBACK: unsupported drawing context; using native drawing."); }
        originalUpdate(engine,queue,time,animate,extra); return;
    }
    Frame f{}; f.engine=engine; f.context=context; f.originalTable=table; f.animate=animate;
    f.rtti=table[-1];
    memcpy(f.table,table,sizeof(f.table));
    f.table[11]=reinterpret_cast<void*>(&beginHook); f.table[12]=reinterpret_cast<void*>(&endHook);
    if(!reportedActive) { reportedActive=true; log("BLEND ACTIVE: 27 modes; one reusable layer buffer; software 32-bit drawing."); }
    struct Scope { ~Scope(){ frame=nullptr; } } scope;
    frame=&f; *static_cast<void***>(context)=f.table;
    originalUpdate(engine,queue,time,animate,extra);
}
// Every entry is a vtable +0x0c referring to the same verified clipped painter.
static std::vector<DWORD> painterSlots(BYTE* image) {
    std::vector<DWORD> slots;
    for(DWORD rva=A->painterLo;rva<A->painterHi;rva+=4)
        if(*reinterpret_cast<void**>(image+rva)==image+A->painter) slots.push_back(rva);
    return slots;
}
static inline bool install(BYTE* image) {
    auto slots=painterSlots(image);
    if(slots.size()!=A->painterCount) return false;
    std::vector<DWORD> protections(slots.size());
    unsigned n=0;
    for(;n<slots.size();n++) if(!VirtualProtect(image+slots[n],4,PAGE_READWRITE,&protections[n])) break;
    if(n!=slots.size()) {
        while(n) { --n; DWORD ignored; VirtualProtect(image+slots[n],4,protections[n],&ignored); }
        return false;
    }
    game=image; Effects::gameImage=image; originalPaint=reinterpret_cast<Unary>(game+A->painter);
    originalUpdate=reinterpret_cast<Update>(base+A->update);
    drawObject=reinterpret_cast<ObjectDraw>(base+A->drawObject);
    for(DWORD slot:slots) InterlockedExchangePointer(reinterpret_cast<void* volatile*>(image+slot),reinterpret_cast<void*>(&paintHook));
    for(size_t i=slots.size();i>0;) { --i; DWORD ignored; VirtualProtect(image+slots[i],4,protections[i],&ignored); }
    return true;
}
}
