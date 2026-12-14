#pragma once
#include "InvestigateXml.h"
#include "../ModResources.h"
#include <climits>
#include <cstdint>
#include <new>
#include <type_traits>

namespace StuckActions {
namespace Xml=SecondNeighborXml;
struct Action { std::wstring actor,animation; };
inline std::vector<Action> actions;

inline std::wstring actionName(const std::wstring& actor,const std::wstring& animation) {
    uint64_t hash=14695981039346656037ull;
    auto add=[&](uint16_t value) { hash=(hash^static_cast<BYTE>(value))*1099511628211ull; hash=(hash^static_cast<BYTE>(value>>8))*1099511628211ull; };
    for(wchar_t c:actor)add(static_cast<uint16_t>(c));
    add(0);
    for(wchar_t c:animation)add(static_cast<uint16_t>(c));
    wchar_t name[]=L"_petalarm_stuck_0000000000000000";
    for(unsigned i=0;i<16;++i) {
        const unsigned shift=(15-i)*4;
        const unsigned digit=static_cast<unsigned>((hash>>shift)&0xf);
        name[16+i]=static_cast<wchar_t>(digit<10?L'0'+digit:L'a'+digit-10);
    }
    return name;
}

template<class C> static bool widen(const Xml::Text<C>& value,std::wstring& output) {
    if constexpr(std::is_same<C,wchar_t>::value) { output=value; return true; }
    else if constexpr(std::is_same<C,char>::value) {
        if(value.empty()) { output.clear(); return true; }
        if(value.size()>static_cast<size_t>(INT_MAX))return false;
        const int size=MultiByteToWideChar(CP_UTF8,0,value.data(),static_cast<int>(value.size()),nullptr,0);
        if(size<=0)return false;
        output.resize(static_cast<size_t>(size));
        return MultiByteToWideChar(CP_UTF8,0,value.data(),static_cast<int>(value.size()),output.data(),size)==size;
    } else return false;
}
template<class C> static bool narrow(const std::wstring& value,Xml::Text<C>& output) {
    if constexpr(std::is_same<C,wchar_t>::value) { output=value; return true; }
    else if constexpr(std::is_same<C,char>::value) {
        if(value.empty()) { output.clear(); return true; }
        if(value.size()>static_cast<size_t>(INT_MAX))return false;
        const int size=WideCharToMultiByte(CP_UTF8,0,value.data(),static_cast<int>(value.size()),nullptr,0,nullptr,nullptr);
        if(size<=0)return false;
        output.resize(static_cast<size_t>(size));
        return WideCharToMultiByte(CP_UTF8,0,value.data(),static_cast<int>(value.size()),output.data(),size,nullptr,nullptr)==size;
    } else return false;
}
inline bool decodeEntities(const std::wstring& source,std::wstring& output) {
    output.clear();
    auto append=[&](uint32_t value) {
        if(!value||value>0x10ffff||(value>=0xd800&&value<=0xdfff)
            ||(value<0x20&&value!=9&&value!=10&&value!=13))return false;
        if constexpr(sizeof(wchar_t)==2) {
            if(value>0xffff) { value-=0x10000; output.push_back(static_cast<wchar_t>(0xd800+(value>>10))); output.push_back(static_cast<wchar_t>(0xdc00+(value&0x3ff))); }
            else output.push_back(static_cast<wchar_t>(value));
        } else output.push_back(static_cast<wchar_t>(value));
        return true;
    };
    for(size_t i=0;i<source.size();) {
        if(source[i]!='&') { output.push_back(source[i++]); continue; }
        const size_t end=source.find(L';',i+1);
        if(end==source.npos||end-i>16)return false;
        const std::wstring entity=source.substr(i+1,end-i-1);
        if(entity==L"amp")output.push_back(L'&'); else if(entity==L"lt")output.push_back(L'<');
        else if(entity==L"gt")output.push_back(L'>'); else if(entity==L"quot")output.push_back(L'\"');
        else if(entity==L"apos")output.push_back(L'\'');
        else if(entity.size()>1&&entity[0]==L'#') {
            size_t at=1; unsigned base=10;
            if(at<entity.size()&&(entity[at]==L'x'||entity[at]==L'X')) { base=16; ++at; }
            if(at==entity.size())return false;
            uint32_t code=0;
            for(;at<entity.size();++at) {
                const wchar_t c=entity[at]; const unsigned digit=c>=L'0'&&c<=L'9'?static_cast<unsigned>(c-L'0'):
                    base==16&&c>=L'a'&&c<=L'f'?static_cast<unsigned>(c-L'a'+10):
                    base==16&&c>=L'A'&&c<=L'F'?static_cast<unsigned>(c-L'A'+10):base;
                if(digit>=base||code>(0x10ffffu-digit)/base)return false;
                code=code*base+digit;
            }
            if(!append(code))return false;
        } else return false;
        i=end+1;
    }
    return true;
}
template<class C> static Xml::Text<C> attribute(const Xml::Text<C>& value) {
    Xml::Text<C> result;
    for(C c:value) {
        if(c=='&')result+=Xml::ascii<C>("&amp;"); else if(c=='<')result+=Xml::ascii<C>("&lt;");
        else if(c=='>')result+=Xml::ascii<C>("&gt;"); else if(c=='\"')result+=Xml::ascii<C>("&quot;");
        else if(c=='\'')result+=Xml::ascii<C>("&apos;"); else result.push_back(c);
    }
    return result;
}

template<class C> inline bool parseTriggerXml(const Xml::Text<C>& text,std::vector<Action>& output) {
    if(text.size()>4u*1024u*1024u)return false;
    std::vector<Xml::Node> nodes;
    if(!Xml::parse(text,nodes)||nodes.size()>200000)return false;
    std::vector<Action> found;
    for(const auto& trigger:nodes) {
        if(!Xml::tag(text,trigger,"trigger")||trigger.parent==static_cast<size_t>(-1))continue;
        const auto& behavior=nodes[trigger.parent];
        if(!Xml::tag(text,behavior,"behavior")||!Xml::has(text,behavior,"name","stuck")
            ||behavior.parent==static_cast<size_t>(-1))continue;
        const auto& actor=nodes[behavior.parent];
        if(!Xml::tag(text,actor,"actor"))continue;
        const auto* actorName=Xml::attr(text,actor,"name");
        if(!actorName)continue;
        const auto* triggerAnimation=Xml::attr(text,trigger,"anims");
        const auto* behaviorAnimation=Xml::attr(text,behavior,"anims");
        const auto* animation=triggerAnimation?triggerAnimation:behaviorAnimation;
        if(!animation||animation->value==animation->valueEnd)continue;
        Action rule;
        std::wstring actorRaw,animationRaw;
        if(!widen(text.substr(actorName->value,actorName->valueEnd-actorName->value),actorRaw)
            ||!widen(text.substr(animation->value,animation->valueEnd-animation->value),animationRaw)
            ||!decodeEntities(actorRaw,rule.actor)||!decodeEntities(animationRaw,rule.animation))return false;
        if(rule.actor.empty()||rule.animation.empty())continue;
        if(std::find_if(found.begin(),found.end(),[&](const Action& a) {
            return a.actor==rule.actor&&a.animation==rule.animation;
        })==found.end()) {
            if(found.size()>=16384)return false;
            found.push_back(std::move(rule));
        }
    }
    output.insert(output.end(),found.begin(),found.end());
    return true;
}

template<class C> struct Result { Xml::Text<C> text; unsigned inserted=0; bool valid=true; };
template<class C> inline Result<C> inject(const Xml::Text<C>& text) {
    Result<C> result{text};
    if(text.size()>16u*1024u*1024u||actions.size()>16384) { result.valid=false; return result; }
    std::vector<Xml::Node> nodes;
    if(!Xml::parse(text,nodes)||nodes.size()>300000) { result.valid=false; return result; }
    struct Edit { size_t at,length; Xml::Text<C> value; };
    std::vector<Edit> edits;
    std::vector<std::vector<std::wstring>> existing(nodes.size());
    for(size_t i=0;i<nodes.size();++i) {
        const auto& action=nodes[i];
        if(!Xml::tag(text,action,"action")||action.parent==static_cast<size_t>(-1)
            ||!Xml::tag(text,nodes[action.parent],"actor"))continue;
        const auto* name=Xml::attr(text,action,"name");
        std::wstring wideName;
        if(name&&widen(text.substr(name->value,name->valueEnd-name->value),wideName))existing[action.parent].push_back(std::move(wideName));
    }
    for(size_t i=0;i<nodes.size();++i) {
        const auto& actor=nodes[i];
        if(!Xml::tag(text,actor,"actor"))continue;
        const auto* name=Xml::attr(text,actor,"name"); if(!name)continue;
        std::wstring actorName;
        std::wstring actorRaw;
        if(!widen(text.substr(name->value,name->valueEnd-name->value),actorRaw)||!decodeEntities(actorRaw,actorName)) { result.valid=false; result.inserted=0; return result; }
        Xml::Text<C> actorValue=text.substr(name->value,name->valueEnd-name->value), additions;
        for(const auto& rule:actions) {
            if(rule.actor!=actorName)continue;
            const auto id=actionName(rule.actor,rule.animation);
            if(std::find(existing[i].begin(),existing[i].end(),id)!=existing[i].end())continue;
            Xml::Text<C> animation;
            if(!narrow(rule.animation,animation)) { result.valid=false; result.inserted=0; return result; }
            additions+=Xml::ascii<C>("\n<action name=\"");
            for(wchar_t c:id)additions.push_back(static_cast<C>(c));
            additions+=Xml::ascii<C>("\" actor=\"")+InvestigateXml::quoted(actorValue)
                +Xml::ascii<C>("\" actoranim=\"")+attribute(animation)
                +Xml::ascii<C>("\" time=\"auto\" noise=\"0\"/>");
            existing[i].push_back(id); ++result.inserted;
        }
        if(additions.empty())continue;
        additions+=Xml::ascii<C>("\n");
        if(actor.end==actor.openEnd) {
            edits.push_back({actor.openEnd-2,2,Xml::ascii<C>(">")+additions+Xml::ascii<C>("</actor>")});
        } else {
            const size_t close=text.rfind(static_cast<C>('<'),actor.end-1);
            if(close==text.npos||close<actor.start) { result.valid=false; result.inserted=0; return result; }
            edits.push_back({close,0,std::move(additions)});
        }
    }
    std::sort(edits.begin(),edits.end(),[](const Edit& a,const Edit& b){return a.at>b.at;});
    size_t boundary=text.size();
    for(const auto& edit:edits) {
        if(edit.at+edit.length>boundary) { result.valid=false; result.inserted=0; result.text=text; return result; }
        result.text.replace(edit.at,edit.length,edit.value); boundary=edit.at;
    }
    return result;
}

inline bool isTriggerFile(const char* name) {
    if(!name)return false;
    const size_t length=strlen(name); if(length<11)return false;
    const char* tail=name+length-11;
    return (!_stricmp(tail,"trigger.xml")&&(tail==name||tail[-1]=='/'||tail[-1]=='\\'));
}
inline bool parseBytes(const std::vector<BYTE>& bytes,std::vector<Action>& output) {
    if(bytes.size()>=2&&((bytes[0]==0xff&&bytes[1]==0xfe)||(bytes[0]==0xfe&&bytes[1]==0xff))) {
        const bool big=bytes[0]==0xfe; const size_t start=2;
        if((bytes.size()-start)%2)return false;
        std::wstring text; text.reserve((bytes.size()-start)/2);
        for(size_t i=start;i<bytes.size();i+=2)
            text.push_back(static_cast<wchar_t>(big?(static_cast<unsigned>(bytes[i])<<8)|bytes[i+1]:bytes[i]|(static_cast<unsigned>(bytes[i+1])<<8)));
        return parseTriggerXml(text,output);
    }
    if(bytes.size()>=4&&bytes[0]=='<'&&bytes[1]==0) {
        if(bytes.size()%2)return false;
        std::wstring text; text.reserve(bytes.size()/2);
        for(size_t i=0;i<bytes.size();i+=2)text.push_back(static_cast<wchar_t>(bytes[i]|(static_cast<unsigned>(bytes[i+1])<<8)));
        return parseTriggerXml(text,output);
    }
    if(bytes.size()>=4&&bytes[0]==0&&bytes[1]=='<') {
        if(bytes.size()%2)return false;
        std::wstring text; text.reserve(bytes.size()/2);
        for(size_t i=0;i<bytes.size();i+=2)text.push_back(static_cast<wchar_t>((static_cast<unsigned>(bytes[i])<<8)|bytes[i+1]));
        return parseTriggerXml(text,output);
    }
    size_t start=bytes.size()>=3&&bytes[0]==0xef&&bytes[1]==0xbb&&bytes[2]==0xbf?3:0;
    return parseTriggerXml(std::string(bytes.begin()+start,bytes.end()),output);
}

inline bool loadArchive(const std::wstring& path) {
    constexpr size_t maxEntries=65536,maxTriggerFiles=4096,maxFileBytes=4u*1024u*1024u,maxTotalBytes=64u*1024u*1024u;
    std::vector<Action> loaded; bool complete=true;
    try {
        ModResources::Reader reader(path);
        if(!reader.ready) { actions.clear(); return false; }
        const mz_uint count=mz_zip_reader_get_num_files(&reader.zip);
        if(count>maxEntries) { actions.clear(); return false; }
        size_t triggerFiles=0,totalBytes=0;
        for(mz_uint i=0;i<count;++i) {
            mz_zip_archive_file_stat info{};
            if(!mz_zip_reader_file_stat(&reader.zip,i,&info)) { complete=false; continue; }
            if(info.m_is_directory||!isTriggerFile(info.m_filename))continue;
            if(++triggerFiles>maxTriggerFiles||info.m_is_encrypted||!info.m_is_supported
                ||info.m_uncomp_size>maxFileBytes||info.m_uncomp_size>maxTotalBytes-totalBytes) { complete=false; continue; }
            const size_t size=static_cast<size_t>(info.m_uncomp_size); totalBytes+=size;
            std::vector<BYTE> bytes(size);
            if(!mz_zip_reader_extract_to_mem(&reader.zip,info.m_file_index,bytes.data(),size,0)
                ||!parseBytes(bytes,loaded))complete=false;
        }
    } catch(const std::bad_alloc&) { actions.clear(); return false; }
    if(!complete) { actions.clear(); return false; }
    actions.swap(loaded);
    return true;
}
inline bool loadInstalled() {
    const auto data=ModStorage::dataRoot();
    return !data.empty()&&loadArchive(data+L"\\gamedata.bnd");
}
}
