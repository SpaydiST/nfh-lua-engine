#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <emmintrin.h>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include "../host_guard.h"
#include "../ModLog.h"
#include "../ModStorage.h"
namespace AlphaFix {
struct Size { int width, height; };
struct Bits { BYTE* data; int pitch; };
struct Rect { int left,top,right,bottom; };
using Init = void (__thiscall*)(void*);
using Draw = void (__thiscall*)(void*,const Rect*,void*);
using Destroy = void* (__thiscall*)(void*,unsigned);
static BYTE* base;
static HMODULE module;
static int mode; // 0: detect; 1: straight; 2: premultiplied
static LONG started;
static LONG ready;
static Init original[4];
static Destroy originalDestroy;
// Native layout per build. Each hooked painter class has three consecutive-pattern
// vtable entries: destructor (slot-16), draw (slot-8) and source-conversion init (slot).
struct Profile {
    unsigned count, variants;
    DWORD slots[8], routines[4], draws[4];
    DWORD destroy;        // deleting destructor RVA
    DWORD vtableBack;     // distance from the init slot back to the vtable start
    DWORD factory;        // test only: surface factory
    DWORD fullscreenSlot, fullscreenPainter;  // test only: 16-bit painter that must stay untouched
};
static const Profile profile78 = {8,4,{0xebb44,0xebb68,0xebb8c,0xebbb0,0xed684,0xed6a8,0xed6cc,0xed700},
    {0x79400,0x79730,0x79a70,0x79db0},{0x791b0,0x794d0,0x79800,0x79b40},0x7a420,32,0x166e0,0xebd58,0x7c320};
// Build 84 has the two 32-bit alpha classes (each in two vtable groups); its painter
// vtable has one extra method before the destructor, so the init slot is index 9.
static const Profile profile84 = {4,2,{0xdee24,0xdee4c,0xdfce8,0xdfd24},
    {0x2df40,0x2e270},{0x2dcf0,0x2e010},0x2d6a0,36,0x16e60,0,0};
static const Profile* P=&profile78;
#define slots (P->slots)
#define routines (P->routines)
#define draws (P->draws)
static SRWLOCK stateLock=SRWLOCK_INIT;
static std::unordered_map<void*,bool> straightSources;
#ifdef ALPHA_FIX_TEST
static bool failMetadata;
#endif
static void remember(void* painter,bool straight) {
#ifdef ALPHA_FIX_TEST
    if(failMetadata) throw std::bad_alloc();
#endif
    straightSources.emplace(painter,straight);
}
struct Guard {
    Guard() { AcquireSRWLockExclusive(&stateLock); }
    ~Guard() { ReleaseSRWLockExclusive(&stateLock); }
};
template<class T> T method(void* object, unsigned slot) {
    return reinterpret_cast<T>((*reinterpret_cast<void***>(object))[slot]);
}
static int format(void* s) { return method<int (__thiscall*)(void*)>(s,5)(s); }
static Size dimensions(void* s) {
    Size size{}; method<Size* (__thiscall*)(void*,Size*)>(s,4)(s,&size); return size;
}
struct Lock {
    void* surface;
    Bits bits{};
    explicit Lock(void* s):surface(s) { method<void (__thiscall*)(void*,Bits*)>(s,6)(s,&bits); }
    ~Lock() { method<void (__thiscall*)(void*)>(surface,7)(surface); }
};
static bool valid(const Bits& b, Size s) {
    return b.data && s.width>0 && s.height>0 && s.width<=16384 && s.height<=16384
        && b.pitch>=s.width*4 && static_cast<uint64_t>(b.pitch)*s.height<=256*1024*1024;
}
static bool exceedsAlpha(uint32_t p) {
    unsigned a=p>>24;
    return a && a<255 && ((p&255)>a || ((p>>8)&255)>a || ((p>>16)&255)>a);
}
static bool detect(void* source,int setting) {
    if(setting) return setting==1;
    Size size=dimensions(source); Lock input(source);
    if(!valid(input.bits,size)) return false;
    // Pixel-only detection cannot distinguish dark straight alpha from valid premultiplied RGB.
    // Source32=1 selects straight alpha for such packs. Legacy 16-bit sources are excluded.
    for(int y=0;y<size.height;y++) {
        auto p=reinterpret_cast<const uint32_t*>(input.bits.data+y*input.bits.pitch);
        for(int x=0;x<size.width;x++) if(exceedsAlpha(p[x])) return true;
    }
    return false;
}
static uint32_t pixel(uint32_t s,uint32_t d,bool straight) {
    unsigned a=s>>24;
    if(!a) return d;
    if(a==255) return s;
    uint32_t result=s&0xff000000;
    for(unsigned shift=0;shift<24;shift+=8) {
        unsigned color=(s>>shift)&255;
        if(straight) color=(color*a+127)/255;
        color+=(((d>>shift)&255)*(256-a))>>8;
        result|=std::min(color,255u)<<shift;
    }
    return result;
}
static __m128i half(__m128i s,__m128i d,bool straight) {
    __m128i a=_mm_shufflehi_epi16(_mm_shufflelo_epi16(s,255),255);
    if(straight) {
        __m128i product=_mm_add_epi16(_mm_mullo_epi16(s,a),_mm_set1_epi16(128));
        s=_mm_srli_epi16(_mm_add_epi16(product,_mm_srli_epi16(product,8)),8);
    } else s=_mm_andnot_si128(_mm_cmpeq_epi16(a,_mm_setzero_si128()),s);
    d=_mm_srli_epi16(_mm_mullo_epi16(d,_mm_sub_epi16(_mm_set1_epi16(256),a)),8);
    return _mm_add_epi16(s,d);
}
static void row(uint32_t* dst,const uint32_t* src,int count,bool straight) {
    const __m128i zero=_mm_setzero_si128();
    for(;count>=4;count-=4,src+=4,dst+=4) {
        __m128i s=_mm_loadu_si128(reinterpret_cast<const __m128i*>(src));
        __m128i a=_mm_srli_epi32(s,24), invisible=_mm_cmpeq_epi32(a,zero);
        if(_mm_movemask_epi8(invisible)==65535) continue;
        if(_mm_movemask_epi8(_mm_cmpeq_epi32(a,_mm_set1_epi32(255)))==65535) {
            _mm_storeu_si128(reinterpret_cast<__m128i*>(dst),s); continue;
        }
        __m128i d=_mm_loadu_si128(reinterpret_cast<const __m128i*>(dst));
        __m128i lo=half(_mm_unpacklo_epi8(s,zero),_mm_unpacklo_epi8(d,zero),straight);
        __m128i hi=half(_mm_unpackhi_epi8(s,zero),_mm_unpackhi_epi8(d,zero),straight);
        __m128i result=_mm_packus_epi16(lo,hi);
        result=_mm_or_si128(_mm_and_si128(result,_mm_set1_epi32(0xffffff)),_mm_andnot_si128(_mm_set1_epi32(0xffffff),s));
        result=_mm_or_si128(_mm_andnot_si128(invisible,result),_mm_and_si128(invisible,d));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(dst),result);
    }
    for(int x=0;x<count;x++) dst[x]=pixel(src[x],dst[x],straight);
}
static void initialize(void* painter,unsigned variant) {
    void* source=(reinterpret_cast<void**>(painter))[2];
    int sourceFormat=source?format(source):0;
    original[variant](painter);
    // Original engine conversion only. No additional bitmap or pixel buffer is allocated.
    try {
        Guard guard;
        straightSources.erase(painter);
        remember(painter,sourceFormat==1 && detect((reinterpret_cast<void**>(painter))[2],mode));
    } catch(...) { /* First draw retries auto detection if metadata allocation fails. */ }
}
static bool sourceIsStraight(void* painter) {
    bool straight=false;
    try {
        Guard guard;
        auto entry=straightSources.find(painter);
        if(entry==straightSources.end()) {
            straight=detect(reinterpret_cast<void**>(painter)[2],0);
            remember(painter,straight);
        } else straight=entry->second;
    } catch(...) { /* Optional metadata must not prevent drawing. */ }
    return straight;
}
static void __fastcall drawHook(void* painter,void*,const Rect* clip,void* target) {
    auto fields=reinterpret_cast<void**>(painter);
    void* source=fields[2];
    if(!source || !target || !clip || !fields[1]) return;
    bool straight=sourceIsStraight(painter);
    Size s=dimensions(source), d=dimensions(target);
    const int* position=reinterpret_cast<const int*>(fields[1])+6;
    int64_t px=position[0], py=position[1];
    int64_t left=std::max<int64_t>({0,clip->left,px}), top=std::max<int64_t>({0,clip->top,py});
    int64_t right=std::min<int64_t>({d.width,clip->right,px+s.width});
    int64_t bottom=std::min<int64_t>({d.height,clip->bottom,py+s.height});
    if(left>=right || top>=bottom) return;
    Lock input(source), output(target);
    if(!valid(input.bits,s) || !valid(output.bits,d)) return;
    for(int64_t y=top;y<bottom;y++) {
        auto src=reinterpret_cast<const uint32_t*>(input.bits.data+(y-py)*input.bits.pitch)+(left-px);
        auto dst=reinterpret_cast<uint32_t*>(output.bits.data+y*output.bits.pitch)+left;
        row(dst,src,static_cast<int>(right-left),straight);
    }
}
static void* __fastcall destroyHook(void* painter,void*,unsigned flags) {
    { Guard guard; straightSources.erase(painter); }
    return originalDestroy(painter,flags);
}
static void __fastcall hook0(void* p,void*) { initialize(p,0); }
static void __fastcall hook1(void* p,void*) { initialize(p,1); }
static void __fastcall hook2(void* p,void*) { initialize(p,2); }
static void __fastcall hook3(void* p,void*) { initialize(p,3); }
static bool install(BYTE* image) {
    void* initHooks[]={reinterpret_cast<void*>(&hook0),reinterpret_cast<void*>(&hook1),reinterpret_cast<void*>(&hook2),reinterpret_cast<void*>(&hook3)};
    const unsigned total=P->count*3;
    struct Patch { DWORD rva; void* expected; void* replacement; DWORD protection; } patches[24]{};
    for(unsigned i=0;i<P->count;i++) {
        patches[i]={slots[i]-16,image+P->destroy,reinterpret_cast<void*>(&destroyHook),0};
        patches[i+P->count]={slots[i],image+routines[i%P->variants],initHooks[i%P->variants],0};
        patches[i+2*P->count]={slots[i]-8,image+draws[i%P->variants],reinterpret_cast<void*>(&drawHook),0};
    }
    for(unsigned i=0;i<total;i++) if(*reinterpret_cast<void**>(image+patches[i].rva)!=patches[i].expected) return false;
    base=image; originalDestroy=reinterpret_cast<Destroy>(base+P->destroy);
    for(unsigned i=0;i<P->variants;i++) original[i]=reinterpret_cast<Init>(base+routines[i]);
    unsigned count=0;
    for(;count<total;count++) if(!VirtualProtect(image+patches[count].rva,sizeof(void*),PAGE_READWRITE,&patches[count].protection)) break;
    if(count!=total) {
        while(count) { --count; DWORD ignored; VirtualProtect(image+patches[count].rva,sizeof(void*),patches[count].protection,&ignored); }
        return false;
    }
    for(unsigned i=0;i<total;i++) InterlockedExchangePointer(reinterpret_cast<void* volatile*>(image+patches[i].rva),patches[i].replacement);
    for(unsigned i=total;i>0;) { --i; DWORD ignored; VirtualProtect(image+patches[i].rva,sizeof(void*),patches[i].protection,&ignored); }
    InterlockedExchange(&ready,1);
    return true;
}
static void log(const char* text) {
    ModLog::write("WindowAlphaFix",text);
}
}
#ifndef ALPHA_FIX_TEST
// Layers99 shares the original-source classification without duplicating pixels.
// 0 = renderer unavailable, 1 = straight, 2 = premultiplied; null queries readiness.
extern "C" __declspec(dllexport) int __cdecl WindowAlphaFixSourceMode(void* painter) {
    if(!InterlockedCompareExchange(&AlphaFix::ready,0,0)) return 0;
    return painter ? (AlphaFix::sourceIsStraight(painter)?1:2) : 2;
}
extern "C" __declspec(dllexport) void __cdecl ModInit() {
    using namespace AlphaFix;
    if(InterlockedCompareExchange(&started,1,0)) return;
    const HostGuard::Build build=HostGuard::exeBuild(HostGuard::path(nullptr));
    if(build==HostGuard::Build::None) { log("REFUSED: unsupported executable.\r\n"); return; }
    P=build==HostGuard::Build::B84?&profile84:&profile78;
    if(!IsProcessorFeaturePresent(PF_XMMI64_INSTRUCTIONS_AVAILABLE)) { log("REFUSED: SSE2 CPU required.\r\n"); return; }
    auto ini=ModStorage::config(L"WindowAlphaFix.ini",ModStorage::directory(HostGuard::path(module)));
    if(ini.empty()) { log("REFUSED: cannot resolve/migrate profile WindowAlphaFix.ini.\r\n"); return; }
    if(!ModStorage::createOnce(ini,"[Alpha]\r\nSource32=0\r\n")) {
        log("REFUSED: cannot create profile WindowAlphaFix.ini.\r\n"); return;
    }
    mode=static_cast<int>(GetPrivateProfileIntW(L"Alpha",L"Source32",0,ini.c_str()));
    if(mode<0 || mode>2) { log("REFUSED: Source32 must be 0, 1 or 2.\r\n"); return; }
    HMODULE pinned;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
        reinterpret_cast<LPCWSTR>(&ModInit),&pinned)) { log("REFUSED: cannot pin mod.\r\n"); return; }
    log(install(reinterpret_cast<BYTE*>(GetModuleHandleW(nullptr)))
        ? "ACTIVE: SSE2 alpha renderer installed; no extra sprite buffers.\r\n"
        : "REFUSED: renderer hooks differ from the supported build.\r\n");
}
BOOL WINAPI DllMain(HINSTANCE h,DWORD reason,LPVOID) {
    if(reason==DLL_PROCESS_ATTACH) { AlphaFix::module=h; DisableThreadLibraryCalls(h); }
    return TRUE;
}
#endif
