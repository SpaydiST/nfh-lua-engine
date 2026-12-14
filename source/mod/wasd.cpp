#define UNICODE
#define NOMINMAX
#include <windows.h>
#include <cstdio>
#include <cstdint>
#include <cstdarg>
#include <string>
#include <algorithm>
#include <climits>
#include <vector>
#include "ModLog.h"
#ifdef WASD_IMPORT_PLUGIN
#include "host_guard.h"
#include "room_neighbors.h"
#else
#include "rooms.h"
#endif

// Addresses belong to the installer-verified native engine profile only.
static HMODULE module;
// Per-build addresses (Build 84 mapped by instruction matching; see tools84).
struct Profile{uintptr_t key,update,slotKey,slotUpdate,message,copyRef,levelRoom,string,gfxRoom,gfxActor;};
static const Profile profile78={0x407500,0x407d20,0x4efb88,0x4efb90,0x4088b0,0x4615d0,0x4331b0,0x412db0,0x2b650,0x2b4e0};
static const Profile profile84={0x408340,0x408c50,0x4e79b0,0x4e79b8,0x4097e0,0x45f670,0x448d70,0x413f70,0x2baf0,0x2b980};
static const Profile* P=&profile78;
#ifndef WASD_IMPORT_PLUGIN
struct RoomEdge { std::wstring level,from,to; };
static std::vector<RoomEdge> roomEdges;
static bool loadRooms(const std::wstring& root){
    if(GetFileAttributesW((root+L"\\game.ini").c_str())==INVALID_FILE_ATTRIBUTES){
        for(const auto& e:edges)roomEdges.push_back({e.level,e.from,e.to});return true;
    }
    HANDLE f=CreateFileW((root+L"\\rooms.tsv").c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr);
    if(f==INVALID_HANDLE_VALUE)return false;
    DWORD size=GetFileSize(f,nullptr),read=0;
    if(size<2||size>1024*1024||size%2){CloseHandle(f);return false;}
    std::wstring content(size/2,L'\0');bool ok=ReadFile(f,content.data(),size,&read,nullptr)&&read==size;CloseHandle(f);
    if(!ok||content[0]!=0xfeff||content.find(L'\0')!=std::wstring::npos)return false;
    size_t start=1;
    while(start<content.size()){
        size_t end=content.find(L'\n',start);if(end==std::wstring::npos)end=content.size();
        auto line=content.substr(start,end-start);start=end+1;if(!line.empty()&&line.back()==L'\r')line.pop_back();
        if(line.empty()||(line[0]==L'#'&&line.find(L'\t')==std::wstring::npos))continue;
        size_t a=line.find(L'\t'),b=a==std::wstring::npos?a:line.find(L'\t',a+1);
        if(a==std::wstring::npos||b==std::wstring::npos||line.find(L'\t',b+1)!=std::wstring::npos)return false;
        RoomEdge edge{line.substr(0,a),line.substr(a+1,b-a-1),line.substr(b+1)};
        for(const auto* s:{&edge.level,&edge.from,&edge.to})if(s->empty()||s->size()>128||s->find(L'\r')!=std::wstring::npos)return false;
        roomEdges.push_back(std::move(edge));if(roomEdges.size()>20000)return false;
    }return true;
}
#endif
static void log(const char* format,...){
    if(!ModLog::enabled())return;
    char buffer[2048];va_list args;va_start(args,format);int n=vsnprintf(buffer,sizeof buffer,format,args);va_end(args);
    if(n>0)ModLog::write("WoodyWASD",buffer);
}
template<class T>static T& at(void* object,size_t offset){return *reinterpret_cast<T*>(static_cast<char*>(object)+offset);}
template<class T>static T method(void* object,size_t offset){return at<T>(*reinterpret_cast<void**>(object),offset);}
static void release(void* p){if(p)method<void(__thiscall*)(void*)>(p,4)(p);}
static std::wstring text(void* p){
    if(!p)return {};
    auto begin=at<const wchar_t*>(p,4),end=at<const wchar_t*>(p,8);
    if(end<begin||end-begin>256)return {};
    return {begin,end}; // Engine strings use begin/end; NUL is not guaranteed.
}
#ifndef WASD_IMPORT_PLUGIN
static void* string(const wchar_t* value){void* out=nullptr;reinterpret_cast<void*(__cdecl*)(void**,const wchar_t*)>(P->string)(&out,value);return out;}
#endif
static void copyRef(void** dest,void* source){reinterpret_cast<void(__thiscall*)(void**,void**)>(P->copyRef)(dest,&source);}
using Update=void(__thiscall*)(void*);
using Key=bool(__thiscall*)(void*,const DWORD*,void*);
static Update originalUpdate;
static Key originalKey;
static bool enabled=true,held[4]={},pending[4]={},moving=false,stopNeeded=false;
static DWORD lastCommand=0,lastTrace=0;
static void* lastScreen=nullptr;
static std::wstring crossing;
static bool foreground(){DWORD pid=0;GetWindowThreadProcessId(GetForegroundWindow(),&pid);return pid==GetCurrentProcessId();}
static void clear(){for(int i=0;i<4;i++){held[i]=false;pending[i]=false;}stopNeeded|=moving;moving=false;crossing.clear();}
static bool ready(void* self){
    void* world=at<void*>(self,0x30);
    return world&&!at<BYTE>(self,0x51)&&!at<BYTE>(self,0x54)
        &&method<bool(__thiscall*)(void*)>(world,0x30)(world)
        &&!method<bool(__thiscall*)(void*)>(world,0x3c)(world);
}
static void* gfxLookup(void* scene,size_t offset,void* name){
    void* out=nullptr;auto base=reinterpret_cast<uintptr_t>(GetModuleHandleW(L"GFXEngine.dll"));
    reinterpret_cast<void*(__stdcall*)(void*,void**,void*)>(base+offset)(at<void*>(scene,4),&out,name);return out;
}
struct GoToPos{void* vtable;void* room;void* object;int x,y;BYTE sneak,floor;BYTE pad[2];int refs;};
static_assert(sizeof(GoToPos)==0x1c,"x86 message layout");
static void go(void* self,void* room,int x,int y,bool sneak){
    GoToPos* msg=nullptr;reinterpret_cast<void*(__thiscall*)(GoToPos**)>(P->message)(&msg);if(!msg)return;
    copyRef(&msg->room,at<void*>(room,0x1c));msg->x=x;msg->y=y;msg->sneak=sneak?1:0;msg->floor=0;
    void* queue=at<void*>(self,0x14);method<void(__thiscall*)(void*,void*)>(queue,8)(queue,msg);release(msg);
    log("goto room=%ls x=%d y=%d sneak=%d\n",text(at<void*>(room,0x1c)).c_str(),x,y,sneak);
}
// Owned result; restrict room changes to connections authored in level.xml.
static void* adjacent(void* self,void* scene,void* current,int x,int y,int dx,int dy){
    int worldX=at<int>(current,4)+x,worldY=at<int>(current,8)+y,bestScore=INT_MAX;void* best=nullptr;
    auto consider=[&](void* name){
        void* room=gfxLookup(scene,P->gfxRoom,name);if(!room)return;
        int centerX=at<int>(room,4)+(at<int>(room,0xc)+at<int>(room,0x14))/2;
        int centerY=at<int>(room,8)+(at<int>(room,0x10)+at<int>(room,0x18))/2;
        int deltaX=centerX-worldX,deltaY=centerY-worldY;
        bool matches=dy?deltaY*dy>60:deltaX*dx>30&&abs(deltaY)<100;
        int score=dy?abs(deltaY)*2+abs(deltaX):abs(deltaX)+abs(deltaY)*2;
        if(matches&&score<bestScore){release(best);best=room;bestScore=score;}else release(room);
    };
#ifdef WASD_IMPORT_PLUGIN
    void* world=at<void*>(self,0x30);
    void* level=world?at<void*>(world,4):nullptr;
    void* room=nullptr;
    if(level)reinterpret_cast<void*(__thiscall*)(void*,void**,void*)>(P->levelRoom)(level,&room,at<void*>(current,0x1c));
    if(room&&!RoomNeighbors::visit(room,consider)){release(best);best=nullptr;}
    release(room);
#else
    auto level=text(at<void*>(self,0x4c)),roomName=text(at<void*>(current,0x1c));
    for(const auto& edge:roomEdges){
        if(level!=edge.level||roomName!=edge.from)continue;
        void* name=string(edge.to.c_str());consider(name);release(name);
    }
#endif
    return best;
}
static void control(void* self){
    if(self!=lastScreen){clear();stopNeeded=false;lastScreen=self;}
    if(!foreground()||!ready(self)){clear();return;}
    if(!enabled){clear();if(!stopNeeded)return;}
    DWORD now=GetTickCount();void* scene=at<void*>(self,0x24);if(!scene)return;
    bool requested=false,fresh=false;for(int i=0;i<4;i++){requested|=pending[i]||held[i];fresh|=pending[i];}
    if(!requested&&!moving&&!stopNeeded&&crossing.empty()&&now-lastTrace<=1000)return;
    void* name=nullptr;void* world=at<void*>(self,0x30);method<void*(__thiscall*)(void*,void**)>(world,0x10)(world,&name);
    void* actor=gfxLookup(scene,P->gfxActor,name);release(name);if(!actor){clear();return;}
    void* room=at<void*>(actor,0x2c);if(!room){release(actor);clear();return;}
    int x=at<int>(actor,4),y=at<int>(actor,8);
    if(stopNeeded){go(self,room,x,y,false);stopNeeded=false;}
    if(now-lastTrace>1000){log("state level=%ls room=%ls x=%d y=%d\n",text(at<void*>(self,0x4c)).c_str(),text(at<void*>(room,0x1c)).c_str(),x,y);lastTrace=now;}
    if(!crossing.empty()){
        if(text(at<void*>(room,0x1c))==crossing||fresh||now-lastCommand>15000)crossing.clear();
        else {release(actor);return;}
    }
    if(!requested&&!moving){release(actor);return;}
    bool sneak=(GetAsyncKeyState(VK_SHIFT)&0x8000)!=0;
    int vertical=pending[0]?-1:pending[2]?1:0;
    if(vertical){
        void* target=adjacent(self,scene,room,x,y,0,vertical);
        if(target){go(self,target,(at<int>(target,0xc)+at<int>(target,0x14))/2,at<int>(target,0x10),sneak);crossing=text(at<void*>(target,0x1c));release(target);moving=false;lastCommand=now;}
    }else{
        int horizontal=(held[3]||pending[3]?1:0)-(held[1]||pending[1]?1:0);bool tap=pending[1]||pending[3];
        if(horizontal&&(tap||now-lastCommand>=180)){
            int lo=std::min(at<int>(room,0xc),at<int>(room,0x14)),hi=std::max(at<int>(room,0xc),at<int>(room,0x14));
            int targetX=std::clamp(x+horizontal*(tap?48:80),lo,hi);void* next=nullptr;
            if(abs(targetX-x)<8)next=adjacent(self,scene,room,x,y,horizontal,0);
            if(next){go(self,next,(at<int>(next,0xc)+at<int>(next,0x14))/2,at<int>(next,0x10),sneak);crossing=text(at<void*>(next,0x1c));release(next);moving=false;}
            else if(targetX!=x){go(self,room,targetX,at<int>(room,0x10),sneak);moving=!tap;}
            lastCommand=now;
        }else if(!horizontal&&moving){go(self,room,x,y,sneak);moving=false;}
    }
    for(bool& p:pending)p=false;release(actor);
}
#ifdef WASD_RUNTIME_TEST
static void testTick(void* self);
static bool testActive=true,testDispatch=false;
#endif
static void __fastcall frame(void* self,void*){
    originalUpdate(self);
#ifdef WASD_RUNTIME_TEST
    testTick(self);
#endif
    control(self);
}
static bool __fastcall key(void* self,void*,const DWORD* event,void* binding){
    DWORD vk=event[1];int index=vk=='W'?0:vk=='A'?1:vk=='S'?2:vk=='D'?3:-1;
#ifdef WASD_RUNTIME_TEST
    if(testActive&&!testDispatch&&(index>=0||vk==VK_F8))return true;
#endif
    if(index<0&&vk!=VK_F8)return originalKey(self,event,binding);
    if(index>=0&&!enabled)return originalKey(self,event,binding);
    void* gui=at<void*>(self,8);if(gui&&method<Key>(gui,0x10)(gui,event,binding)){clear();return true;}
    if(vk==VK_F8){if(event[0]==1){enabled=!enabled;clear();log("WASD %s\n",enabled?"on":"off");}return true;}
    if(event[0]==0){if(!held[index])pending[index]=true;held[index]=true;}else if(event[0]==1)held[index]=false;
    return true;
}
#ifdef WASD_RUNTIME_TEST
#include "runtime_test.h"
#endif
static bool patch(uintptr_t address,void* expected,void* replacement){
    if(*reinterpret_cast<void**>(address)!=expected)return false;
    DWORD old=0;if(!VirtualProtect(reinterpret_cast<void*>(address),4,PAGE_READWRITE,&old))return false;
    InterlockedExchangePointer(reinterpret_cast<PVOID volatile*>(address),replacement);
    DWORD ignored;VirtualProtect(reinterpret_cast<void*>(address),4,old,&ignored);return true;
}
static DWORD WINAPI install(void*){
    wchar_t path[32768];DWORD length=GetModuleFileNameW(module,path,_countof(path));if(!length||length>=_countof(path))return 1;
    wchar_t* sep=wcsrchr(path,L'\\');if(!sep)return 1;
#ifdef WASD_IMPORT_PLUGIN
    if(reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr))!=0x400000){log("unsupported host; no WASD hooks installed\n");return 1;}
    const HostGuard::Build build=HostGuard::exeBuild(HostGuard::path(nullptr));
    if(build==HostGuard::Build::None){log("unsupported host; no WASD hooks installed\n");return 1;}
    P=build==HostGuard::Build::B84?&profile84:&profile78;
    bool gfxValidated=false;
#else
    std::wstring root(path,sep);
    if(!loadRooms(root)){log("invalid installed room data\n");return 1;}
#endif
    for(int i=0;i<600;i++){
        HMODULE gfx=GetModuleHandleW(L"GFXEngine.dll");
#ifdef WASD_IMPORT_PLUGIN
        if(gfx&&!gfxValidated){if(HostGuard::engineBuild(gfx,build)!=build){log("unsupported GFXEngine; no WASD hooks installed\n");return 1;}gfxValidated=true;}
#endif
        if(*reinterpret_cast<uintptr_t*>(P->slotUpdate)==P->update&&gfx){
            originalUpdate=reinterpret_cast<Update>(P->update);originalKey=reinterpret_cast<Key>(P->key);
            bool first=patch(P->slotKey,reinterpret_cast<void*>(originalKey),reinterpret_cast<void*>(key));
            bool second=first&&patch(P->slotUpdate,reinterpret_cast<void*>(originalUpdate),reinterpret_cast<void*>(frame));
            if(!second&&first)patch(P->slotKey,reinterpret_cast<void*>(key),reinterpret_cast<void*>(originalKey));
            log(second?"hooks installed; WASD on; F8 WASD toggle\n":"hook validation failed\n");
#ifdef WASD_IMPORT_PLUGIN
            if(second)log("room links: live level XML; custom gamedata supported\n");
#endif
            if(second){wchar_t eventName[80];swprintf_s(eventName,L"Local\\StopWoody-WASD-ready-%lu",GetCurrentProcessId());HANDLE readyEvent=OpenEventW(EVENT_MODIFY_STATE,FALSE,eventName);if(readyEvent){SetEvent(readyEvent);CloseHandle(readyEvent);}}
            return second?0:1;
        }Sleep(100);
    }log("hook timeout\n");return 1;
}
#ifdef WASD_IMPORT_PLUGIN
extern "C" void __cdecl ModInit(){static LONG started=0;if(InterlockedCompareExchange(&started,1,0)==0){HANDLE t=CreateThread(nullptr,0,install,nullptr,0,nullptr);if(t)CloseHandle(t);}}
BOOL WINAPI DllMain(HINSTANCE instance,DWORD reason,LPVOID){if(reason==DLL_PROCESS_ATTACH)module=instance;return TRUE;}
#else
BOOL WINAPI DllMain(HINSTANCE instance,DWORD reason,LPVOID){if(reason==DLL_PROCESS_ATTACH){module=instance;HANDLE t=CreateThread(nullptr,0,install,nullptr,0,nullptr);if(t)CloseHandle(t);}return TRUE;}
#endif
