#pragma once

// Uses the existing console PE/Loader fixtures in second-neighbor/test_native.cpp.
// Rendering and the final animal reaction are omitted; piano Run, XML actions,
// interruption, leaving the object and the script return are native game code.
struct PianoWorld {
    virtual void addRef() { ++references; }
    virtual void dropRef() { --references; }
    virtual void unused8() {}
    virtual void unusedC() {}
    virtual void unused10() {}
    virtual void unused14() {}
    virtual void unused18() {}
    virtual void** levelName(void** out) { *out=field<void*>(this,0x6c);retain(*out);return out; }
    virtual void motion(void* value,bool) { lastMotion=value;++motionChanges; }
    virtual void unused24() {}
    virtual void stopInput() {}
    virtual void unused2c() {}
    virtual void unused30() {}
    virtual void unused34() {}
    virtual void unused38() {}
    virtual void unused3c() {}
    virtual void follow(void*,bool) {}
    BYTE data[0x98]{};
    unsigned references=1;
    void* lastMotion=nullptr;
    unsigned motionChanges=0;
};
struct PianoEvents {
    virtual void addRef() {}
    virtual void dropRef() {}
    BYTE data[0x30]{};
};
static unsigned pianoReactions;
static void __cdecl pianoReaction(void*,void* actor,void*) {
    field<unsigned>(actor,0x38)=0; ++pianoReactions;
}
static std::wstring pianoAnimation(void* actor) {
    Ref value; native<void**(__thiscall*)(void*,void**)>(0x42f590)(actor,&value.value);
    return value.value?stringText(value.value):L"";
}
static void pianoObjects(void* world) {
    FileSystem fs; Screen screen;
    fs.text="<?xml version='1.0'?>\r\n<actor name='neighbor' gfx='neighbor' hotspot='460/425'>"
        "<speed name='mg1' speed='8' start='8' noise='0'/>"
        "<speed name='mg3' speed='8' start='8' noise='0'/>"
        "<speed name='mr1' speed='18' start='8' noise='0'/>"
        "<speed name='mr3' speed='18' start='8' noise='0'/>"
        "<action name='surprise' actor='neighbor' actoranim='surprise' actornextanim='ms0' time='2' noise='0'/></actor>"
        "<object name='lir/score' gfx='lir/score'>"
        "<hotspot name='neighbor' offset='670/410'/>"
        "<hotspot name='neighbor_out' offset='670/410'/>"
        "<action name='enter' actor='neighbor' actoranim='inv' objanim='play' time='0' noise='0'/>"
        "<action name='leave' actor='neighbor' actoranim='ms0' objanim='ms' time='0' noise='0'/>"
        "<action name='play_piano_normally' actor='neighbor' actoranim='inv' objanim='play' objnextanim='playslow_angry' time='71' noise='0'/>"
        "</object><actor name='kit/football' gfx='kit/football' hotspot='0/0'>"
        "<hotspot name='neighbor' offset='595/420'/>"
        "<action name='inv' actor='kit/football' actoranim='inv' actornextanim='inv' time='60' noise='0'/>"
        "<action name='fly_into_kitchen' actor='kit/football' objanim='flyin' time='0' noise='0'/>"
        "</actor><actor name='kit/bowlingball' gfx='kit/bowlingball' hotspot='0/0'/>";
    Ref parser,list;
    reinterpret_cast<void**(__cdecl*)(void**,void*,void*)>(loader+0x5680)(&parser.value,&fs,&screen);
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&list.value);
    reinterpret_cast<void(__thiscall*)(void*,void*,const char*)>(loader+0x4f70)(parser.value,list.value,"objects.xml");
    void* table[128]; for(auto& p:table)p=reinterpret_cast<void*>(&ignoreMessage);
    for(unsigned offset=0;offset<(GameBuild::b84?0x1b0u:0x1a8u);offset+=4) {
        void* fn=field<void*>(native<void*>(0x4e6cc8),offset);
        if(fn!=native<void*>(0x401000))table[offset/4]=fn;
    }
    BYTE receiver[0x18]{}; field<void*>(receiver,0)=table; field<void*>(receiver,0x14)=world;
    void* head=field<void*>(list.value,8);
    for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
        void* message=field<void*>(node,8);
        method<bool(__thiscall*)(void*,void*)>(message,8)(message,receiver);
    }
    release(field<void*>(receiver,8));
}
static void testPianoAlarm(bool investigate=false) {
    stage=investigate?"native piano investigate cancellation":"native piano alarm regression";
    NativeStrings strings;
    Ref level,messages,roomName,room,kitName,kit,neighborName,neighbor,scoreName,score,footballName,football,routine;
    native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
    PianoWorld world; field<void*>(&world,4)=level.value;
    PianoEvents events; void* sentinel[3]{sentinel,sentinel,nullptr};
    field<void*>(&events,0x14)=sentinel; field<void*>(&world,0x10)=&events;
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&messages.value);
    field<void*>(&world,8)=messages.value;
    pianoObjects(&world);
    roomName.value=makeString(L"lir");kitName.value=makeString(L"kit");
    neighborName.value=makeString(L"neighbor");scoreName.value=makeString(L"lir/score");
    footballName.value=makeString(L"kit/football");
    POINT low{0,410},high{800,410};
    for(auto pair:{std::make_pair(&room,&roomName),std::make_pair(&kit,&kitName)}) {
        native<void*(__thiscall*)(void**,void**,const POINT*,const POINT*)>(0x42d220)(
            &pair.first->value,&pair.second->value,&low,&high);
        void** slot=native<void**(__thiscall*)(void*,void**)>(0x4339f0)(
            static_cast<BYTE*>(level.value)+0x10,&pair.second->value);
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(slot,&pair.first->value);
    }
    native<Lookup>(0x433030)(level.value,&neighbor.value,neighborName.value);
    native<Lookup>(0x433030)(level.value,&score.value,scoreName.value);
    native<Lookup>(0x433030)(level.value,&football.value,footballName.value);
    check(neighbor.value&&score.value&&football.value,"piano XML creates real actors and actions");
    retain(room.value);field<void*>(neighbor.value,0x1c)=room.value;
    retain(room.value);field<void*>(score.value,0x1c)=room.value;
    // Model real level placement as well as its room pointer. Unplaced
    // templates must no longer be allowed to start an object interaction.
    field<unsigned>(neighbor.value,0x14)|=0x20;
    field<unsigned>(score.value,0x14)|=0x20;
    native<void(__thiscall*)(void*,void*)>(0x42efc0)(neighbor.value,scoreName.value);
    field<int>(neighbor.value,0x28)=670;field<int>(neighbor.value,0x2c)=410;
    field<void*>(&world,0x30)=native<void*(__cdecl*)()>(0x42f620)();
    native<void**(__cdecl*)(void**)>(0x457ce0)(&routine.value);
    field<unsigned>(routine.value,0xc)=4;
    native<Queue>(0x42f250)(neighbor.value,routine.value,&world,false);
    for(unsigned tick=0;tick<120;++tick) {
        native<Update>(0x42f2d0)(neighbor.value,&world);
        if(tick==2)check(pianoAnimation(neighbor.value)==L"inv"&&pianoAnimation(score.value)==L"play",
            "native piano sequence hides actor and draws seated neighbor through the object");
        if(tick>0&&jobs(neighbor.value).size()==1)break;
    }
    check(jobs(neighbor.value).size()==1&&field<unsigned>(routine.value,0xc)==5,
        "native piano sequence reaches interruptible wait");
    check(field<unsigned>(routine.value,0x10)==4&&field<unsigned>(routine.value,0x14)==20,
        "native piano Run distinguishes local replay 4 from remote return 20");
    check(pianoAnimation(neighbor.value)==L"inv"&&pianoAnimation(score.value)==L"playslow_angry",
        "piano remains seated while waiting for football");
    BYTE reactionBytes[5];memcpy(reactionBytes,native<void*>(0x471940),5);
    jump(native<BYTE*>(0x471940),reinterpret_cast<void*>(&pianoReaction));pianoReactions=0;
    Ref investigationName;
    if(investigate)investigationName.value=makeString(L"investigate@0@missing");
    void* behavior=investigate?investigationName.value:*native<void**>(0x524488);
    check(native<Trigger>(0x432320)(neighbor.value,&world,behavior,roomName.value,0x100),
        "native dispatcher accepts alarm while seated at piano");
    check(field<unsigned>(routine.value,0xc)==20,
        "alarm uses native remote return rather than replaying piano from the alarm room");
    bool sawSurprise=false;
    for(unsigned tick=0;tick<12&&(PetAlarm::active(neighbor.value)||PetAlarm::investigating(neighbor.value));++tick) {
        native<Update>(0x42f2d0)(neighbor.value,&world);
        sawSurprise|=pianoAnimation(neighbor.value)==L"surprise";
    }
    check(!PetAlarm::active(neighbor.value)&&!PetAlarm::investigating(neighbor.value)
        &&pianoReactions==(investigate?0u:1u),"piano interruption completes exactly the selected behavior");
    if(investigate)check(sawSurprise,"expired investigation finishes native piano leave before actor-local surprise");
    check(!field<void*>(neighbor.value,0x30)&&pianoAnimation(neighbor.value)==L"ms0"
        &&pianoAnimation(score.value)==L"ms","native departure frees piano and restores visible neighbor");
    check(field<unsigned>(routine.value,0xc)==8,"native return 20 resumes approach to the active football");
    check(field<unsigned>(routine.value,0x10)==8&&field<unsigned>(routine.value,0x14)==8,
        "normal route resumes with consistent football checkpoints");
    memcpy(native<void*>(0x471940),reactionBytes,5);FlushInstructionCache(GetCurrentProcess(),native<void*>(0x471940),5);
    clearJobs(neighbor.value);clearJobs(football.value);
    // The repair continuation is another in-place restart: native case3 must
    // return through approach1 after an alarm rather than enter the piano directly.
    field<unsigned>(routine.value,0xc)=3;
    method<bool(__thiscall*)(void*,void*,void*)>(routine.value,8)(routine.value,&world,neighbor.value);
    check(field<unsigned>(routine.value,0x10)==3&&field<unsigned>(routine.value,0x14)==1,
        "native repaired-score continuation also distinguishes local and remote restart");
    native<Queue>(0x42f250)(neighbor.value,routine.value,&world,false);
    check(native<Trigger>(0x432320)(neighbor.value,&world,behavior,roomName.value,0x100),
        "native dispatcher accepts repaired-score alarm");
    check(field<unsigned>(routine.value,0xc)==1,"repaired-score alarm returns through piano approach");
    clearJobs(neighbor.value);
    void* head=field<void*>(&world,0x30);
    for(void* node=field<void*>(head,0);node!=head;) {
        void* next=field<void*>(node,0);release(field<void*>(node,8));freeNative(node);node=next;
    }
    freeNative(head);check(world.references==1,"piano regression releases native world references");
}
