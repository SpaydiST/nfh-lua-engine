#pragma once
#include <tlhelp32.h>

// Supported prologues contain push -1; push SEH-handler, optionally preceded
// by mov eax,fs:[0]. These complete instructions contain no relative operands.
struct NativeHook {
    BYTE* entry;
    void* callback;
    DWORD handler;
    BYTE* original=nullptr;
    DWORD protection=0;
    unsigned prefix=0;
    unsigned length() const { return prefix+7; }
};
class NativeHooks {
    BYTE* memory=nullptr;
    NativeHook* hooks=nullptr;
    size_t count=0;
public:
    char failure[96]{};
    bool retryable=true;
    void fail(const char* what,size_t index,unsigned long a=0,unsigned long b=0) { sprintf_s(failure,"%s hook=%zu a=%08lx b=%08lx",what,index,a,b); }
    bool prepare(NativeHook* values,size_t size) {
        hooks=values; count=size;
        for(size_t i=0;i<count;++i) {
            const auto& h=hooks[i];
            if(h.prefix!=0&&h.prefix!=6)return false;
            if(h.prefix&&memcmp(h.entry,"\x64\xa1\0\0\0\0",6))return false;
            const BYTE* prologue=h.entry+h.prefix;
            if(prologue[0]!=0x6a||prologue[1]!=0xff||prologue[2]!=0x68
                ||*reinterpret_cast<const DWORD*>(prologue+3)!=h.handler) { fail("prologue",i,*reinterpret_cast<const DWORD*>(prologue),*reinterpret_cast<const DWORD*>(prologue+3)); return false; }
        }
        memory=static_cast<BYTE*>(VirtualAlloc(nullptr,count*18,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        if(!memory)return false;
        for(size_t i=0;i<count;++i) {
            auto& h=hooks[i]; h.original=memory+i*18;
            const unsigned length=h.length();
            memcpy(h.original,h.entry,length);
            h.original[length]=0xe9;
            *reinterpret_cast<int32_t*>(h.original+length+1)=static_cast<int32_t>(h.entry+length-h.original-length-5);
        }
        DWORD ignored;
        if(!VirtualProtect(memory,count*18,PAGE_EXECUTE_READ,&ignored))return false;
        FlushInstructionCache(GetCurrentProcess(),memory,count*18);
        return true;
    }
    bool install() {
        for(int attempt=0;attempt<8;++attempt) {
            if(installOnce())return true;
            if(!retryable)return false;
            Sleep(25);
        }
        return false;
    }
    bool installOnce() {
        retryable=true;
        // Allocate/open everything before pausing threads: a paused thread may
        // own a CRT heap lock. No logging or C++ allocation occurs while paused.
        HANDLE handles[256]{}; size_t opened=0,paused=0;
        HANDLE snapshot=CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD,0);
        if(snapshot==INVALID_HANDLE_VALUE) { fail("snapshot",0,GetLastError());return false; }
        THREADENTRY32 entry{}; entry.dwSize=sizeof(entry);
        bool ready=true;
        if(!Thread32First(snapshot,&entry)) { ready=false;fail("thread enum",0,GetLastError()); }
        else do {
            if(entry.th32OwnerProcessID!=GetCurrentProcessId()||entry.th32ThreadID==GetCurrentThreadId())continue;
            if(opened==_countof(handles)) { ready=false;fail("too many threads",opened); break; }
            HANDLE thread=OpenThread(THREAD_SUSPEND_RESUME|THREAD_GET_CONTEXT,FALSE,entry.th32ThreadID);
            if(!thread) { ready=false;fail("open thread",entry.th32ThreadID,GetLastError()); break; }
            handles[opened++]=thread;
        } while(Thread32Next(snapshot,&entry));
        CloseHandle(snapshot);
        for(;ready&&paused<opened;++paused) {
            if(SuspendThread(handles[paused])==static_cast<DWORD>(-1)) { ready=false;fail("suspend thread",paused,GetLastError()); break; }
        }
        for(size_t i=0;ready&&i<paused;++i) {
            CONTEXT context{}; context.ContextFlags=CONTEXT_CONTROL;
            if(!GetThreadContext(handles[i],&context)) { ready=false;fail("thread context",i,GetLastError()); break; }
            for(size_t j=0;j<count;++j) {
                uintptr_t start=reinterpret_cast<uintptr_t>(hooks[j].entry);
                if(context.Eip>=start&&context.Eip<start+hooks[j].length()) { ready=false;fail("thread inside prologue",j,context.Eip); }
            }
        }
        size_t writable=0;
        if(ready)for(;writable<count;++writable)
            if(!VirtualProtect(hooks[writable].entry,hooks[writable].length(),PAGE_EXECUTE_READWRITE,&hooks[writable].protection))break;
        if(ready&&writable!=count)fail("protect",writable,GetLastError());
        ready=ready&&writable==count;
        if(ready)for(size_t i=0;i<count;++i) {
            auto& h=hooks[i];
            h.entry[0]=0xe9;
            *reinterpret_cast<int32_t*>(h.entry+1)=static_cast<int32_t>(static_cast<BYTE*>(h.callback)-h.entry-5);
            memset(h.entry+5,0x90,h.length()-5);
            FlushInstructionCache(GetCurrentProcess(),h.entry,h.length());
        }
        // Multiple entries can share a page. Restore protections in reverse.
        while(writable) { auto& h=hooks[--writable]; DWORD ignored;
            VirtualProtect(h.entry,h.length(),h.protection,&ignored);
        }
        while(paused)ResumeThread(handles[--paused]);
        while(opened)CloseHandle(handles[--opened]);
        return ready;
    }
    void discard() { if(memory)VirtualFree(memory,0,MEM_RELEASE); memory=nullptr; }
};
