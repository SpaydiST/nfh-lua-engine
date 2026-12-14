#define ALPHA_FIX_TEST
#include "WindowAlphaFix.cpp"
#include <cstdlib>
#include <cassert>
#include <fstream>
#include <iostream>
#include <algorithm>
using namespace AlphaFix;
using Factory=void** (__cdecl*)(void**,const Size*,int);
static Factory factory;
static void release(void* s) { if(s) method<void (__thiscall*)(void*)>(s,1)(s); }
struct Surface { void* value=nullptr; ~Surface(){ release(value); } };
static void __fastcall noop(void*,void*) {}
static void* contextVtable[]={reinterpret_cast<void*>(&noop),reinterpret_cast<void*>(&noop)};
static int checks;
static void check(bool ok,const char* message) {
    ++checks;
    if(!ok) { std::cerr<<"FAIL: "<<message<<"\n"; std::exit(1); }
}
static void jump(BYTE* at,void* target) {
    at[0]=0xe9; *reinterpret_cast<int32_t*>(at+1)=static_cast<int32_t>(reinterpret_cast<BYTE*>(target)-at-5);
}
static void* __cdecl allocate(size_t n) { return std::malloc(n); }
static void __cdecl deallocate(void* p) { std::free(p); }
static HostGuard::Build gameBuild;
static BYTE* mapGame(const wchar_t* path) {
    gameBuild=HostGuard::exeBuild(path);
    P=gameBuild==HostGuard::Build::B84?&profile84:&profile78;
    BYTE* image=static_cast<BYTE*>(VirtualAlloc(nullptr,0x400000,
        MEM_RESERVE|MEM_COMMIT,PAGE_EXECUTE_READWRITE));
    check(image!=nullptr,"isolated image mapping");
    auto bytes=HostGuard::read(path);
    check(gameBuild!=HostGuard::Build::None,"supported native sections");
    auto dos=reinterpret_cast<IMAGE_DOS_HEADER*>(bytes.data());
    auto nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(bytes.data()+dos->e_lfanew);
    memcpy(image,bytes.data(),nt->OptionalHeader.SizeOfHeaders);
    auto section=IMAGE_FIRST_SECTION(nt);
    for(unsigned i=0;i<nt->FileHeader.NumberOfSections;i++)
        memcpy(image+section[i].VirtualAddress,bytes.data()+section[i].PointerToRawData,section[i].SizeOfRawData);
    // This build clears directory 5 but retains its original relocation section.
    IMAGE_DATA_DIRECTORY directory=gameBuild==HostGuard::Build::B84?nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC]:IMAGE_DATA_DIRECTORY{0x1e6000,0x1c2b0};
    DWORD delta=static_cast<DWORD>(reinterpret_cast<uintptr_t>(image))-nt->OptionalHeader.ImageBase;
    for(DWORD offset=0;offset<directory.Size;) {
        auto block=reinterpret_cast<IMAGE_BASE_RELOCATION*>(image+directory.VirtualAddress+offset);
        if(!block->SizeOfBlock) break;
        auto entries=reinterpret_cast<WORD*>(block+1);
        for(DWORD j=0;j<(block->SizeOfBlock-sizeof(*block))/2;j++) {
            if((entries[j]>>12)==IMAGE_REL_BASED_HIGHLOW)
                *reinterpret_cast<DWORD*>(image+block->VirtualAddress+(entries[j]&4095))+=delta;
            else check((entries[j]>>12)==IMAGE_REL_BASED_ABSOLUTE,"supported relocation kind");
        }
        offset+=block->SizeOfBlock;
    }
    // No entry point, imports, audio, input, or DirectDraw initialization is executed.
    // Replace only the old executable's CRT allocators with the fixture's CRT.
    if(gameBuild==HostGuard::Build::B84) {
        jump(image+0x7f740,reinterpret_cast<void*>(&allocate));
        jump(image+0x7f7e4,reinterpret_cast<void*>(&allocate));
        jump(image+0x7f984,reinterpret_cast<void*>(&deallocate));
        jump(image+0x802eb,reinterpret_cast<void*>(&deallocate));
    } else {
        jump(image+0x86fd0,reinterpret_cast<void*>(&allocate));
        jump(image+0x87074,reinterpret_cast<void*>(&allocate));
        jump(image+0x87214,reinterpret_cast<void*>(&deallocate));
        jump(image+0x879ad,reinterpret_cast<void*>(&deallocate));
        // Variant 2 uses AMD FEMMS (0F 0E). This Intel test host needs equivalent EMMS
        // cleanup (0F 77); the pixel loop itself is executed unchanged.
        check(image[0x799f4]==0x0f && image[0x799f5]==0x0e,"AMD cleanup opcode");
        image[0x799f5]=0x77;
    }
    return image;
}
static void testImage(Size size,const std::vector<uint32_t>& pixels,int sourceMode,bool expectStraight,bool late=false) {
    mode=sourceMode;
    for(unsigned variant=0;variant<P->count;variant++) {
        Surface source,dest;
        factory(&source.value,&size,1);
        factory(&dest.value,&size,3);
        {
            Lock locked(source.value);
            for(int y=0;y<size.height;y++) memcpy(locked.bits.data+y*locked.bits.pitch,pixels.data()+y*size.width,size.width*4);
        }
        uintptr_t context[8]{reinterpret_cast<uintptr_t>(contextVtable)};
        void* painter[]={base+slots[variant]-P->vtableBack,context,source.value,nullptr};
        method<void (__thiscall*)(void*)>(source.value,0)(source.value);
        if(late) original[variant%P->variants](painter);
        else reinterpret_cast<Init>(*reinterpret_cast<void**>(base+slots[variant]))(painter);
        check(painter[2]==source.value,"no extra sprite allocation/copy");
        auto draw=reinterpret_cast<Draw>(*reinterpret_cast<void**>(base+slots[variant]-8));
        for(int scenario=0;scenario<4;scenario++) {
            Rect clip{0,0,size.width,size.height};
            int px=0,py=0;
            if(scenario==1){ px=-2; py=-1; }
            if(scenario==2){ px=1; py=1; clip.left=2; clip.right=size.width-1; }
            if(scenario==3){ clip.right=0; }
            context[6]=static_cast<uintptr_t>(px); context[7]=static_cast<uintptr_t>(py);
            {
                Lock target(dest.value);
                for(int y=0;y<size.height;y++) std::fill_n(reinterpret_cast<uint32_t*>(target.bits.data+y*target.bits.pitch),size.width,0x00406080u);
            }
            draw(painter,&clip,dest.value);
            {
                Lock target(dest.value), originalPixels(source.value);
                bool correct=true,unchanged=true;
                for(int y=0;y<size.height;y++) {
                    auto output=reinterpret_cast<uint32_t*>(target.bits.data+y*target.bits.pitch);
                    auto input=reinterpret_cast<uint32_t*>(originalPixels.bits.data+y*originalPixels.bits.pitch);
                    for(int x=0;x<size.width;x++) {
                        uint32_t expected=0x00406080;
                        int sx=x-px,sy=y-py;
                        if(x>=clip.left && x<clip.right && y>=clip.top && y<clip.bottom && sx>=0 && sy>=0 && sx<size.width && sy<size.height)
                            expected=pixel(pixels[sy*size.width+sx],expected,expectStraight);
                        correct &= output[x]==expected;
                        unchanged &= input[x]==pixels[y*size.width+x];
                    }
                }
                check(correct,"SSE2 renderer vs scalar oracle, clipping and position");
                check(unchanged,"source pixels unchanged after rendering");
            }
        }
        check(reinterpret_cast<int*>(source.value)[8]==2,"source reference count before destructor");
        reinterpret_cast<Destroy>(*reinterpret_cast<void**>(base+slots[variant]-16))(painter,0);
        check(reinterpret_cast<int*>(source.value)[8]==1,"destructor ownership");
        check(straightSources.find(painter)==straightSources.end(),"destructor clears metadata");
    }
}
static void benchmark(Size size,const std::vector<uint32_t>& pixels) {
    Surface source,dest; factory(&source.value,&size,1); factory(&dest.value,&size,3);
    { Lock input(source.value); Lock output(dest.value);
      for(int y=0;y<size.height;y++) {
        memcpy(input.bits.data+y*input.bits.pitch,pixels.data()+y*size.width,size.width*4);
        memset(output.bits.data+y*output.bits.pitch,0,size.width*4);
      } }
    uintptr_t context[8]{reinterpret_cast<uintptr_t>(contextVtable)};
    void* p[]={base+slots[P->variants-1]-P->vtableBack,context,source.value,nullptr};
    method<void (__thiscall*)(void*)>(source.value,0)(source.value);
    reinterpret_cast<Init>(*reinterpret_cast<void**>(base+slots[P->variants-1]))(p);
    Rect clip{0,0,size.width,size.height}; LARGE_INTEGER frequency,t0,t1;
    QueryPerformanceFrequency(&frequency);
    for(unsigned version=0;version<2;version++) {
        Draw draw=version?reinterpret_cast<Draw>(*reinterpret_cast<void**>(base+slots[P->variants-1]-8)):reinterpret_cast<Draw>(base+draws[P->variants-1]);
        for(int i=0;i<5;i++) draw(p,&clip,dest.value);
        QueryPerformanceCounter(&t0);
        for(int i=0;i<120;i++) draw(p,&clip,dest.value);
        QueryPerformanceCounter(&t1);
        std::cout<<"BENCH "<<size.width<<"x"<<size.height<<" "<<(version?"new":"original")<<" "
                 <<1000.0*double(t1.QuadPart-t0.QuadPart)/double(frequency.QuadPart)/120<<" ms/draw\n";
    }
    reinterpret_cast<Destroy>(*reinterpret_cast<void**>(base+slots[P->variants-1]-16))(p,0);
}
int wmain(int argc,wchar_t** argv) {
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);
    AddVectoredExceptionHandler(1,[](EXCEPTION_POINTERS* p)->LONG {
        if(p->ExceptionRecord->ExceptionCode==0xe06d7363) return EXCEPTION_CONTINUE_SEARCH;
        std::cerr<<"Exception "<<std::hex<<p->ExceptionRecord->ExceptionCode<<" at "
                 <<p->ExceptionRecord->ExceptionAddress<<" RVA "
                 <<reinterpret_cast<BYTE*>(p->ExceptionRecord->ExceptionAddress)-base<<"\n";
        ExitProcess(1);
    });
    check(argc>=2,"game file argument");
    BYTE* image=mapGame(argv[1]);
    factory=reinterpret_cast<Factory>(image+P->factory);
    void* saved=*reinterpret_cast<void**>(image+slots[P->count-1]);
    *reinterpret_cast<void**>(image+slots[P->count-1])=nullptr;
    check(!install(image),"refuse altered renderer before any patch");
    check(*reinterpret_cast<void**>(image+slots[0])==image+routines[0],"refusal leaves other slots unchanged");
    *reinterpret_cast<void**>(image+slots[P->count-1])=saved;
    check(install(image),"install all 24 renderer/init/destructor slots");
    if(P->fullscreenSlot) check(*reinterpret_cast<void**>(image+P->fullscreenSlot)==image+P->fullscreenPainter,"fullscreen 16-bit painter unchanged");
    check(!install(image),"refuse conflicting/duplicate hook");
    {
        uint32_t random=1234567;
        auto next=[&](){random^=random<<13;random^=random>>17;random^=random<<5;return random;};
        std::vector<uint32_t> src(259),dst(259),expected(259);
        for(int iteration=0;iteration<4000;iteration++) {
            for(int i=0;i<259;i++){src[i]=next();dst[i]=next();expected[i]=dst[i];}
            bool straight=(iteration&1)!=0;
            for(int i=1;i<258;i++) expected[i]=pixel(src[i],dst[i],straight);
            row(dst.data()+1,src.data()+1,257,straight);
            check(dst==expected,"random SIMD/scalar parity, unaligned and tail sentinels");
        }
    }
    testImage({5,2},{0x00ffffff,0x80ff8000,0xff123456,0x00000000,0x0100ffff,
                   0x204080c0,0x80ffffff,0xff000000,0x80000000,0x01010101},0,true);
    testImage({5,1},{0x00ffffff,0x80ff8040,0x00000000,0xffabcdef,0x80000000},0,true,true);
    testImage({3,2},{0x00000000,0x80402010,0xffabcdef,0x00404040,0x80000000,0x01010101},0,false);
    testImage({3,1},{0x80102030,0x00224466,0xff204060},1,true);
    testImage({3,1},{0x80102030,0x00224466,0xff204060},2,false);
    // Late objects have already lost their original source format. Explicit modes
    // intentionally fall back to auto until the level reloads (documented limitation).
    testImage({3,1},{0x80402010,0x00224466,0xff204060},1,false,true);
    testImage({3,1},{0x80ff2010,0x00224466,0xff204060},2,true,true);
    failMetadata=true;
    testImage({5,1},{0x00ffffff,0x80ff8040,0x00000000,0xffabcdef,0x80000000},0,true,true);
    failMetadata=false;
    mode=0;
    for(unsigned variant=0;variant<P->variants;variant++) {
        Size size{3,1}; Surface legacy; factory(&legacy.value,&size,9);
        { Lock bits(legacy.value); uint16_t values[]={0x0000,0x8444,0xffff}; memcpy(bits.bits.data,values,6); }
        void* p[]={image+slots[variant]-P->vtableBack,nullptr,legacy.value,nullptr};
        method<void (__thiscall*)(void*)>(legacy.value,0)(legacy.value);
        reinterpret_cast<Init>(*reinterpret_cast<void**>(image+slots[variant]))(p);
        { Lock bits(p[2]); auto v=reinterpret_cast<uint32_t*>(bits.bits.data);
          check(v[0]==0 && v[1]==0x80404040 && v[2]==0xf0f0f0f0,"legacy 16-bit conversion unchanged"); }
        release(p[2]); straightSources.erase(p);
    }
    for(int i=2;i<argc;i++) {
        auto data=HostGuard::read(argv[i]);
        check(data.size()>=8,"sprite fixture header");
        Size s{}; memcpy(&s,data.data(),8);
        check(s.width>0 && s.height>0 && data.size()==8ull+uint64_t(s.width)*s.height*4,"sprite fixture size");
        std::vector<uint32_t> p(static_cast<size_t>(s.width)*s.height);
        memcpy(p.data(),data.data()+8,p.size()*4);
        bool straight=std::any_of(p.begin(),p.end(),exceedsAlpha);
        testImage(s,p,0,straight); benchmark(s,p);
    }
    std::vector<uint32_t> dense(1280*720,0x80c08040);
    mode=1; benchmark({1280,720},dense);
    std::cout<<"PASS: "<<checks<<" checks; real game vtables, SSE2 alpha/clipping, no sprite copies, legacy 16-bit exclusion.\n";
}
