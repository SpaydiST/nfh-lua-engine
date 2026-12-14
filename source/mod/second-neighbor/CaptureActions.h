#pragma once

static std::vector<std::wstring> authoredCaptureActions(void* woody,void* actor) {
    std::vector<std::wstring> names;
    const auto prefix=SecondNeighborXml::ascii<wchar_t>(SecondNeighborXml::captureMarker);
    const auto suffix=L"_"+pathString(field<void*>(actor,4));
    // CoreObject's native action map: header at +50, count at +54;
    // nodes contain left/parent/right at 0/4/8 and "action_actor" at +c.
    void* head=field<void*>(woody,0x50);if(!head)return names;
    void* node=field<void*>(head,0);unsigned visited=0;
    const unsigned count=field<unsigned>(woody,0x54);
    while(node!=head&&visited++<count) {
        const auto key=pathString(field<void*>(node,0xc));
        if(key.size()>prefix.size()+suffix.size()&&key.compare(0,prefix.size(),prefix)==0
            &&key.compare(key.size()-suffix.size(),suffix.size(),suffix)==0) {
            auto name=key.substr(prefix.size(),key.size()-prefix.size()-suffix.size());
            if(SecondNeighborXml::killName(name)) {
                Ref action;programName(action,prefix+name);
                if(pathHasAction(woody,actor,action.value))names.push_back(std::move(name));
            }
        }
        if(field<void*>(node,8)!=head) {
            node=field<void*>(node,8);
            while(field<void*>(node,0)!=head)node=field<void*>(node,0);
        } else {
            void* parent=field<void*>(node,4);
            while(parent!=head&&node==field<void*>(parent,8)) { node=parent;parent=field<void*>(parent,4); }
            node=parent;
        }
    }
    if(node!=head||visited!=count)names.clear();
    else std::sort(names.begin(),names.end());
    return names;
}
static void prepareCaptureAction(void* world,void* actor,void* job,uintptr_t caller) {
    // This is the single native EndJob enqueue that chooses kill1..kill3.
    // Ordinary JSON/use commands, other actors and other endgame modes retain
    // their exact action names, targets, timing callbacks and queue semantics.
    if(caller!=reinterpret_cast<uintptr_t>(native<void*>(0x46f906))||!world||!actor||!job
        ||field<unsigned>(world,GameBuild::world(0x84))!=3||!named(field<void*>(actor,4),L"neighbor2")
        ||method<void*>(job,8)!=native<void*>(0x46e540)||field<BYTE>(job,0x24))return;
    void* head=field<void*>(job,0x10);if(!head)return;
    void* entry=field<void*>(head,0);
    if(entry==head||field<void*>(entry,0)!=head||!named(field<void*>(entry,8),L"woody")
        ||!SecondNeighborXml::killName(pathString(field<void*>(entry,0xc))))return;
    try {
        Ref woody;lookupOriginal(field<void*>(world,4),&woody.value,field<void*>(entry,8));
        if(!woody.value)return;
        const auto choices=authoredCaptureActions(woody.value,actor);
        if(choices.empty())return; // No authored set: keep the stock compatible aliases.
        const unsigned count=static_cast<unsigned>(choices.size());
        const unsigned choice=count==1?0:native<unsigned(__thiscall*)(void*,unsigned)>(0x416970)(world,count)%count;
        Ref action;programName(action,SecondNeighborXml::ascii<wchar_t>(SecondNeighborXml::captureMarker)+choices[choice]);
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(entry,0xc),&action.value);
        ModLog::write("SecondNeighbor",("Capture neighbor2: "+PathXml::utf8(choices[choice])+"\r\n").c_str());
    } catch(const std::bad_alloc&) {
        ModLog::write("SecondNeighbor","Cannot select authored capture action; retaining stock choice.\r\n");
    }
}
