import re
s=open('test_native.cpp',encoding='utf8').read()
def sub(a,b,count=None):
    global s
    n=s.count(a)
    assert n>0,a
    s=s.replace(a,b); print(n,a[:50])
s=re.sub(r'mappedImage\+(\w+(?:\[\d\])?|\w+->)\.?table-0x400000',lambda m:m.group(0),s)
# table VAs
s=re.sub(r'mappedImage\+((?:p|damaged->|profiles\[\d\]\.|profiles\[i\]\.)\.?\w*table)-0x400000',r'mappedImage+GameBuild::va(\1)-0x400000',s)
s=re.sub(r'mappedImage\+(damaged->table)-0x400000',r'mappedImage+GameBuild::va(\1)-0x400000',s) if 'GameBuild::va(damaged->table)' not in s else s
s=re.sub(r'\b(p|profiles\[0\])\.state\b',r'stateOf(&\1)',s)
sub('jump(mappedImage+va-0x400000,replacement);','jump(mappedImage+GameBuild::va(va)-0x400000,replacement);')
sub('check(HostGuard::exe(path),"native profile accepted by shared host guard");','check(HostGuard::exeBuild(path)==HostGuard::Build::B84,"Build 84 host profile accepted"); GameBuild::select84(true);')
sub('jump(rawImage+0x86fd0,','jump(rawImage+0x7f740,')
sub('jump(rawImage+0x87074,','jump(rawImage+0x7f7e4,')
sub('jump(rawImage+0x87214,','jump(rawImage+0x7f984,')
sub('jump(rawImage+0x879ad,','jump(rawImage+0x802eb,')
sub('    if(!preferred) rawImage=','    if(!preferred) { std::cerr<<"no preferred base\\n"; std::exit(8); }\n    if(false) rawImage=')
sub('mappedImage+callback-0x400000','mappedImage+GameBuild::va(callback)-0x400000')
sub('va=0xe4000;va+4<=0x106000;va+=4','va=0x80000;va+4<=mappedImageSize;va+=4')
sub('    PetAlarm::image=nullptr;','    PetAlarm::image=nullptr; GameBuild::select84(false);')
open('test_native84.cpp','w',encoding='utf8').write(s)
s=open('test_native84.cpp',encoding='utf8').read()
a='    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);\n    AddVectoredExceptionHandler'
assert a in s
s=s.replace(a,'    if(!VirtualAlloc(reinterpret_cast<void*>(0x400000),0x350000,MEM_RESERVE,PAGE_NOACCESS))return 8;\n'+a)
open('test_native84.cpp','w',encoding='utf8').write(s)
s=open('test_native84.cpp',encoding='utf8').read()
a='nt->OptionalHeader.SizeOfImage,MEM_RESERVE|MEM_COMMIT,PAGE_EXECUTE_READWRITE));\n    bool preferred'
assert a in s
s=s.replace(a,'nt->OptionalHeader.SizeOfImage,MEM_COMMIT,PAGE_EXECUTE_READWRITE));\n    bool preferred')
open('test_native84.cpp','w',encoding='utf8').write(s)
s=open('test_native84.cpp',encoding='utf8').read()
s=s.replace('static void check(bool ok,const char* message) {\n    ++checks;','static const char* lastMsg="start";\nstatic void check(bool ok,const char* message) {\n    ++checks; lastMsg=message;')
s=s.replace('        std::cerr<<"\n";\n        ExitProcess(1);','        std::cerr<<" last-check-passed: "<<lastMsg<<" #"<<checks<<"\n";\n        ExitProcess(1);')
open('test_native84.cpp','w',encoding='utf8').write(s)
s=open('test_native84.cpp',encoding='utf8').read()
a='    *native<void**>(0x524488)=nullptr;\n    releaseNativeString(alarm);'
assert a in s
s=s.replace(a,'''    if(xmlPath) {
        HMODULE xml=LoadLibraryW(xmlPath);
        check(xml!=nullptr,"load Build 84 Loader.dll without game startup");
        check(HostGuard::loaderMatches(xml,HostGuard::Build::B84),"Build 84 Loader.dll hash accepted");
        check(installInvestigate(mappedImage,reinterpret_cast<BYTE*>(xml)),
              "investigate hooks install on Build 84 (six prologues and SEH handlers validated)");
    }
'''+a)
s=s.replace('static void runImage(const wchar_t* path) {','static void runImage(const wchar_t* path,const wchar_t* xmlPath) {')
s=s.replace('for(int i=1;i<argc;i++) runImage(argv[i]);','runImage(argv[1],argc>2?argv[2]:nullptr);')
open('test_native84.cpp','w',encoding='utf8').write(s)
s=open('test_native84.cpp',encoding='utf8').read()
a='        check(installInvestigate(mappedImage'
assert a in s
s=s.replace(a,'''        for(size_t i=0;i<_countof(investigateProfiles);++i){const auto& p=investigateProfiles[i];
            auto* slots=reinterpret_cast<void**>(mappedImage+GameBuild::va(p.table)-0x400000);
            std::cerr<<"profile "<<i<<" table84="<<std::hex<<GameBuild::va(p.table)<<" slot4="<<(reinterpret_cast<BYTE*>(slots[4])-mappedImage+0x400000)<<" want "<<GameBuild::va(p.trigger)
                <<" slot5="<<(reinterpret_cast<BYTE*>(slots[5])-mappedImage+0x400000)<<" want "<<GameBuild::va(p.filter)<<std::dec<<std::endl;}
'''+a,1)
open('test_native84.cpp','w',encoding='utf8').write(s)

exec(open('gen84b.py',encoding='utf8').read())
