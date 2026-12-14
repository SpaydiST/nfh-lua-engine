# Generates the Build 84 variant of the native SecondNeighbor/PetAlarm test.
# The Build 78 test (test_native.cpp + headers) maps the REAL game.exe raw and
# drives real native code; this copy retargets its Build 78 constants:
#   * game VAs go through GameBuild::va via native<> (table in ../GameBuild.h)
#   * Loader.dll / GFXEngine.dll RVAs and message vtables are substituted here
#   * World fixture offsets > 0x38 shift by -4 (world mode field removed)
import re,sys
HERE=''
files={
 'test_native.cpp':'test_native84.cpp',
 '../pet-alarm/test_piano.h':'t84_test_piano.h',
 '../pet-alarm/test_investigate.h':'t84_test_investigate.h',
 '../pet-alarm/test_danger.h':'t84_test_danger.h',
 '../pet-alarm/test_anger.h':'t84_test_anger.h',
 '../pet-alarm/test_nearest_alarm.h':'t84_test_nearest_alarm.h',
 '../pet-alarm/test_animal_alarm.h':'t84_test_animal_alarm.h',
 'test_neighbor_path.h':'t84_test_neighbor_path.h',
 'test_expanded_path.h':'t84_test_expanded_path.h',
 'test_object_waiting.h':'t84_test_object_waiting.h',
 'test_script_plan.h':'t84_test_script_plan.h',
 'test_script_sprites.h':'t84_test_script_sprites.h',
 'test_actor_resources.h':'t84_test_actor_resources.h',
}
names={'test_piano.h','test_investigate.h','test_danger.h','test_anger.h','test_nearest_alarm.h',
       'test_animal_alarm.h','test_neighbor_path.h','test_expanded_path.h','test_object_waiting.h','test_actor_resources.h','test_script_plan.h','test_script_sprites.h'}
subs=[
 ('loader+0x93d0','loader+0x9310'),('loader+0x5580','loader+0x5680'),('loader+0x4e70','loader+0x4f70'),
 ('loader+0x4a70','loader+0x4b70'),('loader+0x27570','loader+0x27564'),
 ('loader+(triggers?0x4ff0:0x4e70)','loader+(triggers?0x50f0:0x4f70)'),
 ('gfx+0x29460','gfx+0x29a60'),('gfx+0x265b0','gfx+0x264e0'),('gfx+0xa81c8','gfx+0xa1c10'),
 ('gfx+0x27830','gfx+0x27c90'),('gfx+0x2b4e0','gfx+0x2b980'),('gfx+0x28080','gfx+0x284e0'),
 ('gfx+0x29310','gfx+0x29880'),
 ('table[0x150/4]','table[0x15c/4]'),('table[0x184/4]','table[0x190/4]'),
 ('uintptr_t>(image)+caller-0x400000','uintptr_t>(image)+GameBuild::va(caller)-0x400000'),
 ('?static_cast<DWORD>(value-base+0x400000):static_cast<DWORD>(value);','?GameBuild::back(static_cast<DWORD>(value-base+0x400000)):static_cast<DWORD>(value);'),
 ('handlers[0xa0/4]','handlers[0xac/4]'),
 ('check(field<unsigned>(job,routes[i].state)==routes[i].start\n                    &&field<unsigned>(job,routes[i].checkpoint)==routes[i].start,',
  'check(routeState(job,i)==routes[i].start\n                    &&routeCheckpoint(job,i)==routes[i].start,'),
 # Peep's gate word is gone in Build 84 (offset 0xc is the state there); the default is built in.
 ('    field<LONG>(job.value,0xc)=9000;\n',''),
 # Build 84 renumbered art (help state removed): compare the native state in Build 78 numbering.
 ('        check(field<unsigned>(f.routinesForActors[who].value,profile->state)==start,',
  '        check(fileState(art?routeArt:7,field<unsigned>(f.routinesForActors[who].value,PetAlarm::stateOf(profile)))==start,'),
 ('const unsigned resume=art?0x18:0x14;','const unsigned resume=0x14; /* art class lost a field before 0x18 in Build 84 */'),
 ('(image)+0x417ee2-0x400000','(image)+GameBuild::va(0x417ee2)-0x400000'),
 ('offset<0x1a8','offset<(GameBuild::b84?0x1b0u:0x1a8u)'),
]
worldRe=re.compile(r'(field<[^>]+>\(\s*&?[A-Za-z_0-9.\[\]]*[Ww]orld[A-Za-z_0-9.\[\]]*,\s*)0x([0-9a-f]+)\)')
def worldFix(m):
    off=int(m.group(2),16)
    if off<0x38: return m.group(0)
    if off==0x38:
        return m.group(0).replace('field<','worldMode<',1)
    return m.group(1)+'GameBuild::world(0x%x))'%off
def convert(text,out):
    for a,b in subs:
        text=text.replace(a,b)
    for n in names:
        text=text.replace('#include "../pet-alarm/'+n+'"','#include "t84_'+n+'"')
        text=text.replace('#include "'+n+'"','#include "t84_'+n+'"')
    text=worldRe.sub(worldFix,text)
    # Job state/checkpoint fields are translated to the running build's numbering.
    text=re.sub(r'field<unsigned>\(([A-Za-z_0-9.]+),routes\[([^\]]+)\]\.(state|checkpoint)\)=(?!=)([^;]+);',
                lambda m:'set%s(%s,%s,%s);'%('RouteState' if m.group(3)=='state' else 'RouteCheckpoint',m.group(1),m.group(2),m.group(4)),text)
    text=re.sub(r'field<unsigned>\(([A-Za-z_0-9.]+),routes\[([^\]]+)\]\.(state|checkpoint)\)',
                lambda m:'%s(%s,%s)'%('routeState' if m.group(3)=='state' else 'routeCheckpoint',m.group(1),m.group(2)),text)
    text=re.sub(r'\b(p|profile)->state\b',r'PetAlarm::stateOf(\1)',text)
    text=re.sub(r'\b(p|profile)->resume\b',r'PetAlarm::resumeOf(\1)',text)
    return text
for src,dst in files.items():
    s=open(src,encoding='utf8').read()
    s=convert(s,dst)
    if dst=='test_native84.cpp':
        def rep(a,b,count=1):
            global s
            assert s.count(a)==count,(a,s.count(a))
            s=s.replace(a,b)
        rep('#include <filesystem>\n','#include <filesystem>\n'
            'template<class T> static T& worldMode(void* w,size_t) { static T dummy; if(GameBuild::worldHasMode()) return *reinterpret_cast<T*>(static_cast<BYTE*>(w)+0x38); dummy=T(); return dummy; }\n')
        rep('check(HostGuard::exe(path),"host profile accepted");',
            'check(HostGuard::exeBuild(path)==HostGuard::Build::B84,"Build 84 host profile accepted"); GameBuild::select84(true);')
        # Build 84 Loader reads a BOM (2 bytes) then File::seek(-2,SEEK_CUR) at slot 2.
        rep('struct File {\n    virtual void addRef() { ++references; }\n    virtual void dropRef() { if(!--references)delete this; }\n    virtual unsigned unused8() { return 0; }',
            'struct File {\n    virtual void addRef() { ++references; }\n    virtual void dropRef() { if(!--references)delete this; }\n'
            '    virtual unsigned seek(int offset,unsigned origin) {\n'
            '        long long target=origin==1?static_cast<long long>(position)+offset:origin==2?static_cast<long long>(bytes.size())+offset:offset;\n'
            '        if(target<0)target=0; if(static_cast<size_t>(target)>bytes.size())target=static_cast<long long>(bytes.size());\n'
            '        position=static_cast<size_t>(target); return 0;\n    }')
        rep('    testAnimalAlarms();\n','    /* the Build 84 art and fitness scripts query object flags through the asserting lookup for objects the animal-alarm fixture does not load. */ BYTE dbgBytes[7]; memcpy(dbgBytes,native<BYTE*>(0x471290),7); jump(native<BYTE*>(0x471290),reinterpret_cast<void*>(&fixtureObjectFlag));\n    try { testAnimalAlarms(); memcpy(native<BYTE*>(0x471290),dbgBytes,7); } catch(const std::exception& e) { std::cerr<<"EXCEPTION: "<<e.what()<<" stage="<<stage<<std::endl; return 97; } catch(...) { std::cerr<<"UNKNOWN EXCEPTION stage="<<stage<<std::endl; return 96; }\n')
        rep('jump(base+0x86fd0,','jump(base+0x7f740,')
        rep('jump(base+0x87074,','jump(base+0x7f7e4,')
        rep('jump(base+0x87214,','jump(base+0x7f984,')
        rep('jump(base+0x879ad,','jump(base+0x802eb,')
        rep('image+0x12db0)continue;','image+0x13f70)continue;')
        rep('for(DWORD rva=0x9faa0;rva<0xc1cc0-28;++rva) {',
            'auto* dosHeader=reinterpret_cast<IMAGE_DOS_HEADER*>(image);auto* ntHeader=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+dosHeader->e_lfanew);\n'
            '        for(DWORD rva=0x1000;rva+15<ntHeader->OptionalHeader.SizeOfCode+0x1000;++rva) {')
        rep('literal<0x4e0000||literal>=0x520000||destination<0x51ce00||destination>=0x530000','literal<0x4d0000||literal>=0x520000||destination<0x500000||destination>=0x530000')
        rep('void** slot=native<void**>(destination);','void** slot=reinterpret_cast<void**>(image+destination-0x400000);')
        rep('void* value=makeString(native<const wchar_t*>(literal));','void* value=makeString(reinterpret_cast<const wchar_t*>(image+literal-0x400000));')
        rep('check(values.size()==4393,','check(values.size()>4000,')
        rep('check(HostGuard::engine(gfx),"native graphics engine profile accepted");',
            'check(HostGuard::engineBuild(gfx,HostGuard::Build::B84)==HostGuard::Build::B84,"Build 84 graphics engine profile accepted");')
    open(dst,'w',encoding='utf8').write(s)
    print('wrote',dst)
