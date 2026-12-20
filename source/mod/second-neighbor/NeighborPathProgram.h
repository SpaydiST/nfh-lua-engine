#pragma once

// Only individual engine jobs are constructed here; no per-level Run is called.
static std::wstring programValue(const PathActorState& state,const std::wstring& value,void* actor=nullptr) {
    if(value==L"self"&&actor)return pathString(field<void*>(actor,4));
    if(value.empty()||value[0]!=L'$')return value;
    auto found=state.variables.find(value.substr(1));return found==state.variables.end()?L"":found->second;
}
static void programName(Ref& out,const std::wstring& value) {
    if(!value.empty())native<void**(__cdecl*)(void**,const wchar_t*)>(0x412db0)(&out.value,value.c_str());
}
static bool programCompare(const std::wstring& left,const std::wstring& right,const std::wstring& op) {
    if(op.empty()||op==L"eq")return left==right;
    if(op==L"ne")return left!=right;
    LONG a=0,b=0;if(!PathXml::coordinate(left,a)||!PathXml::coordinate(right,b))return false;
    return op==L"lt"?a<b:op==L"le"?a<=b:op==L"gt"?a>b:a>=b;
}
// Offset of a stock binding in the running build's job layout. Build 84 removed
// one world-mode gate per script and the world-mode word, so those bindings
// have no storage there (they read as their ordinary-play value) and every
// field after the gate moved down by four bytes.
static bool bindingOffset(const StockNeighborPaths::Binding& bind,unsigned& offset) {
    offset=bind.offset;
    if(!GameBuild::b84)return true;
    if(bind.flags&2)return false;
    const int gate=removedGate[bind.route];
    if(gate<0)return true;
    if(bind.offset==static_cast<unsigned>(gate))return false;
    if(bind.offset>static_cast<unsigned>(gate))offset-=4;
    return true;
}
static bool bindingIsState(const StockNeighborPaths::Binding& bind) { return !wcscmp(bind.name,L"resume_state"); }
static void programReadVariables(PathActorState& state,void* job,void* world,size_t route) {
    for(const auto& bind:StockNeighborPaths::bindings)if(bind.route==route) {
        unsigned offset=0;
        if(!bindingOffset(bind,offset)) { state.variables[bind.name]=std::to_wstring((bind.flags&2)?0:gateDefault[route]);continue; }
        void* owner=(bind.flags&2)?world:job;
        if(bind.flags&1)state.variables[bind.name]=pathString(field<void*>(owner,offset));
        else {
            LONG value=bind.size==1?field<BYTE>(owner,offset):field<LONG>(owner,offset);
            if(bindingIsState(bind))value=static_cast<LONG>(fileState(route,static_cast<unsigned>(value)));
            state.variables[bind.name]=std::to_wstring(value);
        }
    }
    state.variables[L"state"]=std::to_wstring(routeState(job,route));
    state.variables[L"checkpoint"]=std::to_wstring(routeCheckpoint(job,route));
}
static void programWriteVariable(PathActorState& state,void* job,size_t route,const std::wstring& name,const std::wstring& value) {
    state.variables[name]=value;
    LONG number=0;bool numeric=PathXml::coordinate(value,number);
    if(name==L"checkpoint"&&numeric)setRouteCheckpoint(job,route,static_cast<unsigned>(number));
    for(const auto& bind:StockNeighborPaths::bindings)if(bind.route==route&&name==bind.name) {
        unsigned offset=0;
        if(bind.flags&2||!bindingOffset(bind,offset))continue;
        if(bind.flags&1) { Ref text;programName(text,value);native<void**(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(job,offset),&text.value);continue; }
        if(!numeric)continue;
        if(bindingIsState(bind))number=static_cast<LONG>(nativeState(route,static_cast<unsigned>(number)));
        if(bind.size==1)field<BYTE>(job,offset)=static_cast<BYTE>(number);else field<LONG>(job,offset)=number;
    }
}
static std::wstring programKey(const std::wstring& object) {
    for(const auto& alias:StockNeighborPaths::aliases)if(object==alias.name)return alias.key;
    return object;
}
static bool programSame(const wchar_t* a,const wchar_t* b) {
    return a&&b&&(sameObject(a,b)||programKey(a)==programKey(b));
}
static bool programCondition(void* world,void* actor,const PathActorState& state,const PathXml::Step& step) {
    if(!step.ifObject.empty()) { Ref object;pathLookup(object,world,programValue(state,step.ifObject,actor));if(!pathLive(world,object.value))return false; }
    if(!step.unlessObject.empty()) { Ref object;pathLookup(object,world,programValue(state,step.unlessObject,actor));if(pathLive(world,object.value))return false; }
    if(!step.ifVariable.empty()) {
        auto it=state.variables.find(step.ifVariable);std::wstring value=it==state.variables.end()?L"0":it->second;
        if(!programCompare(value,programValue(state,step.equals,actor),step.compare))return false;
    }
    return true;
}
static void programNext(PathActorState& state) { state.phase=0;state.child=nullptr;++state.cursor; }
static bool programFlush(PathActorState& state,void* world,void* actor,unsigned resume=0);
static bool programQueue(PathActorState& state,void* world,void* actor,void* job,unsigned phase=10) {
    if(state.collecting&&(phase==10||phase==12)) {
        if(job) {
            if(!state.batch.value) { retain(job);state.batch.value=job;state.batchSequence=false; }
            else {
                if(!state.batchSequence) {
                    Ref sequence;native<void**(__cdecl*)(void**,bool)>(0x46d9c0)(&sequence.value,false);
                    if(sequence.value) {
                        native<void(__thiscall*)(void*,void*)>(0x46d930)(sequence.value,state.batch.value);
                        release(state.batch.value);state.batch.value=sequence.value;sequence.value=nullptr;state.batchSequence=true;
                    }
                }
                if(state.batchSequence)native<void(__thiscall*)(void*,void*)>(0x46d930)(state.batch.value,job);
            }
        }
        if(phase==10)programNext(state);else state.phase=phase;return false;
    }
    if(job) { state.phase=phase;state.child=job;queueOriginal(actor,job,world,false); }
    else programNext(state);
    return false;
}
static bool programClaim(PathActorState& state,void* world,void* actor,void* job,int who,const std::wstring& object,const std::wstring& lock) {
    cleanClaim(world,actor);cleanPeer(world,who);
    auto& mine=claims[who];
    state.owned=lock;state.physical=object;
    mine={world,actor,job,state.owned.c_str()};mine.physical=state.physical.c_str();return true;
}
static bool programReserveCase(PathActorState& state,void* world,void* actor,void* job,int who,const PathXml::Actor& program) {
    if(state.caseLease)return true;
    cleanClaim(world,actor);cleanPeer(world,who);
    std::map<std::wstring,std::vector<std::wstring>> values;
    for(const auto& item:state.variables)values[item.first].push_back(item.second);
    values[L"used_object"]={pathString(field<void*>(actor,0x30))};
    auto resolve=[&](const std::wstring& value) {
        if(!value.empty()&&value[0]==L'$')return values[value.substr(1)];
        return std::vector<std::wstring>{programValue(state,value,actor)};
    };
    std::vector<std::wstring> objects,logical;
    auto add=[&](const std::wstring& value) { auto names=resolve(value);objects.insert(objects.end(),names.begin(),names.end()); };
    auto scan=[&](auto&& self,const PathXml::Step& step)->void {
        using K=PathXml::Kind;
        if(step.kind==K::Set) { auto names=resolve(step.value);auto& dest=values[step.variable];dest.insert(dest.end(),names.begin(),names.end()); }
        if(step.kind==K::Select) { auto& dest=values[step.variable];dest.push_back(step.object);dest.push_back(step.alternative); }
        if(step.kind==K::SelectPet) {
            for(const auto& name:resolve(step.room)) { Ref room,pet;programName(room,name);if(room.value)native<void**(__cdecl*)(void**,void*,void*)>(0x471470)(&pet.value,world,room.value);values[step.variable].push_back(pathString(pet.value)); }
        }
        if(step.kind!=K::Test) { add(step.object);add(step.alternative);add(step.from);add(step.to); }
        if(step.kind==K::React)add(step.source);
        auto keys=resolve(step.lock);logical.insert(logical.end(),keys.begin(),keys.end());
        for(const auto& child:step.children)self(self,child);
    };
    for(size_t i=state.cursor+1;i<program.steps.size();++i) {
        const auto& step=program.steps[i];if(step.kind==PathXml::Kind::Label&&(step.entry!=~0u||step.boundary))break;
        scan(scan,step);
    }
    std::vector<std::wstring> locks;
    for(const auto& name:logical)if(!name.empty()) {
        std::wstring key=programKey(name);
        if(std::find(locks.begin(),locks.end(),key)==locks.end())locks.push_back(key);
    }
    for(const auto& name:objects) {
        if(name.empty()||name==pathString(field<void*>(actor,4)))continue;
        Ref object;pathLookup(object,world,name);if(!object.value)continue;
        std::wstring key=programKey(name);
        if(std::find(locks.begin(),locks.end(),key)==locks.end())locks.push_back(key);
    }
    state.caseLocks=std::move(locks);state.caseLease=true;state.waiting.clear();
    state.owned=state.caseLocks.empty()?L"":state.caseLocks.front();
    claims[who]={world,actor,job,state.owned.empty()?nullptr:state.owned.c_str()};return true;
}
static bool programVariantEnter(const PathXml::Step& step,const PathActorState& state,void* actor) {
    return step.kind==PathXml::Kind::Approach&&step.children.size()==1
        &&step.children.front().kind==PathXml::Kind::Enter
        &&!step.children.front().alternative.empty()
        &&programValue(state,step.children.front().object,actor)==programValue(state,step.object,actor);
}
static bool programRestartPeepSofa(PathActorState& state,void* job,void* world,void* actor,int who,
    const PathXml::Actor& program) {
    Ref sofa,fartbag;pathLookup(sofa,world,L"lir/sofa");pathLookup(fartbag,world,L"lir/sofa_fartbag");
    if(!pathLive(world,sofa.value)&&!pathLive(world,fartbag.value))return false;
    size_t restart=program.steps.size();
    for(size_t i=0;i<state.cursor;++i)if(programVariantEnter(program.steps[i],state,actor)
        &&programValue(state,program.steps[i].object,actor)==L"lir/sofa"
        &&programValue(state,program.steps[i].children.front().alternative,actor)==L"lir/sofa_fartbag") {
        for(size_t label=i;label>0;--label)if(program.steps[label].kind==PathXml::Kind::Label
            &&program.steps[label].entry!=~0u) { restart=label;break; }
    }
    if(restart==program.steps.size())return false;
    unsigned entry=program.steps[restart].entry;
    setRouteState(job,0,entry);
    setRouteCheckpoint(job,0,entry);
    state.expectedEntry=entry;state.cursor=restart;state.phase=0;state.child=nullptr;
    release(state.target.value);state.target.value=nullptr;
    claims[who]={};state.caseLocks.clear();state.caseLease=false;
    state.owned.clear();state.physical.clear();
    pathLog("peep: sofa step resumed away from target; restarting its approach.");
    return true;
}
static bool programStockPeepSofaCase(const PathXml::Actor& program,const PathActorState& state) {
    auto gate=state.variables.find(L"native_mode_gate");
    if(gate==state.variables.end()||gate->second!=L"9000")return false;
    size_t firstStep=state.cursor+1;
    while(firstStep<program.steps.size()&&program.steps[firstStep].kind==PathXml::Kind::Wait)++firstStep;
    if(firstStep>=program.steps.size())return false;
    const auto& first=program.steps[firstStep];
    if(first.kind!=PathXml::Kind::Goto||first.ifVariable!=L"native_mode_gate"
        ||first.equals!=L"9000")return false;
    bool sofa=false,fartbag=false,prank=false;
    for(size_t i=state.cursor+1;i<program.steps.size();++i) {
        const auto& part=program.steps[i];
        if(i>firstStep&&part.kind==PathXml::Kind::Label
            &&(part.entry!=~0u||part.boundary))break;
        switch(part.kind) {
        case PathXml::Kind::Label:case PathXml::Kind::Goto:case PathXml::Kind::Test:
        case PathXml::Kind::Wait:break;
        case PathXml::Kind::Event:
            if(part.type==L"prank-start")prank=true;
            else if(part.type!=L"help")return false;
            break;
        case PathXml::Kind::Use:
            if(part.object==L"lir/sofa"&&(part.action==L"sit"||part.action==L"sit_remo"))sofa=true;
            else if(part.object==L"lir/sofa_fartbag"&&part.action==L"surprise")fartbag=true;
            else return false;
            break;
        case PathXml::Kind::Add:
            if(part.variable!=L"sit_retry_count")return false;
            break;
        case PathXml::Kind::React:
            if(part.object!=L"lir/sofa_fartbag")return false;
            break;
        case PathXml::Kind::Replace:
            if(part.from!=L"lir/sofa_fartbag"||part.to!=L"lir/sofa")return false;
            break;
        default:return false; // Edited movement and side effects run in authored order.
        }
    }
    return sofa&&fartbag&&prank;
}
static bool programWalking(void* actor) {
    void* head=field<void*>(field<void*>(actor,0x18),8);
    for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
        void* job=field<void*>(node,8),*run=method<void*>(job,8);
        if(run==native<void*>(0x46cea0)||run==native<void*>(0x473f50))return true;
    }
    return false;
}
static std::wstring programApproachObject(const PathXml::Step& step,const PathActorState& state,void* world,void* actor) {
    std::wstring object=programValue(state,step.object,actor);
    std::wstring alternative=programValue(state,step.alternative,actor);
    bool nested=false;
    // Stock compound routes select the replacement only for Enter. If the
    // prank has already removed the original, Approach must target the placed
    // variant too or it can finish before the actor reaches the object.
    if(alternative.empty()&&programVariantEnter(step,state,actor)) {
        const auto& enter=step.children.front();
        if(programCondition(world,actor,state,enter)) {
            alternative=programValue(state,enter.alternative,actor);nested=true;
        }
    }
    if(alternative.empty())return object;
    Ref first;pathLookup(first,world,object);
    if(!nested)return first.value&&(field<unsigned>(first.value,0x14)&0x20)?object:alternative;
    if(pathLive(world,first.value))return object;
    Ref replacement;pathLookup(replacement,world,alternative);
    if(!pathLive(world,replacement.value))return object;
    return alternative;
}
static void programJob(const PathXml::Step& step,PathActorState& state,void* world,void* actor,Ref& child) {
    using K=PathXml::Kind;
    Ref name,action,functor;std::wstring object=programValue(state,step.object,actor);
    programName(name,object);programName(action,programValue(state,step.action,actor));
    auto exists=[&](const std::wstring& value) { Ref target;pathLookup(target,world,value);return target.value!=nullptr; };
    switch(step.kind) {
    case K::Approach: {
        std::wstring target=programApproachObject(step,state,world,actor);
        if(target!=object) { release(name.value);name.value=nullptr;programName(name,target); }
        if(name.value) {
            if(step.container||!step.children.empty()) {
                Ref followup;
                if(step.children.size()==1) { if(programCondition(world,actor,state,step.children.front()))programJob(step.children.front(),state,world,actor,followup); }
                else {
                    native<void**(__cdecl*)(void**,bool)>(0x46d9c0)(&followup.value,false);
                    for(const auto& item:step.children)if(programCondition(world,actor,state,item)) {
                        Ref part;programJob(item,state,world,actor,part);
                        if(part.value)native<void(__thiscall*)(void*,void*)>(0x46d930)(followup.value,part.value);
                    }
                }
                native<void**(__cdecl*)(void**,void*,void*,bool)>(0x434d50)(&child.value,name.value,followup.value,step.enter);
            } else native<void**(__cdecl*)(void**,void*,bool)>(0x434cc0)(&child.value,name.value,step.enter);
        }
        break;
    }
    case K::Use:
        if(name.value&&action.value) {
            Ref target;pathLookup(target,world,object);
            // A preceding queued replacement/state change can expose this action.
            // The engine resolves its action at execution, just as stock routines do.
            if(target.value)native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(&child.value,name.value,action.value,step.option,step.repeat);
            else pathLog("Missing action target: "+PathXml::utf8(object)+"; command skipped.");
        }
        break;
    case K::Enter: {
        Ref alternate;programName(alternate,programValue(state,step.alternative,actor));
        if(name.value)native<void**(__cdecl*)(void**,void*,void*)>(0x46b030)(&child.value,name.value,alternate.value);break;
    }
    case K::Leave: {
        void* used=name.value?name.value:field<void*>(actor,0x30);
        if(used)native<void**(__cdecl*)(void**,void*)>(0x46b0b0)(&child.value,used);break;
    }
    case K::Replace: {
        Ref from,to;programName(from,programValue(state,step.from,actor));programName(to,programValue(state,step.to,actor));
        if(from.value&&to.value&&exists(programValue(state,step.from,actor))&&exists(programValue(state,step.to,actor))) {
            native<void**(__thiscall*)(void**,void**,void**)>(0x43bda0)(&functor.value,&from.value,&to.value);
            if(functor.value)field<unsigned>(functor.value,0xc)=step.flags==~0u?(step.activate?1u:0u):step.flags;
        }
        break;
    }
    case K::Remove:
        if(name.value&&exists(object))native<void**(__thiscall*)(void**,void**)>(0x43be40)(&functor.value,&name.value);break;
    case K::Place: {
        Ref room;programName(room,programValue(state,step.room,actor));
        if(name.value&&room.value&&exists(object)) { native<void**(__thiscall*)(void**,void**,void**)>(0x43bed0)(&functor.value,&name.value,&room.value);if(functor.value)field<unsigned>(functor.value,0xc)=step.activate?1u:0u; }break;
    }
    case K::ObjectState: {
        Ref value;programName(value,programValue(state,step.value,actor));
        if(name.value&&value.value&&exists(object))native<void**(__thiscall*)(void**,void**,void**)>(0x441750)(&functor.value,&name.value,&value.value);break;
    }
    case K::Transfer: {
        Ref item;programName(item,programValue(state,step.item,actor));
        if(name.value&&item.value&&exists(object))native<void**(__thiscall*)(void**,void**,void**)>(step.type==L"give"?0x452d30:0x452dd0)(&functor.value,&name.value,&item.value);
        break;
    }
    case K::Activity: {
        Ref value;programName(value,programValue(state,step.name,actor));
        native<void**(__thiscall*)(void**,void**)>(0x44bba0)(&functor.value,&value.value);break;
    }
    case K::Speed: {
        unsigned value=0;if(step.value==L"run")value=2;else if(step.value==L"sick")value=3;else PathXml::number(step.value,value,7);
        native<void**(__thiscall*)(void**,unsigned*)>(0x4498e0)(&functor.value,&value);break;
    }
    case K::Walk: {
        Ref room;programName(room,programValue(state,step.room,actor));
        if(room.value)native<void**(__cdecl*)(void**,void*)>(0x46d6d0)(&child.value,room.value);break;
    }
    case K::Move: {
        if(!object.empty()) {
            Ref target;pathLookup(target,world,object);
            // A preceding queued replace/place may activate the target later.
            if(target.value)native<void**(__cdecl*)(void**,void*,bool)>(0x434cc0)(&child.value,name.value,true);
        } else {
            Ref room;programName(room,programValue(state,step.room,actor));
            if(room.value) { field<unsigned>(actor,0x38)=step.run?2u:0u;native<void**(__cdecl*)(void**,void*,const POINT*)>(0x46c9c0)(&child.value,room.value,&step.point); }
        }
        break;
    }
    case K::Align: {
        Ref objectRef;pathLookup(objectRef,world,object);
        if(objectRef.value&&field<void*>(actor,0x1c)) {
            POINT point{};native<POINT*(__thiscall*)(void*,POINT*,void*)>(0x430030)(objectRef.value,&point,field<void*>(actor,4));
            point.y=field<LONG>(actor,0x2c);
            native<void**(__cdecl*)(void**,void*,const POINT*,bool)>(0x435a10)(&child.value,field<void*>(field<void*>(actor,0x1c),4),&point,false);
        }
        break;
    }
    case K::Event:
        if(step.type==L"prank-start"||step.type==L"sick")native<void**(__cdecl*)(void**,void*)>(0x473aa0)(&child.value,native<void*>(step.type==L"prank-start"?0x472740:0x471740));
        break;
    default:break;
    }
    if(functor.value)native<void**(__cdecl*)(void**,void*)>(0x473a20)(&child.value,functor.value);
}
static void programTest(const PathXml::Step& step,PathActorState& state,void* world,void* actor) {
    Ref object,name,action;std::wstring text=programValue(state,step.object,actor);programName(name,text);
    bool result=false;pathLookup(object,world,text);
    if(step.type==L"active")result=object.value&&(field<unsigned>(object.value,0x14)&0x20)!=0;
    else if(step.type==L"variant")result=!(object.value&&(field<unsigned>(object.value,0x14)&0x20)!=0);
    else if(step.type==L"action") { programName(action,programValue(state,step.action,actor));result=object.value&&action.value&&pathHasAction(object.value,actor,action.value); }
    else if(step.type==L"at-object")result=object.value&&field<void*>(object.value,0x1c)&&pathAtObject(actor,object.value);
    else if(step.type==L"object-state") {
        Ref value;programName(value,programValue(state,step.value,actor));
        result=object.value&&value.value&&native<bool(__cdecl*)(void*,void*,void*)>(0x471ed0)(world,name.value,value.value);
    } else if(step.type==L"behavior-active")result=name.value&&native<bool(__cdecl*)(void*,void*)>(0x471fd0)(world,name.value);
    else if(step.type==L"motion-class") { state.variables[step.variable]=std::to_wstring(native<unsigned(__cdecl*)(void*)>(0x473bf0)(actor));return; }
    else if(step.type==L"used-object") { state.variables[step.variable]=pathString(field<void*>(actor,0x30));return; }
    else if(step.type==L"world-mode") { state.variables[step.variable]=std::to_wstring(GameBuild::worldHasMode()?field<LONG>(world,0x38):0);return; }
    else if(step.type==L"inventory") {
        Ref owner;void* source=actor;if(!step.actor.empty()) { pathLookup(owner,world,programValue(state,step.actor,actor));source=owner.value; }
        state.variables[step.variable]=source&&name.value?std::to_wstring(native<unsigned(__thiscall*)(void*,void*)>(0x4305b0)(source,name.value)):L"0";return;
    }
    else if(step.type==L"has-jobs")result=object.value&&native<bool(__thiscall*)(void*)>(0x42f560)(object.value);
    state.variables[step.variable]=result?L"1":L"0";
}
static bool runPathInstruction(const PathXml::Step& step,PathActorState& state,void* job,void* world,void* actor,int who,size_t route) {
    using K=PathXml::Kind;
    const auto& program=pathStore.config.actors[who];
    if(step.kind==K::Visit) {
        if(!state.phase)state.actionIndex=0;
        auto actionName=step.children.empty()?step.action:step.children[std::min(state.actionIndex,step.children.size()-1)].action;
        Ref child,name,action;programName(name,programValue(state,step.object,actor));programName(action,programValue(state,actionName,actor));
        if(!state.phase) {
            if(!programCondition(world,actor,state,step)) { programNext(state);return false; }
            release(state.target.value);state.target.value=nullptr;pathLookup(state.target,world,programValue(state,step.object,actor));
            if(!pathLive(world,state.target.value)||!pathHasAction(state.target.value,actor,action.value)) { programNext(state);return false; }
            std::wstring object=programValue(state,step.object,actor),lock=programValue(state,step.lock,actor);
            if(!programClaim(state,world,actor,job,who,object,lock))return false;
            field<unsigned>(actor,0x38)=step.run?2u:0u;
            native<void**(__cdecl*)(void**,void*,bool)>(0x434cc0)(&child.value,name.value,true);
            return programQueue(state,world,actor,child.value,20);
        }
        if(state.phase==20) {
            if(!pathLive(world,state.target.value)||!pathAtObject(actor,state.target.value)) { if(!state.caseLease)claims[who]={};programNext(state);return false; }
            native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(&child.value,name.value,action.value,false,false);
            return programQueue(state,world,actor,child.value,21);
        }
        if(state.phase==21) {
            if(!step.children.empty()&&++state.actionIndex<step.children.size()) {
                Ref next;programName(next,programValue(state,step.children[state.actionIndex].action,actor));
                if(pathLive(world,state.target.value)&&pathHasAction(state.target.value,actor,next.value)) {
                    native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(&child.value,name.value,next.value,false,false);
                    return programQueue(state,world,actor,child.value,21);
                }
                pathLog("visit: remaining actions skipped after target/action disappeared.");
            }
            if(field<void*>(actor,0x30))native<void**(__cdecl*)(void**,void*)>(0x46b0b0)(&child.value,field<void*>(actor,0x30));
            if(child.value)return programQueue(state,world,actor,child.value,22);
            state.phase=22;
        }
        if(state.phase==22) { if(!state.caseLease)claims[who]={};state.phase=23;state.remaining=step.pause;state.lastTick=field<unsigned>(world,GameBuild::world(0x58));return false; }
        if(state.phase==23&&pathWait(state,field<unsigned>(world,GameBuild::world(0x58))))programNext(state);
        return false;
    }
    if(programVariantEnter(step,state,actor)) {
        if(state.phase==24) {
            std::wstring object=programApproachObject(step,state,world,actor);
            Ref active;pathLookup(active,world,object);
            if(!pathLive(world,active.value)) {
                pathLog("approach: neither object variant is placed; enter skipped.");
                programNext(state);return false;
            }
            // A previous approach may have finished while its native walk is still queued.
            if(programWalking(actor))return false;
            if(!pathAtObject(actor,active.value)) {
                if(active.value!=state.target.value) {
                    release(state.target.value);state.target.value=active.value;active.value=nullptr;
                    Ref name,approach;programName(name,object);
                    native<void**(__cdecl*)(void**,void*,bool)>(0x434cc0)(&approach.value,name.value,step.enter);
                    state.remaining=48;state.lastTick=field<unsigned>(world,GameBuild::world(0x58));
                    return programQueue(state,world,actor,approach.value,24);
                }
                // Let a queued walk finish; retry an early-completed approach at a bounded rate.
                if(pathWait(state,field<unsigned>(world,GameBuild::world(0x58)))) {
                    Ref name,approach;programName(name,object);
                    native<void**(__cdecl*)(void**,void*,bool)>(0x434cc0)(&approach.value,name.value,step.enter);
                    state.remaining=48;state.lastTick=field<unsigned>(world,GameBuild::world(0x58));
                    if(state.actionIndex++==0)pathLog("approach: waiting for arrival; retrying route before enter.");
                    return programQueue(state,world,actor,approach.value,24);
                }
                return false;
            }
            if(!programCondition(world,actor,state,step.children.front())) { programNext(state);return false; }
            if(named(field<void*>(world,GameBuild::world(0x6c)),L"level_peep")&&ModLog::enabled()) {
                POINT hotspot{};native<POINT*(__thiscall*)(void*,POINT*,void*)>(0x430030)(
                    active.value,&hotspot,field<void*>(actor,4));
                void* peer=who<2?pathStore.actors[1-who].actor:nullptr;
                char line[384]{};
                std::snprintf(line,sizeof(line),
                    "PEEP_ENTER tick=%u actor=%s room=%s x=%ld y=%ld target=%s hotspot=%ld/%ld peer=%p peer_x=%ld peer_y=%ld\r\n",
                    field<unsigned>(world,GameBuild::world(0x58)),actorLabel(who),
                    PathXml::utf8(pathString(field<void*>(field<void*>(actor,0x1c),4))).c_str(),
                    field<LONG>(actor,0x28),field<LONG>(actor,0x2c),PathXml::utf8(object).c_str(),
                    hotspot.x,hotspot.y,peer,peer?field<LONG>(peer,0x28):0,peer?field<LONG>(peer,0x2c):0);
                ModLog::write("NeighborPath",line);
            }
            Ref enter;programJob(step.children.front(),state,world,actor,enter);
            return programQueue(state,world,actor,enter.value,25);
        }
        if(state.phase==25) { programNext(state);return false; }
    }
    if(state.phase==10) { programNext(state);return false; }
    if(state.phase==12) { state.phase=0;state.child=nullptr; }
    if(state.phase==11) {
        if(pathWait(state,field<unsigned>(world,GameBuild::world(0x58))))programNext(state);return false;
    }
    if(!programCondition(world,actor,state,step)) { programNext(state);return false; }
    if(route==0&&step.kind==K::Label&&step.entry==2
        &&programStockPeepSofaCase(program,state)) {
        Ref sofa,fartbag;pathLookup(sofa,world,L"lir/sofa");pathLookup(fartbag,world,L"lir/sofa_fartbag");
        void* active=pathLive(world,sofa.value)?sofa.value
            :pathLive(world,fartbag.value)?fartbag.value:nullptr;
        if(active&&!pathAtObject(actor,active)
            &&programRestartPeepSofa(state,job,world,actor,who,program))return false;
    }
    // A stock trigger can resume state 2 after the actor has left the sofa.
    // A bare Use job has no distance check and would start its object animation
    // immediately, producing a seated neighbor while he is still at the door.
    if(route==0&&step.kind==K::Use) {
        std::wstring object=programValue(state,step.object,actor);
        if(object==L"lir/sofa"||object==L"lir/sofa_fartbag") {
            Ref target;pathLookup(target,world,object);
            if(!pathLive(world,target.value)||!pathAtObject(actor,target.value)) {
                // An edited path may have queued an Approach immediately before
                // this Use. Let that authored movement finish before checking
                // whether the action needs a fresh route.
                if(programFlush(state,world,actor))return false;
                if(programRestartPeepSofa(state,job,world,actor,who,program))return false;
                pathLog("peep: sofa action skipped away from target; no active approach path.");
                programNext(state);
                return false;
            }
        }
    }
    switch(step.kind) {
    case K::Label:
        if(step.entry!=~0u||step.boundary) {
            state.batchStart=state.cursor;state.batchEntry=step.entry;
            if(!programReserveCase(state,world,actor,job,who,program))return false;
            if(step.entry!=~0u) { setRouteState(job,route,step.entry);state.expectedEntry=step.entry;state.variables[L"state"]=std::to_wstring(step.entry); }
            state.variables[L"checkpoint"]=std::to_wstring(routeCheckpoint(job,route));
        }
        break;
    case K::Goto: {
        std::wstring label=programValue(state,step.label,actor);unsigned numericLabel=0;
        if(!step.label.empty()&&step.label[0]==L'$'&&PathXml::number(label,numericLabel,4095)) {
            auto target=std::find_if(program.steps.begin(),program.steps.end(),[&](const auto& item) { return item.kind==PathXml::Kind::Label&&item.entry==numericLabel; });
            label=target==program.steps.end()?L"s"+label:target->name;
        }
        auto found=program.labels.find(label);if(found!=program.labels.end()) {
            const auto& destination=program.steps[found->second];
            if(destination.entry!=~0u) {
                LONG checkpoint=static_cast<LONG>(routeCheckpoint(job,route));
                if(!step.checkpoint.empty())PathXml::coordinate(programValue(state,step.checkpoint,actor),checkpoint);
                setRouteCheckpoint(job,route,static_cast<unsigned>(checkpoint));
                if(!step.resume.empty())programWriteVariable(state,job,route,L"resume_state",programValue(state,step.resume,actor));
                setRouteState(job,route,destination.entry);state.expectedEntry=destination.entry;
                state.variables[L"state"]=std::to_wstring(destination.entry);state.variables[L"checkpoint"]=std::to_wstring(checkpoint);
            }
            state.cursor=found->second;return false;
        }
        pathLog("Missing branch label: "+PathXml::utf8(label)+"; command skipped.");break;
    }
    case K::Set:programWriteVariable(state,job,route,step.variable,programValue(state,step.value,actor));break;
    case K::Add: {
        LONG value=0,add=0;PathXml::coordinate(state.variables[step.variable],value);PathXml::coordinate(step.value,add);
        auto sum=std::clamp(static_cast<long long>(value)+add,-1000000ll,1000000ll);
        programWriteVariable(state,job,route,step.variable,std::to_wstring(sum));break;
    }
    case K::Select: {
        Ref first;pathLookup(first,world,programValue(state,step.object,actor));
        state.variables[step.variable]=first.value&&(field<unsigned>(first.value,0x14)&0x20)?programValue(state,step.object,actor):programValue(state,step.alternative,actor);break;
    }
    case K::SelectPet: {
        Ref value,room;programName(room,programValue(state,step.room,actor));
        if(room.value)native<void**(__cdecl*)(void**,void*,void*)>(0x471470)(&value.value,world,room.value);
        state.variables[step.variable]=pathString(value.value);break;
    }
    case K::Test:programTest(step,state,world,actor);break;
    case K::Activity:
        if(!step.deferred) { Ref name;programName(name,programValue(state,step.name,actor));native<void(__thiscall*)(void*,void*,bool,unsigned)>(0x419180)(world,name.value,false,0);break; }
        { Ref child;programJob(step,state,world,actor,child);return programQueue(state,world,actor,child.value); }
    case K::Speed:
        if(!step.deferred) { unsigned speed=0;if(step.value==L"run")speed=2;else if(step.value==L"sick")speed=3;else PathXml::number(step.value,speed,7);field<unsigned>(actor,0x38)=speed;break; }
        { Ref child;programJob(step,state,world,actor,child);return programQueue(state,world,actor,child.value); }
    case K::Inventory: {
        Ref owner,item;pathLookup(owner,world,programValue(state,step.actor,actor));programName(item,programValue(state,step.object,actor));
        LONG count=0;PathXml::coordinate(step.value,count);
        if(owner.value&&item.value)native<void(__thiscall*)(void*,void*,void*,LONG)>(0x418cd0)(world,owner.value,item.value,count);
        break;
    }
    case K::Wait:
        state.phase=11;state.remaining=step.time;state.lastTick=field<unsigned>(world,GameBuild::world(0x58));return false;
    case K::Complete:
        if(pathLeave(world,actor))return false;
        claims[who]={};state.clear();return true;
    case K::Event:
        if(step.type==L"help") { if(GameBuild::has(0x472430))native<void(__stdcall*)(void*)>(0x472430)(world); }
        else if(step.type==L"finish")field<unsigned>(world,GameBuild::world(0x84))=1;
        else if(step.type==L"notification") {
            Ref dispatcher,name,source,target;
            programName(name,programValue(state,step.name,actor));programName(source,programValue(state,step.source,actor));programName(target,programValue(state,step.target,actor));
            native<void**(__thiscall*)(void*,void**)>(0x4618c0)(world,&dispatcher.value);
            if(dispatcher.value&&name.value&&source.value&&target.value)native<void(__thiscall*)(void*,void*,void*,void*)>(0x45d280)(dispatcher.value,name.value,source.value,target.value);
        }
        else if(step.type==L"motion"||step.type==L"focus") {
            Ref name;programName(name,programValue(state,step.object,actor));
            method<void(__thiscall*)(void*,void*,bool)>(world,step.type==L"motion"?0x20:0x40)(world,name.value,step.value==L"true");
        }
        else { Ref child;programJob(step,state,world,actor,child);return programQueue(state,world,actor,child.value); }
        break;
    case K::React:case K::Sequence: {
        Ref name,action,child,sequence;programName(name,programValue(state,step.object,actor));programName(action,programValue(state,step.action,actor));
        Ref receiver;void* executor=actor;
        if(step.kind==K::Sequence&&!step.actor.empty()) { pathLookup(receiver,world,programValue(state,step.actor,actor));executor=receiver.value;if(!executor) { programNext(state);return false; } }
        if(step.container||!step.children.empty()||step.kind==K::Sequence) {
            native<void**(__cdecl*)(void**,bool)>(0x46d9c0)(&sequence.value,step.option);
            for(const auto& item:step.children)if(programCondition(world,actor,state,item)) {
                Ref part;programJob(item,state,world,executor,part);
                if(part.value)native<void(__thiscall*)(void*,void*)>(0x46d930)(sequence.value,part.value);
            }
            if(step.kind==K::Sequence) {
                if(executor!=actor) { if(sequence.value)queueOriginal(executor,sequence.value,world,false);programNext(state);return false; }
                return programQueue(state,world,actor,sequence.value);
            }
            native<void**(__cdecl*)(void**,void*,unsigned,unsigned,void*)>(0x473790)(&child.value,name.value,step.anger,step.mode,sequence.value);
        } else if(action.value) {
            Ref destination;programName(destination,programValue(state,step.source,actor));
            native<void**(__cdecl*)(void**,void*,unsigned,unsigned,void*,void*)>(0x473700)(&child.value,name.value,step.anger,step.mode,action.value,destination.value);
        } else native<void**(__cdecl*)(void**,void*,unsigned,unsigned)>(0x473670)(&child.value,name.value,step.anger,step.mode);
        return programQueue(state,world,actor,child.value);
    }
    case K::Recover: {
        Ref name,replacement,child;programName(name,programValue(state,step.object,actor));programName(replacement,programValue(state,step.to,actor));
        native<void**(__cdecl*)(void**,bool)>(0x46d9c0)(&child.value,false);
        if(child.value)native<void(__cdecl*)(void*,void*,void*,void*,void*,bool)>(0x472120)(world,actor,child.value,name.value,replacement.value,step.activate);
        return programQueue(state,world,actor,child.value);
    }
    default: {
        std::wstring object=programValue(state,step.object,actor);
        if(step.kind==K::Approach||step.kind==K::Use||step.kind==K::Enter) {
            if(step.kind==K::Approach)object=programApproachObject(step,state,world,actor);
            else if(!step.alternative.empty()) { Ref first;pathLookup(first,world,object);if(!first.value||!(field<unsigned>(first.value,0x14)&0x20))object=programValue(state,step.alternative,actor); }
            release(state.target.value);state.target.value=nullptr;pathLookup(state.target,world,object);
            if(!state.target.value) { pathLog("Missing target: "+PathXml::utf8(object)+"; command skipped.");break; }
            std::wstring lock=step.lock.empty()?programKey(object):programValue(state,step.lock,actor);
            bool self=object==pathString(field<void*>(actor,4));
            bool acquire=!self&&!state.caseLease;
            if(acquire&&claims[who].owned&&!programSame(claims[who].owned,lock.c_str())) {
                Ref leave;if(field<void*>(actor,0x30))native<void**(__cdecl*)(void**,void*)>(0x46b0b0)(&leave.value,field<void*>(actor,0x30));
                if(leave.value) { state.releaseAfterBatch=true;return programQueue(state,world,actor,leave.value,12); }
                if(state.batch.value) { state.phase=12;state.releaseAfterBatch=true;return false; }
                claims[who]={};
            }
            if(acquire&&!programClaim(state,world,actor,job,who,object,lock))return false;
        }
        Ref child;
        if(programVariantEnter(step,state,actor)) {
            Ref name;programName(name,object);
            if(pathLive(world,state.target.value)&&name.value)
                native<void**(__cdecl*)(void**,void*,bool)>(0x434cc0)(&child.value,name.value,step.enter);
            if(!child.value) { programNext(state);return false; }
            state.remaining=48;state.lastTick=field<unsigned>(world,GameBuild::world(0x58));state.actionIndex=0;
            return programQueue(state,world,actor,child.value,24);
        }
        programJob(step,state,world,actor,child);
        if(step.kind==K::Leave) { if(state.collecting)state.releaseAfterBatch=true;else claims[who]={}; }
        return programQueue(state,world,actor,child.value);
    }
    }
    programNext(state);return false;
}
static bool programFlush(PathActorState& state,void* world,void* actor,unsigned resume) {
    state.collecting=false;
    if(!state.batch.value)return false;
    state.phase=30;state.resumePhase=resume;state.child=state.batch.value;
    queueOriginal(actor,state.batch.value,world,false);
    release(state.batch.value);state.batch.value=nullptr;state.batchSequence=false;return true;
}
static bool programNeedsCompletedJobs(const PathXml::Step& step) {
    using K=PathXml::Kind;
    if(!step.ifObject.empty()||!step.unlessObject.empty()||!step.ifVariable.empty())return true;
    switch(step.kind) {
    case K::Visit:case K::Wait:case K::Complete:case K::Test:case K::Select:case K::SelectPet:
    case K::Inventory:return true;
    case K::Activity:case K::Speed:return !step.deferred;
    case K::Move:return step.object.empty(); // Coordinate moves set actor speed before queueing.
    case K::Align:return true; // Uses the actor's current room and position.
    case K::Leave:return step.object.empty(); // Resolves the currently used object.
    case K::Approach:
        return !step.alternative.empty()
            ||(step.children.size()==1&&step.children.front().kind==K::Enter
                &&!step.children.front().alternative.empty());
    case K::Use:case K::Enter:return !step.alternative.empty();
    case K::Event:return step.type!=L"prank-start"&&step.type!=L"sick";
    default:return false;
    }
}
// Resolve authored action names against the same live object and active
// actor that an ordinary JSON Use would use. No custom native job or Lua veto.
static const ReactRules::Choices* programReactOptions(const PathXml::Step& step) {
    if(step.kind!=PathXml::Kind::React||!step.action.empty()||!step.source.empty())return nullptr;
    return ReactRules::find(pathStore.reacts,step.anger,step.mode);
}
static bool programConfiguredReact(const PathXml::Step& step,const ReactRules::Choices& choices,
                                   PathActorState& state,void* world,void* actor,PathXml::Step& resolved) {
    if(!programCondition(world,actor,state,step))return false;
    const auto object=programValue(state,step.object,actor);
    Ref target;pathLookup(target,world,object);
    if(!pathLive(world,target.value))return false;
    const auto available=[&](const std::wstring& action) {
        for(const auto& child:step.children)
            if(child.kind==PathXml::Kind::Use&&programCondition(world,actor,state,child)
               &&programValue(state,child.object,actor)==object&&programValue(state,child.action,actor)==action)
                return false; // a pre-existing identical child must not run twice
        Ref name;programName(name,action);
        return name.value&&pathHasAction(target.value,actor,name.value);
    };
    const auto uniform=[](unsigned count) {
        static thread_local std::mt19937 rng(static_cast<std::mt19937::result_type>(
            std::chrono::steady_clock::now().time_since_epoch().count()));
        return std::uniform_int_distribution<unsigned>(0,count-1)(rng);
    };
    const auto* choice=ReactRules::pick(choices,available,uniform);
    if(!choice) {
        if(pathStore.reactWarnings<32) { ++pathStore.reactWarnings;
            pathLog("reacts.xml: no eligible extra action for "+PathXml::utf8(object)+"; original reaction retained."); }
        return false;
    }
    PathXml::Step use;
    use.kind=PathXml::Kind::Use;use.object=step.object;use.action=choice->action;
    ReactRules::project(resolved,step,std::move(use));
    pathLog("reacts.xml: "+PathXml::utf8(object)+" ("+std::to_string(step.anger)+","+
            std::to_string(step.mode)+") -> "+PathXml::utf8(choice->action));
    return true;
}
static bool runExpandedPath(size_t route,void* job,void* world,void* actor,int who) {
    Scope scope(world,actor);
    auto& program=pathStore.config.actors[who];auto& state=pathStore.actors[who];
    bool fresh=state.actor!=actor||state.job!=job;
    if(fresh) { state.clear();state.actor=actor;state.job=job; }
    unsigned entry=routeState(job,route);
    bool entered=fresh||entry!=state.expectedEntry;
    if(entered) {
        bool found=false;
        // A new stock carrier starts at zero. Nonzero entries can be restored
        // saves or native events and must keep their original continuation.
        if(fresh&&entry==0&&!program.start.empty()) { state.cursor=program.labels.at(program.start);found=true; }
        else for(size_t i=0;i<program.steps.size();++i)if(program.steps[i].kind==PathXml::Kind::Label&&program.steps[i].entry==entry) { state.cursor=i;found=true;break; }
        if(!found&&fresh&&!program.start.empty()) { state.cursor=program.labels.at(program.start);found=true; }
        if(!found&&!fresh)pathLog("No XML event entry for state "+std::to_string(entry)+"; continuing authored path.");
        state.expectedEntry=entry;state.phase=0;state.child=nullptr;claims[who]={};
        release(state.batch.value);state.batch.value=nullptr;state.batchSequence=false;state.releaseAfterBatch=false;
        state.caseLocks.clear();state.caseLease=false;
        state.batchStart=state.cursor;state.batchEntry=entry;
    }
    if(state.phase==30) {
        state.phase=state.resumePhase;state.resumePhase=0;state.child=nullptr;
        if(state.releaseAfterBatch) {
            claims[who]={};
            state.caseLocks.clear();state.caseLease=false;
        }
        state.releaseAfterBatch=false;
    }
    programReadVariables(state,job,world,route);
    if(entered) {
        auto resume=state.variables.find(L"resume_state");
        state.variables[L"activity_origin"]=resume==state.variables.end()?std::to_wstring(entry):resume->second;
    }
    // Bound control-only loops so a malformed authored goto cannot freeze a frame.
    for(unsigned budget=0;budget<128;++budget) {
        if(state.cursor>=program.steps.size()) {
            if(programFlush(state,world,actor))return false;
            if(pathLeave(world,actor))return false;claims[who]={};
            if(!program.loop||program.steps.empty()) { state.clear();return true; }
            state.cursor=0;state.phase=0;
        }
        size_t before=state.cursor;
        const auto& original=program.steps[state.cursor];
        const auto* react=programReactOptions(original);
        // Wait for earlier authored jobs before drawing; the object and
        // actor may have changed since that earlier batch was constructed.
        if((react||programNeedsCompletedJobs(original))&&programFlush(state,world,actor))return false;
        state.collecting=original.kind!=PathXml::Kind::Visit;
        PathXml::Step resolved;
        const auto& step=react&&programConfiguredReact(original,*react,state,world,actor,resolved)?resolved:original;
        if(runPathInstruction(step,state,job,world,actor,who,route))return true;
        if(state.phase||state.cursor==before) { programFlush(state,world,actor,state.phase);state.collecting=false;return false; }
        if(state.cursor<program.steps.size()&&program.steps[state.cursor].kind==PathXml::Kind::Label
            &&(program.steps[state.cursor].entry!=~0u||program.steps[state.cursor].boundary)) {
            state.releaseAfterBatch=true;
            if(!programFlush(state,world,actor)) { claims[who]={};state.caseLocks.clear();state.caseLease=false;state.releaseAfterBatch=false; }
            state.collecting=false;return false;
        }
    }
    programFlush(state,world,actor);state.collecting=false;
    return false;
}
