#pragma once
// In-game Lua console. The ` key (ё on a Russian layout) opens and closes it.
// The page is data\dialogs\console.xml: <editcontrol> elements named line1..lineN
// for the output and "input" for the typed line.
//
// Keys reach the game as window messages (no DirectInput; WoodyWASD reads the
// same key events), so while the console is open its window procedure keeps
// them from the game. Characters are fed to the input field through the field's
// own key handler (GFX 0x8e60, slot +0x10, onKey(event{type,key}, parent dialog),
// ret 8): type 2 = character (8 = backspace), type 0 = key (0x23 End, 0x24 Home,
// 0x25 left, 0x27 right, 0x2e Delete). Its text is a wchar_t buffer at +0x28 with
// room for +0x40 characters (255 from the constructor), caret at +0x3c.
// Typed lines run in the level tick when a level is running (so actor.* works),
// otherwise on the next interface frame.
#include <deque>
#include <mutex>

namespace Console {
static const char* pageName="_console";
static const char* pageFile="dialogs/console.xml";
static HWND window;
static WNDPROC previous;
static bool open,wantOpen,skipChar,opening;
static DWORD openAsked;
struct Key { int type; unsigned code; };       // type 0 key, 2 char, 9 enter, 10 older, 11 newer
static std::mutex inputGuard;
static std::vector<Key> input;
static std::mutex lineGuard;
static std::deque<std::wstring> lines;
static bool linesDirty=true;
static std::vector<std::wstring> history;
static size_t historyAt;
struct Command { std::string text; DWORD at; };
static std::vector<Command> commands;
static DWORD lastTick;
static bool echo=false;          // the script log shows in the console (console.echo(true))
static bool running;             // a console line is running: its output always shows
static unsigned wrapChars;       // 0 = from the field width

static void print(const std::string& text) {
    if(!echo&&!running)return;
    std::wstring wide=ScriptEngine::wide(text);
    std::lock_guard<std::mutex> lock(lineGuard);
    size_t from=0;
    for(;;) {
        size_t end=wide.find(L'\n',from);
        std::wstring part=wide.substr(from,end==std::wstring::npos?std::wstring::npos:end-from);
        for(auto& c:part)if(c==L'\r'||c==L'\t')c=L' ';
        if(part.size()>1000)part.resize(1000);
        lines.push_back(part);
        if(end==std::wstring::npos)break;
        from=end+1;
    }
    while(lines.size()>100)lines.pop_front();
    linesDirty=true;
}
static void push(int type,unsigned code) { std::lock_guard<std::mutex> lock(inputGuard); if(input.size()<256)input.push_back({type,code}); }

// ---- input for scripts ----------------------------------------------------------
// The game reads keys and the mouse from window messages inside DispatchMessage on
// the game thread (WndProc 0x412cb0 -> App -> state), between frames. Scripts see
// the same messages here, before the game does: they are queued and delivered on
// the next level tick (or interface frame), where actor.* works. A script can
// "capture" keys or mouse buttons: then the game never gets them (a button's
// down and its matching up, since the game acts on the release).
struct InputEvent { int type; int code; int x,y; };   // 1 key_down 2 key_up 4 move 5 mouse_down 6 mouse_up 7 wheel
static std::mutex eventGuard;
static std::vector<InputEvent> events;
static bool keyHeld[256];
static bool keyCaptured[256];
static bool buttonCaptured[4],buttonSwallowed[4];
// Cutscenes lease only their own capture. Ending one must not release a
// pre-existing user-script capture of the same input.
static bool sceneMouse,sceneEscape,sceneEscapeSwallowed;
static bool swallowChar;
static int mouseX,mouseY;
static const char* keyName(unsigned vk) {
    static char one[2];
    if((vk>='A'&&vk<='Z')||(vk>='0'&&vk<='9')) { one[0]=static_cast<char>(vk>='A'?vk+32:vk);one[1]=0;return one; }
    static char f[4];
    if(vk>=VK_F1&&vk<=VK_F12) { sprintf_s(f,"f%u",vk-VK_F1+1);return f; }
    switch(vk) {
    case VK_SPACE:return "space"; case VK_RETURN:return "enter"; case VK_ESCAPE:return "escape"; case VK_TAB:return "tab";
    case VK_BACK:return "backspace"; case VK_SHIFT:return "shift"; case VK_CONTROL:return "ctrl"; case VK_MENU:return "alt";
    case VK_LEFT:return "left"; case VK_RIGHT:return "right"; case VK_UP:return "up"; case VK_DOWN:return "down";
    case VK_INSERT:return "insert"; case VK_DELETE:return "delete"; case VK_HOME:return "home"; case VK_END:return "end";
    case VK_PRIOR:return "pageup"; case VK_NEXT:return "pagedown";
    }
    return nullptr;
}
static int keyCode(const std::string& name) {
    for(unsigned vk=1;vk<256;++vk) { const char* n=keyName(vk); if(n&&name==n)return static_cast<int>(vk); }
    return 0;
}
static void queueEvent(int type,int code,int x,int y) {
    std::lock_guard<std::mutex> lock(eventGuard);
    if(type==4&&!events.empty()&&events.back().type==4) { events.back().x=x;events.back().y=y;return; }   // moves merge
    if(events.size()<512)events.push_back({type,code,x,y});
}
static void releaseHeld() {
    for(unsigned vk=0;vk<256;++vk)if(keyHeld[vk]) { keyHeld[vk]=false;if(keyName(vk))queueEvent(2,static_cast<int>(vk),0,0); }
    for(auto& b:buttonSwallowed)b=false;
    sceneEscapeSwallowed=false;
}
// true = the game must not see this message.
static bool observe(UINT message,WPARAM w,LPARAM l) {
    int x=static_cast<short>(LOWORD(l)),y=static_cast<short>(HIWORD(l));
    if(window&&(message>=WM_MOUSEFIRST&&message<=WM_MOUSELAST)&&message!=WM_MOUSEWHEEL) {    // game coordinates (800x512) even in a stretched window
        RECT client{};
        if(GetClientRect(window,&client)&&client.right>0&&client.bottom>0&&(client.right!=800||client.bottom!=512)) { x=x*800/client.right;y=y*512/client.bottom; }
    }
    switch(message) {
    case WM_KEYDOWN: case WM_SYSKEYDOWN: {
        const unsigned vk=static_cast<unsigned>(w)&0xff;
        if(!keyHeld[vk]) {
            if(keyName(vk))queueEvent(1,static_cast<int>(vk),0,0);
            if(vk==VK_ESCAPE)sceneEscapeSwallowed=sceneEscape;
        }
        keyHeld[vk]=true;
        swallowChar=keyCaptured[vk]||(vk==VK_ESCAPE&&sceneEscapeSwallowed);
        return swallowChar;
    }
    case WM_KEYUP: case WM_SYSKEYUP: {
        const unsigned vk=static_cast<unsigned>(w)&0xff;
        if(keyHeld[vk]&&keyName(vk))queueEvent(2,static_cast<int>(vk),0,0);
        keyHeld[vk]=false;
        const bool swallow=keyCaptured[vk]||(vk==VK_ESCAPE&&sceneEscapeSwallowed);
        if(vk==VK_ESCAPE)sceneEscapeSwallowed=false;
        return swallow;
    }
    case WM_CHAR: if(swallowChar) { swallowChar=false;return true; } return false;
    case WM_MOUSEMOVE: mouseX=x;mouseY=y;queueEvent(4,0,x,y);return false;
    case WM_LBUTTONDOWN: case WM_RBUTTONDOWN: case WM_MBUTTONDOWN: {
        const int b=message==WM_LBUTTONDOWN?1:message==WM_RBUTTONDOWN?2:3;
        mouseX=x;mouseY=y;queueEvent(5,b,x,y);
        buttonSwallowed[b]=buttonCaptured[b]||(sceneMouse&&b<=2);
        return buttonSwallowed[b];
    }
    case WM_LBUTTONUP: case WM_RBUTTONUP: case WM_MBUTTONUP: {
        const int b=message==WM_LBUTTONUP?1:message==WM_RBUTTONUP?2:3;
        mouseX=x;mouseY=y;queueEvent(6,b,x,y);
        const bool swallow=buttonSwallowed[b];buttonSwallowed[b]=false;
        return swallow;
    }
    case WM_MOUSEWHEEL: queueEvent(7,GET_WHEEL_DELTA_WPARAM(w)/WHEEL_DELTA,mouseX,mouseY);return false;
    case WM_KILLFOCUS: case WM_ACTIVATEAPP: if(message==WM_KILLFOCUS||!w)releaseHeld();return false;
    }
    return false;
}
// Runs queued input as script events (level tick or interface frame).
static void deliverInput() {
    std::vector<InputEvent> work;
    { std::lock_guard<std::mutex> lock(eventGuard);work.swap(events); }
    using ScriptCore::Value;
    static const char* buttons[4]={"","left","right","middle"};
    for(const auto& e:work) {
        try {
            switch(e.type) {
            case 1: ScriptEngine::engine.emit("key_down",{Value(std::string(keyName(static_cast<unsigned>(e.code))))});break;
            case 2: ScriptEngine::engine.emit("key_up",{Value(std::string(keyName(static_cast<unsigned>(e.code))))});break;
            case 4: ScriptEngine::engine.emit("mouse_move",{Value(e.x),Value(e.y)});break;
            case 5: ScriptEngine::engine.emit("mouse_down",{Value(std::string(buttons[e.code])),Value(e.x),Value(e.y)});break;
            case 6: ScriptEngine::engine.emit("mouse_up",{Value(std::string(buttons[e.code])),Value(e.x),Value(e.y)});break;
            case 7: ScriptEngine::engine.emit("wheel",{Value(e.code),Value(e.x),Value(e.y)});break;
            }
        } catch(const std::bad_alloc&) {}
    }
}
static ScriptCore::Value inputCommand(const std::string& name,const std::vector<ScriptCore::Value>& args) {
    using ScriptCore::Value;
    auto text=[&](size_t i) { return i<args.size()&&args[i].type==Value::Text?args[i].text:std::string(); };
    if(name=="input_scene_capture") {
        sceneMouse=args.size()>0&&args[0].type==Value::Bool&&args[0].flag;
        sceneEscape=args.size()>1&&args[1].type==Value::Bool&&args[1].flag;
        return Value(true);
    }
    if(name=="input_capture") {                           // "a,d,left_button" , on
        const bool on=args.size()>1&&args[1].type==Value::Bool&&args[1].flag;
        const std::string list=text(0);
        size_t at=0;bool ok=true;
        while(at<=list.size()) {
            size_t end=list.find(',',at);if(end==std::string::npos)end=list.size();
            const std::string item=list.substr(at,end-at);
            if(item=="mouse_left")buttonCaptured[1]=on;
            else if(item=="mouse_right")buttonCaptured[2]=on;
            else if(item=="mouse_middle")buttonCaptured[3]=on;
            else if(const int vk=keyCode(item)) { if(vk!=VK_OEM_3)keyCaptured[vk]=on; }
            else ok=false;
            at=end+1;
        }
        return Value(ok);
    }
    if(name=="input_held") { const int vk=keyCode(text(0)); return Value(vk!=0&&keyHeld[vk]); }
    if(name=="input_warp") {                              // put the mouse pointer at game x, y (the 800x512 view)
        if(!window||args.size()<3||args[1].type!=Value::Number||args[2].type!=Value::Number)return Value(false);
        RECT client{};
        if(!GetClientRect(window,&client)||client.right<=0||client.bottom<=0)return Value(false);
        const double sx=client.right/800.0,sy=client.bottom/512.0;       // the window may be stretched
        POINT point{static_cast<LONG>(args[1].number*sx+0.5),static_cast<LONG>(args[2].number*sy+0.5)};
        if(point.x<0||point.y<0||point.x>=client.right||point.y>=client.bottom)return Value(false);
        mouseX=static_cast<int>(args[1].number);mouseY=static_cast<int>(args[2].number);
        if(!ClientToScreen(window,&point))return Value(false);
        const BOOL ok=SetCursorPos(point.x,point.y);
        POINT now{};GetCursorPos(&now);
        static int reported;
        if(reported<6) {
            ++reported;
            char line[200];
            sprintf_s(line,"input.warp: client %ldx%ld, asked %.0f,%.0f -> screen %ld,%ld, SetCursorPos %d, pointer now %ld,%ld.",client.right,client.bottom,args[1].number,args[2].number,point.x,point.y,ok?1:0,now.x,now.y);
            ScriptEngine::log(line);
        }
        return Value(ok!=FALSE);
    }
    if(name=="input_mouse_x")return Value(mouseX);
    if(name=="input_mouse_y")return Value(mouseY);
    if(name=="input_release") { for(auto& c:keyCaptured)c=false; for(auto& b:buttonCaptured)b=false; return Value(true); }
    return Value(false);
}

static LRESULT CALLBACK proc(HWND hwnd,UINT message,WPARAM w,LPARAM l) {
    if(message==WM_KEYDOWN&&w==VK_OEM_3&&!(GetKeyState(VK_CONTROL)&0x8000)&&!(GetKeyState(VK_MENU)&0x8000)) {
        wantOpen=!wantOpen;skipChar=true;
        if(wantOpen)releaseHeld();                        // keys held when the console opens are let go for scripts
        return 0;
    }
    if(message==WM_CHAR&&skipChar) { skipChar=false;return 0; }
    if(open||wantOpen) {
        switch(message) {
        case WM_KEYDOWN: {
            const bool ctrl=(GetKeyState(VK_CONTROL)&0x8000)!=0;
            if(w==VK_ESCAPE)wantOpen=false;
            else if(w==VK_RETURN)push(9,0);
            else if(w==VK_UP)push(10,0);
            else if(w==VK_DOWN)push(11,0);
            else if(w==VK_TAB)push(12,0);
            else if(w==VK_PRIOR)push(13,0);                  // scroll the output up
            else if(w==VK_NEXT)push(14,0);                   // and down
            else if(w==VK_BACK&&ctrl)push(15,0);             // delete the word before the caret
            else if(w=='L'&&ctrl)push(16,0);                 // clear the output
            else if(w==VK_LEFT&&ctrl)push(17,0);             // word left / right
            else if(w==VK_RIGHT&&ctrl)push(18,0);
            else if(w==VK_LEFT||w==VK_RIGHT||w==VK_HOME||w==VK_END||w==VK_DELETE)push(0,static_cast<unsigned>(w));
            return 0;
        }
        case WM_KEYUP: case WM_DEADCHAR:
            return 0;
        case WM_CHAR:
            if(w==8||(w>=0x20&&w!=0x7f))push(2,static_cast<unsigned>(w));
            return 0;
        }
    }
    if(observe(message,w,l))return 0;
    return CallWindowProcW(previous,hwnd,message,w,l);
}
static void loadHistory();
static BOOL CALLBACK pickWindow(HWND hwnd,LPARAM out) {
    if(IsWindowVisible(hwnd)&&!GetWindow(hwnd,GW_OWNER)) { *reinterpret_cast<HWND*>(out)=hwnd;return FALSE; }
    return TRUE;
}
static void attach() {
    if(window&&IsWindow(window))return;
    HWND found=nullptr;
    EnumThreadWindows(GetCurrentThreadId(),&pickWindow,reinterpret_cast<LPARAM>(&found));
    if(!found)return;
    window=found;
    previous=reinterpret_cast<WNDPROC>(SetWindowLongPtrW(window,GWLP_WNDPROC,reinterpret_cast<LONG_PTR>(&proc)));
    if(!previous) { window=nullptr;return; }
    loadHistory();
    ScriptEngine::log("Console: ` (ё) opens the Lua console; page dialogs/console.xml.");
}
static bool editField(void* element) { return element&&Menu::at<void*>(element,0)==Menu::gfx+0xa4458; }
static void key(void* element,void* dialog,int type,unsigned code) {
    int event[2]={type,static_cast<int>(code)};
    Menu::slot<void(__thiscall*)(void*,int*,void*)>(element,0x10)(element,event,dialog);
}
// Replaces the field's text and redraws it (End: caret to the end, the field rebuilds its picture).
static void setText(void* element,void* dialog,const std::wstring& text) {
    wchar_t* buffer=Menu::at<wchar_t*>(element,0x28);
    const unsigned room=Menu::at<unsigned>(element,0x40);
    if(!buffer||!room||room>4096)return;
    const size_t n=text.size()<room?text.size():room;
    wmemcpy(buffer,text.data(),n);buffer[n]=0;
    Menu::at<unsigned>(element,0x3c)=static_cast<unsigned>(n);
    key(element,dialog,0,0x23);
}
static std::wstring getText(void* element) {
    const wchar_t* buffer=Menu::at<wchar_t*>(element,0x28);
    const unsigned room=Menu::at<unsigned>(element,0x40);
    if(!buffer||!room||room>4096)return {};
    size_t n=0;while(n<room&&buffer[n])++n;
    return std::wstring(buffer,n);
}
static void run(const std::string& line) {
    running=true;
    try { ScriptEngine::engine.console(line); } catch(const std::bad_alloc&) {}
    running=false;
}
static void add(const std::string& text) { const bool saved=running;running=true;print(text);running=saved; }
static ScriptCore::Value command(const std::string& name,const std::vector<ScriptCore::Value>& args) {
    using ScriptCore::Value;
    if(name=="console_echo") { echo=!args.empty()&&args[0].type==Value::Bool&&args[0].flag; return Value(true); }
    if(name=="console_clear") { std::lock_guard<std::mutex> lock(lineGuard);lines.clear();linesDirty=true;return Value(true); }
    if(name=="console_edit_get"||name=="console_edit_set") {      // <editcontrol>: text of an input field of a page
        Menu::Page* page=args.size()>1&&args[0].type==Value::Text?Menu::findPage(args[0].text):nullptr;
        void* field=page&&args[1].type==Value::Text?Menu::findElement(page->dialog,args[1].text):nullptr;
        if(!editField(field))return name=="console_edit_get"?Value():Value(false);
        if(name=="console_edit_get")return Value(ScriptEngine::utf8(getText(field)));
        if(args.size()<3||args[2].type!=Value::Text)return Value(false);
        setText(field,page->dialog,ScriptEngine::wide(args[2].text));return Value(true);
    }
    if(name=="console_width"&&!args.empty()&&args[0].type==Value::Number) { wrapChars=static_cast<unsigned>(args[0].number);linesDirty=true;return Value(true); }
    return Value(false);
}
// The field draws a frame unless +0x49 is 0 (the constructor sets it through 0x9100).
static void plain(void* element) { Menu::at<BYTE>(element,0x49)=0; }
// The caret blinks: draw (0x8a10) flips +0x48 when 500 ms have passed since +0x44
// and draws it while +0x48 is set. Output rows keep it off on every frame.
static void noCaret(void* element) { Menu::at<BYTE>(element,0x48)=0;Menu::at<DWORD>(element,0x44)=GetTickCount(); }
static void* rowsDialog;
static std::wstring inputText;   // the typed line; the field only shows it
static size_t caret;
static bool caretShown;
static void* inputField;
static std::vector<void*> rowCache;
static size_t scroll;            // output lines scrolled back (PageUp / PageDown)
// Typed lines survive a restart of the game: one per line, UTF-8, in the mod's profile folder.
static std::wstring historyFile() {
    const auto folder=ModStorage::instance(L"scripts");
    return folder.empty()?L"":folder+L"\\console_history.txt";
}
static void saveHistory() {
    const auto path=historyFile();
    if(path.empty())return;
    std::string out;
    for(const auto& h:history) { out+=ScriptEngine::utf8(h);out+="\n"; }
    HANDLE f=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(f==INVALID_HANDLE_VALUE)return;
    DWORD written=0;WriteFile(f,out.data(),static_cast<DWORD>(out.size()),&written,nullptr);CloseHandle(f);
}
static void loadHistory() {
    static bool loaded;
    if(loaded)return;
    loaded=true;
    const auto path=historyFile();
    if(path.empty())return;
    HANDLE f=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr);
    if(f==INVALID_HANDLE_VALUE)return;
    LARGE_INTEGER size{};
    if(GetFileSizeEx(f,&size)&&size.QuadPart>0&&size.QuadPart<256*1024) {
        std::string text(static_cast<size_t>(size.QuadPart),'\0');DWORD got=0;
        if(ReadFile(f,text.data(),static_cast<DWORD>(text.size()),&got,nullptr)) {
            text.resize(got);
            size_t at=0;
            while(at<text.size()) {
                size_t end=text.find('\n',at);if(end==std::string::npos)end=text.size();
                std::string line=text.substr(at,end-at);if(!line.empty()&&line.back()=='\r')line.pop_back();
                if(!line.empty()&&line.size()<=250)history.push_back(ScriptEngine::wide(line));
                at=end+1;
            }
            while(history.size()>200)history.erase(history.begin());
            historyAt=history.size();
        }
    }
    CloseHandle(f);
}
static DWORD gameSince;          // when a dialog of the game came up above the console
static void screenChanged();
// Level tick: typed lines run here while a level is running.
static void levelTick() {
    lastTick=GetTickCount();
    deliverInput();
    if(commands.empty())return;
    auto work=std::move(commands);commands.clear();
    for(const auto& c:work)run(c.text);
}
// Every interface frame (menus and the level screen).
static void frame() {
    attach();
    if(wantOpen!=open) {
        if(wantOpen) {
            if(!opening) {
                Menu::Operation op;op.kind=1;op.name=pageName;op.path=pageFile;Menu::pending.push_back(op);
                opening=true;openAsked=GetTickCount();
                return;                                   // flushed on the next update
            }
            if(Menu::findPage(pageName)) { open=true;opening=false;linesDirty=true; }
            else if(GetTickCount()-openAsked>1000) {
                opening=false;wantOpen=false;
                ScriptEngine::log("Console: cannot open dialogs/console.xml (put it in gamedata.bnd or modloader.bnd).");
            }
        } else {
            open=false;opening=false;
            if(Menu::findPage(pageName)) { Menu::Operation op;op.kind=0;op.name=pageName;Menu::pending.push_back(op); }
            std::lock_guard<std::mutex> lock(inputGuard);input.clear();
        }
    }
    // Lines waiting for a level tick that does not come (menu, pause) run here.
    const DWORD now=GetTickCount();
    if(now-lastTick>300)deliverInput();
    for(size_t i=0;i<commands.size();)
        if(now-lastTick>300||now-commands[i].at>300) { auto c=commands[i];commands.erase(commands.begin()+i);run(c.text); } else ++i;
    if(!open)return;
    Menu::Page* page=Menu::findPage(pageName);
    if(!page) {                                       // the game took the screen down: the console stays closed
        open=false;opening=false;wantOpen=false;return;
    }
    // The game put up its own window (a question box, a dialog) over the console:
    // close it so they do not overlap and keys reach the game's window; ` opens it again.
    // A dialog must stay a moment, so short pop-ups do not close the console.
    const int above=Menu::gameOnTop(page->engine,page->dialog);
    if(above==1&&!gameSince)gameSince=now;
    if(!above)gameSince=0;
    if(above==2||(above==1&&now-gameSince>=400)) { gameSince=0;screenChanged();return; }
    void* field=Menu::findElement(page->dialog,"input");
    if(editField(field))plain(field);
    if(rowsDialog!=page->dialog) {
        rowsDialog=page->dialog;rowCache.clear();
        for(int i=1;i<=40;++i) { void* row=Menu::findElement(page->dialog,"line"+std::to_string(i)); if(!editField(row))break; rowCache.push_back(row); }
    }
    for(void* row:rowCache)noCaret(row);
    std::vector<Key> keys;
    { std::lock_guard<std::mutex> lock(inputGuard);keys.swap(input); }
    // The console edits the line itself and draws the caret as a "|" inside the
    // text, so it always stands where the next character goes (the field's own
    // caret is measured with other widths than the text is drawn and drifts).
    if(editField(field)) {
        bool changed=false;
        for(const auto& k:keys) {
            if(k.type==2) {
                if(k.code==8) { if(caret>0) { inputText.erase(caret-1,1);--caret; } }
                else if(inputText.size()<250) { inputText.insert(caret,1,static_cast<wchar_t>(k.code));++caret; }
            } else if(k.type==0) {
                if(k.code==VK_LEFT&&caret>0)--caret;
                else if(k.code==VK_RIGHT&&caret<inputText.size())++caret;
                else if(k.code==VK_HOME)caret=0;
                else if(k.code==VK_END)caret=inputText.size();
                else if(k.code==VK_DELETE&&caret<inputText.size())inputText.erase(caret,1);
            } else if(k.type==9) {
                const std::wstring text=inputText;
                inputText.clear();caret=0;
                if(!text.empty()) {
                    if(history.empty()||history.back()!=text)history.push_back(text);
                    if(history.size()>200)history.erase(history.begin());
                    historyAt=history.size();
                    saveHistory();
                    scroll=0;                                 // show the newest output
                    const std::string line=ScriptEngine::utf8(text);
                    add("> "+line);
                    commands.push_back({line,GetTickCount()});
                    if(GetTickCount()-lastTick>300) { auto work=std::move(commands);commands.clear();for(const auto& c:work)run(c.text); }
                }
            } else if(k.type==12) {
                ScriptCore::Value answer;
                try { answer=ScriptEngine::engine.complete(ScriptEngine::utf8(inputText.substr(0,caret))); } catch(const std::bad_alloc&) {}
                if(answer.type==ScriptCore::Value::Text) {
                    const size_t cut=answer.text.find('\n');
                    const std::wstring head=ScriptEngine::wide(answer.text.substr(0,cut));
                    inputText=head+inputText.substr(caret);caret=head.size();
                    if(inputText.size()>250)inputText.resize(250);
                    if(caret>inputText.size())caret=inputText.size();
                    if(cut!=std::string::npos&&cut+1<answer.text.size())add(answer.text.substr(cut+1));
                }
            } else if(k.type==13||k.type==14) {
                const size_t step=rowCache.size()>1?rowCache.size()-1:1;
                if(k.type==13)scroll+=step; else scroll=scroll>step?scroll-step:0;
                { std::lock_guard<std::mutex> lock(lineGuard);linesDirty=true; }
                continue;                                     // the input line is unchanged
            } else if(k.type==15) {
                size_t from=caret;
                while(from>0&&inputText[from-1]==L' ')--from;
                while(from>0&&inputText[from-1]!=L' '&&inputText[from-1]!=L'('&&inputText[from-1]!=L'.'&&inputText[from-1]!=L',')--from;
                if(from==caret&&from>0)--from;
                inputText.erase(from,caret-from);caret=from;
            } else if(k.type==16) {
                { std::lock_guard<std::mutex> lock(lineGuard);lines.clear();linesDirty=true; }
                scroll=0;
                continue;
            } else if(k.type==17||k.type==18) {
                auto word=[](wchar_t c) { return iswalnum(c)||c==L'_'; };
                if(k.type==17) { while(caret>0&&!word(inputText[caret-1]))--caret; while(caret>0&&word(inputText[caret-1]))--caret; }
                else { while(caret<inputText.size()&&!word(inputText[caret]))++caret; while(caret<inputText.size()&&word(inputText[caret]))++caret; }
            } else if(!history.empty()) {
                if(k.type==10&&historyAt>0)--historyAt;
                else if(k.type==11&&historyAt<history.size())++historyAt;
                inputText=historyAt<history.size()?history[historyAt]:L"";caret=inputText.size();
            }
            changed=true;
        }
        const bool blink=(GetTickCount()/500)%2==0;
        noCaret(field);
        if(changed||blink!=caretShown||field!=inputField) {
            caretShown=blink;inputField=field;
            if(changed)caretShown=true;                       // the caret shows right after typing
            // Long lines scroll so the caret stays in view.
            const int pixels=Menu::at<int>(field,0x2c);
            const size_t room=pixels>21?static_cast<size_t>(pixels/7)-1:40;
            size_t from=caret+1>room?caret+1-room:0;
            std::wstring view=inputText;
            view.insert(caret,1,caretShown?L'|':L' ');
            setText(field,page->dialog,view.substr(from,room+1));
        }
    }    bool dirty;
    { std::lock_guard<std::mutex> lock(lineGuard);dirty=linesDirty;linesDirty=false; }
    if(!dirty)return;
    std::vector<void*> rows;
    for(int i=1;i<=40;++i) {
        void* row=Menu::findElement(page->dialog,"line"+std::to_string(i));
        if(!editField(row))break;
        rows.push_back(row);
    }
    if(rows.empty())return;
    for(void* row:rows)plain(row);
    // Long lines wrap at the field width (7 pixels a character suits the monospace "fps" font).
    size_t width=wrapChars;
    if(!width) { const int pixels=Menu::at<int>(rows[0],0x2c); width=pixels>14?static_cast<size_t>(pixels/7):60; }
    std::vector<std::wstring> wrapped;
    { std::lock_guard<std::mutex> lock(lineGuard);
      const size_t want=rows.size()+scroll;
      for(size_t i=lines.size();i--&&wrapped.size()<want;) {
          const std::wstring& line=lines[i];
          std::vector<std::wstring> pieces;
          for(size_t at=0;at<line.size()||at==0;at+=width) { pieces.push_back(line.substr(at,width)); if(line.empty())break; }
          for(size_t p=pieces.size();p--&&wrapped.size()<want;)wrapped.push_back(pieces[p]);
      } }
    // PageUp went back past the oldest line: stop at a full page of the oldest ones.
    if(scroll>0) {
        const size_t most=wrapped.size()>rows.size()?wrapped.size()-rows.size():0;
        if(scroll>most)scroll=most;
        wrapped.erase(wrapped.begin(),wrapped.begin()+static_cast<std::ptrdiff_t>(scroll));
        if(wrapped.size()>rows.size())wrapped.resize(rows.size());
    }
    std::vector<std::wstring> shown(rows.size());
    for(size_t i=0;i<wrapped.size();++i)shown[rows.size()-1-i]=wrapped[i];
    for(size_t i=0;i<rows.size();++i)setText(rows[i],page->dialog,shown[i]);
}
// A menu screen is being built (main menu, pause menu): close the console so it
// does not stay behind on the screen underneath; ` opens it again on top.
static void screenChanged() {
    if(!open&&!wantOpen)return;
    wantOpen=false;open=false;opening=false;
    if(Menu::findPage(pageName)) { Menu::Operation op;op.kind=0;op.name=pageName;Menu::pending.push_back(op); }
}
static void install() { ScriptEngine::logSink=&print; Menu::frameHook=&frame; Menu::stateHook=&screenChanged; }
}
