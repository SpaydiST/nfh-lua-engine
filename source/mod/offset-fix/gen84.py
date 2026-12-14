import re
s=open('test_native.cpp',encoding='utf8').read()
i=s.index('struct OffsetFixture');j=s.index('int wmain')
body=s[i:j]
m={'0x41cc30':'0x43b8f0','0x93d0':'0x9310','0x42f620':'0x441090','0x42d220':'0x442cd0','0x4339f0':'0x449920','0x4615d0':'0x45f670','0x42ec10':'0x444670','0x41be70':'0x43ab40','0x43bda0':'0x451de0','0x46d9c0':'0x476770','0x472120':'0x47ae70','0x42f250':'0x444d30','0x42f2d0':'0x444db0','0x433fc0':'0x449f80','0x4e4758':'0x4e07b8','0x432e20':'0x448950','0x5580':'0x5680','0x4e70':'0x4f70','0x419f60':'0x438c80','0x4e48fc':'0x4e0968','0x4e4908':'0x4e0974','0x429310':'0x43ea50'}
for k,v in m.items():
    n=len(re.findall(r'\b'+k+r'\b',body)); body=re.sub(r'\b'+k+r'\b',v,body)
    print(k,'->',v,n)
print('remaining consts',sorted(set(re.findall(r'0x[0-9a-f]{4,6}\b',body))))
main='''
int wmain(int argc,wchar_t** argv) {
    if(argc!=3)return 2;
    if(!VirtualAlloc(reinterpret_cast<void*>(0x400000),0x350000,MEM_RESERVE,PAGE_NOACCESS))return 8;
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);AddVectoredExceptionHandler(1,&fault);
    BYTE* game=mapGame(argv[1]);HMODULE xml=LoadLibraryW(argv[2]);check(xml!=nullptr,"load native XML library without game startup");
    image=game;loader=reinterpret_cast<BYTE*>(xml);OffsetFix::image=game;
    check(HostGuard::loaderMatches(xml,HostGuard::Build::B84),"Build 84 Loader.dll hash accepted");
    OffsetFix::P=&OffsetFix::profile84;
    offsetCases(false);
    layerCases(false);
    explicitLayerCases(false);
    check(OffsetFix::install(game,loader),"OffsetFix installs on Build 84 (hook prologues, SEH, slot validated)");
    offsetCases(true);
    layerCases(true);
    explicitLayerCases(true);
    std::cerr<<"world vtable slots invoked by real code:";for(int i=0;i<64;++i)if(worldCalls[i])std::cerr<<" "<<i<<"x"<<worldCalls[i];std::cerr<<"\\n";
    check(allocations==frees,"all native fixture allocations are released");
    std::cout<<"PASS "<<checks<<" Build84 offset/layer checks; allocations="<<allocations<<" frees="<<frees<<"\\n";
    return 0;
}
'''
open('test_native84.cpp','w',encoding='utf8').write('#include "fixture84.h"\n'+body+main)
