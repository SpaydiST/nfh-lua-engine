#pragma once
// Cutscenes inside the script engine: level_x/intro.mp4 before a level loads and level_x/outro.mp4
// after a win, both read from data\modloader.bnd. No helper program and no second DLL:
//   * a worker thread decodes the clip with Media Foundation (InProcessVideo.h, H.264, DXVA);
//   * the game thread shows the frames in its own borderless window above the game and
//     answers only that window's messages, so the game's own window procedure and its
//     DirectDraw surfaces are never touched;
//   * Esc skips; the music pauses while the clip plays and comes back afterwards.
// Included after custom-loading/CustomLoading.cpp, whose intro/outro points it takes over.
#include <cmath>
#include <memory>
#include <set>
#include "CutsceneXml.h"
#include "../cutscenes/VideoPolicy.h"
#include "../cutscenes/InProcessVideo.h"

namespace Cutscenes {
static bool soundSupported;
static thread_local bool playing;
static void log(const char* text) { ModLog::write("Cutscenes",text); }
template<class T> static T& field(void* object,size_t offset) { return *reinterpret_cast<T*>(static_cast<BYTE*>(object)+offset); }
template<class T> static T method(void* object,size_t offset) { return reinterpret_cast<T>(field<void**>(object,0)[offset/4]); }

struct FindWindowState { HWND result=nullptr;DWORD process=GetCurrentProcessId(); };
static BOOL CALLBACK findWindow(HWND window,LPARAM value) {
    auto& found=*reinterpret_cast<FindWindowState*>(value);DWORD process=0;
    GetWindowThreadProcessId(window,&process);wchar_t name[32]{};GetClassNameW(window,name,_countof(name));
    if(process==found.process&&!wcscmp(name,L"GW")&&IsWindowVisible(window)&&!GetWindow(window,GW_OWNER)) { found.result=window;return FALSE; }
    return TRUE;
}
static HWND gameWindow() { FindWindowState found;EnumWindows(&findWindow,reinterpret_cast<LPARAM>(&found));return found.result; }

// Pauses every stream of the game's sound engine while a clip plays and restores them afterwards.
struct Pause {
    void* engine=nullptr;
    double volume=1;
    struct Saved { unsigned slot;void* handle; };
    std::vector<Saved> saved;
    static bool records(void* e,BYTE*& first,unsigned& count) {
        first=field<BYTE*>(e,0xc);const auto begin=reinterpret_cast<uintptr_t>(first),end=reinterpret_cast<uintptr_t>(field<BYTE*>(e,0x10));
        if(!begin||end<begin||(end-begin)%0x4c||(end-begin)/0x4c>256)return false;
        count=static_cast<unsigned>((end-begin)/0x4c);return true;
    }
    struct Lock {
        CRITICAL_SECTION* section;
        explicit Lock(void* e):section(field<CRITICAL_SECTION*>(e,0x58)){EnterCriticalSection(section);}
        ~Lock(){LeaveCriticalSection(section);}
    };
    Pause() {
        if(!soundSupported)return;
        auto image=reinterpret_cast<BYTE*>(GetModuleHandleW(L"SFXEngine.dll"));if(!image)return;
        void* value=field<void*>(image,0x184c8);if(!value||!field<BYTE>(value,0x54))return;
        Lock lock(value);if(field<unsigned>(value,0x84)>=0x7fffffff)return;
        const double selected=double(method<float(__thiscall*)(void*)>(value,0x40)(value))*double(method<float(__thiscall*)(void*)>(value,0x38)(value));
        volume=std::isfinite(selected)?std::clamp(selected,0.0,1.0):1.0;
        BYTE* first=nullptr;unsigned count=0;
        if(!records(value,first,count))return;
        saved.reserve(count);
        if(!field<unsigned>(value,0x84))for(unsigned i=0;i<count;++i) {
            BYTE* record=first+i*0x4c;
            if(field<void*>(record,4)&&field<BYTE>(record,0x3c)&&field<BYTE>(record,0x3d))saved.push_back({i,field<void*>(record,4)});
        }
        method<void(__thiscall*)(void*)>(value,0)(value);
        method<void(__thiscall*)(void*,bool)>(value,0x5c)(value,true);engine=value;
    }
    ~Pause() {
        if(!engine)return;
        {
            Lock lock(engine);method<void(__thiscall*)(void*,bool)>(engine,0x5c)(engine,false);
            BYTE* first=nullptr;unsigned count=0;
            if(!field<unsigned>(engine,0x84)&&records(engine,first,count))for(const auto& old:saved) {
                if(old.slot>=count)continue;BYTE* record=first+old.slot*0x4c;
                if(field<void*>(record,4)==old.handle&&field<BYTE>(record,0x3c)&&!field<BYTE>(record,0x3d)) {
                    field<BYTE>(record,0x3d)=1;
                    auto miles=GetModuleHandleW(L"mss32.dll");
                    auto pause=reinterpret_cast<void(__stdcall*)(void*,int)>(GetProcAddress(miles,"_AIL_pause_stream@8"));
                    if(pause)pause(old.handle,1);
                }
            }
        }
        method<void(__thiscall*)(void*)>(engine,4)(engine);
    }
};

static LRESULT CALLBACK screenProcedure(HWND window,UINT message,WPARAM w,LPARAM l) {
    switch(message) {
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: { PAINTSTRUCT paint{};BeginPaint(window,&paint);EndPaint(window,&paint);return 0; }
    case WM_CLOSE: return 0;
    case WM_NCHITTEST: return HTTRANSPARENT;       // clicks go to the game, which is paused anyway
    }
    return DefWindowProcW(window,message,w,l);
}
// A child window of the game window itself: it lies inside the game's own window, moves and minimizes with it.
static bool childScreen=true;
static HWND makeScreen(HWND game,int x,int y,int width,int height) {
    static ATOM atom;
    if(!atom) {
        WNDCLASSW c{};c.lpfnWndProc=&screenProcedure;c.hInstance=GetModuleHandleW(nullptr);c.lpszClassName=L"NFHCutscene";
        c.hbrBackground=static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));c.hCursor=nullptr;
        atom=RegisterClassW(&c);if(!atom)return nullptr;
    }
    HWND window=nullptr;
    if(childScreen&&game)window=CreateWindowExW(WS_EX_NOACTIVATE,L"NFHCutscene",L"",WS_CHILD|WS_CLIPSIBLINGS,0,0,width,height,game,nullptr,GetModuleHandleW(nullptr),nullptr);
    if(window) { SetWindowPos(window,HWND_TOP,0,0,width,height,SWP_NOACTIVATE|SWP_SHOWWINDOW);return window; }
    window=CreateWindowExW(WS_EX_TOPMOST|WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW,L"NFHCutscene",L"",WS_POPUP,x,y,width,height,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    if(window)ShowWindow(window,SW_SHOWNOACTIVATE);
    return window;
}
// One decoded frame (24-bit bottom-up TGA) onto the window, 1:1 or scaled to it.
static void showFrame(HWND window,const BYTE* tga,size_t size,int width,int height,std::vector<BYTE>& rows) {
    if(size<18||tga[2]!=2||tga[16]!=24)return;
    const int w=tga[12]|(tga[13]<<8),h=tga[14]|(tga[15]<<8);
    if(w<=0||h<=0||size<18+size_t(w)*h*3)return;
    const size_t source=size_t(w)*3,stride=(source+3)&~size_t(3);
    const BYTE* pixels=tga+18;
    if(stride!=source) {
        rows.assign(stride*h,0);
        for(int y=0;y<h;++y)memcpy(rows.data()+stride*y,pixels+source*y,source);
        pixels=rows.data();
    }
    BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=w;info.bmiHeader.biHeight=h;
    info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=24;info.bmiHeader.biCompression=BI_RGB;
    HDC dc=GetDC(window);if(!dc)return;
    if(w==width&&h==height)SetDIBitsToDevice(dc,0,0,w,h,0,0,0,h,pixels,&info,DIB_RGB_COLORS);
    else StretchDIBits(dc,0,0,width,height,0,0,w,h,pixels,&info,DIB_RGB_COLORS,SRCCOPY);
    ReleaseDC(window,dc);
}
// The decoder's worker must never be waited for on the game thread (Media Foundation can stall):
// a janitor thread stops it and frees it.
static void retire(VideoDecoder* decoder) {
    HANDLE janitor=CreateThread(nullptr,0,[](void* value)->DWORD {
        auto* owned=static_cast<VideoDecoder*>(value);
        const bool joined=owned->stop();
        char text[200]{};
        sprintf_s(text,"Cutscene ended: %u frames, native=%ux%u, canvas=%ux%u, stage=%s, HRESULT=%08lx.",owned->frames(),owned->width(),owned->height(),
            owned->canvasWidth(),owned->canvasHeight(),owned->stage(),static_cast<unsigned long>(owned->error()));
        log(text);
        if(joined)delete owned;else log("Video worker did not stop in time; its state is kept alive.");
        return 0;
    },decoder,0,nullptr);
    if(janitor)CloseHandle(janitor);else log("Cannot start cleanup thread; decoder state is kept alive.");
}
// label empty = a clip that may simply not exist (the intro.mp4 / outro.mp4 fallback): stay silent then.
static bool playVideo(const std::wstring& root,const std::wstring& relative,bool skippable,const std::string& label) {
    if(playing||root.empty())return false;
    try {
        const auto source=ModResources::video(root,relative);
        if(source.path.empty()) { if(!label.empty())log(("Cutscene '"+label+"': the video file is not in modloader.bnd.").c_str());return false; }
        HWND game=gameWindow();if(!game) { log("No visible game window for the cutscene; continuing.");return false; }
        // Media Foundation and Direct3D 11 are delay-loaded: a missing DLL (Windows N) must not crash the game.
        for(const wchar_t* dll:{L"mfplat.dll",L"d3d11.dll"})
            if(!LoadLibraryExW(dll,nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32)) { log("Media Foundation or Direct3D 11 is not installed; no cutscene.");return false; }
        struct Busy { Busy(){playing=true;} ~Busy(){playing=false;} } busy;
        RECT client{};GetClientRect(game,&client);POINT origin{0,0};ClientToScreen(game,&origin);
        const int width=client.right,height=client.bottom;
        if(width<=0||height<=0)return false;
        Pause pause;
        auto* decoder=new VideoDecoder();
        if(!decoder->start(source.path,source.offset,source.length,source.handle?source.handle->value:nullptr,pause.volume,unsigned(width),unsigned(height),8000)) {
            char text[160]{};
            sprintf_s(text,"Cutscene decoder not ready (stage=%s, HRESULT=%08lx); continuing.",decoder->stage(),static_cast<unsigned long>(decoder->error()));
            log(text);
            if(decoder->stop())delete decoder;
            return false;
        }
        HWND screen=makeScreen(game,origin.x,origin.y,width,height);
        if(!screen) { log("Cannot create the cutscene window; continuing.");retire(decoder);return false; }
        log(("Playing cutscene '"+(label.empty()?std::string("fallback"):label)+"'"+(skippable?"; Esc skips.":"; it cannot be skipped.")).c_str());
        std::vector<BYTE> rows;
        const DWORD pid=GetCurrentProcessId();
        const ULONGLONG begin=GetTickCount64();
        bool skipped=false,completed=false;
        for(;;) {
            MSG message{};
            while(PeekMessageW(&message,screen,0,0,PM_REMOVE)) { TranslateMessage(&message);DispatchMessageW(&message); }
            DWORD foreground=0;GetWindowThreadProcessId(GetForegroundWindow(),&foreground);
            if(skippable&&skipKey(foreground,0,pid,GetAsyncKeyState(VK_ESCAPE))) { skipped=true;break; }
            const BYTE* frame=nullptr;size_t size=0;
            const int status=decoder->next(&frame,&size);
            if(status==2) { completed=SUCCEEDED(decoder->error());break; }
            if(status==1)showFrame(screen,frame,size,width,height,rows);
            else MsgWaitForMultipleObjectsEx(0,nullptr,5,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
            if(GetTickCount64()-begin>6ull*60*60*1000)break;
        }
        DestroyWindow(screen);
        retire(decoder);
        // Keys pressed during the clip (the skip included) must not reach the menu.
        MSG key{};while(PeekMessageW(&key,game,WM_KEYFIRST,WM_KEYLAST,PM_REMOVE)) {}
        if(skipped)log("Cutscene skipped by the player.");
        return skipped||completed;
    } catch(...) { log("Cutscene failed; continuing."); }
    return false;
}

// ---- frame sequences: <folder>/0001.tga, 0002.tga ... in gfxdata.bnd (or modloader.bnd), shown at fps ----
// Open through the game's active sound filesystem (stock quality selection and
// mod overlays), but play a private Miles sample. Stopping a cutscene then
// cannot stop other users of the same filename.
static std::vector<BYTE> readFrameSound(const std::string& path) {
    auto** owner=CustomLoading::LoadingAudio::engineSlot;
    if(path.empty()||!owner||!*owner||!field<BYTE>(*owner,0x54))return {};
    void* engine=*owner;
    CustomLoading::LoadingAudio::Lock lock(engine);
    void* fs=field<void*>(engine,0x48);
    if(!fs)return {};
    struct File { void* handle=nullptr;~File(){CustomLoading::release(handle);} } f;
    method<void**(__thiscall*)(void*,void**,const char*)>(fs,0x10)(fs,&f.handle,path.c_str());
    if(!f.handle)return {};
    const auto size=method<unsigned(__thiscall*)(void*)>(f.handle,0x1c)(f.handle);
    if(!size||size>(64u<<20))return {};
    std::vector<BYTE> bytes(size);
    if(method<unsigned(__thiscall*)(void*,void*,unsigned)>(f.handle,0x18)(f.handle,bytes.data(),size)!=size)return {};
    return bytes;
}
static bool readFrame(const std::wstring& root,const std::string& name,std::vector<BYTE>& out) {
    std::wstring relative;for(char c:name)relative.push_back(c=='/'?L'\\':static_cast<wchar_t>(static_cast<unsigned char>(c)));
    const auto data=ModStorage::dataRoot();
    if(!data.empty()&&ModStorage::isFile(data+L"\\gfxdata.bnd")) { out=ModResources::read(data+L"\\gfxdata.bnd",relative,16u<<20);if(out.size()>=18)return true; }
    if(!root.empty()) { out=ModResources::read(root,relative,16u<<20);if(out.size()>=18)return true; }
    return false;
}
// Uncompressed true-colour TGA (24 or 32 bit, either origin) onto the window, scaled to it.
static void showTga(HWND window,const std::vector<BYTE>& tga,int width,int height) {
    if(tga.size()<18||tga[2]!=2||(tga[16]!=24&&tga[16]!=32))return;
    const int w=tga[12]|(tga[13]<<8),h=tga[14]|(tga[15]<<8),bytes=tga[16]/8;
    const size_t offset=18+tga[0];
    if(w<=0||h<=0||tga.size()<offset+size_t(w)*h*bytes)return;
    std::vector<BYTE> rows;const BYTE* pixels=tga.data()+offset;
    const size_t source=size_t(w)*bytes,stride=(source+3)&~size_t(3);
    if(stride!=source) {
        rows.assign(stride*h,0);
        for(int y=0;y<h;++y)memcpy(rows.data()+stride*y,pixels+source*y,source);
        pixels=rows.data();
    }
    BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=w;
    info.bmiHeader.biHeight=(tga[17]&0x20)?-h:h;                 // bit 5: rows run top to bottom
    info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=static_cast<WORD>(tga[16]);info.bmiHeader.biCompression=BI_RGB;
    HDC dc=GetDC(window);if(!dc)return;
    StretchDIBits(dc,0,0,width,height,0,0,w,h,pixels,&info,DIB_RGB_COLORS,SRCCOPY);
    ReleaseDC(window,dc);
}
static bool playFrames(const std::wstring& root,const std::string& folder,int fps,const std::string& sound,bool skippable,const std::string& label) {
    if(playing||root.empty()||fps<1)return false;
    try {
        std::vector<std::vector<BYTE>> frames;
        for(int i=1;i<=9999&&frames.size()<3000;++i) {
            char number[16];sprintf_s(number,"/%04d.tga",i);
            std::vector<BYTE> bytes;
            if(!readFrame(root,folder+number,bytes))break;
            frames.push_back(std::move(bytes));
        }
        if(frames.empty()) { log(("Cutscene '"+label+"': no "+folder+"/0001.tga in gfxdata.bnd or modloader.bnd.").c_str());return false; }
        HWND game=gameWindow();if(!game) { log("No visible game window for the cutscene; continuing.");return false; }
        struct Busy { Busy(){playing=true;} ~Busy(){playing=false;} } busy;
        RECT client{};GetClientRect(game,&client);POINT origin{0,0};ClientToScreen(game,&origin);
        const int width=client.right,height=client.bottom;
        if(width<=0||height<=0)return false;
        auto samples=readFrameSound(sound); // owns the PCM bytes until after the private voice stops
        std::unique_ptr<Pause> pause;
        CustomLoading::LoadingAudio voice;
        const bool audible=CustomLoading::validWav(samples)&&voice.play(samples,1);
        if(!audible) {
            if(!sound.empty())log(("Cutscene '"+label+"': cannot play "+sound+".").c_str());
            pause=std::make_unique<Pause>();
        }
        HWND screen=makeScreen(game,origin.x,origin.y,width,height);
        if(!screen) { log("Cannot create the cutscene window; continuing.");return false; }
        log(("Playing frames '"+label+"' ("+std::to_string(frames.size())+" at "+std::to_string(fps)+" fps)"+(skippable?"; Esc skips.":"; it cannot be skipped.")).c_str());
        const DWORD pid=GetCurrentProcessId();
        const ULONGLONG begin=GetTickCount64();
        size_t shown=frames.size();bool skipped=false;
        for(;;) {
            MSG message{};
            while(PeekMessageW(&message,screen,0,0,PM_REMOVE)) { TranslateMessage(&message);DispatchMessageW(&message); }
            DWORD foreground=0;GetWindowThreadProcessId(GetForegroundWindow(),&foreground);
            if(skippable&&skipKey(foreground,0,pid,GetAsyncKeyState(VK_ESCAPE))) { skipped=true;break; }
            const size_t index=static_cast<size_t>((GetTickCount64()-begin)*fps/1000);
            if(index>=frames.size())break;
            if(index!=shown) { showTga(screen,frames[index],width,height);shown=index; }
            if(audible)voice.update();
            MsgWaitForMultipleObjectsEx(0,nullptr,4,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
        }
        DestroyWindow(screen);
        voice.stop(); // normal end, Escape, and exceptions all release the owned sample
        MSG key{};while(PeekMessageW(&key,game,WM_KEYFIRST,WM_KEYLAST,PM_REMOVE)) {}
        if(skipped)log("Cutscene skipped by the player.");
        return true;
    } catch(...) { log("Cutscene failed; continuing."); }
    return false;
}

// ---- dialogs/cutscenes.xml and the "seen" list ------------------------------------------------
static bool (*readXml)(std::string&);
// Scenes are Lua: the engine starts the scene script (name, file, live, skippable) and it runs on its own.
static bool (*startScene)(const std::string&,const std::string&,bool,bool);           // set by the engine: the mod copy, else gamedata.bnd
static std::vector<CutsceneXml::Entry> entries;
static bool loaded;
static std::set<std::string> seen;
static std::wstring seenFile() {
    const auto folder=ModStorage::instance(L"scripts");
    return folder.empty()?L"":folder+L"\\cutscenes_seen.txt";
}
static void loadSeen() {
    seen.clear();
    const auto file=seenFile();
    if(file.empty()||!ModStorage::isFile(file))return;
    const auto slash=file.find_last_of(L'\\');
    const auto bytes=ModResources::read(file.substr(0,slash),file.substr(slash+1),1<<20);
    std::string name;
    for(BYTE c:bytes) {
        if(c=='\n'||c=='\r') { if(!name.empty())seen.insert(name);name.clear(); }
        else if(name.size()<64)name.push_back(static_cast<char>(c));
    }
    if(!name.empty())seen.insert(name);
}
static void saveSeen() {
    const auto file=seenFile();
    if(file.empty()||!ModStorage::ensureDirectory(ModStorage::directory(file))) { log("Cannot find the profile folder; the 'seen' list is not saved.");return; }
    std::string text;for(const auto& name:seen)text+=name+"\r\n";
    const auto temporary=file+L".tmp";
    HANDLE handle=CreateFileW(ModStorage::nativePath(temporary).c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(handle==INVALID_HANDLE_VALUE) { log("Cannot write the 'seen' list.");return; }
    DWORD written=0;
    bool ok=WriteFile(handle,text.data(),static_cast<DWORD>(text.size()),&written,nullptr)&&written==text.size()&&FlushFileBuffers(handle);
    CloseHandle(handle);
    if(ok)ok=MoveFileExW(ModStorage::nativePath(temporary).c_str(),ModStorage::nativePath(file).c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=FALSE;
    if(!ok) { DeleteFileW(ModStorage::nativePath(temporary).c_str());log("Cannot write the 'seen' list."); }
}
static void load() {
    if(loaded)return;
    loaded=true;entries.clear();
    loadSeen();
    std::string xml;
    if(!readXml||!readXml(xml))return;                     // no cutscenes.xml: only the intro.mp4/outro.mp4 fallback
    const auto result=CutsceneXml::scan(xml);
    for(const auto& problem:result.problems)log(("cutscenes.xml: "+problem).c_str());
    entries=result.entries;
    log((std::to_string(entries.size())+" cutscene(s) declared in dialogs/cutscenes.xml.").c_str());
}
static std::wstring widen(const std::string& text) { return std::wstring(text.begin(),text.end()); }   // paths are ASCII (MenuXml::soundPath)
// The game's folder-relative path of a video: "name.mp4" next to the level, or a full path inside modloader.bnd.
static std::wstring videoPath(const CutsceneXml::Entry& e) {
    std::string path=e.file;
    if(path.find('/')==std::string::npos&&path.find('\\')==std::string::npos&&!e.level.empty())path=e.level+"/"+path;
    for(char& c:path)if(c=='/')c='\\';
    return widen(path);
}
static bool playEntry(const std::wstring& root,const CutsceneXml::Entry& e) {
    if(e.once&&seen.count(e.name))return false;
    bool done=false;
    if(e.type==CutsceneXml::Video)done=playVideo(root,videoPath(e),e.skippable,e.name);
    else if(e.type==CutsceneXml::Frames)done=playFrames(root,e.file,e.fps,e.sound,e.skippable,e.name);
    else if(e.type==CutsceneXml::Scene)
        return startScene&&startScene(e.name,e.file,e.live,e.skippable); // asynchronous; Lua reports completion
    if(done&&e.once) { seen.insert(e.name);saveSeen(); }
    return done;
}
// Plays every cutscene declared for the event (and the level); returns how many are declared for it.
static int fire(const std::wstring& root,const std::string& event,const std::wstring& level) {
    load();
    std::string narrow;
    for(wchar_t c:level)narrow.push_back(c<128?static_cast<char>(c):'?');
    int declared=0;
    for(const auto& e:entries) {
        if(e.on!=event||(!e.level.empty()&&e.level!=narrow))continue;
        ++declared;playEntry(root,e);
    }
    return declared;
}
static std::wstring currentRoot() { return ModResources::root(); }
static std::wstring currentLevel;     // the level whose script runs (Lua level_start), for level.start and menu events
static void __cdecl beforeLevel(const wchar_t* root,const wchar_t* level) {
    if(playing||!root||!level||!ModStorage::levelName(level))return;
    if(!fire(root,"level.intro",level))playVideo(root,std::wstring(level)+L"\\intro.mp4",true,"");
}
static void __cdecl afterLevel(const wchar_t* root,const wchar_t* level) {
    if(playing||!root||!level||!ModStorage::levelName(level))return;
    const int declared=fire(root,"level.outro",level)+fire(root,"level.win",level);
    if(!declared)playVideo(root,std::wstring(level)+L"\\outro.mp4",true,"");
}
static void __cdecl afterDefeat(const wchar_t* root,const wchar_t* level) {
    if(playing||!root||!level||!ModStorage::levelName(level))return;
    fire(root,"level.lose",level);
}
// Lua: cutscene_play name -> played?, cutscene_fire event -> number declared, cutscene_reset name|"" , cutscene_list -> names.
static ScriptCore::Value command(const std::string& name,const std::vector<ScriptCore::Value>& args) {
    using ScriptCore::Value;
    const std::string text=!args.empty()&&args[0].type==Value::Text?args[0].text:std::string();
    load();
    if(name=="cutscene_play") {
        for(const auto& e:entries)if(e.name==text) {
            if(playing)return Value(false);
            return Value(playEntry(currentRoot(),e));
        }
        log(("cutscene.play: no cutscene '"+text+"' in dialogs/cutscenes.xml.").c_str());
        return Value(false);
    }
    if(name=="cutscene_fire") {
        const auto level=args.size()>1&&args[1].type==Value::Text?widen(args[1].text):currentLevel;
        return Value(static_cast<double>(playing?0:fire(currentRoot(),text,level)));
    }
    if(name=="cutscene_scene_done") {
        for(const auto& e:entries)if(e.name==text&&e.type==CutsceneXml::Scene&&e.once) {
            if(seen.insert(text).second)saveSeen();
            return Value(true);
        }
        return Value(false);
    }
    if(name=="cutscene_level") { currentLevel=widen(text);return Value(true); }
    if(name=="cutscene_reset") {
        if(text.empty())seen.clear(); else seen.erase(text);
        saveSeen();return Value(true);
    }
    if(name=="cutscene_seen")return Value(seen.count(text)!=0);
    if(name=="cutscene_list") { std::string out;for(const auto& e:entries)out+=e.name+"\n";return Value(out); }
    return Value();
}
static void levelStarted(const std::wstring& level) {
    currentLevel=level;
    if(playing||!ModStorage::levelName(level))return;
    fire(currentRoot(),"level.start",level);
}
static void menuClicked(const std::string& button) {
    if(playing||!MenuXml::eventName(button))return;
    fire(currentRoot(),"menu."+button,std::wstring());
}
// Called once the loading hooks are in.
static void install(bool (*reader)(std::string&)) {
    readXml=reader;
    soundSupported=CustomLoading::LoadingAudio::engineSlot!=nullptr;
    CustomLoading::registerIntro(&beforeLevel);
    CustomLoading::registerOutro(&afterLevel);
    CustomLoading::registerDefeat(&afterDefeat);
    log("Cutscene events registered (level.intro/outro/win/lose; declared in dialogs/cutscenes.xml, cutscene.play from Lua; Esc skips).");
}
}
