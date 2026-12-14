#pragma once

// Animal scenarios execute real Loader actions, native animal AI, alarm
// delivery and actor queues without the game entry point, renderer or input.
static void animalAlarmObjects(void* world) {
    applyInvestigationXml(world,"<?xml version='1.0'?>"
        "<actor name='neighbor' gfx='neighbor' hotspot='0/0'>"
        "<speed name='mg1' speed='8' start='8' noise='0'/>"
        "<speed name='mg3' speed='8' start='8' noise='0'/>"
        "<action name='search' actor='neighbor' actoranim='search' actornextanim='ms2' time='3' noise='0'/>"
        "<action name='shout0_light' actor='neighbor' actoranim='shout0_light' actornextanim='ms0' time='5' noise='0'/>"
        "<action name='shout2' actor='neighbor' actoranim='shout2' actornextanim='ms0' time='5' noise='0'/></actor>"
        "<actor name='neighbor2' gfx='neighbor' hotspot='0/0'>"
        "<speed name='mg1' speed='8' start='8' noise='0'/>"
        "<speed name='mg3' speed='8' start='8' noise='0'/>"
        "<action name='search' actor='neighbor2' actoranim='search' actornextanim='ms2' time='3' noise='0'/>"
        "<action name='shout0_light' actor='neighbor2' actoranim='shout0_light' actornextanim='ms0' time='5' noise='0'/>"
        "<action name='shout2' actor='neighbor2' actoranim='shout2' actornextanim='ms0' time='5' noise='0'/></actor>"
        "<actor name='chili' gfx='chili' hotspot='0/0'><hotspot name='neighbor' offset='0/0'/>"
        "<action name='wakeup' actor='chili' actoranim='wakeup' actornextanim='ms1' time='3' noise='0'/>"
        "<action name='fallasleep' actor='chili' actoranim='fallasleep' actornextanim='ms0' time='3' noise='0'/>"
        "<action name='bark1' actor='chili' actoranim='bark1' actornextanim='ms1' time='3' noise='0'/>"
        "<action name='bark3' actor='chili' actoranim='bark3' actornextanim='ms3' time='3' noise='0'/>"
        "<action name='whine1' actor='chili' actoranim='whine1' actornextanim='ms1' time='3' noise='0'/>"
        "<action name='whine3' actor='chili' actoranim='whine3' actornextanim='ms3' time='3' noise='0'/></actor>"
        "<actor name='dog' gfx='dog' hotspot='0/0'><hotspot name='neighbor' offset='0/0'/>"
        "<action name='wakeup' actor='dog' actoranim='wakeup' actornextanim='ms1' time='3' noise='0'/>"
        "<action name='fallasleep' actor='dog' actoranim='fallasleep' actornextanim='ms0' time='3' noise='0'/>"
        "<action name='bark1' actor='dog' actoranim='bark1' actornextanim='ms1' time='3' noise='0'/>"
        "<action name='bark3' actor='dog' actoranim='bark3' actornextanim='ms3' time='3' noise='0'/>"
        "<action name='whine1' actor='dog' actoranim='whine1' actornextanim='ms1' time='3' noise='0'/>"
        "<action name='whine3' actor='dog' actoranim='whine3' actornextanim='ms3' time='3' noise='0'/></actor>");
}

static void* alarmArgumentWorld;
static void* alarmArgumentActor;
static void* alarmArgumentRoom;
static void __cdecl alarmArgumentRecorder(void* world,void* actor,void* room) {
    alarmArgumentWorld=world;alarmArgumentActor=actor;alarmArgumentRoom=room;
}
static void testAlarmArguments() {
    stage="native alarm completion argument contract";
    NearestAlarmFixture f;
    auto saved=PetAlarm::alarmReactionOriginal;
    PetAlarm::alarmReactionOriginal=&alarmArgumentRecorder;
    for(void* actor:{f.first.value,f.second.value})for(const auto& room:f.names) {
        native<void(__cdecl*)(void*,void*,void*)>(0x471940)(&f.world,actor,room.value);
        check(alarmArgumentWorld==&f.world&&alarmArgumentActor==actor&&alarmArgumentRoom==room.value,
            "production alarm detour preserves world, actor and source room");
    }
    PetAlarm::alarmReactionOriginal=saved;
}
static std::string legacyAlarmJson(const std::wstring& level,unsigned start) {
    std::string text=jsonPathTemplate(level);
    for(unsigned entry:{start,start+1}) {
        const std::string state="\"state\": "+std::to_string(entry)+",";
        const std::string resume="\"resume\": \"$resume_state\"";
        size_t position=0;unsigned replaced=0;
        while((position=text.find(state,position))!=text.npos) {
            const auto next=text.find("\"next\": {",position);
            const auto value=text.find(resume,next);
            check(next!=text.npos&&value!=text.npos,"legacy alarm fixture finds its generated next edge");
            const std::string old="\"resume\": "+std::to_string(start);
            text.replace(value,resume.size(),old);position=value+old.size();++replaced;
        }
        check(replaced==2,"legacy JSON fixture changes only two actors' alarm edges");
    }
    return text;
}
static std::string legacyAlarmXml(const std::wstring& level,unsigned start) {
    std::string text=pathTemplate(level);
    for(unsigned entry:{start+1,start+2}) {
        const std::string prefix="<goto label=\"s"+std::to_string(entry)+"\" checkpoint=\"$state\" resume=\"";
        const std::string current=prefix+"$resume_state\"/>";
        const std::string old=prefix+std::to_string(start)+"\"/>";
        size_t position=0;unsigned replaced=0;
        while((position=text.find(current,position))!=text.npos) {
            text.replace(position,current.size(),old);position+=old.size();++replaced;
        }
        check(replaced==2,"legacy XML fixture changes only two actors' alarm edges");
    }
    return text;
}
static void testAnimalAlarm(const std::wstring& level,int who,const wchar_t* animal,unsigned format) {
    stage="native animal alarm returns from generated and legacy routes";
    NearestAlarmFixture f;
    clearJobs(f.first.value);clearJobs(f.second.value);
    animalAlarmObjects(&f.world);
    auto lookup=[&](Ref& out,const wchar_t* name) {
        Ref key;key.value=makeString(name);release(out.value);out.value=nullptr;
        lookupOriginal(f.level.value,&out.value,key.value);check(out.value!=nullptr,"animal alarm fixture actor exists");
    };
    lookup(f.first,L"neighbor");lookup(f.second,L"neighbor2");
    Ref pet,woody,brain;lookup(woody,L"woody");
    void* actor=who?f.second.value:f.first.value;
    void* peer=who?f.first.value:f.second.value;
    f.place(actor,0,100);f.place(peer,1,300);f.place(woody.value,2,100);
    if(animal) {
        lookup(pet,animal);f.place(pet.value,0,600);
        native<void**(__cdecl*)(void**)>(0x446730)(&brain.value);
        field<unsigned>(brain.value,0x10)=2;queueOriginal(pet.value,brain.value,&f.world,false);
    }
    const bool art=level==L"level_art";
    const unsigned start=art?20:21,returnEntry=art?7:1;
    f.setup(art?0x4431e0:0x44f620);
    const auto* profile=PetAlarm::profile(f.routinesForActors[who].value);
    const unsigned resume=0x14; /* art class lost a field before 0x18 in Build 84 */
    for(auto& routine:f.routinesForActors) {
        field<unsigned>(routine.value,PetAlarm::stateOf(profile))=returnEntry;
        field<unsigned>(routine.value,PetAlarm::resumeOf(profile))=returnEntry;
        field<unsigned>(routine.value,resume)=returnEntry;
    }
    pathStore.clear();pathStore.world=&f.world;pathStore.level=f.level.value;pathStore.loaded=true;
    std::string error;
    const auto text=format==2?legacyAlarmXml(level,start):format==1?legacyAlarmJson(level,start):jsonPathTemplate(level);
    check(format==2?PathXml::parse(text,level,pathStore.config,error):NeighborPathJson::parse(text,level,pathStore.config,error),
        "generated or legacy alarm route parses through the production frontend");
    const unsigned repaired=NeighborPathCompatibility::repairAlarmReturn(pathStore.config);
    check(repaired==(format?4u:0u),"only legacy alarm return transitions receive compatibility repair");
    Ref alarm;alarm.value=makeString(L"alarm");
    unsigned shouts=0;std::wstring previous;
    for(unsigned cycle=0;cycle<2;++cycle) {
        check(native<PetAlarm::AlarmDelivery>(0x432710)(actor,&f.world,alarm.value,f.names[0].value,0x100),
            "native alarm delivery accepts the selected actor");
        check(fileState(art?routeArt:7,field<unsigned>(f.routinesForActors[who].value,PetAlarm::stateOf(profile)))==start,
            "native alarm handler enters the expected event route");
        for(unsigned tick=0;tick<400;++tick) {
            ++field<unsigned>(&f.world,GameBuild::world(0x58));
            native<Update>(0x42f2d0)(actor,&f.world);
            if(pet.value)native<Update>(0x42f2d0)(pet.value,&f.world);
            native<void(__thiscall*)(void*,void*)>(0x45cd40)(&f.events,&f.world);
            const auto animation=pianoAnimation(actor);
            if(animation!=previous&&(animation==L"shout0_light"||animation==L"shout2"))++shouts;
            previous=animation;
            if(field<unsigned>(f.routinesForActors[who].value,PetAlarm::stateOf(profile))==returnEntry)break;
        }
        check(field<unsigned>(f.routinesForActors[who].value,PetAlarm::stateOf(profile))==returnEntry&&shouts==cycle+1,
            "one alarm causes one scold and returns to the interrupted schedule");
        check(field<unsigned>(f.routinesForActors[who].value,resume)==returnEntry&&field<unsigned>(actor,0x38)==0,
            "alarm completion preserves saved activity and clears running");
        check(field<unsigned>(f.routinesForActors[1-who].value,PetAlarm::stateOf(profile))==returnEntry
            &&field<int>(peer,0x28)==300&&pianoAnimation(peer).empty(),
            "responding actor does not move or animate the other neighbor");
        if(pet.value)check(field<int>(actor,0x28)==600,"responding neighbor reaches the native animal hotspot");
    }
    clearJobs(f.first.value);clearJobs(f.second.value);
    if(pet.value)clearJobs(pet.value);
    pathStore.clear();claims[0]={};claims[1]={};
}
static void testLegacyAlarmLoading() {
    stage="old authored alarm files load without disk changes";
    NearestAlarmFixture f;
    wchar_t temporary[MAX_PATH]{};
    check(GetTempPathW(_countof(temporary),temporary)>0,"alarm loading fixture has a temporary directory");
    const auto root=std::wstring(temporary)+L"WoodyAlarmLoad-"+std::to_wstring(GetCurrentProcessId());
    check(pathsRootOverride.empty(),"alarm loading test owns an isolated path override");
    pathsRootOverride=root;const bool enabled=pathsEnabled;pathsEnabled=true;
    for(const wchar_t* level:{L"level_art",L"level_fitness"}) {
        Ref name;name.value=makeString(level);field<void*>(&f.world,GameBuild::world(0x6c))=name.value;
        const unsigned start=wcscmp(level,L"level_art")?21:20;
        std::string text=legacyAlarmJson(level,start);
        {
            const auto position=text.find("\"steps\": [");check(position!=text.npos,"authored JSON has editable steps");
            text.insert(position+10,"{\"do\":\"wait\",\"time\":17},");
        }
        const auto file=pathFile(root,level);
        check(PathXml::createOnce(file,text),"isolated authored legacy file is saved");
        loadNeighborPath(&f.world,true);
        check(pathStore.config.level==level&&NeighborPathCompatibility::repairAlarmReturn(pathStore.config)==0,
            "production file loader has already repaired old alarm returns");
        unsigned repairedEdges=0;bool pause=false;
        for(const auto& actor:pathStore.config.actors)for(const auto& step:actor.steps) {
            if(step.kind==PathXml::Kind::Wait&&step.time==17)pause=true;
            if(step.kind==PathXml::Kind::Goto&&step.resume==L"$resume_state") {
                auto destination=actor.labels.find(step.label);
                if(destination!=actor.labels.end()) {
                    const auto entry=actor.steps[destination->second].entry;
                    if(entry==start+1||entry==start+2)++repairedEdges;
                }
            }
        }
        check(pause&&repairedEdges==4,"authored pause survives while all four legacy alarm edges are repaired");
        std::string bytes,error;
        check(PathXml::read(file,bytes,error)&&bytes==text,"existing JSON/XML remains byte-for-byte unchanged");
        check(DeleteFileW(file.c_str())!=0,"isolated authored file removed");
        check(RemoveDirectoryW((root+L"\\"+level).c_str())!=0,"isolated level directory removed");
        pathStore.clear();
    }
    check(RemoveDirectoryW(root.c_str())!=0,"isolated alarm loading directory removed");
    pathsRootOverride.clear();pathsEnabled=enabled;
}
static void testAnimalAlarms() {
    testAlarmArguments();
    testLegacyAlarmLoading();
    for(const wchar_t* level:{L"level_art",L"level_fitness"})
        for(int who=0;who<2;++who)for(const wchar_t* animal:{L"chili",L"dog",static_cast<const wchar_t*>(nullptr)})
            for(unsigned format=0;format<3;++format)testAnimalAlarm(level,who,animal,format);
    check(PetAlarm::alarmClaims.empty(),"animal alarm regression releases all retained owners");
}
