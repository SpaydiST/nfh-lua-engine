// Build 84 fixture for the OffsetFix native test. Mirrors the Build 78 fixture
// in second-neighbor/test_native.cpp but with the Build 84 addresses (found by
// instruction matching, see tools84/). Maps the REAL game.exe/Loader.dll code
// raw (entry point never run) and drives the real native placement, effect,
// combination, repair and XML-message functions.
#define UNICODE
#define NOMINMAX
#include <windows.h>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "../host_guard.h"
#include "../ModLog.h"
#include "../second-neighbor/NativeHooks.h"
#define OFFSET_FIX_TEST
#include "OffsetFix.cpp"

static BYTE* image;
static BYTE* loader;
template<class T> static T& field(void* p,size_t offset) { return *reinterpret_cast<T*>(static_cast<BYTE*>(p)+offset); }
template<class T> static T native(DWORD va) { return reinterpret_cast<T>(image+va-0x400000); }
template<class T> static T method(void* p,size_t offset) { return field<T>(*static_cast<void**>(p),offset); }
using OffsetFix::Ref;
using OffsetFix::release;
using InteractionEffect=void(__thiscall*)(void*,void*,void*);
using RepairJobs=void(__cdecl*)(void*,void*,void*,void*,void*,bool);
using Queue=void(__thiscall*)(void*,void*,void*,bool);
using Update=void(__thiscall*)(void*,void*);
static int checks,allocations,frees;
static const char* stage="start";
static const char* lastPrintedStage=nullptr;
static void check(bool ok,const char* message) {
    if(stage!=lastPrintedStage) { lastPrintedStage=stage; std::cerr<<"STAGE: "<<stage<<std::endl; }
    ++checks;
    if(!ok) { std::cerr<<"FAIL: "<<message<<"; stage="<<stage<<"\n"; ExitProcess(1); }
}
static LONG WINAPI fault(EXCEPTION_POINTERS* e) {
    if(e->ExceptionRecord->ExceptionCode==0xe06d7363)return EXCEPTION_CONTINUE_SEARCH;
    std::cerr<<"FAULT "<<std::hex<<e->ExceptionRecord->ExceptionCode<<" at "
        <<e->ExceptionRecord->ExceptionAddress<<" EIP-image="<<(e->ContextRecord->Eip-reinterpret_cast<DWORD>(image)+0x400000)
        <<" stage="<<stage<<" eax="<<e->ContextRecord->Eax<<" ecx="<<e->ContextRecord->Ecx<<" edx="<<e->ContextRecord->Edx
        <<" esi="<<e->ContextRecord->Esi<<" edi="<<e->ContextRecord->Edi<<" ebx="<<e->ContextRecord->Ebx<<"\n";
    auto* stack=reinterpret_cast<DWORD*>(e->ContextRecord->Esp);
    for(int i=0;i<48;++i)std::cerr<<std::hex<<stack[i]<<" ";
    std::cerr<<"\n";
    return EXCEPTION_CONTINUE_SEARCH;
}
static void* __cdecl allocate(size_t size) { void* p=calloc(1,size?size:1); if(p)++allocations; return p; }
static void __cdecl freeNative(void* p) { if(p)++frees; free(p); }
static void jump(BYTE* at,void* to) {
    at[0]=0xe9; *reinterpret_cast<int32_t*>(at+1)=static_cast<int32_t>(static_cast<BYTE*>(to)-at-5);
}
static BYTE* mapGame(const wchar_t* path) {
    auto bytes=HostGuard::read(path); check(HostGuard::exe84(path),"Build 84 host profile accepted");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(bytes.data());
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(bytes.data()+dos->e_lfanew);
    auto* base=static_cast<BYTE*>(VirtualAlloc(reinterpret_cast<void*>(0x400000),nt->OptionalHeader.SizeOfImage,
        MEM_COMMIT,PAGE_EXECUTE_READWRITE));
    check(base!=nullptr,"raw PE allocation, entry point never run");
    memcpy(base,bytes.data(),nt->OptionalHeader.SizeOfHeaders);
    auto* sections=IMAGE_FIRST_SECTION(nt);
    for(unsigned i=0;i<nt->FileHeader.NumberOfSections;++i)
        memcpy(base+sections[i].VirtualAddress,bytes.data()+sections[i].PointerToRawData,sections[i].SizeOfRawData);
    auto* imports=reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(base+nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress);
    for(;imports->Name;++imports) {
        if(_stricmp(reinterpret_cast<char*>(base+imports->Name),"kernel32.dll"))continue;
        auto* names=reinterpret_cast<IMAGE_THUNK_DATA32*>(base+(imports->OriginalFirstThunk?imports->OriginalFirstThunk:imports->FirstThunk));
        auto* addresses=reinterpret_cast<IMAGE_THUNK_DATA32*>(base+imports->FirstThunk);
        for(;names->u1.AddressOfData;++names,++addresses) {
            const char* name=(names->u1.Ordinal&IMAGE_ORDINAL_FLAG32)?reinterpret_cast<const char*>(names->u1.Ordinal&0xffff)
                :reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(base+names->u1.AddressOfData)->Name;
            addresses->u1.Function=reinterpret_cast<DWORD>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"),name));
        }
    }
    // Build 84 allocator entry points (Build 78: 86fd0, 87074, 87214, 879ad).
    jump(base+0x7f740,reinterpret_cast<void*>(&allocate));
    jump(base+0x7f7e4,reinterpret_cast<void*>(&allocate));
    jump(base+0x7f984,reinterpret_cast<void*>(&freeNative));
    jump(base+0x802eb,reinterpret_cast<void*>(&freeNative));
    return base;
}
static void* makeString(const wchar_t* text) {
    void* out=nullptr; native<void**(__cdecl*)(void**,const wchar_t*)>(0x413f70)(&out,text); return out;
}
// Initialize only the literal NativeString constants native routines use.
// Pattern: push literal; push destination; call stringCtor (the CRT startup
// initializers), scanned over the whole text section.
struct NativeStrings {
    std::vector<std::pair<void**,void*>> values;
    NativeStrings() {
        auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);
        auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+dos->e_lfanew);
        DWORD lo=0x1000,hi=nt->OptionalHeader.SizeOfCode+0x1000;
        for(DWORD rva=lo;rva+15<hi;++rva) {
            BYTE* p=image+rva;
            if(p[0]!=0x68||p[5]!=0x68||p[10]!=0xe8
                ||p+15+*reinterpret_cast<int32_t*>(p+11)!=image+0x13f70)continue;
            DWORD literal=*reinterpret_cast<DWORD*>(p+1),destination=*reinterpret_cast<DWORD*>(p+6);
            if(literal<0x4d0000||literal>=0x520000||destination<0x500000||destination>=0x530000)continue;
            void** slot=native<void**>(destination);
            void* value=makeString(native<const wchar_t*>(literal));
            values.emplace_back(slot,value); *slot=value;
        }
        std::cerr<<"literal strings initialized: "<<values.size()<<std::endl;
        check(values.size()>4000,"stock literal strings initialized without executing startup");
    }
    ~NativeStrings() { for(auto& value:values) { *value.first=nullptr; release(value.second); } }
};
static void retain(void* p) { if(p)method<void(__thiscall*)(void*)>(p,0)(p); }
// World fixture. Each virtual reports when the real code calls it, so a
// Build 84 vtable shift is visible instead of silently misrouted.
static unsigned worldCalls[64];
struct PianoWorld {
    virtual void addRef() { ++references; }
    virtual void dropRef() { --references; }
    virtual void s2(){++worldCalls[2];} virtual void s3(){++worldCalls[3];} virtual void s4(){++worldCalls[4];}
    virtual void s5(){++worldCalls[5];} virtual void s6(){++worldCalls[6];}
    virtual void** levelName(void** out) { *out=field<void*>(this,0x68);retain(*out);return out; }
    virtual void motion(void*,bool) { ++worldCalls[8]; }
    virtual void s9(){++worldCalls[9];} virtual void s10(){++worldCalls[10];} virtual void s11(){++worldCalls[11];}
    virtual void s12(){++worldCalls[12];} virtual void s13(){++worldCalls[13];} virtual void s14(){++worldCalls[14];}
    virtual void s15(){++worldCalls[15];} virtual void s16(){++worldCalls[16];} virtual void s17(){++worldCalls[17];}
    virtual void s18(){++worldCalls[18];} virtual void s19(){++worldCalls[19];} virtual void s20(){++worldCalls[20];}
    virtual void s21(){++worldCalls[21];} virtual void s22(){++worldCalls[22];} virtual void s23(){++worldCalls[23];}
    BYTE data[0x98]{};
    unsigned references=1;
};
static bool hasJobs(void* actor) {
    void* jobs=field<void*>(actor,0x18);
    void* sentinel=field<void*>(jobs,8);
    return field<void*>(sentinel,0)!=sentinel;
}
static void* makeActor(void* level,void* name) {
    void* actor=nullptr; unsigned flag=0;
    native<void*(__thiscall*)(void**,void**,unsigned*)>(0x4434a0)(&actor,&name,&flag);
    check(actor&&field<void*>(actor,0)==native<void*>(0x4e17e8),"fresh real CoreActor factory");
    native<void(__thiscall*)(void*,void*)>(0x449a00)(level,actor);
    return actor;
}
static void clearJobs(void* actor) {
    while(hasJobs(actor))native<void(__thiscall*)(void*)>(0x478f50)(field<void*>(actor,0x18));
}
struct File {
    virtual void addRef() { ++references; }
    virtual void dropRef() { if(!--references)delete this; }
    virtual unsigned seek(int offset,unsigned origin) { // Build 84 BOM probe reads 2 bytes then seeks back.
        long long target=origin==1?static_cast<long long>(position)+offset:origin==2?static_cast<long long>(bytes.size())+offset:offset;
        if(target<0)target=0; if(static_cast<size_t>(target)>bytes.size())target=static_cast<long long>(bytes.size());
        position=static_cast<size_t>(target); return 0;
    }
    virtual unsigned unusedC() { return 0; }
    virtual unsigned unused10() { return 0; }
    virtual unsigned unused14() { return 0; }
    virtual unsigned read(void* out,unsigned count) {
        unsigned n=static_cast<unsigned>((bytes.size()-position)<count?bytes.size()-position:count);
        if(n>shortRead)n=shortRead;
        memcpy(out,bytes.data()+position,n); position+=n; return n;
    }
    unsigned references=1,shortRead=4096;
    std::string bytes;
    size_t position=0;
    explicit File(std::string text):bytes(std::move(text)) {}
};
struct FileSystem {
    virtual void addRef() { ++references; }
    virtual void dropRef() { --references; }
    virtual unsigned unused8() { return 0; }
    virtual unsigned unusedC() { return 0; }
    virtual unsigned unused10() { return 0; }
    virtual void** open(void** out,const char*) { *out=new File(text); return out; }
    unsigned references=1;
    std::string text;
};
struct Screen {
    virtual void addRef() { ++references; }
    virtual void dropRef() { --references; }
    virtual void begin() {}
    virtual void end() {}
    virtual void advance(unsigned) {}
    virtual void finish() {}
    unsigned references=1;
};
