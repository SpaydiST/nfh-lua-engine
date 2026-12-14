#pragma once
#include <windows.h>

// UTF-8 logging ABI, identical on x86/x64. Use from ModInit or later, not DllMain.
// Missing/older loader means silent logging; never creates a private log file.
namespace ModLog {
using Enabled=BOOL (__cdecl*)(void);
using Write=void (__cdecl*)(const char*,const char*);
// A resolved export is kept (the loader stays resident); the lookup repeats only
// until the loader is present.
inline bool enabled() {
    static Enabled cached=nullptr;
    Enabled fn=cached;
    if(!fn) {
        HMODULE loader=GetModuleHandleW(L"ModLoader.dll");
        fn=loader?reinterpret_cast<Enabled>(GetProcAddress(loader,"ModLoaderLoggingEnabled")):nullptr;
        cached=fn;
    }
    return fn && fn()!=FALSE;
}
inline void write(const char* source,const char* utf8) {
    HMODULE loader=GetModuleHandleW(L"ModLoader.dll");
    auto fn=loader?reinterpret_cast<Write>(GetProcAddress(loader,"ModLoaderLog")):nullptr;
    if(fn) fn(source,utf8);
}
}
