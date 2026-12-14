#pragma once

static void testPathXml() {
    stage="neighbor_path XML and create-if-absent";
    using namespace NeighborPathXml;
    Config config;std::string error;
    for(const auto& routine:routines) {
        bool valid=parse(pathTemplate(routine.level),routine.level,config,error);
        if(!valid)std::cerr<<"path parser: "<<error<<"\n";
        check(valid,"generated path is accepted by production XML reader");
        check(validateNativeSteps(config,error),"expanded path validates without native blocks");
        check(pathTemplate(routine.level).find("<native")==std::string::npos,"stock export contains no opaque native blocks");
        for(int who=0;who<2;++who)check(config.actors[who].expanded&&!nativePath(config.actors[who],pathRoute(routine.level),who),"generated actor uses editable commands");
        check(parse(legacyPathTemplate(routine.level),routine.level,config,error),"existing version1 files remain accepted");
        for(int who=0;who<2;++who)check(nativePath(config.actors[who],pathRoute(routine.level),who),"unchanged legacy file remains compatible");
    }
    check(parse(pathTemplate(L"new_level"),L"new_level",config,error)&&validateNativeSteps(config,error),"new level gets an editable waiting path without a stock routine");
    std::string sample="<?xml version='1.0' encoding='UTF-8'?><neighbor_path version='1' level='custom_test'>"
        "<actor name='neighbor' loop='false'><visit object='kit/table&amp;chair' action='read' pause='4' speed='run' lock='table' ifobject='kit/table&amp;chair'/>"
        "<move room='custom_room' position='-12/420'/><wait time='96'/></actor><actor name='neighbor2'/></neighbor_path>";
    check(parse(sample,L"custom_test",config,error),"visits, room-local waypoints, waits, entities and two actors parse");
    check(config.actors[0].steps[0].object==L"kit/table&chair"&&config.actors[0].steps[0].run
        &&config.actors[0].steps[1].point.x==-12&&!config.actors[0].loop,"XML values decoded without losing semantics");
    const std::string bad[]={"", "<neighbor_path version='3'><actor name='neighbor'/></neighbor_path>",
        "<neighbor_path version='1'><actor name='neighbor'><wait time='-1'/></actor></neighbor_path>",
        "<neighbor_path version='1'><actor name='neighbor'><wait time='1000001'/></actor></neighbor_path>",
        "<neighbor_path version='1'><actor name='neighbor'><wait time='4' typo='1'/></actor></neighbor_path>",
        "<neighbor_path version='1'><actor name='neighbor'><move room='kit' position='2/3/4'/></actor></neighbor_path>",
        "<neighbor_path version='1'><actor name='neighbor'><visit object='kit/a'/></actor></neighbor_path>",
        "<neighbor_path version='1'><actor name='neighbor'/><actor name='neighbor'/></neighbor_path>",
        "<neighbor_path version='1'><actor name='neighbor'><wait time='4'><wait time='1'/></wait></actor></neighbor_path>",
        "<neighbor_path version='1'><actor name='neighbor'><wait time='4'>text</wait></actor></neighbor_path>",
        "<neighbor_path version='1' level='wrong'><actor name='neighbor'/></neighbor_path>",
        "<neighbor_path xmlns='urn:test' version='1'><actor name='neighbor'/></neighbor_path>",
        "<!DOCTYPE neighbor_path [<!ENTITY x SYSTEM 'file:///C:/Windows/win.ini'>]><neighbor_path version='1'><actor name='neighbor'><wait time='&x;'/></actor></neighbor_path>",
        "<neighbor_path version='1'><actor name='neighbor'/></neighbor_path><other/>"};
    for(const auto& text:bad) {
        config.level=L"sentinel";
        check(!parse(text,L"custom_test",config,error)&&config.level==L"sentinel","invalid config rejected atomically");
    }
    for(const wchar_t* name:{L"../escape",L"..",L"C:\\escape",L"CON",L"NUL",L"COM1",L"folder/file",L"level."})
        check(!levelName(name),"level folder cannot escape game data directory");
    wchar_t temporary[MAX_PATH]{};check(GetTempPathW(_countof(temporary),temporary)>0,"temporary directory available");
    std::wstring root=std::wstring(temporary)+L"WoodyPathTest-"+std::to_wstring(GetCurrentProcessId());
    check(pathDirectory(root),"isolated filesystem test directory created");
    std::wstring file=root+L"\\neighbor_path.xml";DeleteFileW(file.c_str());
    check(createOnce(file,sample),"complete XML published when missing");
    check(createOnce(file,"DO NOT REPLACE"),"existing file wins later generation");
    std::string bytes;check(read(file,bytes,error)&&bytes==sample,"manual XML never overwritten");
    Config readBack;check(parse(bytes,L"custom_test",readBack,error),"filesystem round trip uses production reader");
    check(DeleteFileW(file.c_str())&&RemoveDirectoryW(root.c_str()),"isolated files removed without touching game directories");
}
static void configurePathFixture(void* world,const std::string& xml) {
    pathStore.clear();pathStore.world=world;pathStore.level=field<void*>(world,4);pathStore.loaded=true;
    std::string error;
    check(PathXml::parse(xml,L"custom_path",pathStore.config,error),"native fixture uses actual path parser");
    check(validateNativeSteps(pathStore.config,error),"native fixture validates level activities");
}
static void testPathNativeCycle() {
    stage="neighbor_path complete native cycle";
    NativeStrings strings;
    Ref level,secondName,second,messages,job;
    native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
    secondName.value=makeString(L"neighbor2");second.value=makeActor(level.value,secondName.value);
    World world;field<void*>(&world,4)=level.value;worldMode<unsigned>(&world,0x38)=~0u;
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&messages.value);field<void*>(&world,8)=messages.value;
    pathStore.clear();pathStore.world=&world;pathStore.level=level.value;
    std::string error;
    check(PathXml::parse("<neighbor_path version='1'><actor name='neighbor2' loop='false'>"
        "<native activity='routine'/><wait time='3'/></actor></neighbor_path>",L"level_mail",pathStore.config,error),"whole native block and authored pause parse");
    Queue saved=queueOriginal;queueOriginal=reinterpret_cast<Queue>(&captureQueue);
    BYTE trapBytes[7];memcpy(trapBytes,native<BYTE*>(0x471290),7);
    jump(native<BYTE*>(0x471290),reinterpret_cast<void*>(&fixtureObjectFlag));objectFlag=true;
    native<Input>(routines[12].factory)(&job.value,&world,0);saved(second.value,job.value,&world,false);
    for(unsigned expected:{2u,3u,4u,5u,6u,1u}) {
        check(!method<RoutineRun>(job.value,8)(job.value,&world,second.value),"authored whole block yields between real native steps");
        check(field<unsigned>(job.value,0x10)==expected,"editing neighbor2 path retains candle, cake and mailbox in a full cycle");
        check(pathStore.actors[1].cursor==0,"whole block does not finish at its former phase offset");finishCaptured();
    }
    check(pathStore.actors[1].phase==5,"native full-cycle boundary is detected before the appended wait");
    method<RoutineRun>(job.value,8)(job.value,&world,second.value);
    check(pathStore.actors[1].cursor==1,"authored wait follows the complete native cycle");
    clearJobs(second.value);pathStore.clear();queueOriginal=saved;memcpy(native<BYTE*>(0x471290),trapBytes,7);
}
// Any actor named in neighbor_path.json gets a route (slots 2.. after neighbor and neighbor2).
static void testThirdActorPath() {
    stage="neighbor_path route for an actor that is not a neighbor";
    PathXml::Config config;std::string error;
    const std::string json="{\"version\":1,\"actors\":[{\"actor\":\"neighbor\",\"paths\":[{\"name\":\"main\",\"steps\":[{\"do\":\"wait\",\"time\":5}]}]},"
        "{\"actor\":\"woody\",\"loop\":false,\"paths\":[{\"name\":\"main\",\"steps\":[{\"do\":\"wait\",\"time\":3}]}]},"
        "{\"actor\":\"mother\",\"paths\":[{\"name\":\"main\",\"steps\":[{\"do\":\"wait\",\"time\":9}]}]}]}";
    check(NeighborPathJson::parse(json,L"custom_path",config,error),"JSON with neighbor, woody and mother parses");
    check(config.names[2]==L"woody"&&config.actors[2].present&&!config.actors[2].loop&&config.names[3]==L"mother"&&config.actors[3].present&&!config.actors[4].present,
        "other actors take slots 2.. in file order");
    check(config.find(L"neighbor2")==1&&config.find(L"mother")==3&&config.find(L"nobody")==-1,"slot lookup by name");
    check(!NeighborPathJson::parse("{\"version\":1,\"actors\":[{\"actor\":\"wo ody\",\"paths\":[{\"name\":\"main\",\"steps\":[]}]}]}",L"custom_path",config,error),"actor names are plain words");
    check(!PathXml::parse("<neighbor_path version='1'><actor name='woody'><native activity='routine'/></actor></neighbor_path>",L"custom_path",config,error),
        "native activities are refused for actors that are not neighbors");
    std::string nine="{\"version\":1,\"actors\":[";
    for(int i=0;i<9;++i)nine+=std::string(i?",":"")+"{\"actor\":\"a"+std::to_string(i)+"\",\"paths\":[{\"name\":\"main\",\"steps\":[{\"do\":\"wait\",\"time\":1}]}]}";
    check(!NeighborPathJson::parse(nine+"]}",L"custom_path",config,error),"more than eight actors are refused");
    // Running: the carrier job is a stock routine, intercepted for any actor that has a route.
    NativeStrings strings;
    Ref level,woodyName,woody,messages,job;
    native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
    woodyName.value=makeString(L"woody");woody.value=makeActor(level.value,woodyName.value);
    World world;field<void*>(&world,4)=level.value;worldMode<unsigned>(&world,0x38)=~0u;
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&messages.value);field<void*>(&world,8)=messages.value;
    pathStore.clear();pathStore.world=&world;pathStore.level=level.value;pathStore.loaded=true;
    check(neighborIndex(woodyName.value)==-1,"an actor without a route is not routed");
    check(PathXml::parse("<neighbor_path version='1'><actor name='woody' loop='false'><wait time='3'/></actor></neighbor_path>",L"custom_path",pathStore.config,error)
        &&pathStore.config.names[2]==L"woody","fixture path for woody parses");
    extraActors[2]=pathStore.config.names[2];
    check(neighborIndex(woodyName.value)==2,"the loaded route gives the actor slot 2");
    Queue saved=queueOriginal;queueOriginal=reinterpret_cast<Queue>(&captureQueue);
    native<Input>(routines[12].factory)(&job.value,&world,0);saved(woody.value,job.value,&world,false);
    bool done=false;
    for(unsigned tick=1;tick<=8&&!done;++tick) {
        field<unsigned>(&world,GameBuild::world(0x58))=tick;
        done=method<RoutineRun>(job.value,8)(job.value,&world,woody.value);
        if(tick==1)check(!done&&pathStore.actors[2].actor==woody.value&&pathStore.actors[2].job==job.value&&pathStore.actors[2].phase==4,"first run adopts the actor and starts the wait");
    }
    check(done,"the authored wait ends and the route reports finished");
    clearJobs(woody.value);pathStore.clear();queueOriginal=saved;
    check(extraActors[2].empty(),"clearing the store forgets the extra actors");
}
static void testPathLoading() {
    stage="neighbor_path level loading and central storage";
    NativeStrings strings;Ref level,levelName;
    native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
    World world;field<void*>(&world,4)=level.value;
    levelName.value=makeString(L"level_mail");field<void*>(&world,GameBuild::world(0x6c))=levelName.value;
    wchar_t temporary[MAX_PATH]{};check(GetTempPathW(_countof(temporary),temporary)>0,"path load test has isolated directory");
    std::wstring root=std::wstring(temporary)+L"WoodyPathLoad-"+std::to_wstring(GetCurrentProcessId());
    check(pathDirectory(root),"path load test root created");
    pathsRootOverride=root+L"\\data";pathsFallbackOverride=root+L"\\fallback";pathsEnabled=true;
    loadNeighborPath(&world,true);
    std::wstring file=pathsRootOverride+L"\\level_mail\\neighbor_path.xml";
    const auto json=file.substr(0,file.size()-3)+L"json";
    std::string bytes,error;
    check(PathXml::read(json,bytes,error)&&bytes==jsonPathTemplate(L"level_mail"),"level setup creates its JSON file");
    check(pathStore.config.actors[0].expanded&&pathStore.config.actors[1].expanded,"generated file loads both expanded schedules");
    auto write=[&](const std::wstring& name,const std::string& content) {
        HANDLE handle=CreateFileW(name.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
        check(handle!=INVALID_HANDLE_VALUE,"test editor opens isolated file");DWORD wrote=0;
        check(WriteFile(handle,content.data(),static_cast<DWORD>(content.size()),&wrote,nullptr)&&wrote==content.size(),"test editor saves isolated XML");CloseHandle(handle);
    };
    check(DeleteFileW(json.c_str()),"initial JSON removed for the old-XML test");
    // The XML schedule format is retired: an old neighbor_path.xml is neither read nor changed.
    const std::string oldXml=legacyPathTemplate(L"level_mail")+"<!-- authored -->\n";
    write(file,oldXml);loadNeighborPath(&world,true);
    check(PathXml::read(json,bytes,error)&&bytes==jsonPathTemplate(L"level_mail")&&pathStore.config.actors[0].expanded,"an old XML file is ignored and the JSON file is generated");
    check(PathXml::read(file,bytes,error)&&bytes==oldXml,"an old XML file is never changed");
    check(DeleteFileW(file.c_str())&&DeleteFileW(json.c_str()),"old XML fixture removed");
    const std::string edited="{\"version\":1,\"actors\":[{\"actor\":\"neighbor\",\"loop\":false,\"paths\":[{\"name\":\"main\",\"steps\":[{\"do\":\"wait\",\"time\":17}]}]}]}";
    write(json,edited);loadNeighborPath(&world,true);
    bool seventeen=false;for(const auto& step:pathStore.config.actors[0].steps)if(step.kind==PathXml::Kind::Wait&&step.time==17)seventeen=true;
    check(seventeen&&pathStore.config.actors[0].present&&!pathStore.config.actors[1].present,"level restart loads edited JSON and leaves the omitted actor native");
    loadNeighborPath(&world,true);check(PathXml::read(json,bytes,error)&&bytes==edited,"repeated level setup preserves authored JSON");
    write(json,"{broken json");loadNeighborPath(&world,true);
    check(!pathStore.config.actors[0].present&&!pathStore.config.actors[1].present,"broken JSON atomically falls back to native schedules");
    check(PathXml::read(json,bytes,error)&&bytes=="{broken json","malformed authored JSON is never overwritten");
    check(DeleteFileW(json.c_str()),"invalid isolated JSON removed");
    check(RemoveDirectoryW((pathsRootOverride+L"\\level_mail").c_str())&&RemoveDirectoryW(pathsRootOverride.c_str()),"primary test paths removed");
    pathsRootOverride=root+L"\\blocked";write(pathsRootOverride,"not a directory");
    loadNeighborPath(&world,true);
    std::wstring fallback=pathsFallbackOverride+L"\\level_mail\\neighbor_path.json";
    check(!pathExists(fallback)&&!pathStore.config.actors[0].present,
        "blocked central storage retains native behavior without generating files elsewhere");
    pathsEnabled=false;pathStore.clear();
    check(DeleteFileW(pathsRootOverride.c_str())&&RemoveDirectoryW(root.c_str()),"all path loading fixtures cleaned");
    check(pathDirectory(root),"isolated archive fixture directory created");
    pathsRootOverride=root+L"\\paths.bnd";pathsFallbackOverride=root+L"\\fallback";
    ModStorage::testDocuments=root+L"\\Documents";
    check(pathDirectory(pathsFallbackOverride+L"\\level_mail"),"old fallback path fixture created");
    const auto authored=jsonPathTemplate(L"level_mail")+" \n";
    write(pathsFallbackOverride+L"\\level_mail\\neighbor_path.json",authored);
    auto archiveFile=preparePathFile(pathsRootOverride,L"level_mail");
    check(!archiveFile.empty()&&PathXml::read(archiveFile,bytes,error)&&bytes==authored,"archive imports authored JSON from legacy fallback before generating defaults");
    auto generated=preparePathFile(pathsRootOverride,L"custom_archive");
    check(!generated.empty()&&ModResources::exists(pathsRootOverride,L"custom_archive/neighbor_path.json"),"new unknown level JSON generated inside BND");
    check(PathXml::read(preparePathFile(pathsRootOverride,L"level_mail"),bytes,error)&&bytes==authored,"archived authored JSON preserved on repeated setup");
    std::filesystem::remove_all(std::filesystem::path(root)); // Exact fixture root recreated above after its earlier cleanup.
    ModStorage::testDocuments.clear();
    pathsRootOverride.clear();pathsFallbackOverride.clear();
}
static void testNscLoading() {
    stage="Re:Neighbour routine.nsc loading and priority";
    NativeStrings strings;Ref level,levelName;
    native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
    World world;field<void*>(&world,4)=level.value;
    levelName.value=makeString(L"level_peep");field<void*>(&world,GameBuild::world(0x6c))=levelName.value;
    wchar_t temporary[MAX_PATH]{};check(GetTempPathW(_countof(temporary),temporary)>0,"nsc load test has isolated directory");
    std::wstring root=std::wstring(temporary)+L"WoodyNscLoad-"+std::to_wstring(GetCurrentProcessId());
    std::filesystem::remove_all(std::filesystem::path(root));
    check(pathDirectory(root),"nsc load test root created");
    std::string fixture,error,bytes;
    check(PathXml::read(L"nsc-fixtures\\level_peep.nsc",fixture,error),"Re:Neighbour level_peep fixture is readable");
    auto write=[&](const std::wstring& name,const std::string& content) {
        std::filesystem::create_directories(std::filesystem::path(name).parent_path());
        HANDLE handle=CreateFileW(name.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
        check(handle!=INVALID_HANDLE_VALUE,"nsc test writes an isolated file");DWORD wrote=0;
        check(WriteFile(handle,content.data(),static_cast<DWORD>(content.size()),&wrote,nullptr)&&wrote==content.size(),"nsc test saves an isolated file");CloseHandle(handle);
    };
    const bool enabled=pathsEnabled;pathsEnabled=true;
    // Loose files: the ReNeighbour folder next to the level folders.
    pathsRootOverride=root+L"\\data";pathsFallbackOverride=root+L"\\fallback";
    write(pathsRootOverride+L"\\ReNeighbour\\level_peep\\routine.nsc",fixture);
    loadNeighborPath(&world,true);
    check(pathStore.config.actors[0].present&&pathStore.config.actors[1].present
        &&pathStore.config.actors[0].labels.count(L"s2")&&pathStore.config.actors[1].labels.count(L"s8"),
        "ReNeighbour/level_peep/routine.nsc loads for both neighbours");
    check(!pathExists(pathsRootOverride+L"\\level_peep\\neighbor_path.json"),"no JSON is generated while a routine.nsc is used");
    // Our own template never shadows it.
    write(pathsRootOverride+L"\\level_peep\\neighbor_path.json",jsonPathTemplate(L"level_peep"));
    loadNeighborPath(&world,true);
    check(pathStore.config.actors[0].labels.count(L"s2")&&!pathStore.config.actors[0].labels.count(L"s20"),
        "an untouched generated JSON does not shadow routine.nsc");
    // An edited JSON of ours wins.
    write(pathsRootOverride+L"\\level_peep\\neighbor_path.json",
        "{\"version\":1,\"actors\":[{\"actor\":\"neighbor\",\"paths\":[{\"name\":\"main\",\"steps\":[{\"do\":\"wait\",\"time\":17}]}]}]}");
    loadNeighborPath(&world,true);
    check(pathStore.config.actors[0].present&&!pathStore.config.actors[1].present&&pathStore.config.actors[0].steps.size()>0
        &&!pathStore.config.actors[0].labels.count(L"s2"),"an edited neighbor_path.json wins over routine.nsc");
    // The level's own routine.nsc beats the ReNeighbour copy.
    check(DeleteFileW((pathsRootOverride+L"\\level_peep\\neighbor_path.json").c_str()),"edited JSON removed");
    std::string own=fixture;
    const auto at=own.find("think(\"sofa\")");
    check(at!=own.npos,"fixture has a sofa thought");
    own.replace(at,13,"think(\"binoculars\")");
    write(pathsRootOverride+L"\\level_peep\\routine.nsc",own);
    loadNeighborPath(&world,true);
    bool thinksBinoculars=false;
    for(const auto& step:pathStore.config.actors[0].steps)thinksBinoculars|=step.kind==PathXml::Kind::Activity&&step.name==L"binoculars";
    check(pathStore.config.actors[0].present&&thinksBinoculars,"<level>/routine.nsc is read before ReNeighbour/<level>/routine.nsc");
    // A broken routine falls back to the native schedule without touching the file.
    write(pathsRootOverride+L"\\level_peep\\routine.nsc","level \"level_peep\"\nstep 0:\n    do(act(\"a\"))\n");
    loadNeighborPath(&world,true);
    check(!pathStore.config.actors[0].present&&!pathStore.config.actors[1].present,"a routine.nsc with an error keeps the native schedule");
    check(PathXml::read(pathsRootOverride+L"\\level_peep\\routine.nsc",bytes,error)&&bytes.find("do(act(\"a\"))")!=bytes.npos,"a broken routine.nsc is never overwritten");
    // A routine for another level is refused.
    write(pathsRootOverride+L"\\level_peep\\routine.nsc","level \"level_bath\"\nstep 0:\n    pass\n");
    loadNeighborPath(&world,true);
    check(!pathStore.config.actors[0].present,"a routine.nsc written for another level is refused");
    // Archive: ReNeighbour inside the shared modloader.bnd.
    std::filesystem::remove_all(std::filesystem::path(root));check(pathDirectory(root),"nsc archive fixture root created");
    pathsRootOverride=root+L"\\paths.bnd";
    check(ModResources::ensure(pathsRootOverride,L"ReNeighbour/level_peep/routine.nsc",fixture),"routine.nsc is placed in the archive");
    auto file=preparePathFile(pathsRootOverride,L"level_peep");
    check(!file.empty()&&file.size()>4&&file.substr(file.size()-4)==L".nsc"&&PathXml::read(file,bytes,error)&&bytes==fixture,
        "archive: ReNeighbour/<level>/routine.nsc is selected");
    check(!ModResources::exists(pathsRootOverride,L"level_peep/neighbor_path.json"),"archive: no JSON is generated beside a routine.nsc");
    loadNeighborPath(&world,true);
    check(pathStore.config.actors[0].labels.count(L"s2")&&pathStore.config.actors[1].labels.count(L"s2"),"archive: the routine loads");
    check(ModResources::ensure(pathsRootOverride,L"level_peep/neighbor_path.json",
        "{\"version\":1,\"actors\":[{\"actor\":\"neighbor\",\"paths\":[{\"name\":\"main\",\"steps\":[{\"do\":\"wait\",\"time\":5}]}]}]}"),"edited JSON placed in the archive");
    file=preparePathFile(pathsRootOverride,L"level_peep");
    check(file.size()>5&&file.substr(file.size()-5)==L".json","archive: an edited JSON wins over routine.nsc");
    // Loose folders beside the archive: <level>\routine.nsc and ReNeighbour\<level>\routine.nsc.
    std::filesystem::remove(std::filesystem::path(pathsRootOverride));
    check(ModResources::ensure(pathsRootOverride,L"level_peep/neighbor_path.json",jsonPathTemplate(L"level_peep")),"fresh archive with an untouched template JSON");
    write(root+L"\\ReNeighbour\\level_peep\\routine.nsc",fixture);
    file=preparePathFile(pathsRootOverride,L"level_peep");
    check(file==root+L"\\ReNeighbour\\level_peep\\routine.nsc","loose ReNeighbour\\<level>\\routine.nsc beside the archive is read");
    write(root+L"\\level_peep\\routine.nsc",fixture);
    file=preparePathFile(pathsRootOverride,L"level_peep");
    check(file==root+L"\\level_peep\\routine.nsc","loose <level>\\routine.nsc beside the archive wins over ReNeighbour");
    loadNeighborPath(&world,true);
    check(pathStore.config.actors[0].labels.count(L"s2")&&pathStore.config.actors[1].labels.count(L"s2"),"loose routine loads for both neighbours");
    std::filesystem::remove_all(std::filesystem::path(root));
    pathsRootOverride.clear();pathsFallbackOverride.clear();pathsEnabled=enabled;pathStore.clear();
}
static void testCustomPath(bool separateLocks=false) {
    stage="neighbor_path native custom scheduler";
    NativeStrings strings;
    Ref level,messages,roomName,room,neighborName,secondName,neighbor,second,targetName,target,levelName;
    native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
    PianoWorld world;field<void*>(&world,4)=level.value;
    InvestigationEvents events;field<void*>(&world,0x10)=&events;
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&messages.value);
    field<void*>(&world,8)=messages.value;field<unsigned>(&world,GameBuild::world(0x84))=2;
    field<void*>(&world,0x30)=native<void*(__cdecl*)()>(0x42f620)();
    loadInvestigationObjects(&world);
    applyInvestigationXml(&world,"<?xml version='1.0'?><object name='kit/desk' gfx='desk'>"
        "<hotspot name='neighbor' offset='600/420'/><hotspot name='neighbor_out' offset='600/420'/>"
        "<action name='enter' actor='neighbor' actoranim='ms0' time='0' noise='0'/>"
        "<action name='read' actor='neighbor' actoranim='search' actornextanim='ms2' time='200' noise='0'/>"
        "<action name='leave' actor='neighbor' actoranim='ms0' time='2' noise='0'/></object>");
    roomName.value=makeString(L"kit");levelName.value=makeString(L"custom_path");
    neighborName.value=makeString(L"neighbor");secondName.value=makeString(L"neighbor2");targetName.value=makeString(L"kit/desk");
    field<void*>(&world,GameBuild::world(0x6c))=levelName.value;
    POINT low{0,420},high{800,420};
    native<void*(__thiscall*)(void**,void**,const POINT*,const POINT*)>(0x42d220)(&room.value,&roomName.value,&low,&high);
    auto slot=native<void**(__thiscall*)(void*,void**)>(0x4339f0)(static_cast<BYTE*>(level.value)+0x10,&roomName.value);
    native<void(__thiscall*)(void**,void**)>(0x4615d0)(slot,&room.value);
    native<Lookup>(0x433030)(level.value,&neighbor.value,neighborName.value);
    native<Lookup>(0x433030)(level.value,&second.value,secondName.value);
    native<Lookup>(0x433030)(level.value,&target.value,targetName.value);
    check(neighbor.value&&second.value&&target.value,"real XML produces both neighbors and visit target");
    for(void* object:{neighbor.value,second.value,target.value}) {
        retain(room.value);field<void*>(object,0x1c)=room.value;field<unsigned>(object,0x14)|=0x20;
        field<int>(object,0x28)=0;field<int>(object,0x2c)=420;
    }
    field<int>(target.value,0x2c)=0;
    for(void* actor:{neighbor.value,second.value})native<void(__thiscall*)(void*,void*)>(0x41af70)(&world,actor);
    std::string program="<neighbor_path version='1' level='custom_path'><actor name='neighbor' loop='false'>"
        "<visit object='kit/desk' action='read' pause='5'/><wait time='3'/><move room='kit' position='200/420'/><wait time='0'/>"
        "<visit object='missing' action='read'/><wait time='100' ifobject='missing'/></actor>"
        "<actor name='neighbor2' loop='false'><visit object='kit/desk' action='read'/><move room='kit' position='700/420'/></actor></neighbor_path>";
    if(separateLocks) {
        size_t first=program.find("action='read'");program.insert(first,"lock='first-lock' ");
        size_t secondVisit=program.find("action='read'",program.find("name='neighbor2'"));
        program.insert(secondVisit,"lock='second-lock' ");
    }
    configurePathFixture(&world,program);
    if(separateLocks) {
        // Exercise the public JSON frontend with real movement/use/leave jobs,
        // explicit start, an ordered action list, and two competing neighbors.
        const std::string json=R"JSON({"version":1,"level":"custom_path","actors":[
          {"actor":"neighbor","start":"read_desk","loop":false,"paths":[
            {"name":"unused","steps":[{"do":"wait","time":9999}]},
            {"name":"read_desk","steps":[
              {"do":"visit","object":"kit/desk","actions":["read","read"],"pause":5,"lock":"first-lock"},
              {"do":"wait","time":3},{"do":"move","room":"kit","position":"200/420"}],"next":null}]},
          {"actor":"neighbor2","loop":false,"paths":[{"name":"read_desk","steps":[
            {"do":"visit","object":"kit/desk","actions":["read","read"],"lock":"second-lock"},
            {"do":"move","room":"kit","position":"700/420"}],"next":null}]}]})JSON";
        std::string error;check(NeighborPathJson::parse(json,L"custom_path",pathStore.config,error),"native fixture loads named JSON paths");
    }
    for(void* actor:{neighbor.value,second.value})ensurePathCarrier(&world,actor);
    check(hasNativeRoutine(neighbor.value)&&hasNativeRoutine(second.value),"new level receives independent serialized stock carriers");
    bool walked=false,firstRead=false,secondRead=false,waited=false;unsigned firstUse=0,secondUse=0;
    for(unsigned tick=0;tick<1600&&(hasJobs(neighbor.value)||hasJobs(second.value));++tick) {
        ++field<unsigned>(&world,GameBuild::world(0x58));native<void(__thiscall*)(void*)>(0x41b000)(&world);
        walked|=field<int>(neighbor.value,0x28)>0&&field<int>(neighbor.value,0x28)<600;
        bool reading1=pianoAnimation(neighbor.value)==L"search",reading2=pianoAnimation(second.value)==L"search";
        check(!(reading1&&reading2),"custom visits cannot use shared object concurrently");
        if(reading1) { firstRead=true;++firstUse; }
        if(reading2) { secondRead=true;++secondUse; }
        waited|=claims[1].waiting!=nullptr;
    }
    check(walked&&firstRead&&secondRead&&waited,"native path walks, executes authored actions and waits for peer");
    check(firstUse>=200&&secondUse>=200,"native action duration retained from objects.xml");
    if(separateLocks)check(firstUse>=400&&secondUse>=400,"JSON action arrays execute repeated actions for both neighbors");
    check(!hasJobs(neighbor.value)&&!hasJobs(second.value),"loop=false finishes both authored paths");
    if(field<int>(neighbor.value,0x28)!=200||field<int>(second.value,0x28)!=700)
        std::cerr<<"path waypoint x="<<field<int>(neighbor.value,0x28)<<","<<field<int>(second.value,0x28)<<"\n";
    check(field<int>(neighbor.value,0x28)==200&&field<int>(second.value,0x28)==700,"both paths reach their independent room-local waypoints");
    check(!field<void*>(neighbor.value,0x30)&&!field<void*>(second.value,0x30),"object leave completes before custom route ends");
    check(!claims[0].owned&&!claims[1].owned,"ending paths release object ownership");
    if(!separateLocks) {
        configurePathFixture(&world,"<neighbor_path version='1'><actor name='neighbor' loop='false'>"
            "<move room='kit' position='100/420'/></actor></neighbor_path>");
        ensurePathCarrier(&world,neighbor.value);
        for(unsigned tick=0;tick<8;++tick) {
            ++field<unsigned>(&world,GameBuild::world(0x58));native<Update>(0x42f2d0)(neighbor.value,&world);
        }
        check(field<int>(neighbor.value,0x28)>100,"authored move is interrupted before arrival");
        native<Interrupt>(0x431cc0)(neighbor.value,&world,nullptr,2);
        check(hasNativeRoutine(neighbor.value),"reaction-priority interrupt retains authored scheduler");
        for(unsigned tick=0;tick<150&&hasJobs(neighbor.value);++tick) {
            ++field<unsigned>(&world,GameBuild::world(0x58));native<Update>(0x42f2d0)(neighbor.value,&world);
        }
        check(field<int>(neighbor.value,0x28)==100&&!hasJobs(neighbor.value),"interrupted native move resumes and reaches authored waypoint");
        configurePathFixture(&world,"<neighbor_path version='1'><actor name='neighbor' loop='false'>"
            "<visit object='kit/desk' action='read'/><move room='kit' position='100/420'/></actor></neighbor_path>");
        ensurePathCarrier(&world,neighbor.value);
        unsigned ticks=0;
        for(;ticks<250&&pianoAnimation(neighbor.value)!=L"search";++ticks) {
            ++field<unsigned>(&world,GameBuild::world(0x58));native<Update>(0x42f2d0)(neighbor.value,&world);
        }
        check(ticks<250&&pathStore.actors[0].phase==2,"interrupt test reaches authored object action");
        void* child=pathPendingChild(&world,neighbor.value);
        check(child!=nullptr,"authored action retains its pending native child");
        // Stock object actions can refuse cancellation. Also model an
        // interruptible priority-2 action stack to exercise successful removal.
        for(void* pending:jobs(neighbor.value)) {
            if(pending==pathStore.actors[0].job)break;
            field<BYTE>(pending,4)=1;field<unsigned>(pending,8)=2;
        }
        native<Interrupt>(0x431cc0)(neighbor.value,&world,nullptr,2);
        bool cancelled=child&&!queued(neighbor.value,child);unsigned readTicks=0;
        if(!cancelled||pathStore.actors[0].phase!=0||pathStore.actors[0].cursor!=0)
            std::cerr<<"use interrupt cancelled="<<cancelled<<" phase="<<pathStore.actors[0].phase<<" cursor="<<pathStore.actors[0].cursor<<"\n";
        check(cancelled&&pathStore.actors[0].phase==0&&pathStore.actors[0].cursor==0,"successful use interruption retries same XML step");
        for(ticks=0;ticks<500&&hasJobs(neighbor.value);++ticks) {
            ++field<unsigned>(&world,GameBuild::world(0x58));native<Update>(0x42f2d0)(neighbor.value,&world);
            if(pianoAnimation(neighbor.value)==L"search")++readTicks;
        }
        check(readTicks>=200,"cancelled use retries its complete native action before advancing");
        check(!hasJobs(neighbor.value)&&field<int>(neighbor.value,0x28)==100&&!field<void*>(neighbor.value,0x30),"authored path recovers from use interruption and exits object");
    }
    configurePathFixture(&world,"<neighbor_path version='1'><actor name='neighbor'><wait time='3'/></actor></neighbor_path>");
    ensurePathCarrier(&world,neighbor.value);
    for(unsigned tick=0;tick<12;++tick) {
        ++field<unsigned>(&world,GameBuild::world(0x58));native<Update>(0x42f2d0)(neighbor.value,&world);
    }
    check(hasNativeRoutine(neighbor.value),"loop=true repeats waiting schedule");
    clearJobs(neighbor.value);clearJobs(second.value);pathStore.clear();
    void* head=field<void*>(&world,0x30);
    for(void* node=field<void*>(head,0);node!=head;) { void* next=field<void*>(node,0);release(field<void*>(node,8));freeNative(node);node=next; }
    freeNative(head);
}
