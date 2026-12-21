#pragma once
// Menu pages for scripts (GFXEngine.dll, Build 84). Addresses and layouts come
// from analysis\script-engine\gui-re.md and were rechecked in the disassembly.
//  * A proxy in front of the GUI engine's file system serves dialogs\*.xml from
//    data\dialogs or modloader.bnd, so stock pages can be replaced and new
//    pages added without touching gamedata.bnd.
//  * A script page is a stock Dialog whose button listener (vtable slot +0x20)
//    is ours. Stock main-menu clicks are seen through a hook on its listener.
//  * Opening and closing is deferred to MainMenuGUI::update or the level clock:
//    a page must not be destroyed while the engine is delivering its own event.
#include "../second-neighbor/NativeHooks.h"
#include "MenuXml.h"

namespace Menu {
static BYTE* gfx;
static bool active;
static void* guiEngine;
struct TextMemo { void* dialog; std::wstring value; };
static std::map<void*,TextMemo> texts;                // last text per element: a new font or alignment lays it out again
static void forgetTexts(void* dialog) { for(auto it=texts.begin();it!=texts.end();)if(it->second.dialog==dialog)it=texts.erase(it); else ++it; }
template<class T> static T& at(void* p,size_t offset) { return *reinterpret_cast<T*>(static_cast<BYTE*>(p)+offset); }
template<class T> static T slot(void* object,size_t offset) { return reinterpret_cast<T>((*static_cast<void***>(object))[offset/4]); }
template<class T> static T code(DWORD rva) { return reinterpret_cast<T>(gfx+rva); }
static void retain(void* object) { if(object)slot<void(__thiscall*)(void*)>(object,0)(object); }
static void release(void* object) { if(object)slot<void(__thiscall*)(void*)>(object,4)(object); }

// Engine string: UTF-16 begin at +4, end at +8. Guarded: a wrong layout must
// cost a missing name, not a crash.
static size_t copyText(void* value,wchar_t* out,size_t capacity) {
    __try {
        if(!value)return 0;
        const wchar_t* begin=at<const wchar_t*>(value,4);
        const wchar_t* end=at<const wchar_t*>(value,8);
        if(!begin||end<begin||static_cast<size_t>(end-begin)>=capacity)return 0;
        const size_t n=static_cast<size_t>(end-begin);
        memcpy(out,begin,n*sizeof(wchar_t));
        return n;
    } __except(EXCEPTION_EXECUTE_HANDLER) { return 0; }
}
static std::string text(void* value) {
    wchar_t buffer[128];
    const size_t n=copyText(value,buffer,_countof(buffer));
    return ScriptEngine::utf8(std::wstring(buffer,n));
}

// ---- file system proxy ----------------------------------------------------
// Same stream ABI as the XML proxy in SecondNeighbor: seek +8, read +0x18.
struct Stream {
    virtual void addRef() { ++references; }
    virtual void dropRef() { if(!--references)delete this; }
    virtual unsigned seek(int offset,unsigned origin) {
        long long target=origin==1?static_cast<long long>(position)+offset
            :origin==2?static_cast<long long>(bytes.size())+offset:offset;
        if(target<0)target=0;
        if(static_cast<size_t>(target)>bytes.size())target=static_cast<long long>(bytes.size());
        position=static_cast<size_t>(target);return 0;
    }
    virtual unsigned unusedC() { return 0; }
    virtual unsigned unused10() { return 0; }
    virtual unsigned unused14() { return 0; }
    virtual unsigned read(void* output,unsigned size) {
        const size_t available=bytes.size()-position;
        const unsigned count=static_cast<unsigned>(available<size?available:size);
        if(count)memcpy(output,bytes.data()+position,count);
        position+=count;return count;
    }
    unsigned references=1;
    std::string bytes;
    size_t position=0;
    explicit Stream(std::string&& value):bytes(std::move(value)) {}
    virtual ~Stream()=default;
};
struct Proxy { void** table; void* unused; void* original; };   // thunks read +8
static Proxy proxy;
static const size_t proxySlots=64;
// "dialogs/name.xml", lower case with forward slashes, or false.
static bool dialogPath(const char* path,std::string& relative) {
    if(!path)return false;
    relative.clear();
    for(const char* p=path;*p;++p) {
        if(relative.size()>=200)return false;
        const unsigned char c=static_cast<unsigned char>(*p);
        relative.push_back(c=='\\'?'/':static_cast<char>(c>='A'&&c<='Z'?c+32:c));
    }
    return relative.size()>=13&&!relative.compare(0,8,"dialogs/")&&!relative.compare(relative.size()-4,4,".xml")&&ScriptCore::safePath(relative);
}
// Named gamedata overrides first, then the root dialogs/ directory in modloader.bnd.
static bool overrideFile(const char* path,std::string& bytes) {
    std::string relative;
    if(!dialogPath(path,relative))return false;
    std::vector<BYTE> overlay;
    if(ModOverlay::read("gamedata",relative.c_str(),overlay)&&!overlay.empty())
        bytes.assign(overlay.begin(),overlay.end());
    else if(!ScriptEngine::readScript(relative,bytes)||bytes.empty())return false;
    static std::set<std::string> announced;
    if(announced.insert(relative).second)ScriptEngine::log("Menu: "+relative+" is served from the mod files.");
    return true;
}
// The XML a page is built from: the mod copy, else the game's own in gamedata.bnd
// (which the game file system opens by itself, so only the extras need reading).
static bool dialogXml(const char* path,std::string& bytes) {
    if(overrideFile(path,bytes))return true;
    std::string relative;
    return dialogPath(path,relative)&&ScriptEngine::readGameData(relative,bytes);
}
// Pictures for pages: GFX opens them through file system slot +0x10 (0xa987 in
// the image constructor) and decodes TGA/BMP with read (+0x18) and seek (+8)
// only (0x33c90, 0x3b550). A .tga/.bmp found in data or modloader.bnd wins;
// everything else comes from the game archives as before.
static bool overrideImage(const char* path,std::string& bytes) {
    if(!path)return false;
    std::string relative;
    for(const char* p=path;*p;++p) {
        if(relative.size()>=200)return false;
        const unsigned char c=static_cast<unsigned char>(*p);
        relative.push_back(c=='\\'?'/':static_cast<char>(c>='A'&&c<='Z'?c+32:c));
    }
    if(relative.size()<5)return false;
    const std::string ext=relative.substr(relative.size()-4);
    if(ext!=".tga"&&ext!=".bmp")return false;
    if(!ScriptCore::safePath(relative)||!ScriptEngine::readScript(relative,bytes)||bytes.size()<18)return false;
    static std::set<std::string> announced;
    if(announced.insert(relative).second)ScriptEngine::log("Menu: picture "+relative+" is served from the mod files.");
    return true;
}
static void** __fastcall proxyOpenImage(Proxy* self,void*,void** output,const char* path) {
    try {
        std::string bytes;
        if(overrideImage(path,bytes))
            if(auto* stream=new(std::nothrow) Stream(std::move(bytes))) { *output=stream; return output; }
    } catch(const std::bad_alloc&) {}
    return slot<void**(__thiscall*)(void*,void**,const char*)>(self->original,0x10)(self->original,output,path);
}
static void** __fastcall proxyOpen(Proxy* self,void*,void** output,const char* path) {
    try {
        std::string bytes;
        if(overrideFile(path,bytes))
            if(auto* stream=new(std::nothrow) Stream(std::move(bytes))) { *output=stream; return output; }
    } catch(const std::bad_alloc&) {}
    return slot<void**(__thiscall*)(void*,void**,const char*)>(self->original,0x14)(self->original,output,path);
}
// Every other slot forwards to the real file system whatever its signature:
//   mov ecx,[ecx+8] ; mov eax,[ecx] ; jmp [eax+slot*4]
static bool buildProxy() {
    const size_t codeSize=proxySlots*11,tableSize=proxySlots*sizeof(void*);
    auto* memory=static_cast<BYTE*>(VirtualAlloc(nullptr,codeSize+tableSize,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
    if(!memory)return false;
    void** table=reinterpret_cast<void**>(memory+codeSize);
    for(size_t i=0;i<proxySlots;++i) {
        BYTE* thunk=memory+i*11;
        const BYTE bytes[]={0x8b,0x49,0x08,0x8b,0x01,0xff,0xa0};
        memcpy(thunk,bytes,sizeof bytes);
        *reinterpret_cast<DWORD*>(thunk+7)=static_cast<DWORD>(i*4);
        table[i]=thunk;
    }
    table[4]=reinterpret_cast<void*>(&proxyOpenImage);
    table[5]=reinterpret_cast<void*>(&proxyOpen);
    DWORD ignored;
    if(!VirtualProtect(memory,codeSize+tableSize,PAGE_EXECUTE_READ,&ignored))return false;
    FlushInstructionCache(GetCurrentProcess(),memory,codeSize);
    proxy.table=table;
    return true;
}
// The engine keeps its file system at +0x18. The proxy lives for the whole
// process: objects created during a load may keep the pointer they were given.
static void installProxy(void* engine) {
    void*& held=at<void*>(engine,0x18);
    if(!held||held==&proxy||!proxy.table)return;
    retain(held);               // the proxy's own reference; never dropped
    proxy.original=held;
    held=&proxy;
}

// ---- pages ----------------------------------------------------------------
// Every game state (main menu, level, pause menu) owns a GUI engine of its own,
// so a page remembers the engine it was added to.
static unsigned long long pageGeneration;
struct Page { std::string name; void* dialog=nullptr; bool own=false; bool volatileStock=false; void* engine=nullptr; float alpha=1.0f; bool hasXf=false; float xf[8]={1,1,0,0,0,0,0,0};
    unsigned long long generation=++pageGeneration; // copies retain identity; native addresses can be reused
};
static std::vector<Page> pages;
struct Operation { int kind; std::string name,path; };   // 0 close, 1 open, 2 show the options page
static void* gameEngine;          // engine of the level GUI last seen updating
static void forgetBubbles();
static bool gameAnnounce;         // tell scripts that the level GUI is (again) ready
static int menuState=-1;
static std::vector<Operation> pending;
static void* pageTable[11];
static Page* findPage(const std::string& name) { for(auto& p:pages)if(p.name==name)return &p; return nullptr; }
static Page* findPage(void* dialog) { for(auto& p:pages)if(p.dialog==dialog)return &p; return nullptr; }
// ---- page transparency ------------------------------------------------------------
// Dialog slot 2 is render() (GFX 0x5440, thiscall, ret 0): the background and every
// visible child. A page with alpha < 1 is rendered between Layers99PaintAlpha(alpha)
// and Layers99PaintAlpha(1): pictures go through the game's painters, which Layers99
// already hooks, so the page is blended inside the game's own drawing. Alpha 0 skips
// the render. Our own pages and the start screen already have a table copy; other
// stock pages get one the first time they fade (per-object table swap, no code hook).
static std::map<std::string,float> pendingAlpha;     // set before the page was open
struct RenderSwap { void** original; void* table[11]; };
static std::vector<RenderSwap*> renderSwaps;        // kept for the process: pages may still point at them
static void* pageRenderOriginal;                     // generic dialog render (our pages)
static void* splashRenderOriginal;
// Nested paint effects in Layers99: push (alpha, brightening) / pop.
static int (__cdecl* paintPushFn)(float,float);
static int (__cdecl* paintPopFn)();
static bool paintLooked;
static void lookPaint() {
    if(paintLooked)return;
    paintLooked=true;
    if(HMODULE m=GetModuleHandleW(L"Layers99mod.dll")) {
        paintPushFn=reinterpret_cast<int(__cdecl*)(float,float)>(GetProcAddress(m,"Layers99PaintPush"));
        paintPopFn=reinterpret_cast<int(__cdecl*)()>(GetProcAddress(m,"Layers99PaintPop"));
    }
}
static int (__cdecl* paintCropFn)(int,float,float,float,float,int);
static bool paintCrop(const float* v,int kind,bool invert) {
    lookPaint();
    if(!paintCropFn)if(HMODULE m=GetModuleHandleW(L"Layers99mod.dll"))paintCropFn=reinterpret_cast<int(__cdecl*)(int,float,float,float,float,int)>(GetProcAddress(m,"Layers99PaintCrop"));
    return paintCropFn&&paintCropFn(kind,v[0],v[1],v[2],v[3],invert?1:0)==1;
}
static int (__cdecl* paintTransformFn)(const float*);
static bool paintTransform(const float* v) {
    if(!paintTransformFn)if(HMODULE m=GetModuleHandleW(L"Layers99mod.dll"))paintTransformFn=reinterpret_cast<int(__cdecl*)(const float*)>(GetProcAddress(m,"Layers99PaintTransform"));
    return paintTransformFn&&paintTransformFn(v)==1;
}
static bool paintPush(float alpha,float add) { lookPaint(); return paintPushFn&&paintPopFn&&paintPushFn(alpha,add)==1; }
static void paintPop() { if(paintPopFn)paintPopFn(); }
static int paintAlpha(float alpha) {                 // availability check for the log line
    if(!paintPush(alpha,0.0f))return 0;
    paintPop();
    return 1;
}
static void* swappedRender(void** table) {
    for(auto* s:renderSwaps)if(reinterpret_cast<void**>(s->table)==table)return s->original[2];
    return nullptr;
}
static void __fastcall pageRender(void* self) {
    void** table=at<void**>(self,0);
    void* original=table==pageTable?pageRenderOriginal:swappedRender(table);
    if(!original)original=splashRenderOriginal;          // the start screen's copy
    const Page* page=findPage(self);
    const float alpha=page?page->alpha:1.0f;
    if(alpha<=0.0f)return;
    const bool xf=page&&page->hasXf;
    bool blended=(alpha<1.0f||xf)&&paintPush(alpha,0.0f);
    if(blended&&xf&&!paintTransform(page->xf)) { if(alpha>=1.0f) { paintPop();blended=false; } }   // no transform without Layers99
    reinterpret_cast<void(__thiscall*)(void*)>(original)(self);
    if(blended)paintPop();
}
static bool givePageRender(void* dialog) {
    void** table=at<void**>(dialog,0);
    if(table==pageTable||swappedRender(table))return true;
    if(table[2]==reinterpret_cast<void*>(&pageRender))return true;  // the start screen's copy
    if(renderSwaps.size()>=16)return false;
    auto* s=new(std::nothrow) RenderSwap;
    if(!s)return false;
    s->original=table;memcpy(s->table,table,sizeof s->table);s->table[2]=reinterpret_cast<void*>(&pageRender);
    renderSwaps.push_back(s);
    at<void**>(dialog,0)=s->table;
    return true;
}
static bool setPageAlpha(const std::string& name,float alpha) {
    alpha=alpha<0.0f?0.0f:alpha>1.0f?1.0f:alpha;
    Page* page=findPage(name);
    if(!page) { pendingAlpha[name]=alpha; return false; }
    if(!givePageRender(page->dialog))return false;
    page->alpha=alpha;
    static bool told;
    if(alpha>0.0f&&alpha<1.0f&&!told&&paintAlpha(0.5f)!=1) { told=true;ScriptEngine::log("menu.fade: half-transparent pages need Layers99 with WindowAlphaFix; without them a page is only shown or hidden."); }
    return true;
}
static bool emptyDialog(void* dialog) {
    void* head=at<void*>(dialog,0x24);
    return !at<void*>(dialog,0xc)&&(!head||at<void*>(head,0)==head);
}
// The game destroys the menu's GUI engine when a level loads, and nothing tells
// us. A page must never be built on, or removed from, a dead engine: its method
// table is checked first (reading freed memory is guarded).
static bool engineAlive(void* engine) {
    __try { return engine&&at<void**>(engine,0)==reinterpret_cast<void**>(gfx+0xa41f0); }
    __except(EXCEPTION_EXECUTE_HANDLER) { return false; }
}
static bool engineAlive() { return engineAlive(guiEngine); }
// Is the game showing something above our page `dialog`? GUIEngine keeps a
// message box at +4 (it takes all input while it is up, 0x9fa0) and the dialog
// list at +8 (head node at +0xc; node = {next, prev, Dialog*}; addDialog 0x9d10
// appends, so the last node is the topmost dialog). Pages of ours do not count.
// 2 = a message box, 1 = a dialog of the game above ours, 0 = nothing.
static int gameOnTop(void* engine,void* dialog) {
    if(!engineAlive(engine))return 0;
    __try {
        if(at<void*>(engine,4))return 2;
        void* head=at<void*>(engine,0xc);
        if(!head)return 0;
        void* last=at<void*>(head,4);
        for(int guard=0;last&&last!=head&&guard<64;++guard,last=at<void*>(last,4)) {
            void* top=at<void*>(last,8);
            if(top==dialog)return 0;
            const Page* page=findPage(top);
            if(!page||!page->own)return 1;                 // a dialog of the game was added after ours
        }
        return 0;
    } __except(EXCEPTION_EXECUTE_HANDLER) { return 0; }
}
// Is `dialog` still in the engine's dialog list? (the level select is removed by the game without
// going through clearDialogs, so its pages are checked against the list every frame)
static bool inEngineList(void* engine,void* dialog) {
    if(!engineAlive(engine))return false;
    __try {
        void* head=at<void*>(engine,0xc);
        if(!head)return false;
        void* node=at<void*>(head,0);
        for(int guard=0;node&&node!=head&&guard<64;++guard,node=at<void*>(node,0))if(at<void*>(node,8)==dialog)return true;
        return false;
    } __except(EXCEPTION_EXECUTE_HANDLER) { return false; }
}
static void sweepVolatile() {
    for(size_t i=pages.size();i--;)if(pages[i].volatileStock&&!inEngineList(pages[i].engine,pages[i].dialog)) {
        pendingAlpha.erase(pages[i].name);
        pages.erase(pages.begin()+i);                      // the game released this dialog: nothing to touch
    }
}
// ---- controlled animations and buttons ---------------------------------------
// No code is patched here: a controlled element gets a copy of its class's
// method table with tick/draw replaced. Elements nobody asked about keep the
// stock table. Render order (0x5440): for each visible child tick(now, dialog),
// then draw(context, &dialog position); hidden children get neither.
// Animation: frames vector +0x2c/+0x30, current index +0x38, last advance +0x40.
// Button: position +8/+0xc, left pressed +0x3c, hovered +0x3f.
struct Anim {
    void* object=nullptr; void* dialog=nullptr;
    std::string page,name;
    unsigned time=83; std::vector<int> times;
    int mode=MenuXml::Loop; bool playing=true; int direction=1;
    void* button=nullptr; int state=MenuXml::Hover; bool shown=true;
    // Per-frame flags from <image sfx offset event>.
    void* engine=nullptr;              // GUI engine of the page (its sound engine plays the sounds)
    std::vector<int> sounds;           // sound ids, -1 = none
    std::vector<std::string> events;
    std::vector<int> dx,dy; std::vector<char> moved;
    int entered=-1;                    // frame whose flags last fired
    bool resetTime=false;              // anchor an explicit seek/resume to the next native animation tick
};
struct Draw { void* object=nullptr; void* dialog=nullptr; int x=0,y=0; };
struct Glow { void* object=nullptr; void* dialog=nullptr; float amount=0.0f; };   // a button drawn brighter
static std::vector<Glow> glows;
// A crop of one element's picture (Layers99 paint crop): kind/values as in Layers99 Effects::Crop.
struct Cropped { void* object=nullptr; void* dialog=nullptr; int kind=0; float p[4]={0,0,0,0}; bool invert=false; };
static std::vector<Cropped> crops;
// Flip / scale / rotation of one element's picture (Layers99 paint transform; v as in Layers99PaintTransform).
struct Xformed { void* object=nullptr; void* dialog=nullptr; float v[8]={1,1,0,0,0,0,0,0}; };
static std::vector<Xformed> xforms;
static std::vector<Anim> anims;
static std::vector<Draw> draws;
static void* animTable[11];
static void* buttonTable[14];
static void* levelButtonTable[14];     // the same, for <levelbutton> (vtable 0xa4484 has the same tick/draw)
static void (*animEnded)(const std::string& page,const std::string& name);
// Sounds go through the page engine's sound engine, the same calls a stock
// button makes (GFX 0x2dc0 addSfx, 0x384c play): engine slot +0x50 hands out
// the sound engine (SFXEngine.dll), whose +0x20 finds a loaded file (-1 when
// absent), +0x24 loads it (path, volume) and +0x2c plays (id, 1.0, 0.5).
// Pointers, so the offline tests can watch them.
static int (*soundLoad)(void* engine,const std::string& file);
static void (*soundPlay)(void* engine,int id);
static void (*frameEvent)(const std::string& page,const std::string& name,const std::string& event);
using AnimDraw=void(__thiscall*)(void*,void*,void*);
static AnimDraw animDrawOriginal;               // GFX 0x1470
static Anim* findAnim(void* object) { for(auto& a:anims)if(a.object==object)return &a; return nullptr; }
static Draw* findDraw(void* object) { for(auto& d:draws)if(d.object==object)return &d; return nullptr; }
static bool isAnimation(void* element) { void** table=at<void**>(element,0); return table==animTable||table==reinterpret_cast<void**>(gfx+0xa442c); }
static bool isLevelButton(void* element) { void** table=at<void**>(element,0); return table==levelButtonTable||table==reinterpret_cast<void**>(gfx+0xa4484); }
static bool isButton(void* element) { void** table=at<void**>(element,0); return table==buttonTable||table==reinterpret_cast<void**>(gfx+0xa4348)||isLevelButton(element); }
// A slider (<progressbar>, e.g. the volume bars of the options page; Build 84): live objects carry the
// vtable 0xa43d8, its base class 0xa3fac. min +0x4c, max +0x50, value +0x54, steps +0x58, vertical +0x28,
// reacts to the mouse +0x29. setValue 0xbd70 (eax = bar, stack: value, ret 4) clamps, redraws the front
// picture; setRange 0xbd40 (eax = min, ecx = max, edx = bar, edi = steps, 0 = max - min). A drag makes the
// bar tell its dialog's listener flag 0x1000.
static bool isProgress(void* element) { void** table=at<void**>(element,0); return table==reinterpret_cast<void**>(gfx+0xa43d8)||table==reinterpret_cast<void**>(gfx+0xa3fac); }
static void progressSetValue(void* bar,int value) {
    void* fn=gfx+0xbd70;
    __asm { push value
            mov eax,bar
            call fn }
}
static void progressSetRange(void* bar,int minimum,int maximum,int stepCount) {
    void* fn=gfx+0xbd40;
    __asm { push edi
            push esi
            mov edi,stepCount
            mov edx,bar
            mov eax,minimum
            mov ecx,maximum
            call fn
            pop esi
            pop edi }
}
static int frameCount(void* animation) {
    BYTE* begin=at<BYTE*>(animation,0x2c);
    return begin?static_cast<int>((at<BYTE*>(animation,0x30)-begin)/4):0;
}
static void dropControls(void* dialog) {
    for(size_t i=anims.size();i--;)if(anims[i].dialog==dialog)anims.erase(anims.begin()+i);
    for(size_t i=draws.size();i--;)if(draws[i].dialog==dialog)draws.erase(draws.begin()+i);
    for(size_t i=glows.size();i--;)if(glows[i].dialog==dialog)glows.erase(glows.begin()+i);
    for(size_t i=crops.size();i--;)if(crops[i].dialog==dialog)crops.erase(crops.begin()+i);
    for(size_t i=xforms.size();i--;)if(xforms[i].dialog==dialog)xforms.erase(xforms.begin()+i);
}
static void selectFrame(Anim& a,int index) {
    at<int>(a.object,0x38)=index;
    a.entered=-1;
    a.resetTime=true;
}
static void restart(Anim& a,unsigned now) {
    selectFrame(a,frameCount(a.object)>0?0:-1);
    at<unsigned>(a.object,0x40)=now;
    a.direction=1;
}
// Fires the flags of the current frame once per entry. The event can run any
// script, so names are copied first and the record is not used afterwards.
static void enterFrame(void* self) {
    Anim* a=findAnim(self);
    if(!a)return;
    const int index=at<int>(self,0x38);
    if(index<0||index==a->entered)return;
    a->entered=index;
    const size_t i=static_cast<size_t>(index);
    if(i<a->sounds.size()&&a->sounds[i]>=0&&soundPlay)soundPlay(a->engine,a->sounds[i]);
    if(i<a->events.size()&&!a->events[i].empty()&&frameEvent) {
        const std::string page=a->page,name=a->name,event="frame:"+a->events[i];
        frameEvent(page,name,event);
    }
}
static void animStep(void* self,unsigned now,void* dialog);
static void __fastcall animTick(void* self,void*,unsigned now,void* dialog) {
    ScriptEngine::Guard guard;
    animStep(self,now,dialog);
    enterFrame(self);
}
static void animStep(void* self,unsigned now,void* dialog) {
    Anim* a=findAnim(self);
    if(!a) { code<void(__thiscall*)(void*,unsigned,void*)>(0x16c0)(self,now,dialog); return; }
    const int count=frameCount(self);
    if(count<=0)return;
    int& index=at<int>(self,0x38);
    unsigned& last=at<unsigned>(self,0x40);
    if(index<0||index>=count) { index=0;last=now;a->resetTime=false;return; }
    // Draw and enter the requested frame before timed progression. The clock
    // here comes from the native dialog, not the Lua UI clock or GetTickCount.
    if(a->resetTime) { last=now;a->resetTime=false;return; }
    if(!a->playing)return;
    const unsigned wait=static_cast<size_t>(index)<a->times.size()&&a->times[index]>0?static_cast<unsigned>(a->times[index]):a->time;
    if(now-last<wait)return;
    last=now;
    if(a->mode==MenuXml::Loop)index=(index+1)%count;
    else if(a->mode==MenuXml::PingPong) {
        if(count>1) {
            if(index+a->direction<0||index+a->direction>=count)a->direction=-a->direction;
            index+=a->direction;
        }
    } else if(index+1<count)++index;
    else {
        a->playing=false;
        if(animEnded) { const std::string page=a->page,name=a->name; animEnded(page,name); }   // 'a' may move
    }
}
// Shows each animation bound to this button only in its button state.
static void syncBound(void* button,unsigned now) {
    const int state=at<BYTE>(button,0x3c)?MenuXml::Down:at<BYTE>(button,0x3f)?MenuXml::Hover:MenuXml::Std;
    for(auto& a:anims)if(a.button==button) {
        const bool want=a.state==state;
        if(want==a.shown)continue;
        a.shown=want;
        slot<void(__thiscall*)(void*,bool)>(a.object,0x28)(a.object,want);
        if(want) { restart(a,now);a.playing=true; }
    }
}
// Draws the current frame shifted by its offset (GFX 0x1470: ctx, parent position).
static bool cropOf(void* self,Cropped& out) {
    for(const auto& c:crops)if(c.object==self) { out=c;return true; }
    return false;
}
static void paintPop();
static bool paintPush(float alpha,float add);
static bool paintTransform(const float* v);
static bool xformOf(void* self,Xformed& out) {
    for(const auto& x:xforms)if(x.object==self) { out=x;return true; }
    return false;
}
static void __fastcall animDraw(void* self,void*,void* context,void* parent) {
    bool moved=false;int x=0,y=0;Cropped crop;bool cropped=false;Xformed turn;bool turned=false;
    {
        ScriptEngine::Guard guard;
        if(Anim* a=findAnim(self)) {
            const int index=at<int>(self,0x38);
            const size_t i=static_cast<size_t>(index);
            if(index>=0&&i<a->moved.size()&&a->moved[i]) { moved=true;x=a->dx[i];y=a->dy[i]; }
        }
        cropped=cropOf(self,crop);
        turned=xformOf(self,turn);
    }
    bool lit=(cropped||turned)&&paintPush(1.0f,0.0f);      // its picture cropped and/or turned (Layers99)
    if(lit) {
        bool worked=false;
        if(cropped&&paintCrop(crop.p,crop.kind,crop.invert))worked=true;
        if(turned&&paintTransform(turn.v))worked=true;
        if(!worked) { paintPop();lit=false; }
    }
    if(!moved) animDrawOriginal(self,context,parent);
    else {
        const int oldX=at<int>(self,8),oldY=at<int>(self,0xc);
        at<int>(self,8)=oldX+x;at<int>(self,0xc)=oldY+y;
        animDrawOriginal(self,context,parent);
        at<int>(self,8)=oldX;at<int>(self,0xc)=oldY;
    }
    if(lit)paintPop();
}
static void __fastcall buttonTick(void* self,void*,unsigned now,void* dialog) {
    { ScriptEngine::Guard guard; syncBound(self,now); }
    code<void(__thiscall*)(void*,unsigned,void*)>(0x34c0)(self,now,dialog);
}
static void __fastcall buttonDraw(void* self,void*,void* context,void* parent) {
    bool moved=false;int x=0,y=0;float glow=0.0f;Cropped crop;bool cropped=false;Xformed turn;bool turned=false;
    {
        ScriptEngine::Guard guard;
        if(Draw* d=findDraw(self)) { moved=true;x=d->x;y=d->y; }
        for(const auto& g:glows)if(g.object==self)glow=g.amount;
        cropped=cropOf(self,crop);
        turned=xformOf(self,turn);
    }
    const auto original=code<void(__thiscall*)(void*,void*,void*)>(0x3300);
    bool lit=(glow>0.0f||cropped||turned)&&paintPush(1.0f,glow);    // its pictures drawn brighter, cropped and/or turned (Layers99)
    if(lit) {
        bool worked=glow>0.0f;
        if(cropped&&paintCrop(crop.p,crop.kind,crop.invert))worked=true;
        if(turned&&paintTransform(turn.v))worked=true;
        if(!worked) { paintPop();lit=false; }
    }
    if(!moved) original(self,context,parent);
    else {
        const int oldX=at<int>(self,8),oldY=at<int>(self,0xc);
        at<int>(self,8)=x;at<int>(self,0xc)=y;              // only for the drawing; the hit area stays
        original(self,context,parent);
        at<int>(self,8)=oldX;at<int>(self,0xc)=oldY;
    }
    if(lit)paintPop();
}
static Anim* adoptAnim(const std::string& page,void* dialog,void* element,const std::string& name) {
    if(Anim* known=findAnim(element))return known;
    if(!isAnimation(element))return nullptr;
    Anim a;a.object=element;a.dialog=dialog;a.page=page;a.name=name;
    anims.push_back(a);
    at<void**>(element,0)=animTable;
    return &anims.back();
}
static bool adoptButton(void* element) {
    if(!isButton(element))return false;
    at<void**>(element,0)=isLevelButton(element)?levelButtonTable:buttonTable;
    return true;
}
static void setDraw(void* dialog,void* button,int x,int y) {
    Draw* d=findDraw(button);
    if(!d) { draws.emplace_back();d=&draws.back();d->object=button;d->dialog=dialog; }
    d->x=x;d->y=y;
}
static void* findElement(void* dialog,const std::string& name);
// Applies the mod-only attributes of the XML the page was built from.
static void applyExtras(const std::string& page,void* dialog,const std::string& xml) {
    const MenuXml::Extras extras=MenuXml::scan(xml);
    auto note=[&](const std::string& text) { ScriptEngine::log("Menu: page '"+page+"': "+text+"."); };
    for(const auto& problem:extras.problems)note(problem);
    for(const auto& b:extras.buttons) {
        void* element=findElement(dialog,b.name);
        if(!element||!adoptButton(element)) { note("button '"+b.name+"' with draw=\"x/y\" was not found (levelbutton is not supported)");continue; }
        setDraw(dialog,element,b.x,b.y);
    }
    for(const auto& x:extras.animations) {
        void* element=findElement(dialog,x.name);
        Anim* a=element?adoptAnim(page,dialog,element,x.name):nullptr;
        if(!a) { note("animation '"+x.name+"' was not found");continue; }
        if(x.time>0)a->time=static_cast<unsigned>(x.time);
        if(x.mode>=0)a->mode=x.mode;
        if(x.play>=0)a->playing=x.play!=0;
        a->times=x.times;
        a->engine=guiEngine;a->entered=-1;
        a->events=x.events;a->dx=x.dx;a->dy=x.dy;a->moved=x.moved;
        a->sounds.assign(x.sounds.size(),-1);
        for(size_t f=0;f<x.sounds.size();++f)if(!x.sounds[f].empty()) {
            a->sounds[f]=soundLoad?soundLoad(guiEngine,x.sounds[f]):-1;
            if(a->sounds[f]<0)note("animation '"+x.name+"': sound "+x.sounds[f]+" could not be loaded by the game");
        }
        if(x.button.empty())continue;
        void* button=findElement(dialog,x.button);
        if(!button||!adoptButton(button)) { note("animation '"+x.name+"': button '"+x.button+"' was not found");continue; }
        a->button=button;a->state=x.state;
        a->shown=x.state==MenuXml::Std;                   // a page opens with its buttons idle
        slot<void(__thiscall*)(void*,bool)>(element,0x28)(element,a->shown);
    }
}
static void destroyPage(const Page& page) {
    void* dialog=page.dialog;
    dropControls(dialog);
    if(!engineAlive(page.engine))return;     // the engine went away with its dialogs; ours is abandoned, not touched
    slot<void(__thiscall*)(void*,void*)>(page.engine,0x38)(page.engine,dialog);   // removeDialog
    slot<void(__thiscall*)(void*)>(dialog,0x24)(dialog);                       // drop children
    release(dialog);
}
// The name of the first element of an XML text ("dialog", "resizedialog"...).
static bool rootTagIs(const std::string& bytes,const char* tag) {
    const auto xml=MenuXml::normalize(bytes);
    for(size_t i=0;i<xml.size();++i) {
        if(xml[i]!='<')continue;
        if(xml.compare(i,4,"<!--")==0) {
            const auto end=xml.find("-->",i+4);
            if(end==std::string::npos)return false;
            i=end+2;continue;
        }
        if(i+1<xml.size()&&(xml[i+1]=='?'||xml[i+1]=='!')) { const size_t end=xml.find('>',i);if(end==std::string::npos)return false;i=end;continue; }
        const size_t n=strlen(tag);
        if(xml.compare(i+1,n,tag)||i+1+n>=xml.size())return false;
        const char next=xml[i+1+n];
        return next==' '||next=='>'||next=='/'||next==9||next==13||next==10;
    }
    return false;
}
static bool openNow(const std::string& name,const std::string& path) {
    if(!engineAlive()) { guiEngine=nullptr;ScriptEngine::log("menu.open('"+name+"'): there is no menu or level screen now."); return false; }
    if(findPage(name)) { ScriptEngine::log("menu.open('"+name+"'): the page is already open."); return false; }
    std::string bytes;
    std::string narrow=path;
    for(auto& c:narrow)if(c=='/')c='\\';
    if(!dialogXml(narrow.c_str(),bytes)) { ScriptEngine::log("menu.open('"+name+"'): "+path+" not found in gamedata.bnd, data or modloader.bnd (it must be dialogs/<name>.xml)."); return false; }
    const bool resize=rootTagIs(bytes,"resizedialog");                          // its own class: 0x6c bytes (vtable 0xa3b64, base constructor 0xd170)
    void* dialog=code<void*(__cdecl*)(size_t)>(0x47ef0)(resize?0x6c:0x30);      // engine's operator new
    if(!dialog)return false;
    try {
        code<void*(__stdcall*)(void*,void*)>(resize?0xd170:0x4e20)(dialog,guiEngine);   // Dialog / ResizeDialog base constructor
        if(resize) { at<void**>(dialog,0)=reinterpret_cast<void**>(gfx+0xa3b64);at<int>(dialog,0x68)=0; }   // the tutorial box class: ResizeDialog itself is abstract
        else { at<void**>(dialog,0)=pageTable;at<int>(dialog,0x2c)=0; }
        retain(dialog);
        installProxy(guiEngine);
        code<void(__stdcall*)(void*,const char*)>(0x4f60)(dialog,narrow.c_str()); // LoadDialogXml
    } catch(...) {
        ScriptEngine::log("menu.open('"+name+"'): the game rejected "+path+".");
        return false;
    }
    if(!resize&&emptyDialog(dialog)) {
        ScriptEngine::log("menu.open('"+name+"'): "+path+" has no <dialog> content (check the XML).");
        slot<void(__thiscall*)(void*)>(dialog,0x24)(dialog);release(dialog);
        return false;
    }
    applyExtras(name,dialog,bytes);
    slot<void(__thiscall*)(void*,void*)>(guiEngine,0x34)(guiEngine,dialog);     // addDialog (on top)
    Page page;page.name=name;page.dialog=dialog;page.own=true;page.engine=guiEngine;
    pages.push_back(page);
    { auto it=pendingAlpha.find(name); if(it!=pendingAlpha.end()) { const float a=it->second;pendingAlpha.erase(it);setPageAlpha(name,a); } }
    ScriptEngine::log("Menu: page '"+name+"' opened from "+path+".");
    return true;
}
static bool closeNow(const std::string& name) {
    for(size_t i=0;i<pages.size();++i)if(pages[i].name==name&&pages[i].own) {
        const Page page=pages[i];
        pages.erase(pages.begin()+i);
        destroyPage(page);
        forgetTexts(page.dialog);
        ScriptEngine::log("Menu: page '"+name+"' closed.");
        return true;
    }
    return false;
}
static bool showOptions(void* menuGui);
// 'menuGui' is the main menu object when called from its own update, else null.
// Without a live engine the queue waits: a level script may ask for a page
// before the level screen exists.
// The menu screen last seen updating. While the pause menu is up, the level
// screen updates too; the console goes onto the menu screen so it lies on top.
static void* menuEngine;
static DWORD menuSeen;
static void flush(void* menuGui=nullptr) {
    if(pending.empty()||!engineAlive())return;
    std::vector<Operation> work;work.swap(pending);
    for(const auto& op:work) {
        if(op.kind==1&&op.name=="_console"&&menuEngine&&GetTickCount()-menuSeen<300&&engineAlive(menuEngine)) {
            void* saved=guiEngine;guiEngine=menuEngine;
            openNow(op.name,op.path);
            guiEngine=saved;
        }
        else if(op.kind==1)openNow(op.name,op.path);
        else if(op.kind==0)closeNow(op.name);
        else if(menuGui)showOptions(menuGui);
        else ScriptEngine::log("game.options(): the main menu is not on screen.");
    }
}
// The game rebuilt its menu: stock page pointers are stale and the engine has
// dropped every dialog, so script pages are released too.
static void forgetPages(void* engine) {
    pending.clear();
    std::vector<Page> old;
    for(size_t i=pages.size();i--;)if(pages[i].engine==engine) { old.push_back(pages[i]);pages.erase(pages.begin()+i); }
    for(const auto& page:old) { forgetTexts(page.dialog); if(page.own)destroyPage(page); else dropControls(page.dialog); }
}
static void forgetCursors();
static void levelReloaded() { gameAnnounce=true; }
static void worldEnded() { gameEngine=nullptr;gameAnnounce=false;forgetBubbles(); }
// A level is loading: the main menu and its GUI engine are gone. Everything
// that pointed into them is forgotten without being touched, including opens
// that were queued but never reached the menu's update.
static void levelStarted() {
    pending.clear();pages.clear();anims.clear();draws.clear();texts.clear();
    guiEngine=nullptr;gameEngine=nullptr;gameAnnounce=false;menuEngine=nullptr;
    forgetBubbles();
    forgetCursors();                                  // registered on an engine that is gone
}
static void* findInList(void* dialog,const std::string& name) {
    void* head=at<void*>(dialog,0x24);
    if(!head)return nullptr;
    unsigned guard=0;
    for(void* node=at<void*>(head,0);node&&node!=head&&guard<4096;node=at<void*>(node,0),++guard) {
        void* element=at<void*>(node,8);
        if(element&&text(at<void*>(element,4))==name)return element;
    }
    return nullptr;
}
// A <resizedialog> keeps its top, mid and bottom parts (dialogs themselves) at +0x30, +0x34, +0x38.
static void* findElement(void* dialog,const std::string& name) {
    if(void* found=findInList(dialog,name))return found;
    void** table=at<void**>(dialog,0);
    for(const auto* swap:renderSwaps)
        if(swap->table==table) { table=swap->original;break; }
    if(table==reinterpret_cast<void**>(gfx+0xa3b64)) {
        for(size_t offset=0x30;offset<=0x38;offset+=4) {
            void* part=at<void*>(dialog,offset);
            if(part)if(void* found=findInList(part,name))return found;
        }
    }
    return nullptr;
}

// ---- events ---------------------------------------------------------------
struct Kind { unsigned flag; const char* name; };
static const Kind kinds[]={{0x1,"enter"},{0x2,"leave"},{0x80,"down"},{0x200,"up"},{0x4,"click"},{0x2000,"click"},
    {0x2000,"double"},{0x8,"rclick"},{0x800,"hold"},{0x4000,"hover"},{0x1000,"change"}};
// Set by the engine: a click on a button of any page (cutscenes.xml on="menu.<button>").
static void (*clickHook)(const std::string&);
// Returns true when a script answered false (the stock action is skipped).
static bool dispatch(const std::string& page,void* nameObject,unsigned flags) {
    bool cancel=false;
    try {
        const std::string button=text(nameObject);
        for(const auto& kind:kinds)if(flags&kind.flag) {
            const auto result=ScriptEngine::engine.emit("menu_event",{ScriptCore::Value(page),ScriptCore::Value(button),ScriptCore::Value(kind.name)});
            if(result.type==ScriptCore::Value::Bool&&!result.flag)cancel=true;
        }
        if(!cancel&&clickHook&&(flags&0x2004)&&!button.empty())clickHook(button);
    } catch(const std::bad_alloc&) {}
    return cancel;
}
static void __fastcall pageEvent(void* self,void*,void* name,unsigned flags) {
    ScriptEngine::Guard guard;
    Page* page=findPage(self);
    if(page) { const std::string id=page->name; dispatch(id,name,flags); }
}
using MainEvent=void(__thiscall*)(void*,void*,unsigned);
using SetState=void(__thiscall*)(void*,void*,void*);
using Update=void*(__thiscall*)(void*,void*,void*);
static MainEvent mainEventOriginal;
static SetState setStateOriginal;
static Update updateOriginal;
static void __fastcall mainEventHook(void* self,void*,void* name,unsigned flags) {
    bool cancel=false;
    {
        ScriptEngine::Guard guard;
        Page* page=findPage(self);
        cancel=dispatch(page?page->name:std::string("mainmenu"),name,flags);
    }
    if(!cancel)mainEventOriginal(self,name,flags);
}
// ---- start screen (splash, menu state 0) -----------------------------------
// The splash page (MainMenuGUI+0x20, vtable 0xa2be8) leaves on a key press
// (onKey 0x22370: event type 1 posts a message, vtable 0xa2084, that game.exe
// reads to show the main menu) or a mouse button (onMouse 0x22460, buttons in
// byte +6). It also swallows the mouse, so buttons in splasher.xml never got it.
// Its own copy of the method table lets scripts: get the page as "splash" (button
// events, tweens, animations), decide whether a key/click leaves (event
// splash_leave), and leave whenever they like (menu.splash_continue).
static void* splashTable[11];
using SplashKey=bool(__thiscall*)(void*,int*,void*);
using SplashMouse=bool(__thiscall*)(void*,void*);
static bool askLeave(const char* how) {
    try {
        const auto r=ScriptEngine::engine.emit("splash_leave",{ScriptCore::Value(std::string(how))});
        return !(r.type==ScriptCore::Value::Bool&&!r.flag);
    } catch(const std::bad_alloc&) { return true; }
}
static bool __fastcall splashKey(void* self,void*,int* event,void* second) {
    bool leave=true;
    if(event&&event[0]==1) { ScriptEngine::Guard guard;leave=askLeave("key"); }
    if(!leave)return true;
    return code<SplashKey>(0x22370)(self,event,second);
}
static bool __fastcall splashMouse(void* self,void*,void* event) {
    // Buttons on the splash page get the mouse like on any page (Dialog::onMouse 0x5690).
    const bool hit=code<SplashMouse>(0x5690)(self,event);
    if(!event||!(at<BYTE>(event,6)&7))return hit;
    if(hit)return true;                                 // a click on a button is that button's
    bool leave;
    { ScriptEngine::Guard guard;leave=askLeave("click"); }
    if(!leave)return true;
    return code<SplashMouse>(0x22460)(self,event);
}
static bool splashContinue() {
    for(const auto& p:pages)if(p.name=="splash"&&p.dialog) {
        int event[4]={1,0x20,0,0};                      // a key press, as the engine sends it
        code<SplashKey>(0x22370)(p.dialog,event,nullptr);
        return true;
    }
    return false;
}
static void (*stateHook)();                      // the console closes when a menu screen is built
static void __fastcall setStateHook(void* self,void*,void* state,void* second) {
    {
        ScriptEngine::Guard guard;
        if(stateHook)stateHook();
        guiEngine=at<void*>(self,0xc);
        forgetPages(guiEngine);
        if(guiEngine)installProxy(guiEngine);
        menuState=static_cast<int>(reinterpret_cast<intptr_t>(state));
        if(menuState==1)ScriptEngine::endLevel(); // main menu; pause uses state 3
    }
    setStateOriginal(self,state,second);
    ScriptEngine::Guard guard;
    try {
        std::string xml;
        if(void* main=at<void*>(self,0x10)) {
            Page page;page.name="mainmenu";page.dialog=main;page.engine=guiEngine; pages.push_back(page);
            if(dialogXml("dialogs/mainmenu.xml",xml))applyExtras("mainmenu",main,xml);
        }
        if(void* splash=reinterpret_cast<intptr_t>(state)==0?at<void*>(self,0x20):nullptr)      // freed after state 0
            if(at<void**>(splash,0)==reinterpret_cast<void**>(gfx+0xa2be8)||at<void**>(splash,0)==splashTable) {
                at<void**>(splash,0)=splashTable;
                Page page;page.name="splash";page.dialog=splash;page.engine=guiEngine;pages.push_back(page);
                if(dialogXml("dialogs/splasher.xml",xml))applyExtras("splash",splash,xml);
            }
        if(void* options=at<void*>(self,0x14)) {
            Page page;page.name="options";page.dialog=options;page.engine=guiEngine; pages.push_back(page);
            if(dialogXml("dialogs/options.xml",xml))applyExtras("options",options,xml);
        }
        for(const char* stock:{"mainmenu","splash","options"}) {          // alpha asked for before the page existed
            auto it=pendingAlpha.find(stock);
            if(it!=pendingAlpha.end()&&findPage(stock)) { const float a=it->second;pendingAlpha.erase(it);setPageAlpha(stock,a); }
        }
        ScriptEngine::engine.emit("menu_state",{ScriptCore::Value(static_cast<int>(reinterpret_cast<intptr_t>(state)))});
    } catch(const std::bad_alloc&) {}
}
// ---- level select (newgameleft / newgameright) -----------------------------------
// GFX 0x1c510 builds both pages of the level select: stdcall(holder, engine, x), the left page is
// stored at holder+4 and the right one at holder+8. They become the pages "newgameleft" (the level
// buttons) and "newgameright" (the briefing), so scripts can tween, fade and transform them.
using NewGame=void(__stdcall*)(void*,void*,void*);
static NewGame newGameOriginal;
static void* holderDialog(void* holder,size_t offset) {
    __try { return at<void*>(holder,offset); } __except(EXCEPTION_EXECUTE_HANDLER) { return nullptr; }
}
static void __stdcall newGameHook(void* holder,void* engine,void* extra) {
    newGameOriginal(holder,engine,extra);
    ScriptEngine::Guard guard;
    try {
        const char* names[2]={"newgameleft","newgameright"};
        for(int i=0;i<2;++i) {
            void* dialog=holderDialog(holder,4+4*i);
            if(!dialog||!guiEngine)continue;
            for(size_t k=pages.size();k--;)if(pages[k].name==names[i])pages.erase(pages.begin()+k);
            Page page;page.name=names[i];page.dialog=dialog;page.engine=guiEngine;page.volatileStock=true;pages.push_back(page);
            auto it=pendingAlpha.find(names[i]);
            if(it!=pendingAlpha.end()) { const float a=it->second;pendingAlpha.erase(it);setPageAlpha(names[i],a); }
        }
        ScriptEngine::log("Menu: level select pages registered.");
    } catch(const std::bad_alloc&) {}
}
// Interface clock for scripts: real milliseconds, advanced from the per-frame
// updates of the menu and of the level screen. A long stall (loading) counts
// as at most a quarter of a second, so tweens do not jump to their end.
static DWORD clockLast;
static std::uint64_t clockNow;
static bool clockStarted;
static double clockMillis() { return static_cast<double>(clockNow); }
static void (*frameHook)();                      // the in-game console
static void frameClock() {
    const DWORD now=GetTickCount();
    if(clockStarted) { DWORD step=now-clockLast; if(step>250)step=250; clockNow+=step; }
    clockLast=now;clockStarted=true;
    try { ScriptEngine::engine.frame(clockMillis()); } catch(const std::bad_alloc&) {}
    if(frameHook)try { frameHook(); } catch(const std::bad_alloc&) {}
}
static void* __fastcall updateHook(void* self,void*,void* output,void* queue) {
    {
        ScriptEngine::Guard guard;
        if(guiEngine!=at<void*>(self,0xc))guiEngine=at<void*>(self,0xc);       // back from a level screen
        menuEngine=guiEngine;menuSeen=GetTickCount();
        sweepVolatile();
        try { flush(self); } catch(const std::bad_alloc&) {}
        frameClock();
#ifndef SCRIPT_ENGINE_TEST
        SecondNeighbor::attachSoundOverlay();   // mods/<name>/sfxdata
#endif
    }
    return updateOriginal(self,output,queue);
}
// ---- level screen -------------------------------------------------------------
// InGameGUI::update (GFX 0xf010, three arguments) runs every frame of a level;
// its GUI engine is at +0x28. GUIEngine::clearDialogs (GFX 0x9c30) runs when a
// state shuts down and when the level GUI is rebuilt: the engine lets go of
// every dialog, so our pages on it are released right after.
static void registerCursors(void* engine);
using GameUpdate=void*(__thiscall*)(void*,void*,void*,void*);
using ClearDialogs=void*(__thiscall*)(void*);
static GameUpdate gameUpdateOriginal;
static ClearDialogs clearOriginal;
static void* __fastcall gameUpdateHook(void* self,void*,void* a,void* b,void* c) {
    {
        ScriptEngine::Guard guard;
        void* engine=at<void*>(self,0x28);
        if(engineAlive(engine)) {
            guiEngine=engine;
            if(gameEngine!=engine||gameAnnounce) {
                gameEngine=engine;gameAnnounce=false;
                installProxy(engine);
                try { registerCursors(engine);ScriptEngine::engine.emit("level_screen",{}); } catch(const std::bad_alloc&) {}
            }
            try { flush(); } catch(const std::bad_alloc&) {}
            frameClock();
        }
    }
    return gameUpdateOriginal(self,a,b,c);
}
static void* __fastcall clearHook(void* self) {
    void* dialogs[32];size_t count=0;
    {
        ScriptEngine::Guard guard;
        for(size_t i=pages.size();i--;)if(pages[i].engine==self) {
            dropControls(pages[i].dialog);forgetTexts(pages[i].dialog);
            if(pages[i].own&&count<_countof(dialogs))dialogs[count++]=pages[i].dialog;
            pages.erase(pages.begin()+i);
        }
        if(self==gameEngine)gameAnnounce=true;
    }
    void* result=clearOriginal(self);
    for(size_t i=0;i<count;++i) {
        slot<void(__thiscall*)(void*)>(dialogs[i],0x24)(dialogs[i]);          // drop children
        release(dialogs[i]);                                                 // ours was the last reference
    }
    return result;
}
// ---- object under the mouse and its cursor --------------------------------------
// game.exe 0x407240 picks the cursor for whatever is under the mouse, calls
// GUIEngine::setCursor and then InGameGUI slot +0x1c (GFX 0xf550) with that
// object, or null. Scripts get "hover"(object name) when the object changes and
// may answer with a cursor name, which is applied over the game's choice on
// every call while the mouse stays there. Only cursors the game registered.
static const char* const cursorNames[]={"arrow","wait","hide","camera","doorup","doorright","doordown","doorleft","use","usewith","move","look","nocombine"};
using Hover=void*(__thiscall*)(void*,void*,void*);
static Hover hoverOriginal;
static std::string hoverName,hoverCursor;
static DWORD hoverAsked;
static bool hoverKnown;
struct CursorDef { std::string name,file; int x=0,y=0,id=0; void* engine=nullptr; bool failed=false; };
static std::vector<CursorDef> cursorDefs;
static bool stockCursor(const std::string& name) { for(const char* c:cursorNames)if(name==c)return true; return false; }
static bool knownCursor(const std::string& name) {
    if(stockCursor(name))return true;
    for(const auto& def:cursorDefs)if(def.name==name&&def.engine&&def.engine==gameEngine)return true;
    return false;
}
static std::string hoverSecond;
static void hoverChanged(const std::string& name,const std::string& second,DWORD now) {
    hoverKnown=true;hoverName=name;hoverSecond=second;hoverAsked=now;hoverCursor.clear();
    const auto answer=ScriptEngine::engine.emit("hover",{ScriptCore::Value(name),ScriptCore::Value(second)});
    if(answer.type!=ScriptCore::Value::Text||answer.text.empty())return;
    if(knownCursor(answer.text)) { hoverCursor=answer.text;return; }
    static std::set<std::string> told;
    if(told.insert(answer.text).second)ScriptEngine::log("hover: '"+answer.text+"' is neither a cursor of the game (arrow, wait, hide, camera, doorup, doorright, doordown, doorleft, use, usewith, move, look, nocombine) nor one made with cursor.define.");
}
static void* __fastcall hoverHook(void* self,void*,void* object,void* second) {
    {
        ScriptEngine::Guard guard;
        try {
            // Both arguments are engine strings (the level GUI keeps them at +0x50 and +0x54).
            const std::string name=text(object),extra=text(second);
            const DWORD now=GetTickCount();
            if(!hoverKnown||name!=hoverName||extra!=hoverSecond||now-hoverAsked>=500)hoverChanged(name,extra,now);   // asked again twice a second: script state may change
            void* engine=at<void*>(self,0x28);
            if(!hoverCursor.empty()&&engineAlive(engine)) {
                const std::wstring wide=ScriptEngine::wide(hoverCursor);
                slot<void(__thiscall*)(void*,const wchar_t*)>(engine,0x1c)(engine,wide.c_str());    // setCursor(const wchar_t*)
            }
        } catch(const std::bad_alloc&) {}
    }
    return hoverOriginal(self,object,second);
}
// ---- game.exe requests (Build 84; analysis\script-engine\ingame-gui-re.md) -----
// The window object is a static at 0x51c110 and keeps the application at +4.
// Application: +4 pending level name, +8 pending level number, +0xc request
// code (4 = start a level, 7 = quit), +0x10 current state. The request is
// carried out by the game's own loop on its next turn.
static BYTE* exe;
template<class T> static T exeCode(DWORD rva) { return reinterpret_cast<T>(exe+rva); }
static void* application() {
    __try {
        void* app=*reinterpret_cast<void**>(exe+0x11c114);
        return app&&at<void**>(app,0)==reinterpret_cast<void**>(exe+0xe6e80)?app:nullptr;
    } __except(EXCEPTION_EXECUTE_HANDLER) { return nullptr; }
}
// ---- world graphics (read only) ------------------------------------------------
// The level screen is App+0x10 while its method table is the level state's (0x4e79c0);
// its GFX scene engine is at +0x24 (WoodyWASD reads the same field). A scene
// object's graphic comes from the registry (scene+4) by name: GFX 0x2b980,
// stdcall(registry, &out, String*), the result holds a reference.
// Graphic: +0x24 animation set (std::map at set+4, header at set+8, root at
// header+4, leaves point back to the header; node +0xc name String*, +0x10
// instance), +0x28 current instance. Instance: +0x14 frame index (-1 = not
// started), +0x18 frame count, +0x1c loop byte. A oneshot stops on its last
// frame (advance 0x29880); playing an unknown name leaves +0x28 empty, which
// makes the object invisible and unclickable, so names are checked first.
static void* levelScene() {
    void* app=exe?application():nullptr;
    if(!app)return nullptr;
    __try {
        void* state=at<void*>(app,0x10);
        // The level factory (0x409cb0) builds a derived class: after the InGameState
        // constructor (table 0x4e799c) it sets its own table 0x4e79c0, so a running
        // level has that one. Both are accepted.
        void** table=state?at<void**>(state,0):nullptr;
        if(table!=reinterpret_cast<void**>(exe+0xe79c0)&&table!=reinterpret_cast<void**>(exe+0xe799c))return nullptr;
        return at<void*>(state,0x24);
    } __except(EXCEPTION_EXECUTE_HANDLER) { return nullptr; }
}
static std::wstring engineText(void* s) {
    if(!s)return {};
    const wchar_t* b=at<const wchar_t*>(s,4);const wchar_t* e=at<const wchar_t*>(s,8);
    return b&&e>=b&&e-b<=256?std::wstring(b,e):std::wstring();
}
// The named graphic with a reference, or null.
static void* worldGraphic(const std::string& name) {
    void* scene=levelScene();
    if(!scene||name.empty()||name.size()>128)return nullptr;
    const std::wstring wide=ScriptEngine::wide(name);
    void* text=nullptr;
    exeCode<void**(__cdecl*)(void**,const wchar_t*)>(0x13f70)(&text,wide.c_str());
    if(!text)return nullptr;
    void* out=nullptr;
    code<void*(__stdcall*)(void*,void**,void*)>(0x2b980)(at<void*>(scene,4),&out,text);
    release(text);
    return out;
}
// Walks the animation set: the node whose name is `want` (want != null) or whose instance is `inst`.
static void* setNode(void* node,void* header,const wchar_t* want,size_t len,void* inst,int depth) {
    if(!node||node==header||depth>64)return nullptr;
    if(want) {
        void* s=at<void*>(node,0xc);
        const wchar_t* b=s?at<const wchar_t*>(s,4):nullptr;const wchar_t* e=s?at<const wchar_t*>(s,8):nullptr;
        if(b&&e>=b&&static_cast<size_t>(e-b)==len&&!wmemcmp(b,want,len))return node;
    } else if(at<void*>(node,0x10)==inst)return node;
    if(void* left=setNode(at<void*>(node,0),header,want,len,inst,depth+1))return left;
    return setNode(at<void*>(node,8),header,want,len,inst,depth+1);
}
static void* animationNode(void* graphic,const wchar_t* want,size_t len,void* inst) {
    __try {
        void* set=at<void*>(graphic,0x24);
        void* header=set?at<void*>(set,8):nullptr;
        return header?setNode(at<void*>(header,4),header,want,len,inst,0):nullptr;
    } __except(EXCEPTION_EXECUTE_HANDLER) { return nullptr; }
}
struct AnimationState { void* key=nullptr; int index=0,count=0; bool loop=false; bool ok=false; };
static AnimationState currentAnimation(void* graphic) {
    AnimationState s;
    __try {
        void* inst=at<void*>(graphic,0x28);
        if(!inst)return s;
        s.index=at<int>(inst,0x14);s.count=at<int>(inst,0x18);s.loop=at<BYTE>(inst,0x1c)!=0;
        void* node=animationNode(graphic,nullptr,0,inst);
        s.key=node?at<void*>(node,0xc):nullptr;
        s.ok=true;
    } __except(EXCEPTION_EXECUTE_HANDLER) { s.ok=false; }
    return s;
}
// 1 = the graphic has that animation, 0 = it does not, -1 = no such graphic now.
static int graphicHasAnimation(const std::string& name,const std::string& animation) {
    void* graphic=worldGraphic(name);
    if(!graphic)return -1;
    const std::wstring want=ScriptEngine::wide(animation);
    const int result=!want.empty()&&animationNode(graphic,want.c_str(),want.size(),nullptr)?1:0;
    release(graphic);
    return result;
}
// "animation index count loop" of what the graphic shows now, or empty.
static std::string graphicAnimationState(const std::string& name) {
    void* graphic=worldGraphic(name);
    if(!graphic)return {};
    const AnimationState s=currentAnimation(graphic);
    std::string out;
    if(s.ok) {
        char line[64];
        sprintf_s(line," %d %d %d",s.index,s.count,s.loop?1:0);
        out=ScriptEngine::utf8(engineText(s.key))+line;
    }
    release(graphic);
    return out;
}
// ---- camera -----------------------------------------------------------------------
// One scroll offset per scene: scene+0x6c/+0x70 (screen = world + offset, so <= 0),
// clamped to [800-W,0] x [512-H,0], level size at +0xa0/+0xa4. The scene's stepper slides
// toward a target at +0x64/+0x68 (16 px a step; (1,1) = none) or scrolls by edge and
// keys. Holding the offset against all of that happens in Layers99's layer pass (after
// the stepper, before drawing); it is also written here at once. A graphic's +0x14/+0x18
// is the offset that centres it (GFX 0x2a0e0), which is what the game's CenterOn uses.
static int* sceneInts(void* scene,unsigned offset) { return reinterpret_cast<int*>(static_cast<BYTE*>(scene)+offset); }
static void clampOffset(void* scene,int& x,int& y) {
    const int w=*sceneInts(scene,0xa0),h=*sceneInts(scene,0xa4);
    const int minX=w>800?800-w:0,minY=h>512?512-h:0;
    x=x>0?0:x<minX?minX:x; y=y>0?0:y<minY?minY:y;
}
static std::string cameraState() {
    void* scene=levelScene();
    if(!scene)return {};
    char line[96];
    sprintf_s(line,"%d %d %d %d",*sceneInts(scene,0x6c),*sceneInts(scene,0x70),*sceneInts(scene,0xa0),*sceneInts(scene,0xa4));
    return line;
}
static bool cameraTarget(int x,int y) {                  // the game's own slide
    void* scene=levelScene();
    if(!scene)return false;
    clampOffset(scene,x,y);
    *sceneInts(scene,0x64)=x;*sceneInts(scene,0x68)=y;
    return true;
}
static int layersCall(const char* name,void* scene,int a,int b,int c) {
    static HMODULE module;
    if(!module)module=GetModuleHandleW(L"Layers99mod.dll");
    if(!module)return 0;
    if(!strcmp(name,"Layers99CameraHold")) {
        auto f=reinterpret_cast<int(__cdecl*)(void*,int,int,int)>(GetProcAddress(module,name));
        return f?f(scene,a,b,c):0;
    }
    auto f=reinterpret_cast<int(__cdecl*)(void*,int,int)>(GetProcAddress(module,name));
    return f?f(scene,a,b):0;
}
static bool cameraHold(int x,int y,bool hold) {
    void* scene=levelScene();
    if(!scene) { layersCall("Layers99CameraHold",nullptr,0,0,0); return false; }
    clampOffset(scene,x,y);
    if(hold) { *sceneInts(scene,0x6c)=x;*sceneInts(scene,0x70)=y;*sceneInts(scene,0x64)=1;*sceneInts(scene,0x68)=1; }
    static bool told;
    if(layersCall("Layers99CameraHold",scene,x,y,hold?1:0)!=1&&hold&&!told) {
        told=true;ScriptEngine::log("camera: Layers99 (with WindowAlphaFix) is not drawing; the camera is set once a tick and edge scrolling may move it between ticks.");
    }
    return true;
}
static std::string graphicCentre(const std::string& name) {
    void* graphic=worldGraphic(name);
    if(!graphic)return {};
    char line[64];
    sprintf_s(line,"%d %d",at<int>(graphic,0x14),at<int>(graphic,0x18));
    release(graphic);
    return line;
}
// ---- sounds and music -------------------------------------------------------------
// The GUI engine's sound engine (slot +0x50, SFXEngine.dll wrapper, vtable 0x10014300):
// +0x20 find(file) -1 = not loaded, +0x24 load(file, volume), +0x2c play(id, volume, pan),
// +0x30 stop(id), +0x34 playMusic(String key, fadeMs) (same key again = nothing),
// +0x38 stopMusic(), +0x3c addMusic(String key, const char* path) (keeps the raw
// pointer), +0x40 jingle(path). Loaded sounds are freed at every level start, so ids
// are looked up on each call. Strings are borrowed.
static void* soundEngine() {
    if(!engineAlive())return nullptr;
    void* sound=nullptr;
    slot<void**(__thiscall*)(void*,void**)>(guiEngine,0x50)(guiEngine,&sound);
    return sound;
}
static bool soundFile(const std::string& file) {
    if(file.size()<5||file.size()>200||!ScriptCore::safePath(file))return false;
    const std::string ext=file.substr(file.size()-4);
    return ext==".wav"||ext==".mp3"||ext==".ogg";
}
static bool playSound(const std::string& file,float volume,float pan) {
    if(!soundFile(file))return false;
    void* sound=soundEngine();
    if(!sound)return false;
    int id=slot<int(__thiscall*)(void*,const char*)>(sound,0x20)(sound,file.c_str());
    if(id==-1)id=slot<int(__thiscall*)(void*,const char*,float)>(sound,0x24)(sound,file.c_str(),1.0f);
    if(id!=-1)slot<void(__thiscall*)(void*,int,float,float)>(sound,0x2c)(sound,id,volume,pan);
    release(sound);
    return id!=-1;
}
static bool stopSound(const std::string& file) {
    if(!soundFile(file))return false;
    void* sound=soundEngine();
    if(!sound)return false;
    const int id=slot<int(__thiscall*)(void*,const char*)>(sound,0x20)(sound,file.c_str());
    if(id!=-1)slot<void(__thiscall*)(void*,int)>(sound,0x30)(sound,id);
    release(sound);
    return id!=-1;
}
static void* engineString(const std::string& text) {
    const std::wstring wide=ScriptEngine::wide(text);
    void* s=nullptr;
    exeCode<void**(__cdecl*)(void**,const wchar_t*)>(0x13f70)(&s,wide.c_str());
    return s;
}
// Music under a private key "script:<path>"; registered once (the engine keeps the path pointer).
static bool addMusic(const std::string& key,const std::string& path) {
    if(!soundFile(path)||key.size()>220)return false;
    static std::set<std::string> paths;                    // never freed: the engine points into them
    static std::set<std::string> keys;
    void* sound=soundEngine();
    if(!sound)return false;
    if(!keys.count(key)) {
        const std::string& kept=*paths.insert(path).first;
        void* k=engineString(key);
        if(k) { slot<void(__thiscall*)(void*,void*,const char*)>(sound,0x3c)(sound,k,kept.c_str());release(k);keys.insert(key); }
    }
    release(sound);
    return keys.count(key)!=0;
}
static bool playMusicNow(const std::string& key,int fade) {
    void* sound=soundEngine();
    if(!sound)return false;
    void* k=engineString(key);
    const bool submitted=k!=nullptr;
    // The verified Build 84 vtable slot returns void. Its AL is not success.
    if(k) { slot<void(__thiscall*)(void*,void*,int)>(sound,0x34)(sound,k,fade);release(k); }
    release(sound);
    return submitted;
}
static bool soundCall(int offset,const std::string& path) {
    void* sound=soundEngine();
    if(!sound)return false;
    if(offset==0x38)slot<void(__thiscall*)(void*)>(sound,0x38)(sound);
    else slot<void(__thiscall*)(void*,const char*)>(sound,0x40)(sound,path.c_str());
    release(sound);
    return true;
}
static bool startLevel(const std::string& name) {
    if(name.empty()||name.size()>40)return false;
    for(char c:name)if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'))return false;
    void* app=exe?application():nullptr;
    if(!app||at<int>(app,0xc)!=0)return false;                 // not ready, or another request is waiting
    const std::wstring wide=ScriptEngine::wide(name);
    void* text=nullptr;
    exeCode<void**(__cdecl*)(void**,const wchar_t*)>(0x13f70)(&text,wide.c_str());   // engine string, one reference
    if(!text)return false;
    // The level loader asks the player's save (App+0x30, slot +0x10) for this
    // level's record and uses it unchecked when the time limit option is on
    // (crash at 43BCAF on 2026-11-14 with a level the save does not have yet).
    // The stock level page never offers such a level, so neither do we.
    void* save=at<void*>(app,0x30);
    void* record=nullptr;
    if(save)slot<void**(__thiscall*)(void*,void**,void*)>(save,0x10)(save,&record,text);
    if(!record) {
        release(text);
        ScriptEngine::log("game.start_level('"+name+"'): the player's save has no such level (it is locked or does not exist).");
        return false;
    }
    release(record);
    void* old=at<void*>(app,4);                                // same writes as game.exe 0x40ff00
    at<void*>(app,4)=text;at<int>(app,8)=0;at<int>(app,0xc)=4;
    release(old);
    return true;
}
// game.logicfps([n]): the logic ticks per second. game.exe keeps the rate at
// 0x513cc0 (stock 12) and the period 1000/rate ms at 0x513cc4 (stock 83); the
// speed_inc/speed_dec shortcuts (0x408210) clamp it to 1..96 and set both, and
// so does this. Returns the rate now in force, or 0 when it cannot be read.
static int logicFps(int set) {
    if(!exe)return 0;
    __try {
        int* rate=reinterpret_cast<int*>(exe+0x113cc0);
        int* period=reinterpret_cast<int*>(exe+0x113cc4);
        if(set>0) {
            if(set>96)set=96;
            *rate=set;*period=1000/set;
        }
        return *rate;
    } __except(EXCEPTION_EXECUTE_HANDLER) { return 0; }
}
static bool quitGame() {
    void* app=exe?application():nullptr;
    if(!app)return false;
    at<int>(app,0xc)=7;
    return true;
}
// game.exe 0x401840(menu state, whilegame) is what the stock "options" button
// ends in. Called only from the main menu's own update, on that menu's state.
static bool showOptions(void* menuGui) {
    void* app=exe?application():nullptr;
    void* state=app?at<void*>(app,0x10):nullptr;
    if(!state||at<void**>(state,0)!=reinterpret_cast<void**>(exe+0xe8e34)||at<void*>(state,0x18)!=menuGui) {
        ScriptEngine::log("game.options(): the main menu is not on screen.");
        return false;
    }
    exeCode<void(__stdcall*)(void*,unsigned)>(0x1840)(state,menuState==3?1u:0u);
    return true;
}

// ---- cursors with their own picture ----------------------------------------------
// The game registers its cursors per GUI engine (game.exe 0x404da0): it decodes
// cursor/<name>.tga with 0x416d40(out image, stream, scratch) - BMP or TGA, told
// apart by the first bytes - and calls engine slot +0x24 (name, id, {image,
// hot x, hot y, 0}). That branch runs only with the "coloured cursors" option
// (options+0x2d); without it the game uses cursors from its own resources and a
// new picture has nowhere to go. We do the same calls with our own stream.
static void* application();
static bool registerCursor(CursorDef& def,void* engine) {
    def.engine=nullptr;
    void* app=exe?application():nullptr;
    void* options=app?at<void*>(app,0x2c):nullptr;
    static bool toldOption;
    if(!options||!at<BYTE>(options,0x2d)) {
        if(!toldOption) { toldOption=true;ScriptEngine::log("cursor.define: own cursor pictures need the 'coloured cursors' option of the game to be on."); }
        return false;
    }
    if(def.failed)return false;
    std::string bytes;
    if((!ScriptEngine::readGfxData(def.file,bytes)||bytes.empty())&&(!ScriptEngine::readScript(def.file,bytes)||bytes.empty())) {
        def.failed=true;ScriptEngine::log("cursor.define('"+def.name+"'): the picture '"+def.file+"' is in neither gfxdata.bnd nor modloader.bnd. Put the .tga/.bmp into gfxdata.bnd under exactly this path (forward slashes) or into modloader.bnd, and check the spelling.");
        return false;
    }
    auto* stream=new(std::nothrow) Stream(std::move(bytes));
    if(!stream)return false;
    void* image=nullptr;
    BYTE scratch[64]{};
    try { exeCode<void**(__cdecl*)(void**,void*,void*)>(0x16d40)(&image,stream,scratch); }
    catch(...) { image=nullptr; }
    stream->dropRef();
    if(!image) {
        def.failed=true;ScriptEngine::log("cursor.define('"+def.name+"'): the game could not read "+def.file+" (it takes BMP and TGA pictures).");
        return false;
    }
    struct Description { void* image; int x,y; BYTE resource; } description{image,def.x,def.y,0};
    const std::wstring wide=ScriptEngine::wide(def.name);
    slot<void(__thiscall*)(void*,const wchar_t*,int,void*)>(engine,0x24)(engine,wide.c_str(),def.id,&description);
    release(image);                      // the engine keeps its own reference
    def.engine=engine;
    ScriptEngine::log("Menu: cursor '"+def.name+"' registered from "+def.file+".");
    return true;
}
static void forgetCursors() { for(auto& def:cursorDefs)def.engine=nullptr; }
static void registerCursors(void* engine) {
    for(auto& def:cursorDefs)if(def.engine!=engine)registerCursor(def,engine);
}
static bool defineCursor(const std::string& name,const std::string& file,int x,int y) {
    if(name.empty()||name.size()>32||stockCursor(name)||!ScriptCore::safePath(file))return false;
    for(char c:name)if(!((c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='_'))return false;
    if(x<0||y<0||x>255||y>255)return false;
    for(const auto& def:cursorDefs)if(def.name==name)return true;        // scripts were reloaded; the picture stays
    if(cursorDefs.size()>=64)return false;
    CursorDef def;def.name=name;def.file=file;def.x=x;def.y=y;def.id=0x2000+static_cast<int>(cursorDefs.size());
    cursorDefs.push_back(def);
    if(gameEngine&&engineAlive(gameEngine))registerCursor(cursorDefs.back(),gameEngine);
    return true;
}
// ---- text and fonts ---------------------------------------------------------
// <text> elements (vtable gfx+0xa5228) keep a TextBlock at +0x1c; fonts come from the GUI
// engine's FontMgr (+0x3c), filled from fonts.xml. Every String here is borrowed by the engine.
static bool isText(void* element) { return element&&at<void*>(element,0)==gfx+0xa5228; }
static void* gfxString(const std::wstring& text) {
    void* s=nullptr;
    code<void**(__cdecl*)(void**,const wchar_t*)>(0x31930)(&s,text.c_str());
    return s;
}
// Map walk (MSVC tree: +0 left, +8 right, isNil byte at nilAt); visit returns true to stop.
template<class F> static bool walkTree(void* node,size_t nilAt,F&& visit,int depth=0) {
    if(!node||depth>64||at<BYTE>(node,nilAt))return false;
    if(walkTree(at<void*>(node,0),nilAt,visit,depth+1))return true;
    if(visit(node))return true;
    return walkTree(at<void*>(node,8),nilAt,visit,depth+1);
}
static void* fontManager(void* engine) { return engine?at<void*>(engine,0x3c):nullptr; }
// A font of fonts.xml by name, or null (never asks the engine: an unknown name ends the game).
static void* findFont(void* engine,const std::string& name) {
    void* manager=fontManager(engine);
    void* head=manager?at<void*>(manager,8):nullptr;
    if(!head||name.empty())return nullptr;
    void* found=nullptr;
    walkTree(at<void*>(head,4),0x15,[&](void* node) {
        if(_stricmp(text(at<void*>(node,0xc)).c_str(),name.c_str()))return false;
        void* spec=at<void*>(node,0x10);
        found=spec?at<void*>(spec,4):nullptr;
        return true;
    });
    return found;
}
static std::string fontNames(void* engine) {
    void* manager=fontManager(engine);
    void* head=manager?at<void*>(manager,8):nullptr;
    std::string out;
    if(head)walkTree(at<void*>(head,4),0x15,[&](void* node) { out+=text(at<void*>(node,0xc));out+="\n";return out.size()>16000; });
    return out;
}
static bool layoutText(void* dialog,void* element,const std::wstring& value) {
    if(!at<void*>(element,0x10)||!at<void*>(element,0x1c))return false;      // no font: the engine would crash
    void* s=gfxString(value);
    if(!s)return false;
    // What Text::setText (0xc7f0) does, without its register convention: the element's font goes into
    // the TextBlock (+0x14), the block lays the text out (0x2d0f0, thiscall, ret 8), then the element
    // takes the width (+0x20) and the measured height (block +0x40) as its reported size.
    void* block=at<void*>(element,0x1c);
    void* font=at<void*>(element,0x10);
    retain(font);
    release(at<void*>(block,0x14));
    at<void*>(block,0x14)=font;
    code<void(__thiscall*)(void*,void*,void*)>(0x2d0f0)(block,s,at<void*>(dialog,4));
    at<int>(element,0x28)=at<int>(element,0x20);
    at<int>(element,0x2c)=at<int>(block,0x40);
    release(s);
    texts[element]=TextMemo{dialog,value};
    return true;
}
// A button's label: every state image has its own TextBlock (map at +0x1c, header +0x20, node +0x14).
static bool relabelButton(void* dialog,void* button,const std::wstring& value) {
    void* head=at<void*>(button,0x20);
    if(!head||!at<void*>(button,0x10))return false;
    void* s=gfxString(value);
    if(!s)return false;
    bool any=false;
    walkTree(at<void*>(head,4),0x19,[&](void* node) {
        void* block=at<void*>(node,0x14);
        if(block&&at<void*>(block,0x14)) { code<void(__thiscall*)(void*,void*,void*)>(0x2d0f0)(block,s,at<void*>(dialog,4));any=true; }
        return false;
    });
    release(s);
    if(any)texts[button]=TextMemo{dialog,value};
    return any;
}
static void setElementFont(void* element,void* font) {
    slot<void(__thiscall*)(void*)>(font,0)(font);
    void* old=at<void*>(element,0x10);
    at<void*>(element,0x10)=font;
    release(old);
}
static int alignOf(const std::string& s,bool vertical) {
    if(s=="center"||s=="middle")return 2;
    if(s==(vertical?"bottom":"right"))return 1;
    if(s==(vertical?"top":"left"))return 0;
    return -1;
}
// New <text> element on a page (drawn on top of the page's others).
static void* addText(void* dialog,const std::string& name,int x,int y,int w,int h,void* font) {
    void* element=code<void*(__cdecl*)(size_t)>(0x47ef0)(0x3c);
    if(!element)return nullptr;
    void* label=gfxString(ScriptEngine::wide(name));
    POINT pos{x,y},size{w,h};
    code<void*(__stdcall*)(void*,void*,POINT*,POINT*)>(0xc6c0)(element,label,&pos,&size);
    release(label);
    at<void*>(element,0)=gfx+0xa5228;at<int>(element,0x38)=0;
    slot<void(__thiscall*)(void*)>(element,0)(element);
    setElementFont(element,font);
    slot<void(__thiscall*)(void*,void*)>(dialog,0xc)(dialog,element);
    release(element);
    return element;
}
static ScriptCore::Value textCommand(const std::string& name,const std::vector<ScriptCore::Value>& args,Page* page) {
    using ScriptCore::Value;
    auto textArg=[&](size_t i) { return i<args.size()&&args[i].type==Value::Text?args[i].text:std::string(); };
    auto numArg=[&](size_t i,double d) { return i<args.size()&&args[i].type==Value::Number?args[i].number:d; };
    if(name=="font_list")return Value(fontNames(page?page->engine:guiEngine));
    if(name=="font_exists")return Value(findFont(page?page->engine:guiEngine,textArg(1))!=nullptr);
    void* engine=page?page->engine:guiEngine;
    if(name=="font_define") {                          // page (may be ""), name, face, size, bold, slanted
        void* manager=fontManager(engine);
        const std::string font=textArg(1),face=textArg(2);
        const int size=static_cast<int>(numArg(3,12));
        if(!manager||font.empty()||face.empty()||size<4||size>200)return Value(false);
        void* n=gfxString(ScriptEngine::wide(font));void* f=gfxString(ScriptEngine::wide(face));
        bool ok=true;
        try { slot<void(__thiscall*)(void*,void*,void*,int,bool,bool)>(manager,8)(manager,n,f,size,args.size()>4&&args[4].flag,args.size()>5&&args[5].flag); }
        catch(...) { ok=false; }
        release(n);release(f);
        return Value(ok&&findFont(engine,font)!=nullptr);
    }
    if(!page) {
        if(name!="menu_text_get") {
            std::string open;for(const auto& p:pages)open+=(open.empty()?"":", ")+p.name;
            ScriptEngine::log(name+"('"+textArg(0)+"'): no such page is open (open pages: "+(open.empty()?"none":open)+").");
        }
        return name=="menu_text_get"?Value():Value(false);
    }
    if(name=="menu_add_text") {                        // page, name, x, y, w, h, font
        if(findElement(page->dialog,textArg(1)))return Value(false);
        void* font=findFont(page->engine,textArg(6));
        if(!font)return Value(false);
        const int w=static_cast<int>(numArg(4,200)),h=static_cast<int>(numArg(5,20));
        if(textArg(1).empty()||w<1||h<1||w>4096||h>4096)return Value(false);
        return Value(addText(page->dialog,textArg(1),(args.size()>2&&args[2].type==Value::Number?static_cast<int>(args[2].number):0),static_cast<int>(numArg(3,0)),w,h,font)!=nullptr);
    }
    void* element=findElement(page->dialog,textArg(1));
    if(!element) {
        if(name!="menu_text_get")ScriptEngine::log(name+"('"+page->name+"', '"+textArg(1)+"'): the page has no element with this name.");
        return name=="menu_text_get"?Value():Value(false);
    }
    if(name=="menu_text_get") { auto it=texts.find(element); return it==texts.end()?Value():Value(ScriptEngine::utf8(it->second.value)); }
    if(name=="menu_text") {
        const std::wstring value=ScriptEngine::wide(textArg(2));
        const std::string where="menu.text('"+page->name+"', '"+textArg(1)+"'): ";
        if(isText(element)) {
            const bool ok=layoutText(page->dialog,element,value);
            if(!ok)ScriptEngine::log(where+"this text has no font, so the engine cannot lay it out.");
            return Value(ok);
        }
        if(isButton(element)) {
            const bool ok=relabelButton(page->dialog,element,value);
            if(!ok)ScriptEngine::log(where+"this button has no label to replace (its states have no text).");
            return Value(ok);
        }
        char kind[16];sprintf_s(kind,"%p",at<void*>(element,0));
        ScriptEngine::log(where+"the element is neither a text nor a button (vtable "+kind+").");
        return Value(false);
    }
    if(!isText(element)) {
        ScriptEngine::log(name+"('"+page->name+"', '"+textArg(1)+"'): the element is not a text.");
        return Value(false);
    }
    if(name=="menu_text_height")return Value(at<int>(element,0x2c));      // the height the engine measured for the laid out text
    if(name=="menu_text_color") {
        auto c=[&](size_t i) { const double v=numArg(i,255); return static_cast<unsigned>(v<0?0:v>255?255:v); };
        code<void(__stdcall*)(void*,unsigned)>(0x8950)(element,c(2)|(c(3)<<8)|(c(4)<<16));
        return Value(true);
    }
    if(name=="menu_font") {
        void* font=findFont(page->engine,textArg(2));
        if(!font)return Value(false);
        setElementFont(element,font);
        auto it=texts.find(element);
        if(it!=texts.end())layoutText(page->dialog,element,it->second.value);
        else ScriptEngine::log("menu.font('"+page->name+"', '"+textArg(1)+"'): the new font shows from the next menu.text (the page's own text is kept).");
        return Value(true);
    }
    if(name=="menu_align") {                           // h, v, multiline
        void* block=at<void*>(element,0x1c);
        const int h=alignOf(textArg(2),false),v=alignOf(textArg(3),true);
        if(!block)return Value(false);
        if(h>=0)at<int>(block,0x34)=h;
        if(v>=0)at<int>(block,0x30)=v;
        if(args.size()>4&&args[4].type==Value::Bool)at<BYTE>(block,0x38)=args[4].flag?1:0;
        auto it=texts.find(element);
        if(it!=texts.end())layoutText(page->dialog,element,it->second.value);
        return Value(true);
    }
    return Value(false);
}
// ---- text bubbles (stage 10) ------------------------------------------------------
// The scene command visitors (GFX tables 0xa1928 slot 59 and 0xa1c10 slot 55; handler 0x28ac0, thiscall
// (visitor, command), ret 4) show a text bubble. CONFIRMED in game from the spy log:
//   command +4 = String object ("lir/sofa"), +8 = String key ("description"), +0xc = String owner actor
//   ("woody"), +0x10 = int (2); +4 and +8 null = remove the owner's bubble. The text comes from strings.xml
//   by object + key; the owner is the actor the bubble hangs over.
// The slot is replaced by bubbleA / bubbleB: event text_shown(owner, object, key) lets a script keep the
// bubble (nil), cancel it (false) or move it to another actor (the actor's name). bubble.show / bubble.hide
// send the same command for any actor through the visitor last seen (a scene command must have gone
// through once in the level).
using BubbleHandler=int(__thiscall*)(void*,void*);
static BubbleHandler bubbleOriginal[2];      // 0x28ac0 as found in table A / B
static BubbleHandler bubbleTick[2];          // 0x28a40 (every scene command): only used to learn the visitor
static void* bubbleSelf;
static int bubbleWhich;
static void* bubbleSeen[2];   // last visitor of each of the two kinds
static int bubbleVia=-1;      // forced visitor kind (-1: the one that ticked last)
static int bubbleKind=2;
static std::map<std::string,std::string> bubbleMoved;   // owner whose bubble was moved -> actor that shows it
static bool readWord(void* msg,int index,DWORD& out) {
    __try { out=*reinterpret_cast<DWORD*>(static_cast<BYTE*>(msg)+4*index);return true; } __except(EXCEPTION_EXECUTE_HANDLER) { return false; }
}
static bool writeWord(void* msg,int index,DWORD value) {
    __try { *reinterpret_cast<DWORD*>(static_cast<BYTE*>(msg)+4*index)=value;return true; } __except(EXCEPTION_EXECUTE_HANDLER) { return false; }
}
static std::string wordText(void* msg,int index) {
    DWORD value=0;
    if(!readWord(msg,index,value)||value<0x10000)return std::string();
    return text(reinterpret_cast<void*>(static_cast<uintptr_t>(value)));
}
// Runs the handler for a command built here (strings are engine Strings made and dropped here).
static bool safeBubbleCall(BubbleHandler handler,void* self,void* msg) {
    __try { handler(self,msg);return true; } __except(EXCEPTION_EXECUTE_HANDLER) { return false; }
}
// Before the game has sent any bubble command the visitor is not known. The handler only reads the
// scene from visitor+4, so a stand-in object holding the level scene stands for it.
static BYTE fakeVisitor[16];
static bool fakeBroken;
static bool bubbleSend(const std::string& object,const std::string& key,const std::string& owner) {
    if(!bubbleSelf&&!fakeBroken&&bubbleOriginal[1]) {
        if(void* scene=levelScene()) {
            *reinterpret_cast<void**>(fakeVisitor+4)=scene;
            bubbleSelf=fakeVisitor;bubbleWhich=1;
            ScriptEngine::log("bubble.show: using a stand-in scene visitor until the game sends a bubble command.");
        }
    }
    if(bubbleVia>=0&&bubbleSeen[bubbleVia]) { bubbleSelf=bubbleSeen[bubbleVia];bubbleWhich=bubbleVia; }
    if(!bubbleSelf||!bubbleOriginal[bubbleWhich]||owner.empty())return false;
    BYTE fake[0x40]{};
    void* o=object.empty()?nullptr:gfxString(ScriptEngine::wide(object));
    void* k=key.empty()?nullptr:gfxString(ScriptEngine::wide(key));
    void* w=gfxString(ScriptEngine::wide(owner));
    if(!w||(!object.empty()&&!o)||(!key.empty()&&!k)) { release(o);release(k);release(w);return false; }
    *reinterpret_cast<void**>(fake+4)=o;*reinterpret_cast<void**>(fake+8)=k;*reinterpret_cast<void**>(fake+0xc)=w;*reinterpret_cast<int*>(fake+0x10)=bubbleKind;
    const bool ok=safeBubbleCall(bubbleOriginal[bubbleWhich],bubbleSelf,fake);
    release(o);release(k);release(w);
    if(!ok&&bubbleSelf==fakeVisitor) { fakeBroken=true;ScriptEngine::log("bubble.show: the stand-in scene visitor did not work; it needs one real bubble first."); }
    return ok;
}
static int bubbleHandle(int which,void* self,void* msg) {
    bubbleSelf=self;bubbleWhich=which;bubbleSeen[which]=self;
    static bool compared;
    if(!compared) { compared=true;DWORD scene=0;readWord(self,1,scene);ScriptEngine::log(std::string("bubble: the real visitor holds the level scene: ")+(reinterpret_cast<void*>(static_cast<uintptr_t>(scene))==levelScene()?"yes":"NO")+"."); }
    DWORD a=0,b=0,kind=0;
    readWord(msg,1,a);readWord(msg,2,b);
    if(readWord(msg,4,kind)&&kind<16)bubbleKind=static_cast<int>(kind);
    const std::string owner=wordText(msg,3);
    static bool inside;
    if((a||b)&&!inside) {
        const std::string object=wordText(msg,1),key=wordText(msg,2);
        ScriptCore::Value answer;
        { ScriptEngine::Guard guard;
          inside=true;
          try { answer=ScriptEngine::engine.emit("text_shown",{ScriptCore::Value(owner),ScriptCore::Value(object),ScriptCore::Value(key)}); } catch(const std::bad_alloc&) {}
          inside=false; }
        static int shown;
        if(shown<40) { ++shown;ScriptEngine::log("bubble: "+owner+" says "+object+" / "+key+"."); }
        if(answer.type==ScriptCore::Value::Bool&&!answer.flag)return 1;                     // cancelled
        if(answer.type==ScriptCore::Value::Text&&!answer.text.empty()&&answer.text!=owner) {  // shown over another actor
            DWORD old=0;
            void* other=gfxString(ScriptEngine::wide(answer.text));
            if(other&&readWord(msg,3,old)&&writeWord(msg,3,static_cast<DWORD>(reinterpret_cast<uintptr_t>(other)))) {
                const int r=bubbleOriginal[which](self,msg);
                writeWord(msg,3,old);
                release(other);
                bubbleMoved[owner]=answer.text;
                return r;
            }
            release(other);
        }
    } else if(!a&&!b) {
        auto it=bubbleMoved.find(owner);
        if(it!=bubbleMoved.end()) { const std::string other=it->second;bubbleMoved.erase(it);bubbleSend(std::string(),std::string(),other); }
    }
    return bubbleOriginal[which](self,msg);
}
static int __fastcall bubbleA(void* self,void*,void* msg) { return bubbleHandle(0,self,msg); }
static int __fastcall bubbleB(void* self,void*,void* msg) { return bubbleHandle(1,self,msg); }
static int __fastcall tickA(void* self,void*,void* msg) { bubbleSelf=self;bubbleWhich=0;bubbleSeen[0]=self;return bubbleTick[0](self,msg); }
static int __fastcall tickB(void* self,void*,void* msg) { bubbleSelf=self;bubbleWhich=1;bubbleSeen[1]=self;return bubbleTick[1](self,msg); }
static void installBubbles() {
    struct Target { size_t table,slot;void* hook;int index;bool tick; } targets[4]={
        {0xa1928,59,reinterpret_cast<void*>(&bubbleA),0,false},{0xa1c10,55,reinterpret_cast<void*>(&bubbleB),1,false},
        {0xa1928,62,reinterpret_cast<void*>(&tickA),0,true},{0xa1c10,58,reinterpret_cast<void*>(&tickB),1,true}};
    for(const auto& t:targets) {
        void** where=reinterpret_cast<void**>(gfx+t.table+4*t.slot);
        if(*where!=gfx+(t.tick?0x28a40:0x28ac0)) { ScriptEngine::log("bubbles: table slot is not the expected handler; not installed."); continue; }
        DWORD old;
        if(!VirtualProtect(where,4,PAGE_READWRITE,&old))continue;
        (t.tick?bubbleTick:bubbleOriginal)[t.index]=reinterpret_cast<BubbleHandler>(*where);
        *where=t.hook;
        VirtualProtect(where,4,old,&old);
    }
    ScriptEngine::log("bubbles: text_shown / bubble.show are on.");
}
// Any text in the game's own scene bubble. The scene bubble is shown by GFX 0x2a1b0 (thiscall, this = the
// object's bubble holder, 4 stack args, ret 0x10; arg 1 = the text String, null clears the bubble). It is
// reached by the command handler above also when the command's object / key are empty (the "remove" form,
// which finds the owner and calls it with a null text). bubble.say sends that form with a script text pending:
// the detour swaps the null text for a String made here. The Strings are kept for a while (the bubble
// reads the text when it is built and when it is laid out again).
static NativeHooks bubbleTextSet;
static NativeHook bubbleTextHook1;
static void* bubbleTextOriginal;
static std::wstring bubblePendingText;
static bool bubblePending;
static bool bubbleReached;                               // the game really got as far as showing the text (the owner exists)
static void* bubbleKept[8];
static unsigned bubbleKeptAt;
static std::string bubbleOwnerNow;
static void* bubbleHolderNow;
static bool bubbleProbe;   // a hide command only to learn which node belongs to an owner
static void* __cdecl bubbleTextChoose(void* text,void* self) {
    if(bubbleProbe) { bubbleReached=true;bubbleHolderNow=self;return text; }
    if(!bubblePending)return text;
    bubblePending=false;
    bubbleReached=true;bubbleHolderNow=self;
    void* mine=gfxString(bubblePendingText);
    if(!mine)return text;
    void* old=bubbleKept[bubbleKeptAt%8];bubbleKept[bubbleKeptAt%8]=mine;++bubbleKeptAt;release(old);
    return mine;
}
__declspec(naked) static void bubbleTextDetour() {
    __asm {
        push ecx
        push ecx
        push dword ptr [esp+0xc]
        call bubbleTextChoose
        add esp,8
        pop ecx
        mov dword ptr [esp+4],eax
        jmp dword ptr [bubbleTextOriginal]
    }
}
static bool bubbleTextOn;
// The scene bubble hangs on a node ("holder", GFX vtable 0xa1e1c). The node's screen offset (+0x14/+0x18 =
// centre of the view minus its position minus the camera) is recalculated by GFX 0x2a0e0 (ESI = node) only
// when the node is moved. A node that the camera has left behind (the neighbor while Woody walks) keeps an old
// offset, so its bubble is drawn away from the screen. bubble_refresh calls 0x2a0e0 again each frame.
static std::map<std::string,void*> bubbleHolders;
static bool refreshHolder(void* holder) {
    void* fn=gfx+0x2a0e0;
    __try { __asm { push esi
                    mov esi,holder
                    call fn
                    pop esi } return true; }
    __except(EXCEPTION_EXECUTE_HANDLER) { return false; }
}
static bool bubbleRefresh(const std::string& owner) {
    auto it=bubbleHolders.find(owner);
    if(it==bubbleHolders.end())return false;
    DWORD vt=0;
    if(!readWord(it->second,0,vt)||vt!=static_cast<DWORD>(reinterpret_cast<uintptr_t>(gfx+0xa1e1c)))return false;
    const bool r=refreshHolder(it->second);
    return r;
}
static void* holderOf(const std::string& owner) {
    auto it=bubbleHolders.find(owner);
    if(it!=bubbleHolders.end())return it->second;
    bubbleProbe=true;bubbleReached=false;bubbleHolderNow=nullptr;bubbleOwnerNow=owner;
    const bool ok=bubbleSend(std::string(),std::string(),owner);
    bubbleProbe=false;
    if(!ok||!bubbleReached||!bubbleHolderNow)return nullptr;
    bubbleHolders[owner]=bubbleHolderNow;
    return bubbleHolderNow;
}
// The scene draws a bubble (GFX 0x2a590) at: holder position + view offset - holder size + the anchor point stored
// at +0x30/+0x34 of the holder's hotspot object (holder+0x24). The game fills that anchor from Woody's animation;
// a holder that never got one (the neighbor: zeros) has its bubble drawn off target. Woody's anchor is
// (width-105, height-89) of his holder, so the same point is written for a holder whose anchor is still zero.
static void bubbleAnchor(void* holder) {
    DWORD hs=0,hw=0,hh=0,ax=0,ay=0;
    if(!readWord(holder,9,hs)||hs<0x10000)return;
    auto P=[](DWORD v){return reinterpret_cast<void*>(static_cast<uintptr_t>(v));};
    readWord(P(hs),12,ax);readWord(P(hs),13,ay);readWord(holder,3,hw);readWord(holder,4,hh);
    if(ax==0&&ay==0&&hw>105&&hh>89) { writeWord(P(hs),12,hw-105);writeWord(P(hs),13,hh-89); }
}
static void installBubbleText() {
    bubbleTextHook1={gfx+0x2a1b0,reinterpret_cast<void*>(&bubbleTextDetour),static_cast<DWORD>(reinterpret_cast<uintptr_t>(gfx))+0x57ab8};
    if(!bubbleTextSet.prepare(&bubbleTextHook1,1)) { ScriptEngine::log(std::string("bubble text hook not prepared: ")+bubbleTextSet.failure);bubbleTextSet.discard();return; }
    bubbleTextOriginal=bubbleTextHook1.original;
    if(!bubbleTextSet.install()) { ScriptEngine::log(std::string("bubble text hook not installed: ")+bubbleTextSet.failure);bubbleTextSet.discard();return; }
    bubbleTextOn=true;
    ScriptEngine::log("bubble text: bubble.say shows any text in the game's own bubble.");
}
// Another look for the scene bubble: the builder (GFX 0x2df90) reads the names of its four pictures from
// four global Strings (0x100c65c0..cc: top / center / bottom / spitz) every time a bubble is built. For
// one bubble they are pointed at gui/ingame/<look>_<part>.tga (pictures in gfxdata.bnd) and put back.
static bool swapPointer(DWORD* where,DWORD value,DWORD* old) {
    __try { if(old)*old=*where;*where=value;return true; } __except(EXCEPTION_EXECUTE_HANDLER) { return false; }
}
static bool copyCString(DWORD address,char* out,size_t size) {
    __try { strncpy_s(out,size,reinterpret_cast<const char*>(static_cast<uintptr_t>(address)),_TRUNCATE);return true; } __except(EXCEPTION_EXECUTE_HANDLER) { return false; }
}
static bool bubbleSay(const std::string& owner,const std::string& text,const std::string& look=std::string()) {
    if(!bubbleTextOn||text.empty())return false;
    // The four slots hold plain C string pointers ("gui/ingame/textbubble_<part>.tga"); the engine's picture
    // loader takes them as they are. Our names live in static buffers until the bubble is built.
    static const char* const parts[4]={"top","center","bottom","spitz"};
    static char names[4][96];
    DWORD* slot[4];DWORD saved[4]{};bool swapped[4]{};
    for(int i=0;i<4;++i)slot[i]=reinterpret_cast<DWORD*>(gfx+0xc65c0+4*i);
    if(!look.empty()&&look.size()<40) {
        for(int i=0;i<4;++i) {
            DWORD cur=0;
            if(!swapPointer(slot[i],0,&cur))continue;
            swapPointer(slot[i],cur,nullptr);                                 // only read it: put it back at once
            char seen[64]{};
            if(!copyCString(cur,seen,sizeof seen))continue;
            if(!strstr(seen,(std::string("_")+parts[i]+".tga").c_str()))continue;   // not the slot we think it is
            sprintf_s(names[i],"gui/ingame/%s_%s.tga",look.c_str(),parts[i]);
            if(swapPointer(slot[i],static_cast<DWORD>(reinterpret_cast<uintptr_t>(names[i])),&saved[i]))swapped[i]=true;
        }
        static bool told;
        if(!told) { told=true;ScriptEngine::log("bubble.say: look \""+look+"\" swaps the bubble pictures for this bubble."); }
    }
    bubblePendingText=ScriptEngine::wide(text);bubblePending=true;bubbleReached=false;bubbleOwnerNow=owner;
    bool ok=bubbleSend(std::string(),std::string(),owner);
    bubblePending=false;
    if(ok&&bubbleReached&&bubbleHolderNow) { bubbleHolders[owner]=bubbleHolderNow;bubbleRefresh(owner);bubbleAnchor(bubbleHolderNow); }
    if(ok&&!bubbleReached) { ok=false;static int missed;if(missed<10) { ++missed;ScriptEngine::log("bubble.say: the scene has no bubble for \""+owner+"\"."); } }
    for(int i=0;i<4;++i)if(swapped[i])swapPointer(slot[i],saved[i],nullptr);
    return ok;
}
// The inventory item caption: GFX 0x12f50 (usercall: ESI = the GUI object, one stack argument = the
// caption String already looked up in strings.xml, ret 4; null clears it). Same event as the scene
// bubbles: text_shown("inventory", "item", text). false = no caption; a text = that text instead.
static NativeHooks captionSet;
static NativeHook captionHook1;
static void* captionOriginal;
static void* captionKept;                                 // our replacement String lives until the next caption
// The item under the pointer: the GUI keeps the hovered slot at +0x3b0 and the slot's name String at
// +0x2c + 0x1c * slot (the caller of 0x12f50 reads it from there to look the caption up).
// The object whose <string category="description"> has this text, in the level's strings.xml or generic's.
static std::wstring attributeOf(const std::wstring& tag,const wchar_t* name) {
    const std::wstring key=std::wstring(L" ")+name+L"=\"";
    const size_t at=tag.find(key);
    if(at==std::wstring::npos)return std::wstring();
    const size_t from=at+key.size(),to=tag.find(L'"',from);
    return to==std::wstring::npos?std::wstring():tag.substr(from,to-from);
}
static std::wstring trimmed(std::wstring t) {
    auto blank=[](wchar_t c) { return c==L' '||c==L'\t'||c==L'\r'||c==L'\n'; };
    while(!t.empty()&&blank(t.back()))t.pop_back();
    size_t i=0;while(i<t.size()&&blank(t[i]))++i;
    return t.substr(i);
}
static std::string descriptionOwner(const std::string& caption) {
    static std::map<std::string,std::string> cache;
    const auto cached=cache.find(caption);
    if(cached!=cache.end())return cached->second;
    const std::wstring wanted=trimmed(ScriptEngine::wide(caption));
    std::string found;
    for(const std::string& file:{ScriptEngine::utf8(ScriptEngine::level)+"/strings.xml",std::string("generic/strings.xml")}) {
        std::string bytes;
        if(file.size()<14||!ScriptEngine::readGameData(file,bytes)||bytes.size()<4)continue;
        const size_t skip=(static_cast<BYTE>(bytes[0])==0xff&&static_cast<BYTE>(bytes[1])==0xfe)?2:0;
        const std::wstring xml(reinterpret_cast<const wchar_t*>(bytes.data()+skip),(bytes.size()-skip)/2);
        for(size_t at=xml.find(L"<string ");at!=std::wstring::npos&&found.empty();at=xml.find(L"<string ",at+8)) {
            const size_t end=xml.find(L'>',at);
            if(end==std::wstring::npos)break;
            const std::wstring tag=xml.substr(at,end-at);
            if(attributeOf(tag,L"category")==L"description"&&trimmed(attributeOf(tag,L"text"))==wanted)found=ScriptEngine::utf8(attributeOf(tag,L"name"));
        }
        if(!found.empty())break;
    }
    if(cache.size()<256)cache[caption]=found;
    return found;
}
static std::string captionItem(void* self) {
    DWORD slotIndex=0;
    if(!self||!readWord(self,0x3b0/4,slotIndex)||slotIndex>0x100)return std::string();
    return wordText(self,(0x2c+0x1c*static_cast<int>(slotIndex))/4);
}
static void* __cdecl captionChoose(void* self,void* text) {
    if(!text) {                                            // the caption goes away
        static bool inside;
        if(!inside) {
            ScriptEngine::Guard guard;
            inside=true;
            try { ScriptEngine::engine.emit("text_hidden",{ScriptCore::Value(std::string("inventory"))}); } catch(const std::bad_alloc&) {}
            inside=false;
        }
        return nullptr;
    }
    const std::string shown=Menu::text(text);
    std::string item=descriptionOwner(shown);
    if(item.empty())item=captionItem(self);
    ScriptCore::Value answer;
    static bool inside;
    if(!inside) {
        ScriptEngine::Guard guard;
        inside=true;
        try { answer=ScriptEngine::engine.emit("text_shown",{ScriptCore::Value(std::string("inventory")),ScriptCore::Value(item.empty()?std::string("item"):item),ScriptCore::Value(shown)}); } catch(const std::bad_alloc&) {}
        inside=false;
    }
    static int told;
    if(told<20) { ++told;ScriptEngine::log("caption: inventory item \""+item+"\" shows \""+shown+"\"."); }
    if(answer.type==ScriptCore::Value::Bool&&!answer.flag)return nullptr;
    if(answer.type==ScriptCore::Value::Text&&!answer.text.empty()) {
        void* mine=gfxString(ScriptEngine::wide(answer.text));
        if(mine) { void* old=captionKept;captionKept=mine;release(old);return mine; }
    }
    return text;
}
__declspec(naked) static void captionDetour() {
    __asm {
        push dword ptr [esp+4]
        push esi
        call captionChoose
        add esp,8
        mov dword ptr [esp+4],eax
        jmp dword ptr [captionOriginal]
    }
}
static void installCaption() {
    captionHook1={gfx+0x12f50,reinterpret_cast<void*>(&captionDetour),static_cast<DWORD>(reinterpret_cast<uintptr_t>(gfx))+0x58418};
    if(!captionSet.prepare(&captionHook1,1)) { ScriptEngine::log(std::string("caption hook not prepared: ")+captionSet.failure);captionSet.discard();return; }
    captionOriginal=captionHook1.original;
    if(!captionSet.install()) { ScriptEngine::log(std::string("caption hook not installed: ")+captionSet.failure);captionSet.discard();return; }
    ScriptEngine::log("caption: inventory captions go through text_shown(\"inventory\", \"item\", text).");
}
// The level is over: the visitor is gone.
static void forgetBubbles() { bubbleHolders.clear();bubbleSelf=nullptr;bubbleSeen[0]=bubbleSeen[1]=nullptr;bubbleMoved.clear(); }
// ---- script commands --------------------------------------------------------
static ScriptCore::Value command(const std::string& name,const std::vector<ScriptCore::Value>& args) {
    using ScriptCore::Value;
    auto textArg=[&](size_t i) { return i<args.size()&&args[i].type==Value::Text?args[i].text:std::string(); };
    if(name=="cursor_define")
        return Value(defineCursor(textArg(0),textArg(1),args.size()>2?static_cast<int>(args[2].number):0,args.size()>3?static_cast<int>(args[3].number):0));
    if(name=="game_start_level")return Value(startLevel(textArg(0)));
    if(name=="bubble_show") {                           // actor, object, key
        const bool ok=bubbleSend(textArg(1),textArg(2),textArg(0));
        if(!ok) { static bool told;if(!told) { told=true;ScriptEngine::log("bubble.show: no text bubble has been shown in this level yet (the scene's command visitor is not known), or the names are empty."); } }
        return Value(ok);
    }
    if(name=="bubble_refresh")return Value(bubbleRefresh(textArg(0)));
    if(name=="bubble_place") {                          // owner, sx, sy, refx, refy: the node's bubble is drawn at screen (sx, sy); (refx, refy) = where Woody's own node is on the screen
        auto it=bubbleHolders.find(textArg(0));
        void* ref=holderOf("woody");
        if(it==bubbleHolders.end()||!ref||args.size()<5)return Value(false);
        DWORD vt=0,vr=0;
        if(!readWord(it->second,0,vt)||!readWord(ref,0,vr)||vt!=vr)return Value(false);
        if(it->second==ref)refreshHolder(ref);          // Woody's own node: start again from the offsets the game would give it
        DWORD r5=0,r6=0;readWord(ref,5,r5);readWord(ref,6,r6);
        const int dx=static_cast<int>(args[1].number)-static_cast<int>(args[3].number),dy=static_cast<int>(args[2].number)-static_cast<int>(args[4].number);
        const bool done=writeWord(it->second,5,static_cast<DWORD>(static_cast<int>(r5)-dx))&&writeWord(it->second,6,static_cast<DWORD>(static_cast<int>(r6)-dy));
        return Value(done);
    }
    if(name=="bubble_via") { bubbleVia=args.empty()?-1:static_cast<int>(args[0].number);ScriptEngine::log("bubble: visitor kind "+std::to_string(bubbleVia)+" seen A="+std::to_string(bubbleSeen[0]!=nullptr)+" B="+std::to_string(bubbleSeen[1]!=nullptr)); return Value(true); }
    if(name=="bubble_say") {                            // actor, text
        const bool ok=bubbleSay(textArg(0),textArg(1),textArg(2));
        if(!ok) { static bool told;if(!told) { told=true;ScriptEngine::log("bubble.say: the bubble hook is off, no scene visitor is known yet, or the text is empty."); } }
        return Value(ok);
    }
    if(name=="bubble_hide")return Value(bubbleSend(std::string(),std::string(),textArg(0)));
    if(!name.compare(0,5,"font_")||name=="menu_text"||name=="menu_text_get"||name=="menu_text_color"||name=="menu_font"||name=="menu_align"||name=="menu_add_text"||name=="menu_text_height") {
        Page* page=findPage(textArg(0));
        if(!(page?engineAlive(page->engine):engineAlive()))return name=="menu_text_get"||name=="font_list"?Value():Value(false);
        return textCommand(name,args,page);
    }
    if(name=="gfx_anim_has") {                         // true / false; nil when the object has no graphic now
        const int has=graphicHasAnimation(textArg(0),textArg(1));
        return has<0?Value():Value(has==1);
    }
    auto number=[&](size_t i,double d) { return i<args.size()&&args[i].type==Value::Number?args[i].number:d; };
    if(name=="menu_alpha")return Value(setPageAlpha(textArg(0),static_cast<float>(number(1,1.0))));
    if(name=="menu_alpha_get") { const Page* p=findPage(textArg(0)); return p?Value(static_cast<double>(p->alpha)):Value(); }
    if(name=="camera_state") { const auto s=cameraState(); return s.empty()?Value():Value(s); }
    if(name=="camera_target")return Value(cameraTarget(static_cast<int>(number(0,1)),static_cast<int>(number(1,1))));
    if(name=="camera_hold")return Value(cameraHold(static_cast<int>(number(0,0)),static_cast<int>(number(1,0)),args.size()>2&&args[2].type==Value::Bool&&args[2].flag));
    if(name=="camera_shake") { void* scene=levelScene(); return Value(scene&&layersCall("Layers99CameraShake",scene,static_cast<int>(number(0,0)),static_cast<int>(number(1,300)),0)==1); }
    if(name=="camera_centre") { const auto s=graphicCentre(textArg(0)); return s.empty()?Value():Value(s); }
    if(name=="sound_ready") {
        void* sound=soundEngine();const bool ready=sound!=nullptr;release(sound);return Value(ready);
    }
    if(name=="sound_play")return Value(playSound(textArg(0),static_cast<float>(number(1,1.0)),static_cast<float>(number(2,0.5))));
    if(name=="sound_stop")return Value(stopSound(textArg(0)));
    if(name=="sound_jingle")return Value(soundFile(textArg(0))&&soundCall(0x40,textArg(0)));
    if(name=="sound_music_add")return Value(addMusic(textArg(0),textArg(1)));
    if(name=="sound_music_play")return Value(playMusicNow(textArg(0),static_cast<int>(number(1,500))));
    if(name=="sound_music_stop")return Value(soundCall(0x38,""));
    if(name=="gfx_exists") {                           // nil when there is no level scene to ask
        if(!levelScene())return Value();
        void* graphic=worldGraphic(textArg(0));
        if(graphic)release(graphic);
        return Value(graphic!=nullptr);
    }
    if(name=="gfx_anim_state") { const auto s=graphicAnimationState(textArg(0)); return s.empty()?Value():Value(s); }
    if(name=="game_quit")return Value(quitGame());
    if(name=="game_logicfps") { const double n=number(0,0);const int now=logicFps(n>=1?static_cast<int>(n):0);return now>0?Value(static_cast<double>(now)):Value(); }
    if(name=="game_options") { Operation op;op.kind=2;pending.push_back(op);return Value(true); }
    if(name=="menu_splash_continue")return Value(active&&splashContinue());
    if(name.compare(0,5,"menu_"))return Value();
    if(!active) { ScriptEngine::log("menu: unavailable (the graphics engine is not the supported Build 84 one)."); return Value(false); }
    if(name=="menu_open") {
        const auto page=textArg(0),path=textArg(1);
        if(!ScriptCore::safePath(path)) { ScriptEngine::log("menu.open('"+page+"'): bad file path."); return Value(false); }
        Operation op;op.kind=1;op.name=page;op.path=path;pending.push_back(op);
        return Value(true);
    }
    if(name=="menu_close") {
        const auto page=textArg(0);
        Page* found=findPage(page);
        bool queued=false;
        for(const auto& op:pending)if(op.kind==1&&op.name==page)queued=true;
        if(!(found&&found->own)&&!queued)return Value(false);
        Operation op;op.kind=0;op.name=page;pending.push_back(op);
        return Value(true);
    }
    if(name=="menu_is_open")return Value(findPage(textArg(0))!=nullptr);
    if(name=="menu_generation") {
        const Page* page=findPage(textArg(0));
        return page && engineAlive(page->engine)?Value(static_cast<double>(page->generation)):Value();
    }
    if(name=="menu_xml") {
        std::string bytes;
        return dialogXml(textArg(0).c_str(),bytes)?Value(MenuXml::normalize(bytes)):Value();
    }
    if(name=="menu_show"||name=="menu_move") {
        Page* page=findPage(textArg(0));
        void* element=page?findElement(page->dialog,textArg(1)):nullptr;
        if(!element)return Value(false);
        if(name=="menu_show") {
            const bool visible=args.size()>2&&args[2].type==Value::Bool&&args[2].flag;
            slot<void(__thiscall*)(void*,bool)>(element,0x28)(element,visible);
        } else {
            POINT point{args.size()>2?static_cast<LONG>(args[2].number):0,args.size()>3?static_cast<LONG>(args[3].number):0};
            slot<void(__thiscall*)(void*,POINT*)>(element,0x24)(element,&point);
        }
        return Value(true);
    }
    // Positions: element +8/+0xc (setPos 0x9230 writes them), page +0x10/+0x14 (also its click area).
    if(name=="menu_x"||name=="menu_y") {
        Page* page=findPage(textArg(0));
        if(!page)return Value();
        if(textArg(1).empty())return Value(at<int>(page->dialog,name=="menu_x"?0x10:0x14));
        void* element=findElement(page->dialog,textArg(1));
        if(!element)return Value();
        return Value(at<int>(element,name=="menu_x"?0x8:0xc));
    }
    if(name=="menu_place") {
        Page* page=findPage(textArg(0));
        if(!page||args.size()<3)return Value(false);
        at<int>(page->dialog,0x10)=static_cast<int>(args[1].number);
        at<int>(page->dialog,0x14)=static_cast<int>(args[2].number);
        return Value(true);
    }
    if(name=="menu_anim"||name=="menu_frame"||name=="menu_frames") {
        Page* page=findPage(textArg(0));
        void* element=page?findElement(page->dialog,textArg(1)):nullptr;
        if(!element||!isAnimation(element))return name=="menu_anim"?Value(false):Value();
        const int count=frameCount(element);
        if(name=="menu_frames")return Value(count);
        if(name=="menu_frame") { const int index=at<int>(element,0x38); return Value(index<0?1:index+1); }
        Anim* a=adoptAnim(page->name,page->dialog,element,textArg(1));
        if(!a||args.size()<4)return Value(false);
        const std::string key=textArg(2);
        const Value& value=args[3];
        if(key=="time"&&value.type==Value::Number&&value.number>=1&&value.number<=600000)a->time=static_cast<unsigned>(value.number);
        else if(key=="type"&&value.type==Value::Text&&MenuXml::modeOf(value.text,a->mode))a->direction=1;
        else if(key=="play"&&value.type==Value::Bool) {
            // Playing again from the last frame of a finished oneshot starts over.
            if(value.flag&&!a->playing) {
                if(a->mode==MenuXml::OneShot&&at<int>(element,0x38)>=count-1)selectFrame(*a,count>0?0:-1);
                else a->resetTime=true;
            }
            a->playing=value.flag;
        }
        else if(key=="frame"&&value.type==Value::Number&&value.number>=1&&value.number<=count)
            selectFrame(*a,static_cast<int>(value.number)-1);     // a set frame fires its flags
        else return Value(false);
        return Value(true);
    }
    if(name=="menu_value"||name=="menu_set_value"||name=="menu_limit"||name=="menu_set_range") {   // sliders
        Page* page=findPage(textArg(0));
        void* element=page?findElement(page->dialog,textArg(1)):nullptr;
        if(!element||!isProgress(element))return name=="menu_set_value"||name=="menu_set_range"?Value(false):Value();
        if(name=="menu_value")return Value(at<int>(element,0x54));
        if(name=="menu_limit") { const std::string key=textArg(2);return Value(at<int>(element,key=="min"?0x4c:key=="max"?0x50:0x58)); }
        if(name=="menu_set_value") { if(args.size()<3||args[2].type!=Value::Number)return Value(false);progressSetValue(element,static_cast<int>(args[2].number));return Value(true); }
        if(args.size()<4||args[2].type!=Value::Number||args[3].type!=Value::Number)return Value(false);
        progressSetRange(element,static_cast<int>(args[2].number),static_cast<int>(args[3].number),args.size()>4&&args[4].type==Value::Number?static_cast<int>(args[4].number):0);
        return Value(true);
    }
    if(name=="menu_level"||name=="menu_set_level") {      // levelbutton: +0x58 state (0/1 locked, 2 playable, 3 finished, 4 perfect), +0x40 locked flag
        Page* page=findPage(textArg(0));
        void* element=page?findElement(page->dialog,textArg(1)):nullptr;
        if(!element||!isLevelButton(element))return name=="menu_set_level"?Value(false):Value();
        if(name=="menu_level")return Value(at<int>(element,0x58));
        if(args.size()<3||args[2].type!=Value::Number||args[2].number<0||args[2].number>4)return Value(false);
        const int state=static_cast<int>(args[2].number);
        at<int>(element,0x58)=state;at<BYTE>(element,0x40)=state<2?1:0;
        slot<void(__thiscall*)(void*)>(element,0x34)(element);
        return Value(true);
    }
    if(name=="menu_glow") {                            // page, button, amount 0..1 (0 = normal)
        Page* page=findPage(textArg(0));
        void* element=page?findElement(page->dialog,textArg(1)):nullptr;
        if(!element||!isButton(element)||!adoptButton(element))return Value(false);
        float amount=args.size()>2&&args[2].type==Value::Number?static_cast<float>(args[2].number):0.0f;
        amount=amount<0.0f?0.0f:amount>1.0f?1.0f:amount;
        for(size_t i=glows.size();i--;)if(glows[i].object==element)glows.erase(glows.begin()+i);
        if(amount>0.0f) { Glow g;g.object=element;g.dialog=page->dialog;g.amount=amount;glows.push_back(g); }
        return Value(true);
    }
    if(name=="menu_crop") {                            // page, element, kind, a, b, c, d, invert ; kind 0 = no crop
        Page* page=findPage(textArg(0));
        void* element=page?findElement(page->dialog,textArg(1)):nullptr;
        if(!element)return Value(false);
        const bool button=isButton(element);
        if(!button&&!isAnimation(element))return Value(false);
        const int kind=static_cast<int>(number(2,0));
        if(kind<0||kind>4)return Value(false);
        for(size_t i=crops.size();i--;)if(crops[i].object==element)crops.erase(crops.begin()+i);
        if(kind==0)return Value(true);
        if(button?!adoptButton(element):!adoptAnim(page->name,page->dialog,element,textArg(1)))return Value(false);
        Cropped c;c.object=element;c.dialog=page->dialog;c.kind=kind;
        for(int i=0;i<4;++i)c.p[i]=static_cast<float>(number(3+i,0.0));
        c.invert=args.size()>7&&args[7].type==Value::Bool&&args[7].flag;
        crops.push_back(c);
        static bool told;
        if(!told) {
            told=true;
            const bool ok=paintPush(1.0f,0.0f);
            const bool cropOk=ok&&paintCrop(c.p,kind,false);
            if(ok)paintPop();
            if(!cropOk)ScriptEngine::log("menu.crop: needs Layers99 with WindowAlphaFix; without them the picture is drawn whole.");
        }
        return Value(true);
    }
    if(name=="menu_transform") {                       // page, element ("" = the page), sx, sy, rot, flipx, flipy, hasPivot, px, py
        Page* page=findPage(textArg(0));
        if(!page)return Value(false);
        float v[8]={static_cast<float>(number(2,1.0)),static_cast<float>(number(3,1.0)),static_cast<float>(number(4,0.0)),
            static_cast<float>(number(5,0.0)),static_cast<float>(number(6,0.0)),static_cast<float>(number(8,0.0)),static_cast<float>(number(9,0.0)),static_cast<float>(number(7,0.0))};
        const bool identity=v[0]==1.0f&&v[1]==1.0f&&v[2]==0.0f&&v[3]==0.0f&&v[4]==0.0f;
        if(textArg(1).empty()) {
            if(!givePageRender(page->dialog))return Value(false);
            page->hasXf=!identity;memcpy(page->xf,v,sizeof v);
            return Value(true);
        }
        void* element=findElement(page->dialog,textArg(1));
        if(!element)return Value(false);
        const bool button=isButton(element);
        if(!button&&!isAnimation(element))return Value(false);
        for(size_t i=xforms.size();i--;)if(xforms[i].object==element)xforms.erase(xforms.begin()+i);
        if(identity)return Value(true);
        if(button?!adoptButton(element):!adoptAnim(page->name,page->dialog,element,textArg(1)))return Value(false);
        Xformed x;x.object=element;x.dialog=page->dialog;memcpy(x.v,v,sizeof v);
        xforms.push_back(x);
        static bool told;
        if(!told) {
            told=true;
            const bool ok=paintPush(1.0f,0.0f);
            const bool turnOk=ok&&paintTransform(v);
            if(ok)paintPop();
            if(!turnOk)ScriptEngine::log("menu.transform: needs Layers99 with flip/scale/rotation support (this Layers99mod.dll is older); the picture is drawn as it is.");
        }
        return Value(true);
    }
    if(name=="menu_draw") {
        Page* page=findPage(textArg(0));
        void* element=page?findElement(page->dialog,textArg(1)):nullptr;
        if(!element||!isButton(element))return Value(false);
        if(args.size()<4) { for(size_t i=draws.size();i--;)if(draws[i].object==element)draws.erase(draws.begin()+i); return Value(true); }
        if(!adoptButton(element))return Value(false);
        setDraw(page->dialog,element,static_cast<int>(args[2].number),static_cast<int>(args[3].number));
        return Value(true);
    }
    return Value();
}

// ---- loading screen: dialogs/loading.xml -----------------------------------
// GFX 0x2c050 draws the loading screen (this+0xc = picture source, slot +0xc opens
// a path; this+0x14 = the bar, created on the first call at the position pushed
// at 0x2c0aa). While the original runs, the picture source is wrapped so the
// three pictures can be swapped, and the bar position constants are patched.
static MenuXml::Loading loadingLook;
static void* loadingFirst;
struct LoadingFiles {
    virtual void addRef() { ++references; }
    virtual void dropRef() { if(!--references)delete this; }
    virtual unsigned unused8() { return 0; }
    virtual void** open(void** out,const char* path) {
        const char* use=path;
        if(path) {
            if(!_stricmp(path,"loading.tga")&&!loadingLook.background.empty())use=loadingLook.background.c_str();
            else if(!_stricmp(path,"gui/progress_back.tga")&&!loadingLook.barBack.empty())use=loadingLook.barBack.c_str();
            else if(!_stricmp(path,"gui/progress_front.tga")&&!loadingLook.barFront.empty())use=loadingLook.barFront.c_str();
        }
        return slot<void**(__thiscall*)(void*,void**,const char*)>(original,0xc)(original,out,use);
    }
    unsigned references=1;
    void* original;
    explicit LoadingFiles(void* source):original(source) { retain(original); }
    ~LoadingFiles() { release(original); }
};
static void loadingPlace(int x,int y) {
    BYTE* a=gfx+0x2c0aa;
    if(memcmp(a,"\xc7\x44\x24\x18",4)||memcmp(a+8,"\xc7\x44\x24\x1c",4))return;
    DWORD old=0;
    if(!VirtualProtect(a,16,PAGE_EXECUTE_READWRITE,&old))return;
    *reinterpret_cast<int*>(a+4)=x;*reinterpret_cast<int*>(a+12)=y;
    VirtualProtect(a,16,old,&old);FlushInstructionCache(GetCurrentProcess(),a,16);
}
using LoadingUpdate=void(__thiscall*)(void*,unsigned);
static LoadingUpdate loadingOriginal;
static void __fastcall loadingHook(void* self,void*,unsigned value) {
    if(self&&at<void*>(self,0x14)==nullptr&&loadingFirst!=self) {      // a new loading screen: read the page again
        loadingFirst=self;
        std::string xml;
        { ScriptEngine::Guard guard;
          loadingLook=MenuXml::Loading();
          if(dialogXml("dialogs/loading.xml",xml)) {
              loadingLook=MenuXml::scanLoading(xml);
              for(const auto& p:loadingLook.problems)ScriptEngine::log("dialogs/loading.xml: "+p);
          } }
        loadingPlace(loadingLook.x,loadingLook.y);
    }
    const bool swap=self&&(!loadingLook.background.empty()||!loadingLook.barBack.empty()||!loadingLook.barFront.empty());
    if(!swap) { loadingOriginal(self,value);return; }
    void*& source=at<void*>(self,0xc);
    auto* files=new(std::nothrow) LoadingFiles(source);
    if(!files) { loadingOriginal(self,value);return; }
    struct Restore { void*& slot;void* original;LoadingFiles* files; ~Restore() { slot=original;files->dropRef(); } } restore{source,source,files};
    source=files;
    loadingOriginal(self,value);
}
static NativeHooks loadingSet;
static NativeHook loadingEntry[1];
static void installLoading() {
    loadingEntry[0]={gfx+0x2c050,reinterpret_cast<void*>(&loadingHook),static_cast<DWORD>(reinterpret_cast<uintptr_t>(gfx))+0x55a08};
    if(!loadingSet.prepare(loadingEntry,1)) { ScriptEngine::log(std::string("loading hook not prepared: ")+loadingSet.failure);loadingSet.discard();return; }
    loadingOriginal=reinterpret_cast<LoadingUpdate>(loadingEntry[0].original);
    if(!loadingSet.install()) { ScriptEngine::log(std::string("loading hook not installed: ")+loadingSet.failure);loadingSet.discard(); }
}

// ---- installation -----------------------------------------------------------
static NativeHooks hookSet;
static NativeHook hooks[7];
static bool install(BYTE* base) {
    gfx=base;
    if(!buildProxy())return false;
    memcpy(pageTable,gfx+0xa3b8c,sizeof pageTable);        // generic dialog vtable
    pageTable[8]=reinterpret_cast<void*>(&pageEvent);     // +0x20 button listener
    pageRenderOriginal=pageTable[2];
    pageTable[2]=reinterpret_cast<void*>(&pageRender);    // +0x08 render (page transparency)
    memcpy(splashTable,gfx+0xa2be8,sizeof splashTable);    // start screen page
    splashRenderOriginal=splashTable[2];
    splashTable[2]=reinterpret_cast<void*>(&pageRender);
    splashTable[6]=reinterpret_cast<void*>(&splashKey);
    splashTable[7]=reinterpret_cast<void*>(&splashMouse);
    splashTable[8]=reinterpret_cast<void*>(&pageEvent);
    memcpy(animTable,gfx+0xa442c,sizeof animTable);
    animTable[2]=reinterpret_cast<void*>(&animTick);
    animTable[3]=reinterpret_cast<void*>(&animDraw);
    animDrawOriginal=code<AnimDraw>(0x1470);
    soundLoad=[](void* engine,const std::string& file)->int {
        if(!engineAlive(engine))return -1;
        void* sound=nullptr;
        slot<void**(__thiscall*)(void*,void**)>(engine,0x50)(engine,&sound);
        if(!sound)return -1;
        const int found=slot<int(__thiscall*)(void*,const char*)>(sound,0x20)(sound,file.c_str());
        const int id=found!=-1?found:slot<int(__thiscall*)(void*,const char*,float)>(sound,0x24)(sound,file.c_str(),1.0f);
        release(sound);
        ScriptEngine::log("Menu: sound "+file+" -> id "+std::to_string(id)+(found!=-1?" (already loaded)":" (loaded now)")+".");
        return id;
    };
    soundPlay=[](void* engine,int id) {
        if(id<0||!engineAlive(engine))return;
        void* sound=nullptr;
        slot<void**(__thiscall*)(void*,void**)>(engine,0x50)(engine,&sound);
        if(!sound)return;
        slot<void(__thiscall*)(void*,int,float,float)>(sound,0x2c)(sound,id,1.0f,0.5f);
        release(sound);
        static int told;
        if(told<3) { ++told;ScriptEngine::log("Menu: played sound id "+std::to_string(id)+"."); }
    };
    frameEvent=[](const std::string& page,const std::string& name,const std::string& event) {
        try { ScriptEngine::engine.emit("menu_event",{ScriptCore::Value(page),ScriptCore::Value(name),ScriptCore::Value(event)}); }
        catch(const std::bad_alloc&) {}
    };
    memcpy(buttonTable,gfx+0xa4348,sizeof buttonTable);
    buttonTable[2]=reinterpret_cast<void*>(&buttonTick);
    buttonTable[3]=reinterpret_cast<void*>(&buttonDraw);
    memcpy(levelButtonTable,gfx+0xa4484,sizeof levelButtonTable);
    levelButtonTable[2]=reinterpret_cast<void*>(&buttonTick);
    levelButtonTable[3]=reinterpret_cast<void*>(&buttonDraw);
    animEnded=[](const std::string& page,const std::string& name) {
        try { ScriptEngine::engine.emit("menu_event",{ScriptCore::Value(page),ScriptCore::Value(name),ScriptCore::Value("end")}); }
        catch(const std::bad_alloc&) {}
    };
    const DWORD image=static_cast<DWORD>(reinterpret_cast<uintptr_t>(gfx));
    hooks[0]={gfx+0x19990,reinterpret_cast<void*>(&mainEventHook),image+0x54418};
    hooks[1]={gfx+0x1a750,reinterpret_cast<void*>(&setStateHook),image+0x58c50};
    hooks[2]={gfx+0x1afb0,reinterpret_cast<void*>(&updateHook),image+0x541cf};
    hooks[3]={gfx+0xf010,reinterpret_cast<void*>(&gameUpdateHook),image+0x58e57};
    hooks[4]={gfx+0x9c30,reinterpret_cast<void*>(&clearHook),image+0x53a48};
    hooks[5]={gfx+0xf550,reinterpret_cast<void*>(&hoverHook),image+0x546b0};
    hooks[5].prefix=6;
    hooks[6]={gfx+0x1c510,reinterpret_cast<void*>(&newGameHook),image+0x58be0};
    if(!hookSet.prepare(hooks,7)) { ScriptEngine::log(std::string("Menu hooks not prepared: ")+hookSet.failure); hookSet.discard(); return false; }
    mainEventOriginal=reinterpret_cast<MainEvent>(hooks[0].original);
    setStateOriginal=reinterpret_cast<SetState>(hooks[1].original);
    updateOriginal=reinterpret_cast<Update>(hooks[2].original);
    gameUpdateOriginal=reinterpret_cast<GameUpdate>(hooks[3].original);
    clearOriginal=reinterpret_cast<ClearDialogs>(hooks[4].original);
    hoverOriginal=reinterpret_cast<Hover>(hooks[5].original);
    newGameOriginal=reinterpret_cast<NewGame>(hooks[6].original);
    if(!hookSet.install()) { ScriptEngine::log(std::string("Menu hooks not installed: ")+hookSet.failure); hookSet.discard(); return false; }
    installBubbles();
    installBubbleText();
    installCaption();
    installLoading();
    active=true;
    return true;
}
}
