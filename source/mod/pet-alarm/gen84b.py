s=open('test_native84.cpp',encoding='utf8').read()
# The investigate-hook check runs on its own fresh image: the fixtures patch a
# native prologue (0x471940) that the investigate hook set also detours.
i=s.index('    if(xmlPath) {')
end='    *native<void**>(0x524488)=nullptr;\n    releaseNativeString(alarm);'
j=s.index(end)
s=s[:i]+s[j:]
func='''
static void runInvestigate(const wchar_t* path,const wchar_t* xmlPath) {
    if(!VirtualAlloc(reinterpret_cast<void*>(0x400000),0x350000,MEM_RESERVE,PAGE_NOACCESS)) std::exit(8);
    mappedImage=mapGame(path);
    image=mappedImage;
    HMODULE xml=LoadLibraryW(xmlPath);
    check(xml!=nullptr,"load Build 84 Loader.dll without game startup");
    check(HostGuard::loaderMatches(xml,HostGuard::Build::B84),"Build 84 Loader.dll hash accepted");
    const bool ok=installInvestigate(mappedImage,reinterpret_cast<BYTE*>(xml));
    if(!ok) std::cerr<<"investigate failure step: "<<investigateFailure<<std::endl;
    check(ok,"investigate hooks install on Build 84 (six prologues, SEH handlers and Season 2/3 tables validated)");
    check(investigateReady,"investigate runtime ready");
    for(auto& h:investigateHooks) check(h.entry[0]==0xe9,"hook entry detoured");
    std::cerr<<"investigate hooks installed on Build 84"<<std::endl;
    PetAlarm::image=nullptr; GameBuild::select84(false);
}
'''
k=s.index('int wmain')
s=s[:k]+func+s[k:]
s=s.replace('runImage(argv[1],argc>2?argv[2]:nullptr);','runImage(argv[1],nullptr);\n    if(argc>2) { runInvestigate(argv[1],argv[2]); }')
open('test_native84.cpp','w',encoding='utf8').write(s)
s=open('test_native84.cpp',encoding='utf8').read()
s=s.replace('static void runImage(const wchar_t* path,const wchar_t* xmlPath)','static void runImage(const wchar_t* path,const wchar_t*)')
open('test_native84.cpp','w',encoding='utf8').write(s)
