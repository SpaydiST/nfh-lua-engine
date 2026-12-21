// Checks the menu layer against the real Build 84 GFXEngine.dll without running
// the game: hook addresses and prologues, the forwarding proxy's machine code,
// the in-memory stream and the dialogs\*.xml override lookup.
// Usage: test_menu.exe <path to bin84\GFXEngine.dll>   (exe lives in testroot\bin)
#include "ScriptEngine.cpp"
#include <iostream>
static int total=0,bad=0;
static void check(bool ok,const char* label) { ++total; if(!ok) { ++bad; std::cout<<"FAIL "<<label<<"\n"; } }
static void put(const std::wstring& path,const std::string& text) {
    ModStorage::ensureDirectory(ModStorage::directory(path));
    HANDLE file=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,0,nullptr);
    DWORD written=0;WriteFile(file,text.data(),static_cast<DWORD>(text.size()),&written,nullptr);CloseHandle(file);
}
// A stand-in for gamedata.bnd: a zip with stored (uncompressed) entries.
static std::string storedZip(const std::vector<std::pair<std::string,std::string>>& files) {
    std::string out,central;
    auto u16=[](std::string& s,unsigned v){ s.push_back(char(v));s.push_back(char(v>>8)); };
    auto u32=[&](std::string& s,unsigned v){ u16(s,v&0xffff);u16(s,v>>16); };
    for(const auto& f:files) {
        const unsigned crc=static_cast<unsigned>(mz_crc32(MZ_CRC32_INIT,reinterpret_cast<const unsigned char*>(f.second.data()),f.second.size()));
        const unsigned offset=static_cast<unsigned>(out.size()),size=static_cast<unsigned>(f.second.size()),name=static_cast<unsigned>(f.first.size());
        u32(out,0x04034b50);u16(out,20);u16(out,0);u16(out,0);u16(out,0);u16(out,0);u32(out,crc);u32(out,size);u32(out,size);u16(out,name);u16(out,0);
        out+=f.first+f.second;
        u32(central,0x02014b50);u16(central,20);u16(central,20);u16(central,0);u16(central,0);u16(central,0);u16(central,0);u32(central,crc);u32(central,size);u32(central,size);
        u16(central,name);u16(central,0);u16(central,0);u16(central,0);u16(central,0);u32(central,0);u32(central,offset);central+=f.first;
    }
    const unsigned at=static_cast<unsigned>(out.size());out+=central;
    u32(out,0x06054b50);u16(out,0);u16(out,0);u16(out,unsigned(files.size()));u16(out,unsigned(files.size()));u32(out,unsigned(central.size()));u32(out,at);u16(out,0);
    return out;
}
// A stand-in file system: every slot records its index and arguments.
struct FakeFs { void** table; int references=0; int lastSlot=-1; int a=0,b=0; const char* opened=nullptr; };
static void __fastcall fakeAddRef(FakeFs* self) { ++self->references;self->lastSlot=0; }
static void __fastcall fakeRelease(FakeFs* self) { --self->references;self->lastSlot=1; }
static int __fastcall fakeThree(FakeFs* self,void*,int a,int b) { self->lastSlot=3;self->a=a;self->b=b;return a+b; }
static void** __fastcall fakeOpen(FakeFs* self,void*,void** output,const char* path) { self->lastSlot=5;self->opened=path;*output=nullptr;return output; }
static int __fastcall fakeSixty(FakeFs* self,void*,int a) { self->lastSlot=60;self->a=a;return a*2; }
// Stands in for the game's animation draw: records the position it was called with.
static int seenX,seenY;
static void __fastcall drawProbe(void* self,void*,void*,void*) { seenX=Menu::at<int>(self,8);seenY=Menu::at<int>(self,0xc); }
int wmain(int argc,wchar_t** argv) {
    if(argc<2) { std::cout<<"usage: test_menu <GFXEngine.dll>\n"; return 2; }
    const auto root=ModStorage::directory(ModStorage::directory(ModStorage::modulePath()));
    const auto data=root+L"\\data";
    ModStorage::removeTree(data);
    put(data+L"\\dialogs\\loose.xml","<dialog name=\"loose\"/>");                   // loose folders are not read any more
    put(data+L"\\scripts\\secret.xml","no");
    put(data+L"\\modloader.bnd",storedZip({{"dialogs/mods.xml","<?xml version=\"1.0\"?><dialog/>"},{"scripts/init.lua","x = 1"}}));
    put(data+L"\\gamedata.bnd",storedZip({{"dialogs/mainmenu.xml","<dialog name=\"stock\"/>"},{"dialogs/mods.xml","<dialog name=\"archive\"/>"},{"scripts/x.xml","no"}}));
    {
        std::string xml;
        check(Menu::dialogXml("Dialogs\\MainMenu.xml",xml)&&xml=="<dialog name=\"stock\"/>"&&!Menu::overrideFile("dialogs\\mainmenu.xml",xml),
            "page extras read the stock dialog from gamedata.bnd; the file system is not overridden for it");
        check(Menu::dialogXml("dialogs/mods.xml",xml)&&xml=="<?xml version=\"1.0\"?><dialog/>","the modloader.bnd copy wins over gamedata.bnd");
        std::string script;
        check(ScriptEngine::readScript("scripts/init.lua",script)&&script=="x = 1"&&!ScriptEngine::readScript("scripts/secret.xml",script)&&!Menu::dialogXml("dialogs/loose.xml",xml),
            "scripts and pages come from modloader.bnd only; loose files in data are ignored");
        check(!Menu::dialogXml("scripts/x.xml",xml)&&!Menu::dialogXml("dialogs/none.xml",xml)&&!Menu::dialogXml("dialogs/../x.xml",xml),"only existing, safe dialogs/*.xml");
    }

    // Release the cached Win32 handle before replacing its destination. On Windows,
    // MoveFileExW can refuse to overwrite a mounted destination, even with delete sharing.
    ModOverlay::invalidate();
    const auto archive=data+L"\\modloader.bnd", next=data+L"\\next.bnd";
    const auto swapArchive=[&](const std::vector<std::pair<std::string,std::string>>& files){
        put(next,storedZip(files));
        return MoveFileExW(next.c_str(),archive.c_str(),MOVEFILE_REPLACE_EXISTING)!=FALSE;
    };
    check(swapArchive({
        {"dialogs/owned.xml","<dialog name=\"root\"/>"},
        {"mods/A/sfxdatahigh/sfx/voice.wav","older-high"},
        {"mods/Z/sfxdata/sfx/voice.wav","newer-standard"},
        {"mods/Z/sfxdatahigh/sfx/control.wav","newer-high"},
        {"mods/Z/sfxdata/sfx/control.wav","newer-low"},
        {"mods/Z/gamedata/dialogs/owned.xml","<dialog name=\"named\"/>"}}),
        "installed named archive fixture");
    ModOverlay::invalidate();
    {
        std::string xml, proxyXml;
        check(Menu::dialogXml("dialogs/owned.xml",xml)&&xml=="<dialog name=\"named\"/>"&&
            Menu::overrideFile("Dialogs\\Owned.xml",proxyXml)&&proxyXml==xml,
            "named mod dialog is the exact XML read by both menu entry points");
        std::vector<BYTE> audio;
        std::string source;
        check(ModOverlay::readSound("sfx/voice.wav",audio,&source)&&source=="mods/Z/sfxdata/sfx/voice.wav"&&
            std::string(audio.begin(),audio.end())=="newer-standard",
            "latest mod wins across soundtrack quality packs");
        check(ModOverlay::readSound("sfx/control.wav",audio,&source)&&source=="mods/Z/sfxdatahigh/sfx/control.wav",
            "quality preference within the winning mod is unchanged");
        const auto oldNames=ModOverlay::modNames();
        ModOverlay::invalidate();
        check(swapArchive({{"mods/B/gamedata/dialogs/owned.xml","<dialog name=\"new\"/>"}}),
            "replaced fixture after releasing the native archive handle");
        ModOverlay::invalidate();
        check(oldNames==std::vector<std::string>{"A","Z"}&&
            ModOverlay::modNames()==std::vector<std::string>{"B"}&&
            Menu::dialogXml("dialogs/owned.xml",xml)&&xml=="<dialog name=\"new\"/>"&&
            !ModOverlay::readSound("sfx/voice.wav",audio),
            "reload clears the mount and mod discovery, retaining independent snapshots");
    }
    ModOverlay::invalidate();
    check(swapArchive({{"dialogs/mods.xml","<?xml version=\"1.0\"?><dialog/>"},{"scripts/init.lua","x = 1"}}),
        "restored initial standalone menu fixture");

    HMODULE graphics=LoadLibraryExW(argv[1],nullptr,DONT_RESOLVE_DLL_REFERENCES);
    check(graphics!=nullptr,"GFXEngine.dll maps");
    if(!graphics) { std::cout<<"FAIL 0/1\n"; return 1; }
    check(HostGuard::engineBuild(graphics,HostGuard::Build::B84)==HostGuard::Build::B84,"file is the supported Build 84 engine");
    BYTE* base=reinterpret_cast<BYTE*>(graphics);
    BYTE before[5][7];
    const DWORD targets[5]={0x19990,0x1a750,0x1afb0,0xf010,0x9c30};
    for(int i=0;i<5;++i)memcpy(before[i],base+targets[i],7);
    const BYTE returns12[]={0xc2,0x0c,0x00},storesEngine[]={0x89,0x7e,0x28};
    check(!memcmp(base+0xf224,returns12,3)&&base[0x9d00]==0xc3&&!memcmp(base+0xec58,storesEngine,3),
        "level GUI update takes three arguments, clearDialogs none, engine is kept at +0x28");
    InitializeCriticalSection(&ScriptEngine::lock);
    check(Menu::install(base),"hooks prepare and install on the real prologues");
    void* callbacks[5]={&Menu::mainEventHook,&Menu::setStateHook,&Menu::updateHook,&Menu::gameUpdateHook,&Menu::clearHook};
    for(int i=0;i<5;++i) {
        BYTE* entry=base+targets[i];
        const bool jump=entry[0]==0xe9&&entry+5+*reinterpret_cast<int32_t*>(entry+1)==static_cast<BYTE*>(callbacks[i]);
        check(jump,"entry jumps to the callback");
        BYTE* original=Menu::hooks[i].original;
        const bool copied=!memcmp(original,before[i],7)&&original[7]==0xe9&&original+12+*reinterpret_cast<int32_t*>(original+8)==entry+7;
        check(copied,"trampoline keeps the prologue and returns after it");
    }
    void** stock=reinterpret_cast<void**>(base+0xa3b8c);
    check(stock[0]==base+0x5950&&stock[1]==base+0x10a40&&stock[2]==base+0x5440&&stock[7]==base+0x5690&&stock[8]==base+0x1e50&&stock[9]==base+0x4ef0,
        "generic dialog vtable is where the report says");
    check(Menu::pageTable[8]==static_cast<void*>(&Menu::pageEvent)&&Menu::pageTable[1]==stock[1]&&Menu::pageTable[7]==stock[7],"page vtable replaces only the listener");
    check(base[0x1e50]==0xc2&&base[0x1e51]==0x08,"stock listener slot is 'ret 8' (two arguments)");
    void** engineTable=reinterpret_cast<void**>(base+0xa41f0);
    check(engineTable[0x34/4]==base+0x9d10&&engineTable[0x38/4]==base+0x9da0&&engineTable[0x40/4]==base+0x9bd0,"engine add/remove/getFileSystem slots");
    const BYTE fsRead[]={0x51,0x8b,0x49,0x18};
    check(!memcmp(base+0x9bd0,fsRead,sizeof fsRead),"engine keeps its file system at +0x18");

    // Proxy forwarding.
    void* table[Menu::proxySlots];
    for(auto& entry:table)entry=reinterpret_cast<void*>(&fakeAddRef);
    table[1]=reinterpret_cast<void*>(&fakeRelease);table[3]=reinterpret_cast<void*>(&fakeThree);
    table[5]=reinterpret_cast<void*>(&fakeOpen);table[60]=reinterpret_cast<void*>(&fakeSixty);
    FakeFs fake;fake.table=table;
    struct FakeEngine { BYTE pad[0x18]; void* fs; } fakeEngine{};
    fakeEngine.fs=&fake;
    Menu::installProxy(&fakeEngine);
    check(fakeEngine.fs==&Menu::proxy&&Menu::proxy.original==&fake&&fake.references==1,"proxy replaces the engine file system and holds one reference");
    Menu::installProxy(&fakeEngine);
    check(fake.references==1,"installing twice changes nothing");
    void* fs=fakeEngine.fs;
    Menu::retain(fs);Menu::release(fs);
    check(fake.references==1&&fake.lastSlot==1,"AddRef/Release forward to the real object");
    check(Menu::slot<int(__thiscall*)(void*,int,int)>(fs,0xc)(fs,40,2)==42&&fake.lastSlot==3&&fake.a==40&&fake.b==2,"slot with two arguments forwards");
    check(Menu::slot<int(__thiscall*)(void*,int)>(fs,60*4)(fs,21)==42&&fake.lastSlot==60,"high slot forwards");
    auto open=Menu::slot<void**(__thiscall*)(void*,void**,const char*)>(fs,0x14);
    void* stream=reinterpret_cast<void*>(1);
    open(fs,&stream,"gui\\main\\mainmenu.tga");
    check(fake.lastSlot==5&&stream==nullptr&&!strcmp(fake.opened,"gui\\main\\mainmenu.tga"),"other files go to the real file system");
    fake.lastSlot=-1;
    open(fs,&stream,"dialogs\\mainmenu.xml");
    check(fake.lastSlot==5,"stock dialog without a mod copy goes to the real file system");
    fake.lastSlot=-1;
    open(fs,&stream,"scripts\\secret.xml");
    check(fake.lastSlot==5,"only dialogs\\*.xml can be overridden");
    fake.lastSlot=-1;stream=nullptr;
    open(fs,&stream,"Dialogs\\MODS.xml");
    check(fake.lastSlot==-1&&stream!=nullptr,"mod copy is served from data\\dialogs");
    if(stream) {
        char buffer[64]{};
        auto read=Menu::slot<unsigned(__thiscall*)(void*,void*,unsigned)>(stream,0x18);
        auto seek=Menu::slot<unsigned(__thiscall*)(void*,int,unsigned)>(stream,8);
        check(read(stream,buffer,2)==2&&!memcmp(buffer,"<?",2),"stream reads");
        seek(stream,-2,1);
        const unsigned all=read(stream,buffer,sizeof buffer);
        check(all==30&&!memcmp(buffer,"<?xml",5)&&read(stream,buffer,8)==0,"stream rewinds like the BOM probe and ends");
        Menu::release(stream);
    }
    // Text reader must survive garbage.
    struct FakeString { void* table; const wchar_t* begin; const wchar_t* end; };
    const wchar_t word[]=L"quit";
    FakeString good{nullptr,word,word+4},reversed{nullptr,word+4,word},wild{nullptr,reinterpret_cast<const wchar_t*>(8),reinterpret_cast<const wchar_t*>(16)};
    check(Menu::text(&good)=="quit"&&Menu::text(&reversed).empty()&&Menu::text(&wild).empty()&&Menu::text(nullptr).empty(),"engine strings read safely");
    // Commands that need no engine.
    using ScriptCore::Value;
    check(Menu::command("menu_is_open",{Value("mods")}).flag==false,"no page is open");
    check(Menu::command("menu_open",{Value("mods"),Value("../x.xml")}).flag==false,"bad path refused");
    check(Menu::command("menu_open",{Value("mods"),Value("dialogs/mods.xml")}).flag==true&&Menu::pending.size()==1,"open is queued");
    Menu::flush();
    check(Menu::pages.empty()&&Menu::pending.size()==1,"without a screen the queued open waits");
    Menu::pending.clear();
    check(Menu::command("menu_close",{Value("mods")}).flag==false&&Menu::command("menu_show",{Value("mods"),Value("x"),Value(true)}).flag==false,"close/show of an unknown page");
    // ---- a GUI engine that the game has already destroyed (crash of 2026-11-14) ----
    {
        void* dead[8]{};                                  // freed object: no method table
        Menu::guiEngine=dead;
        check(!Menu::engineAlive(),"an engine without its method table is not alive");
        Menu::command("menu_open",{Value("mods"),Value("dialogs/mods.xml")});
        Menu::flush();
        check(Menu::pages.empty()&&Menu::pending.size()==1,"a queued open on a dead engine is not executed");
        Menu::pending.clear();
        Menu::guiEngine=reinterpret_cast<void*>(8);       // unreadable memory
        check(!Menu::engineAlive(),"an unreadable engine pointer is not alive");
        dead[0]=base+0xa41f0;Menu::guiEngine=dead;
        check(Menu::engineAlive(),"the real method table is recognised");
        Menu::command("menu_open",{Value("mods"),Value("dialogs/mods.xml")});
        Menu::Page stale;stale.name="old";stale.dialog=dead;stale.own=true;Menu::pages.push_back(stale);
        // Pages belong to engines: forgetting one engine's pages leaves the others.
        void* other[8]{};
        Menu::Page distant;distant.name="far";distant.dialog=other;distant.own=false;distant.engine=other;Menu::pages.push_back(distant);
        Menu::forgetPages(other);
        check(Menu::pages.size()==1&&Menu::pages[0].name=="old","forgetting an engine's pages keeps pages of other engines");
        Menu::command("menu_open",{Value("mods"),Value("dialogs/mods.xml")});
        Menu::levelStarted();
        check(Menu::pending.empty()&&Menu::pages.empty()&&Menu::guiEngine==nullptr,"a level start forgets the menu and its queued opens");
        {   // A graphic's animation set: std::map at set+4 (header +8, root header+4, leaves -> header), node +0xc name, +0x10 instance.
            struct Str { void* vt; const wchar_t* b; const wchar_t* e; };
            static const wchar_t msText[]=L"ms",openText[]=L"open",fallText[]=L"fall";
            Str ms{nullptr,msText,msText+2},openName{nullptr,openText,openText+4},fall{nullptr,fallText,fallText+4};
            BYTE instMs[0x20]{},instOpen[0x20]{},instFall[0x20]{};
            Menu::at<int>(instOpen,0x14)=2;Menu::at<int>(instOpen,0x18)=5;Menu::at<BYTE>(instOpen,0x1c)=0;
            struct Node { Node* left; Node* parent; Node* right; void* key; void* value; };
            Node header{},a{},b{},c{};
            b.key=&ms;b.value=instMs;a.key=&fall;a.value=instFall;c.key=&openName;c.value=instOpen;
            b.left=&a;b.right=&c;a.left=a.right=&header;c.left=c.right=&header;header.parent=&b;
            BYTE set[0x10]{};Menu::at<void*>(set,8)=&header;
            BYTE graphic[0x30]{};Menu::at<void*>(graphic,0x24)=set;Menu::at<void*>(graphic,0x28)=instOpen;
            const bool found=Menu::animationNode(graphic,L"open",4,nullptr)==&c&&Menu::animationNode(graphic,L"fall",4,nullptr)==&a
                &&!Menu::animationNode(graphic,L"nope",4,nullptr)&&!Menu::animationNode(graphic,L"ope",3,nullptr);
            const auto state=Menu::currentAnimation(graphic);
            check(found&&state.ok&&state.key==&openName&&state.index==2&&state.count==5&&!state.loop,
                "animation names are found in the graphic's set; the current one reads its frame, count and loop");
        }
        {   // What the game shows above a page of ours (list at +0xc, node {next, prev, dialog}, message box +4).
            void* engine[8]{};engine[0]=base+0xa41f0;
            int console=0,hud=0,ours=0;
            struct Node { Node* next; Node* prev; void* dialog; };
            Node head{},a{},b{},c{};
            auto link=[&](std::initializer_list<Node*> nodes) {
                Node* prev=&head;
                for(Node* n:nodes) { prev->next=n;n->prev=prev;prev=n; }
                prev->next=&head;head.prev=prev;
            };
            a.dialog=&hud;b.dialog=&console;c.dialog=&ours;
            engine[3]=&head;
            Menu::Page cp;cp.name="_console";cp.dialog=&console;cp.own=true;cp.engine=engine;Menu::pages.push_back(cp);
            Menu::Page op;op.name="mods";op.dialog=&ours;op.own=true;op.engine=engine;Menu::pages.push_back(op);
            link({&a,&b});
            const int alone=Menu::gameOnTop(engine,&console);
            link({&a,&b,&c});
            const int pageAbove=Menu::gameOnTop(engine,&console);
            int question=0;a.dialog=&hud;Node d{};d.dialog=&question;link({&a,&b,&c,&d});
            const int dialogAbove=Menu::gameOnTop(engine,&console);
            link({&a,&b});engine[1]=&question;
            const int box=Menu::gameOnTop(engine,&console);
            check(alone==0&&pageAbove==0&&dialogAbove==1&&box==2&&Menu::gameOnTop(nullptr,&console)==0,
                "the console sees a game dialog or a message box above it, not its own pages or what is below");
            Menu::pages.clear();
        }
        Menu::flush();
    }
    // ---- start screen ----
    {
        void** splash=reinterpret_cast<void**>(base+0xa2be8);
        auto bytes=[&](DWORD rva,std::initializer_list<BYTE> expected) { return !memcmp(base+rva,expected.begin(),expected.size()); };
        check(splash[6]==base+0x22370&&splash[7]==base+0x22460&&splash[8]==base+0x1e50,"splash page: own key and mouse handlers, no button listener");
        check(bytes(0x22390,{0x83,0x38,0x01})&&bytes(0x2244e,{0xc2,0x08,0x00}),"splash key handler: type 1 leaves, two arguments");
        check(bytes(0x22480,{0xf6,0x40,0x06,0x07})&&bytes(0x22498,{0xc7,0x00,0x84,0x20,0x0a,0x10})&&bytes(0x22543,{0xc2,0x04,0x00}),
            "splash mouse handler: buttons in byte +6 post the leave message, one argument");
        check(Menu::splashTable[6]==reinterpret_cast<void*>(&Menu::splashKey)&&Menu::splashTable[7]==reinterpret_cast<void*>(&Menu::splashMouse)
            &&Menu::splashTable[8]==reinterpret_cast<void*>(&Menu::pageEvent)&&Menu::splashTable[2]==reinterpret_cast<void*>(&Menu::pageRender)
            &&Menu::splashRenderOriginal==splash[2]&&Menu::splashTable[1]==splash[1]&&Menu::splashTable[3]==splash[3],
            "the splash copy replaces input, the button listener and render (for fading); the rest is stock");
        check(Menu::pageTable[2]==reinterpret_cast<void*>(&Menu::pageRender)&&Menu::pageRenderOriginal==reinterpret_cast<void**>(base+0xa3b8c)[2],
            "our pages render through the transparency wrapper, then the stock render");
        {   // a page's render: alpha 0 skips it, 1 calls the stock render once, a stock page gets its own table copy
            static int renders;renders=0;
            struct Fake { static void __fastcall render(void*) { ++renders; } };
            void* fakeTable[11]{};for(auto& s:fakeTable)s=reinterpret_cast<void*>(&Fake::render);
            void* dialog[4]={fakeTable,nullptr,nullptr,nullptr};
            Menu::Page p;p.name="stockpage";p.dialog=dialog;Menu::pages.push_back(p);
            check(Menu::setPageAlpha("stockpage",1.0f)&&dialog[0]!=fakeTable&&reinterpret_cast<void**>(dialog[0])[2]==reinterpret_cast<void*>(&Menu::pageRender)
                &&reinterpret_cast<void**>(dialog[0])[5]==fakeTable[5],"a stock page gets a table copy with only render wrapped");
            Menu::pageRender(dialog);
            Menu::setPageAlpha("stockpage",0.0f);Menu::pageRender(dialog);
            check(renders==1,"alpha 1 renders through the stock render, alpha 0 skips it");
            check(!Menu::setPageAlpha("notyet",0.0f)&&Menu::pendingAlpha.count("notyet")==1,"alpha for a page that is not open yet waits for it");
            Menu::pendingAlpha.clear();
            dialog[0]=fakeTable;Menu::pages.clear();
        }
        check(!Menu::splashContinue(),"no splash page, nothing to continue");
    }
    // ---- positions for menu.pos / menu.place / menu.tween ----
    {
        const BYTE setPos[]={0x8b,0x44,0x24,0x04,0x8b,0x10,0x89,0x51,0x08,0x8b,0x40,0x04,0x89,0x41,0x0c,0xc2,0x04,0x00};
        const BYTE hitTest[]={0x8b,0x47,0x10,0x8b,0x7f,0x14};
        check(!memcmp(base+0x9230,setPos,sizeof setPos),"element setPos writes x/y at +8/+0xc");
        check(!memcmp(base+0x5512,hitTest,sizeof hitTest),"the page hit test reads the page position at +0x10/+0x14");
        BYTE dialog[0x40]{};
        Menu::at<int>(dialog,0x10)=20;Menu::at<int>(dialog,0x14)=30;
        Menu::Page page;page.name="slide";page.dialog=dialog;page.own=false;Menu::pages.push_back(page);
        const bool read=Menu::command("menu_x",{Value("slide"),Value("")}).number==20&&Menu::command("menu_y",{Value("slide"),Value("")}).number==30;
        const bool placed=Menu::command("menu_place",{Value("slide"),Value(-150),Value(45)}).flag&&Menu::at<int>(dialog,0x10)==-150&&Menu::at<int>(dialog,0x14)==45;
        const bool missing=Menu::command("menu_x",{Value("slide"),Value("nothing")}).type==Value::Nil
            &&Menu::command("menu_x",{Value("none"),Value("")}).type==Value::Nil&&!Menu::command("menu_place",{Value("none"),Value(1),Value(2)}).flag;
        Menu::pages.clear();
        check(read&&placed&&missing,"page position is read and moved; unknown pages and elements give nothing");
    }
    // ---- console: the edit field the console writes to and feeds keys ----
    {
        void** edit=reinterpret_cast<void**>(base+0xa4458);
        auto bytes=[&](DWORD rva,std::initializer_list<BYTE> expected) { return !memcmp(base+rva,expected.begin(),expected.size()); };
        check(edit[4]==base+0x8e60&&edit[2]==base+0x92a0&&edit[3]==base+0x8a10,"edit field method table: onKey at slot +0x10, tick, draw");
        check(bytes(0x8e7e,{0x8b,0x45,0x28})&&bytes(0x8e93,{0x8b,0x07})&&bytes(0x8ea4,{0x8b,0x7f,0x04})&&bytes(0x9072,{0xc2,0x08,0x00}),
            "onKey reads the text at +0x28, the event type at [0] and key at [4], and takes two arguments");
        check(bytes(0x8825,{0xbb,0xff,0,0,0})&&bytes(0x90f3,{0x66,0xc7,0x07,0,0,0x89,0x7e,0x28,0x89,0x5e,0x40}),
            "the constructor gives the field a 255-character buffer at +0x28 and stores the room at +0x40");
        check(bytes(0x8ec1,{0x8b,0x45,0x3c}),"the caret is at +0x3c");
        check(bytes(0x9100,{0x88,0x48,0x49,0xc3}),"0x9100 sets the field frame flag at +0x49");
        // Pictures: the image constructor opens through file system slot +0x10 with (out, path), and the
        // decoder reads the stream only through read (+0x18) and seek (+8).
        check(bytes(0xa978,{0x8b,0x01})&&bytes(0xa987,{0xff,0x50,0x10}),"pictures are opened through file system slot +0x10");
        check(Menu::proxy.table&&Menu::proxy.table[4]==reinterpret_cast<void*>(&Menu::proxyOpenImage)&&Menu::proxy.table[5]==reinterpret_cast<void*>(&Menu::proxyOpen),"the proxy serves pictures and dialogs");
        std::string none;
        check(!Menu::overrideImage("dialogs/x.xml",none)&&!Menu::overrideImage("../x.tga",none)&&!Menu::overrideImage(nullptr,none),"only safe picture paths are served");
    }
    // ---- game.exe requests: bytes the calls rely on ----
    {
        std::wstring exePath(argv[1]);exePath.resize(exePath.find_last_of(L"/\\")+1);exePath+=L"game.exe";
        HMODULE game=LoadLibraryExW(exePath.c_str(),nullptr,DONT_RESOLVE_DLL_REFERENCES);
        check(game!=nullptr,"game.exe maps");
        if(game) {
            const BYTE* g=reinterpret_cast<const BYTE*>(game);
            auto bytes=[&](DWORD rva,std::initializer_list<BYTE> expected) { return !memcmp(g+rva,expected.begin(),expected.size()); };
            check(bytes(0xa13c1,{0xbe,0x10,0xc1,0x51,0x00})&&bytes(0x122c3,{0x89,0x47,0x04}),"window object is the static at 0x51c110 and keeps the application at +4");
            check(bytes(0x10aad,{0x80,0x6e,0x4e,0x00})&&bytes(0x1d02,{0x34,0x8e,0x4e,0x00}),"application and menu state method tables");
            check(bytes(0xff24,{0xc7,0x46,0x0c,0x04,0,0,0})&&bytes(0xff43,{0x89,0x7e,0x04,0xc7,0x46,0x08,0,0,0,0}),"level request: code 4 at +0xc, name at +4, number 0 at +8");
            check(bytes(0xff80,{0xc7,0x40,0x0c,0x07,0,0,0,0xc3}),"quit request: code 7 at +0xc");
            check(bytes(0x1151,{0x8b,0x48,0x30})&&bytes(0x3bc96,{0x8b,0x4e,0x68})&&bytes(0x3bca8,{0x8b,0xcf,0xff,0x52,0x10,0x8b,0x00,0x8b,0x40,0x20}),
                "level loader reads the save at App+0x30 and uses its slot +0x10 record for the level name unchecked");
            check(bytes(0x13f70,{0x51,0x8b,0x4c,0x24,0x0c})&&bytes(0x13fa2,{0xc3}),"string factory takes (out, text) and leaves the stack to the caller");
            check(bytes(0x1840,{0x6a,0xff,0x68,0xa8,0x55,0x49,0x00})&&bytes(0x1857,{0x8b,0x6c,0x24,0x18,0x8b,0x4d,0x18})&&bytes(0x195b,{0xc2,0x08,0x00}),
                "options call takes (menu state, flag) and reads the menu GUI at state+0x18");
        }
        if(game) {
            const BYTE* g=reinterpret_cast<const BYTE*>(game);
            auto bytes=[&](DWORD rva,std::initializer_list<BYTE> expected) { return !memcmp(g+rva,expected.begin(),expected.size()); };
            check(bytes(0x4e07,{0x8b,0x45,0x04})&&bytes(0x4e15,{0x8a,0x48,0x2d})&&bytes(0x4e2d,{0x0f,0x84}),"cursor pictures are registered only when options+0x2d is set");
            check(bytes(0x16d40,{0x6a,0xff,0x68,0x27,0x8f,0x48,0x00})&&bytes(0x16e53,{0x83,0xc4,0x18,0xc3})&&bytes(0x4e7a,{0xe8})&&bytes(0x4e7f,{0x83,0xc4,0x0c}),
                "picture decoder takes three arguments and leaves the stack to the caller");
            check(bytes(0x16bbd,{0xff,0x50,0x18})&&bytes(0x16bc2,{0x6a,0x01,0x6a,0xf0})&&bytes(0x16bc8,{0xff,0x52,0x08}),"decoder uses the stream's read (+0x18) and seek (+8)");
            check(bytes(0x4a73,{0x89,0x0e})&&bytes(0x4a7d,{0x89,0x4e,0x04})&&bytes(0x4a87,{0x89,0x56,0x08,0xc6,0x46,0x0c,0x00}),"cursor description: picture, hot x, hot y, zero byte");
            check(bytes(0x4f06,{0x50,0x68,0x93,0x00,0x00,0x00,0x68,0x98,0x7d,0x4e,0x00})&&bytes(0x4f16,{0xff,0x52,0x24}),"registration call: engine slot +0x24 (name, id, description)");
        }
        {
            void** engineSlots=reinterpret_cast<void**>(base+0xa41f0);
            check(engineSlots[0x24/4]==base+0x99a0&&!memcmp(base+0x9a11,"\xc2\x0c\x00",3),"engine registerCursor(text) takes three arguments");
            check(!Menu::defineCursor("hide","cursor/x.tga",0,0)&&!Menu::defineCursor("Bad Name","cursor/x.tga",0,0)&&!Menu::defineCursor("ghost","../x.tga",0,0)
                &&!Menu::defineCursor("ghost","cursor/x.tga",-1,0)&&Menu::cursorDefs.empty(),"bad cursor definitions are refused");
            check(Menu::defineCursor("ghost","cursor/ghost.tga",3,4)&&Menu::defineCursor("ghost","cursor/other.tga",0,0)&&Menu::cursorDefs.size()==1
                &&Menu::cursorDefs[0].file=="cursor/ghost.tga"&&Menu::cursorDefs[0].x==3&&!Menu::knownCursor("ghost"),"a definition is kept once and is not usable before it is registered");
            int engineStub=0;Menu::gameEngine=&engineStub;Menu::cursorDefs[0].engine=&engineStub;
            const bool usable=Menu::knownCursor("ghost");
            Menu::levelStarted();
            check(usable&&!Menu::knownCursor("ghost")&&Menu::cursorDefs.size()==1,"a registered cursor is usable until its engine goes away");
            Menu::cursorDefs.clear();
        }
        check(!Menu::startLevel("")&&!Menu::startLevel("../x")&&!Menu::startLevel("level peep")&&!Menu::startLevel("level_peep")&&!Menu::quitGame(),
            "requests are refused without a running game");
        check(Menu::command("game_options",{}).flag&&Menu::pending.size()==1&&Menu::pending[0].kind==2,"options request is queued for the menu's update");
        Menu::pending.clear();
        {   // game.logicfps: both words of the logic clock, clamped like speed_inc / speed_dec
            std::vector<BYTE> image(0x114000,0);BYTE* const saved=Menu::exe;
            *reinterpret_cast<int*>(image.data()+0x113cc0)=12;*reinterpret_cast<int*>(image.data()+0x113cc4)=83;
            Menu::exe=image.data();
            const int rate=*reinterpret_cast<int*>(image.data()+0x113cc0),period=*reinterpret_cast<int*>(image.data()+0x113cc4);
            const auto asked=Menu::command("game_logicfps",{});
            check(rate==12&&period==83&&asked.type==Value::Number&&asked.number==12,"game.logicfps() reads the stock rate");
            Value want;want.type=Value::Number;want.number=24;
            const auto set=Menu::command("game_logicfps",{want});
            check(set.number==24&&*reinterpret_cast<int*>(image.data()+0x113cc0)==24&&*reinterpret_cast<int*>(image.data()+0x113cc4)==41,"game.logicfps(24) writes the rate and 1000/rate");
            want.number=500;
            const auto high=Menu::command("game_logicfps",{want});
            check(high.number==96&&*reinterpret_cast<int*>(image.data()+0x113cc4)==10,"the rate is clamped to 96");
            Menu::exe=nullptr;
            check(Menu::command("game_logicfps",{}).type!=Value::Number,"without the game there is no rate");
            Menu::exe=saved;
        }
    }
    // ---- sound engine calls (SFXEngine.dll next to GFXEngine.dll) ----
    {
        std::wstring sfxPath(argv[1]);sfxPath.resize(sfxPath.find_last_of(L"/\\")+1);sfxPath+=L"SFXEngine.dll";
        HMODULE sound=LoadLibraryExW(sfxPath.c_str(),nullptr,DONT_RESOLVE_DLL_REFERENCES);
        check(sound!=nullptr,"SFXEngine.dll maps");
        if(sound) {
            const BYTE* s=reinterpret_cast<const BYTE*>(sound);
            const BYTE* soundTable=s+0x14300;
            auto slotRva=[&](int k) { return *reinterpret_cast<const DWORD*>(soundTable+k*4)-static_cast<DWORD>(reinterpret_cast<uintptr_t>(s)); };   // relocated with the module
            auto bytes=[&](DWORD rva,std::initializer_list<BYTE> expected) { return !memcmp(s+rva,expected.begin(),expected.size()); };
            check(slotRva(8)==0x7740&&slotRva(9)==0x7700&&slotRva(11)==0x7760,"sound engine method table: find, load, play");
            check(bytes(0x7700,{0x56,0x8b,0xf1})&&bytes(0x7740,{0x56,0x8b,0xf1})&&bytes(0x7760,{0x56,0x8b,0xf1}),"sound engine methods start as read");
        }
        const BYTE* g=base;
        auto gfxBytes=[&](DWORD rva,std::initializer_list<BYTE> expected) { return !memcmp(g+rva,expected.begin(),expected.size()); };
        check(gfxBytes(0x9751,{0x8b,0x49,0x40})&&gfxBytes(0x2e43,{0xff,0x50,0x50})&&gfxBytes(0x2e57,{0xff,0x50,0x20})&&gfxBytes(0x2eb6,{0x68,0x00,0x00,0x80,0x3f})&&gfxBytes(0x2ec8,{0xff,0x50,0x24}),
            "stock button loads its sound: engine +0x50, find +0x20, load +0x24 with volume 1.0");
        check(gfxBytes(0x3856,{0x68,0x00,0x00,0x00,0x3f,0x68,0x00,0x00,0x80,0x3f})&&gfxBytes(0x3866,{0xff,0x50,0x2c}),"stock button plays its sound: +0x2c (id, 1.0, 0.5)");
    }
    // ---- object under the mouse ----
    {
        void** gameGui=reinterpret_cast<void**>(base+0xa3908);
        const BYTE prefix[]={0x64,0xa1,0,0,0,0,0x6a,0xff,0x68},returns8[]={0xc2,0x08,0x00},firstArgument[]={0x8b,0x7c,0x24,0x18};
        check(gameGui[7]==base+0xf550&&gameGui[2]==base+0xf010,"level GUI method table: update and hover slots");
        check(!memcmp(Menu::hooks[5].original,prefix,sizeof prefix)&&!memcmp(base+0xf5bf,returns8,3)&&!memcmp(base+0xf569,firstArgument,4),
            "hover function: prologue form, two arguments, object is the first");
        check(base[0xf550]==0xe9&&base+0xf550+5+*reinterpret_cast<int32_t*>(base+0xf551)==reinterpret_cast<BYTE*>(&Menu::hoverHook)
            &&Menu::hooks[5].original[13]==0xe9,"hover entry jumps to the callback and the trampoline keeps 13 bytes");
        check(engineTable[0x1c/4]==base+0x98a0&&engineTable[0x20/4]==base+0x97b0,"engine setCursor slots (text and string)");
        check(Menu::knownCursor("hide")&&Menu::knownCursor("usewith")&&!Menu::knownCursor("spooky")&&!Menu::knownCursor(""),"only the game's cursor names are accepted");
    }
    // ---- mod-only XML attributes ----
    {
        const auto x=MenuXml::scan(
            "<?xml version=\"1.0\"?><dialog><!-- <animation name=\"ghost\" time=\"5\"/> -->"
            "<animation name=\"plain\" offset=\"1/2\"><image gfx=\"a.tga\"/></animation>"
            "<animation name='spin' time=\"120\" type=\"pingpong\" play=\"false\"><image gfx=\"a.tga\"/><image gfx=\"b.tga\" time=\"400\"/></animation>"
            "<animation name=\"glow\" button=\"yes\" state=\"down\" type=\"oneshot\"/>"
            "<animation time=\"50\"><image gfx=\"a.tga\"/></animation>"
            "<animation name=\"bad\" type=\"wobble\" time=\"0\"/>"
            "<button name=\"yes\" offset=\"1/1\" draw=\"-30/45\"><image name=\"std\" gfx=\"x.tga\" time=\"9\"/></button>"
            "<button name=\"no\" draw=\"oops\"/></dialog>");
        check(x.animations.size()==2&&x.animations[0].name=="spin"&&x.animations[0].time==120&&x.animations[0].mode==MenuXml::PingPong
            &&x.animations[0].play==0&&x.animations[0].times.size()==2&&x.animations[0].times[0]==0&&x.animations[0].times[1]==400,"animation attributes and frame times are read");
        check(x.animations.size()==2&&x.animations[1].name=="glow"&&x.animations[1].button=="yes"&&x.animations[1].state==MenuXml::Down&&x.animations[1].mode==MenuXml::OneShot,"button binding is read");
        check(x.buttons.size()==1&&x.buttons[0].name=="yes"&&x.buttons[0].x==-30&&x.buttons[0].y==45,"button draw point is read");
        check(x.problems.size()==4,"bad values are reported, plain and commented tags ignored");
        {
            const auto f=MenuXml::scan(
                "<dialog><animation name=\"lamp\"><image gfx=\"a.tga\"/><image gfx=\"b.tga\" sfx=\"sfx/but2.wav\" offset=\"4/-2\" event=\"flash\"/>"
                "<image gfx=\"c.tga\" sfx=\"../x.wav\" offset=\"no\" event=\"bad name\"/></animation>"
                "<animation name=\"only\"><image gfx=\"a.tga\" event=\"go\"/></animation></dialog>");
            check(f.animations.size()==2&&f.animations[0].sounds.size()==3&&f.animations[0].sounds[1]=="sfx/but2.wav"&&f.animations[0].sounds[2].empty()
                &&f.animations[0].moved[1]==1&&f.animations[0].dx[1]==4&&f.animations[0].dy[1]==-2&&f.animations[0].moved[2]==0
                &&f.animations[0].events[1]=="flash"&&f.animations[0].events[2].empty(),"per-frame sfx, offset and event are read");
            check(f.problems.size()==3&&f.animations[1].name=="only"&&f.animations[1].events[0]=="go","bad frame flags are reported; frame flags alone make an animation controlled");
        }
        {
            const auto l=MenuXml::scanLoading("<loading><!-- c --><background image=\"gui/my_load.tga\"/>"
                "<progressbar offset=\"10/20\"><image back=\"gui/b.tga\" front=\"gui/f.tga\"/></progressbar></loading>");
            check(l.background=="gui/my_load.tga"&&l.barBack=="gui/b.tga"&&l.barFront=="gui/f.tga"&&l.placed&&l.x==10&&l.y==20&&l.problems.empty(),"loading.xml: background, bar images and position");
            const auto d=MenuXml::scanLoading("<loading><background image=\"../x.tga\"/><progressbar offset=\"a\"/></loading>");
            check(d.background.empty()&&!d.placed&&d.x==214&&d.y==473&&d.problems.size()==2,"loading.xml: bad values are reported and ignored");
        }
        {
            const auto c=CutsceneXml::scan("<cutscenes><!-- x --><cutscene name=\"intro1\" type=\"video\" file=\"level_peep/intro.mp4\" on=\"level.intro\" level=\"level_peep\" mode=\"live\" skippable=\"false\" once=\"true\"/>"
                "<cutscene name=\"dream\" type=\"scene\" on=\"menu.start\"/><cutscene name=\"titles\" type=\"frames\" file=\"cutscenes/titles\" fps=\"12\" sound=\"sfx/t.wav\" on=\"menu.credits\"/></cutscenes>");
            check(c.entries.size()==3&&c.problems.empty()&&c.entries[0].type==CutsceneXml::Video&&c.entries[0].live&&!c.entries[0].skippable&&c.entries[0].once&&c.entries[0].level=="level_peep"
                &&c.entries[1].type==CutsceneXml::Scene&&c.entries[1].file.empty()&&c.entries[1].skippable&&c.entries[2].fps==12&&c.entries[2].sound=="sfx/t.wav","cutscenes.xml: fields and defaults");
            const auto b=CutsceneXml::scan("<cutscene name=\"a\" file=\"../x.mp4\"/><cutscene file=\"a.mp4\"/><cutscene name=\"b\" type=\"gif\" file=\"a\"/><cutscene name=\"c\" file=\"c.mp4\" on=\"menu.\" level=\"a/b\" mode=\"x\" fps=\"0\"/>"
                "<cutscene name=\"c\" file=\"d.mp4\"/><cutscene name=\"d\" type=\"video\"/><cutscene name=\"m\" file=\"m.mp4\" on=\"menu.play_1\"/>");
            check(b.entries.size()==2&&b.entries[0].name=="c"&&b.entries[0].on.empty()&&b.entries[0].level.empty()&&b.entries[1].on=="menu.play_1"&&b.problems.size()==9,"cutscenes.xml: bad entries are reported and skipped");
            check(CutsceneXml::scan("<cutscene name=\"a\" file=").entries.empty(),"cutscenes.xml: broken XML does not crash");
        }
        check(MenuXml::scan("<animation name=\"a\" time=\"5").animations.empty()&&MenuXml::scan("<<<>>>< a=").problems.empty(),"broken XML does not crash the reader");
    }
    // ---- controlled animations and buttons, on the engine's own layouts ----
    {
        void** animStock=reinterpret_cast<void**>(base+0xa442c);
        void** buttonStock=reinterpret_cast<void**>(base+0xa4348);
        check(animStock[2]==base+0x16c0&&animStock[3]==base+0x1470&&animStock[10]==base+0x91d0&&animStock[11]==buttonStock[0],"animation method table: tick, draw, setVisible, 11 slots");
        check(buttonStock[2]==base+0x34c0&&buttonStock[3]==base+0x3300&&buttonStock[10]==base+0x3400,"button method table: tick and draw");
        check(Menu::animTable[2]==static_cast<void*>(&Menu::animTick)&&Menu::animTable[3]==static_cast<void*>(&Menu::animDraw)&&Menu::animTable[4]==animStock[4]&&Menu::buttonTable[2]==static_cast<void*>(&Menu::buttonTick)
            &&Menu::buttonTable[3]==static_cast<void*>(&Menu::buttonDraw)&&Menu::buttonTable[5]==buttonStock[5],"copies replace only tick and draw");
        const BYTE period[]={0xc7,0x46,0x3c,0x53,0,0,0};
        check(!memcmp(base+0x13c7,period,sizeof period),"animation constructor sets the 83 ms period at +0x3c");
        static std::vector<std::string> ended;
        Menu::animEnded=[](const std::string& page,const std::string& name) { ended.push_back(page+"/"+name); };
        void* frames[4]{};
        BYTE object[0x48]{};int dialog=0;
        auto reset=[&] { memset(object,0,sizeof object);Menu::at<void**>(object,0)=animStock;Menu::at<void*>(object,0x2c)=frames;
            Menu::at<void*>(object,0x30)=frames+4;Menu::at<int>(object,0x38)=-1;Menu::at<unsigned>(object,0x3c)=0x53;object[0x14]=1; };
        auto tick=[&](unsigned now) { Menu::slot<void(__thiscall*)(void*,unsigned,void*)>(object,8)(object,now,&dialog); };
        auto frame=[&] { return Menu::at<int>(object,0x38); };
        reset();
        Menu::at<void**>(object,0)=Menu::animTable;       // our table, but nobody controls it
        tick(1000);const int first=frame();tick(1050);const int same=frame();tick(1100);
        check(first==0&&same==0&&frame()==1,"uncontrolled animation runs the game's own tick");
        {
            const std::string utf8="<dialog><animation name=\"view\" type=\"oneshot\"><image gfx=\"x\" event=\"flash\"/></animation></dialog>";
            std::string utf16="\xff\xfe";
            for(char c:utf8) { utf16+=c; utf16+='\0'; }
            const auto one=MenuXml::scan(utf16);
            check(one.animations.size()==1&&one.animations.front().events.front()=="flash",
                "UTF-16LE dialogs preserve Lua frame flags");
            std::string resize="\xff\xfe";
            for(const char c:std::string{"<!-- Ignore > in comments --><resizedialog/>"}) { resize+=c; resize+='\0'; }
            check(Menu::rootTagIs(resize,"resizedialog"),"a BOM and a comment do not hide the resizedialog root");
        }
        reset();
        Menu::Anim* a=Menu::adoptAnim("mods",&dialog,object,"spin");
        check(a&&Menu::at<void**>(object,0)==Menu::animTable&&Menu::adoptAnim("mods",&dialog,object,"spin")==a&&Menu::anims.size()==1,"animation is adopted once");
        a->time=100;a->times={0,300};
        tick(1000);tick(1099);const int held=frame();tick(1100);const int second=frame();
        tick(1399);const int slow=frame();tick(1400);tick(1500);tick(1600);
        check(held==0&&second==1&&slow==1&&frame()==0,"own frame time, per-frame time and loop");
        reset();Menu::at<void**>(object,0)=Menu::animTable;a=Menu::findAnim(object);a->times.clear();a->mode=MenuXml::OneShot;
        for(unsigned t=0;t<10;++t)tick(1000+t*100);
        check(frame()==3&&!a->playing&&ended.size()==1&&ended[0]=="mods/spin","oneshot stops on the last frame and reports the end once");
        reset();Menu::at<void**>(object,0)=Menu::animTable;a->mode=MenuXml::PingPong;a->playing=true;a->direction=1;
        std::string path;
        for(unsigned t=0;t<9;++t) { tick(1000+t*100);path+=static_cast<char>('0'+frame()); }
        check(path=="012321012","pingpong walks there and back");
        a->playing=false;tick(5000);tick(6000);
        check(frame()==2,"stopped animation keeps its frame");
        Menu::at<void*>(object,0x30)=frames;tick(7000);
        check(frame()==2,"animation without frames is left alone");
        Menu::at<void*>(object,0x30)=frames+4;
        // A button drives the animation's visibility.
        BYTE button[0x5c]{};Menu::at<void**>(button,0)=buttonStock;
        check(Menu::adoptButton(button)&&Menu::at<void**>(button,0)==Menu::buttonTable&&!Menu::adoptButton(object),"only buttons are adopted as buttons");
        a->button=button;a->state=MenuXml::Hover;a->shown=false;object[0x14]=0;a->mode=MenuXml::Loop;
        Menu::syncBound(button,100);
        const bool idle=object[0x14]==0;
        button[0x3f]=1;Menu::syncBound(button,200);
        const bool hover=object[0x14]==1&&frame()==0&&a->playing&&Menu::at<unsigned>(object,0x40)==200;
        button[0x3c]=1;Menu::syncBound(button,300);
        check(idle&&hover&&object[0x14]==0,"bound animation shows only in its button state and restarts");
        Menu::setDraw(&dialog,button,5,6);Menu::setDraw(&dialog,button,7,8);
        check(Menu::draws.size()==1&&Menu::findDraw(button)->x==7&&Menu::findDraw(button)->y==8,"draw point is stored per button");
        // ---- per-frame flags: sound, event, offset ----
        {
            static std::string fired;
            Menu::soundPlay=[](void*,int id) { fired+="s"+std::to_string(id); };
            Menu::frameEvent=[](const std::string& page,const std::string& name,const std::string& event) { fired+="["+page+"/"+name+"/"+event+"]"; };
            a->button=nullptr;object[0x14]=1;
            reset();Menu::at<void**>(object,0)=Menu::animTable;a=Menu::findAnim(object);
            a->mode=MenuXml::PingPong;a->playing=true;a->direction=1;a->time=100;a->times.clear();a->entered=-1;
            a->sounds={7,-1,-1,9};a->events={"","","","top"};a->dx={0,0,5,0};a->dy={0,0,-3,0};a->moved={0,0,1,0};
            for(unsigned t=0;t<8;++t)tick(1000+t*100);        // frames 0 1 2 3 2 1 0 1
            check(fired=="s7s9[mods/spin/frame:top]s7","sound and event fire on entering a frame; each pingpong end once");
            fired.clear();a->playing=false;tick(3000);tick(4000);
            check(fired.empty(),"a stopped animation fires nothing");
            Menu::restart(*a,5000);tick(5000);
            check(fired=="s7","a restart enters frame 1 again");
            fired.clear();a->playing=true;tick(5100);tick(5100);
            check(fired.empty(),"the same frame does not fire twice");
            a->playing=true;
            Menu::selectFrame(*a,3);
            tick(8000);
            check(frame()==3&&fired=="s9[mods/spin/frame:top]",
                "a script-selected frame emits its sound/event before an expired prior delay can skip it");
            tick(8099);
            check(frame()==3,"explicit frame duration uses the current native tick");

            // The draw wrapper shifts only frames with an offset and puts the position back.
            Menu::animDrawOriginal=reinterpret_cast<Menu::AnimDraw>(&drawProbe);
            Menu::at<int>(object,8)=100;Menu::at<int>(object,0xc)=200;
            Menu::at<int>(object,0x38)=2;
            Menu::slot<void(__thiscall*)(void*,void*,void*)>(object,0xc)(object,nullptr,nullptr);
            const bool shifted=seenX==105&&seenY==197&&Menu::at<int>(object,8)==100&&Menu::at<int>(object,0xc)==200;
            Menu::at<int>(object,0x38)=1;
            Menu::slot<void(__thiscall*)(void*,void*,void*)>(object,0xc)(object,nullptr,nullptr);
            check(shifted&&seenX==100&&seenY==200,"frame offset shifts only that frame's drawing and the position is put back");
            Menu::animDrawOriginal=Menu::code<void(__thiscall*)(void*,void*,void*)>(0x1470);
            const BYTE drawReturn[]={0xc2,0x08,0x00},drawPosition[]={0x8b,0x41,0x0c};
            check(!memcmp(base+0x14f5,drawReturn,3)&&!memcmp(base+0x14b1,drawPosition,3),"animation draw takes two arguments and reads its position at +8/+0xc");
            fired.clear();
        }
        int other=0;Menu::dropControls(&other);
        const bool kept=Menu::anims.size()==1&&Menu::draws.size()==1;
        Menu::dropControls(&dialog);
        check(kept&&Menu::anims.empty()&&Menu::draws.empty(),"closing a page forgets its controls");
        check(Menu::command("menu_anim",{Value("mods"),Value("spin"),Value("time"),Value(5)}).flag==false
            &&Menu::command("menu_frame",{Value("mods"),Value("spin")}).type==Value::Nil
            &&Menu::command("menu_draw",{Value("mods"),Value("yes"),Value(1),Value(2)}).flag==false,"animation commands on an unknown page");
    }
    { // text and fonts: the engine code the commands call, and the font tree walk
        BYTE* g=Menu::gfx;
        void** textTable=reinterpret_cast<void**>(g+0xa5228);
        check(textTable[3]==g+0xc8e0&&textTable[6]==g+0xc960,"Text vtable: draw and getSize");
        static const BYTE textSetEnd[]={0x83,0xc4,0x20,0xc2,0x08,0x00},setFont[]={0x8b,0x4e,0x10},colorEnd[]={0x5e,0xc2,0x08,0x00};
        check(!memcmp(g+0xc8ca,textSetEnd,6)&&!memcmp(g+0xc811,setFont,3),"setText takes the element in ESI and pops two arguments");
        check(!memcmp(g+0x8972,colorEnd,4),"text colour is stdcall with two arguments");
        static const BYTE ret10[]={0xc2,0x10,0x00},ret8[]={0xc2,0x08,0x00};
        check(!memcmp(g+0xc7ac,ret10,3)&&!memcmp(g+0x2d3cd,ret8,3)&&g[0x31962]==0xc3&&g[0x3195b]==0x83,
            "Text constructor pops four arguments, layout pops two, the string helper is cdecl");
        static const BYTE buttonNil[]={0x8a,0x46,0x19},fontNil[]={0x8a,0x46,0x15},fontGetter[]={0x8b,0x49,0x3c};
        check(!memcmp(g+0x404a,buttonNil,3)&&!memcmp(g+0x42da,fontNil,3)&&!memcmp(g+0x9721,fontGetter,3),"map nil flags: button +0x19, font +0x15; FontMgr at engine +0x3c");
        void** fontTable=reinterpret_cast<void**>(g+0xa1f68);
        check(fontTable[2]==g+0x235b0&&fontTable[4]==g+0x23890,"FontMgr defineFont and getFont slots");
        // A fake FontMgr tree: header (nil) -> fontRoot "menu_normal" with left "fps".
        struct Str { void* vt; const wchar_t* b; const wchar_t* e; };
        static const wchar_t n1[]=L"menu_normal",n2[]=L"fps";
        Str s1{nullptr,n1,n1+11},s2{nullptr,n2,n2+3};
        BYTE header[0x20]{},fontRoot[0x20]{},left[0x20]{},spec1[8]{},spec2[8]{};
        int font1=1,font2=2;
        *reinterpret_cast<void**>(spec1+4)=&font1;*reinterpret_cast<void**>(spec2+4)=&font2;
        header[0x15]=1;
        auto node=[&](BYTE* n,Str* key,BYTE* spec,BYTE* l) { *reinterpret_cast<void**>(n)=l?static_cast<void*>(l):header;*reinterpret_cast<void**>(n+8)=header;
            *reinterpret_cast<void**>(n+0xc)=key;*reinterpret_cast<void**>(n+0x10)=spec; };
        node(fontRoot,&s1,spec1,left);node(left,&s2,spec2,nullptr);
        *reinterpret_cast<void**>(header+4)=fontRoot;
        BYTE manager[0x28]{};*reinterpret_cast<void**>(manager+8)=header;
        BYTE engine[0x40]{};*reinterpret_cast<void**>(engine+0x3c)=manager;
        check(Menu::findFont(engine,"menu_normal")==&font1&&Menu::findFont(engine,"FPS")==&font2&&!Menu::findFont(engine,"nosuch")&&!Menu::findFont(nullptr,"fps"),
            "fonts are found by walking the tree; unknown names give null instead of the engine's fatal error");
        check(Menu::fontNames(engine)=="fps\nmenu_normal\n","font names in order");
        check(Menu::alignOf("center",false)==2&&Menu::alignOf("right",false)==1&&Menu::alignOf("bottom",true)==1&&Menu::alignOf("top",true)==0&&Menu::alignOf("x",false)==-1,"alignment names");
        check(Menu::command("menu_text",{Value("nopage"),Value("t"),Value("hi")}).flag==false&&Menu::command("menu_text_get",{Value("nopage"),Value("t")}).type==Value::Nil,
            "text commands on an unknown page");
    }
    std::cout<<(bad?"FAIL ":"PASS ")<<total-bad<<"/"<<total<<"\n";
    return bad!=0;
}
