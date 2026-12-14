#pragma once

// This is the game's resource stream, which the runtime receives from its
// BND filesystem. Authored actor blocks live inside standard XML documents.
struct ResourceFileSystem:FileSystem {
    void** open(void** out,const char* path) override {
        paths.emplace_back(path);return FileSystem::open(out,path);
    }
    std::vector<std::string> paths;
};
static void testArchiveResources() {
    stage="independent actor resources in standard game XML";
    const std::string first="<actor name='neighbor' gfx='neighbor'><speed name='mg0' speed='3'/></actor>";
    const std::string custom="<actor name='neighbor2' gfx='neighbor2'><speed name='mg0' speed='7' start='0' noise='0'/>"
        "<action name='solo' actor='neighbor2' actoranim='ms0' time='7' noise='0' "
        "behavior='anger' behavioractor='neighbor2' angertime='9'/></actor>";
    const std::string plainLevel="<object name='table' gfx='table'/>";
    const std::string levelActor="<actor name='neighbor2'><action name='peep' actor='neighbor2' time='4'/></actor>";
    auto bytes=[&](const std::string& text,Kind kind,bool behaviors=false) {
        auto result=expandBytes({text.begin(),text.end()},kind,behaviors);return std::string(result.begin(),result.end());
    };
    const auto fallback=bytes(first,Kind::Objects);
    check(fallback.find(first)!=fallback.npos&&fallback.find("gfx='neighbor2'")!=fallback.npos,
        "absent neighbor2 definition gets an independent in-memory fallback");
    const auto authored=bytes(first+custom,Kind::Objects);
    check(authored.find(custom)!=authored.npos&&authored.find(first)!=authored.npos,
        "authored actor block and original actor survive without replacement by disk overlays");
    bytes("<actor name='neighbor2' gfx='neighbor2' gfxdata='neighbor_blue'/>",Kind::Objects);
    check(pixelSource=="neighbor_blue","actor gfxdata chooses a custom pixel folder");
    bytes("<actor name='neighbor2' gfx='neighbor2' gfxdata='neighbor'/>",Kind::Objects);
    check(pixelSource=="neighbor","actor gfxdata can restore original pixel folder");
    const auto behavior=bytes(first+custom,Kind::Objects,true);
    check(behavior.find("anger2@9@-1@0@")!=behavior.npos&&behavior.find("angertime=")==behavior.npos,
        "PetAlarm metadata is transformed in the authored archive actor block");
    check(bytes(plainLevel+levelActor,Kind::Objects).find(levelActor)!=std::string::npos,
        "level-specific actor additions are read from the level XML");
    {
        const auto encoded=bytes("<actor name='woody'><action name='kill4' actor='neighbor2' time='9' "
            "behavior='anger' behavioractor='neighbor2' angertime='7' angertype='once'/></actor>",Kind::Objects,true);
        std::vector<SecondNeighborXml::Node> nodes;
        check(SecondNeighborXml::parse(encoded,nodes),"authored kill behavior and private dispatch remain valid XML");
        std::vector<std::string> behaviorIds;
        for(const auto& node:nodes)if(SecondNeighborXml::tag(encoded,node,"action")) {
            if(const auto* attr=SecondNeighborXml::attr(encoded,node,"behavior"))
                behaviorIds.push_back(encoded.substr(attr->value,attr->valueEnd-attr->value));
        }
        check(behaviorIds.size()==2&&behaviorIds[0]==behaviorIds[1]&&behaviorIds[0].find("anger2@7@1@0@")!=std::string::npos,
            "public and private kill names share the same encoded PetAlarm rule and quota identity");
    }
    for(Kind kind:{Kind::Graphics,Kind::Animations}) {
        const std::string own="<object name='neighbor2'><animation name='own'/></object>";
        auto text="<all_objects><object name='neighbor'><animation name='stock'/></object>"+own+"</all_objects>";
        check(bytes(text,kind)==text,"authored independent graphics and animation groups take precedence in standard XML");
    }
    NativeStrings strings;ResourceFileSystem fs;Screen screen;Ref gameLoader,list,level;
    fs.text="<?xml version='1.0'?><actor name='neighbor' gfx='neighbor'>"
        "<action name='native_only' actor='neighbor' actoranim='ms0' time='3' noise='0'/></actor>"+custom;
    native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
    World world;field<void*>(&world,4)=level.value;
    reinterpret_cast<void**(__cdecl*)(void**,void*,void*)>(loader+0x5680)(&gameLoader.value,&fs,&screen);
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&list.value);
    reinterpret_cast<void(__thiscall*)(void*,void*,const char*)>(loader+0x4f70)(gameLoader.value,list.value,"generic\\objects.xml");
    void* table[128];for(auto& entry:table)entry=reinterpret_cast<void*>(&ignoreMessage);
    for(unsigned offset=0;offset<(GameBuild::b84?0x1b0u:0x1a8u);offset+=4) {
        void* fn=field<void*>(native<void*>(0x4e6cc8),offset);
        if(fn!=native<void*>(0x401000))table[offset/4]=fn;
    }
    BYTE receiver[0x18]{};field<void*>(receiver,0)=table;field<void*>(receiver,0x14)=&world;
    auto dispatch=[&]() {
        void* head=field<void*>(list.value,8);
        for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
            void* message=field<void*>(node,8);method<bool(__thiscall*)(void*,void*)>(message,8)(message,receiver);
        }
    };
    dispatch();
    check(fs.paths==std::vector<std::string>{"generic\\objects.xml"},"actor XML is read solely from the original Loader path");
    Ref firstName,secondName,a,b,solo,stock,serviceName;
    firstName.value=makeString(L"neighbor");secondName.value=makeString(L"neighbor2");
    solo.value=makeString(L"solo");stock.value=makeString(L"native_only");serviceName.value=makeString(L"_petalarm_destroy");
    native<Lookup>(0x433030)(level.value,&a.value,firstName.value);
    native<Lookup>(0x433030)(level.value,&b.value,secondName.value);
    check(a.value&&b.value&&a.value!=b.value,"archive XML creates two real native actor instances");
    auto has=[&](void* actor,void* action) {
        return native<bool(__thiscall*)(void*,void*,void*)>(0x4302c0)(actor,field<void*>(actor,4),action);
    };
    check(has(b.value,solo.value)&&!has(a.value,solo.value),"authored objects.xml actor block supplies only the second actor's real action table");
    check(has(a.value,stock.value)&&!has(b.value,stock.value),"native first actor's action table is preserved when the second is customized");
    check(has(a.value,serviceName.value)&&has(b.value,serviceName.value),"custom actor and PetAlarm service coexist in native action tables");
    release(list.value);list.value=nullptr;
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&list.value);
    fs.text="<?xml version='1.0'?>"+plainLevel+levelActor;
    reinterpret_cast<void(__thiscall*)(void*,void*,const char*)>(loader+0x4f70)(gameLoader.value,list.value,"level_test\\objects.xml");
    dispatch();Ref peep;peep.value=makeString(L"peep");
    check(has(b.value,peep.value)&&!has(a.value,peep.value)&&has(b.value,solo.value)&&has(a.value,stock.value),
        "real native parser merges level-only authored actor additions without changing the first actor");
    release(field<void*>(receiver,8));
}

struct ImageFixtureFileSystem {
    virtual void addRef() { ++references; }
    virtual void dropRef() { --references; }
    virtual unsigned unused8() { return 0; }
    virtual void** open(void** output,const char* path) {
        paths.emplace_back(path);*output=nullptr;
        bool authored=secondImage(path);
        if(authored&&!own) { if(throws)throw 1;return output; }
        *output=new File(authored?"own":"original");return output;
    }
    unsigned references=1;
    bool own=false,throws=false;
    std::vector<std::string> paths;
};
static void* imageProbeOffset,*imageProbeGraphics,*imageProbeVideo;
static unsigned imageProbeId;
static std::string imageProbeContent;
static void __fastcall imageProbe(void* offset,void*,void* graphics,void* name,unsigned id,void* video,void* fs) {
    imageProbeOffset=offset;imageProbeGraphics=graphics;imageProbeVideo=video;imageProbeId=id;
    Ref file;const auto path=PathXml::utf8(pathString(name));
    method<void**(__thiscall*)(void*,void**,const char*)>(fs,0xc)(fs,&file.value,path.c_str());
    check(file.value!=nullptr,"graphics file adapter returns a valid source");
    char bytes[16]{};const auto count=method<unsigned(__thiscall*)(void*,void*,unsigned)>(file.value,0x18)(file.value,bytes,sizeof(bytes));
    imageProbeContent.assign(bytes,count);
}
static void testImageFallback(BYTE* gfx) {
    stage="native image-hook ABI and pixel lookup";
    ImageFixtureFileSystem fs;ImageLoad original=imageLoadOriginal;
    imageLoadOriginal=reinterpret_cast<ImageLoad>(&imageProbe);
    POINT offset{3,7};BYTE graphics{},video{};Ref name;
    name.value=makeString(L"neighbor2/dot.tga");
    auto invoke=[&]() {
        reinterpret_cast<ImageLoad>(gfx+0x29a60)(&offset,&graphics,name.value,17,&video,&fs);
        check(imageProbeOffset==&offset&&imageProbeGraphics==&graphics&&imageProbeVideo==&video&&imageProbeId==17,
            "native five-stack-argument image ABI preserved by detour");
        check(fs.references==1,"temporary graphics filesystem adapter releases its source");
    };
    invoke();check(fs.paths==std::vector<std::string>{"neighbor2/dot.tga","neighbor/dot.tga"}&&imageProbeContent=="original",
        "missing own pixels fall back to original neighbor assets");
    fs.paths.clear();fs.own=true;invoke();
    check(fs.paths==std::vector<std::string>{"neighbor2/dot.tga"}&&imageProbeContent=="own","authored second actor pixels are requested from the game archive filesystem");
    fs.paths.clear();fs.own=false;fs.throws=true;invoke();
    check(fs.paths.size()==2&&imageProbeContent=="original","archive missing-entry exception permits only the second actor fallback");
    fs.paths.clear();release(name.value);name.value=makeString(L"neighbor/dot.tga");invoke();
    check(fs.paths==std::vector<std::string>{"neighbor/dot.tga"},"original actor pixel requests pass through unchanged");
    fs.paths.clear();release(name.value);name.value=makeString(L"neighbor_blue/skin_idle.tga");invoke();
    check(fs.paths==std::vector<std::string>{"neighbor_blue/skin_idle.tga"},"custom graphics folder reaches the original filesystem without neighbor2 fallback");
    fs.paths.clear();release(name.value);name.value=makeString(L"neighbor2/dot.tga");
    readPixelSource(std::string("<actor name='neighbor2' gfx='neighbor2' gfxdata='neighbor_blue'/>"));invoke();
    check(fs.paths==std::vector<std::string>{"neighbor2/dot.tga","neighbor_blue/dot.tga"},
        "actor gfxdata selects the fallback pixel directory");
    readPixelSource(std::string("<actor name='neighbor2' gfx='neighbor2' gfxdata='neighbor'/>"));
    check(!secondImage("neighbor20/dot.tga")&&!secondImage("neighbor2")&&secondImage("NEIGHBOR2\\dot.tga"),
        "asset prefix alias is restricted to the second actor directory");
    imageLoadOriginal=original;
}
static void testMissingArchiveImage(const wchar_t* gameExe) {
    stage="first-load missing neighbor2 pixels";
    ModResources::Reader archive(ModStorage::dataRoot(gameExe)+L"\\gfxdata.bnd");
    check(archive.ready,"game graphics archive opens for first-load lookup");
    check(!archivedImage(archive,"neighbor2/__missing_probe__.tga"),
        "missing second-neighbor image is known before native filesystem open");
    ImageFixtureFileSystem fs;
    {
        ImageFileSystem proxy(&fs,&archive);
        Ref file;
        proxy.open(&file.value,"neighbor2/__missing_probe__.tga");
        check(file.value&&fs.paths==std::vector<std::string>{"neighbor/__missing_probe__.tga"},
            "first load uses original pixels without probing a missing neighbor2 folder");
    }
    check(fs.references==1,"archive-aware graphics adapter releases its source");
}

static std::vector<std::wstring> nativePixelPaths;
static void __fastcall captureNativePixelPath(void*,void*,void*,void* name,unsigned,void*,void*) {
    nativePixelPaths.push_back(pathString(name));
}

static void testIndependentGraphics(const wchar_t* loaderPath) {
    stage="real GFXEngine independent animation clocks";
    std::wstring path(loaderPath);path.resize(path.find_last_of(L"/\\")+1);path+=L"GFXEngine.dll";
    BYTE* gfx=reinterpret_cast<BYTE*>(LoadLibraryW(path.c_str()));
    check(gfx!=nullptr,"load native graphics library without a window or game entry point");
    {
        FileSystem fs;Screen screen;RECT rect{0,0,800,600};
        Ref engine,gameLoader,list;
        reinterpret_cast<void**(__cdecl*)(void**,void*,void*,const RECT*,void*,void*,void*)>(gfx+0x264e0)(
            &engine.value,nullptr,&fs,&rect,nullptr,nullptr,nullptr);
        check(engine.value!=nullptr,"real GFXEngine constructor accepts headless context");
        reinterpret_cast<void**(__cdecl*)(void**,void*,void*)>(loader+0x5680)(&gameLoader.value,&fs,&screen);
        reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&list.value);
        fs.text="<?xml version=\"1.0\"?><all_objects><object name='neighbor'>";
        for(const char* name:{"mg0","enter","leave"}) {
            fs.text+="<animation name='"+std::string(name)+"' type='loop'></animation>";
        }
        fs.text+="</object><object name='doorback'>"
            "<animation name='neighbor_enter' type='loop'></animation>"
            "<animation name='neighbor_leave' type='loop'></animation></object></all_objects>";
        reinterpret_cast<void(__thiscall*)(void*,void*,const char*)>(loader+0x4b70)(gameLoader.value,list.value,"generic\\anims.xml");
        BYTE receiver[0x18]{};field<void*>(receiver,0)=gfx+0xa1c10;field<void*>(receiver,4)=engine.value;
        auto dispatch=[&]() {
            void* head=field<void*>(list.value,8);
            for(void* n=field<void*>(head,0);n!=head;n=field<void*>(n,0)) {
                void* msg=field<void*>(n,8);method<bool(__thiscall*)(void*,void*)>(msg,8)(msg,receiver);
            }
            release(list.value);list.value=nullptr;
            reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&list.value);
        };
        dispatch();
        fs.text="<?xml version=\"1.0\"?><actor name='neighbor' gfx='neighbor'/>";
        reinterpret_cast<void(__thiscall*)(void*,void*,const char*)>(loader+0x4f70)(gameLoader.value,list.value,"generic\\objects.xml");
        dispatch();
        Ref firstName,secondName,legacyName,clipName,first,second,legacy;
        firstName.value=makeString(L"neighbor");secondName.value=makeString(L"neighbor2");legacyName.value=makeString(L"legacy_shared");
        BYTE binding[0x10]{};field<void*>(binding,4)=legacyName.value;field<void*>(binding,8)=firstName.value;
        reinterpret_cast<bool(__thiscall*)(void*,void*)>(gfx+0x27c90)(receiver,binding);
        auto find=[&](Ref& out,void* name) {
            reinterpret_cast<void**(__stdcall*)(void*,void**,void*)>(gfx+0x2b980)(field<void*>(engine.value,4),&out.value,name);
            check(out.value!=nullptr,"native render instance found by its own actor name");
        };
        find(first,firstName.value);find(second,secondName.value);find(legacy,legacyName.value);
        check(first.value!=second.value&&first.value!=legacy.value,"all native outer render instances are distinct");
        check(field<void*>(first.value,0x24)!=field<void*>(second.value,0x24),"neighbor2 has its own native graphics template");
        auto select=[&](void* name) {
            BYTE message[0x10]{};field<void*>(message,4)=name;field<void*>(message,8)=clipName.value;
            reinterpret_cast<bool(__thiscall*)(void*,void*)>(gfx+0x284e0)(receiver,message);
        };
        auto advance=reinterpret_cast<bool(__thiscall*)(void*)>(gfx+0x29880);
        for(const wchar_t* name:{L"mg0",L"enter",L"leave"}) {
            release(clipName.value);clipName.value=makeString(name);
            select(firstName.value);select(secondName.value);select(legacyName.value);
            void* a=field<void*>(first.value,0x28),*b=field<void*>(second.value,0x28),*old=field<void*>(legacy.value,0x28);
            check(a&&b&&old&&a==old&&a!=b,"legacy graphics share a mutable clip; neighbor2's clip is distinct");
            // Exercise the native cursor operations with a controlled length.
            // No frame pixels or video device are needed; restore the empty
            // clip length before the real native destructors run.
            check(field<int>(a,0x18)==0&&field<int>(b,0x18)==0,"headless XML fixture creates empty native clips");
            field<int>(a,0x18)=field<int>(b,0x18)=4;
            advance(a);const int initial=field<int>(a,0x14);advance(old);
            check(field<int>(a,0x14)==initial+1,"regression reproduced: rendering the legacy second actor advances the first actor's clip");
            select(firstName.value);select(secondName.value);
            advance(a);const int before=field<int>(a,0x14);advance(b);
            check(field<int>(a,0x14)==before&&field<int>(b,0x14)==before,"independent actor updates do not speed up each other's clip");
            select(secondName.value);
            check(field<int>(a,0x14)==before&&field<int>(b,0x14)==-1,"restarting neighbor2's animation does not reset the first neighbor");
            field<int>(a,0x18)=field<int>(b,0x18)=0;
        }
        {
            stage="real Loader door actions and independent door animation clocks";
            Ref doorNames[2],doors[2];
            doorNames[0].value=makeString(L"anc/lir");doorNames[1].value=makeString(L"kit/lir");
            fs.text="<?xml version='1.0'?>";
            for(const char* name:{"anc/lir","kit/lir"})fs.text+="<door name='"+std::string(name)+"' gfx='doorback'>"
                "<action name='enter' actor='neighbor' actoranim='inv' objanim='neighbor_enter' objnextanim='ms' time='11' noise='0'/>"
                "<action name='leave' actor='neighbor' actoranim='inv' objanim='neighbor_leave' objnextanim='ms' time='22' noise='0'/></door>";
            reinterpret_cast<void(__thiscall*)(void*,void*,const char*)>(loader+0x4f70)(gameLoader.value,list.value,"level_test\\objects.xml");
            std::vector<std::pair<std::wstring,std::wstring>> parsedClips;
            void* head=field<void*>(list.value,8);
            for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
                void* msg=field<void*>(node,8);if(field<void*>(msg,0)!=loader+0x27564)continue;
                const auto actor=stringText(field<void*>(msg,8));
                // Native Action reference fields include strings and expressions.
                // Read only actual NativeStrings, then select the decoded clip.
                for(unsigned offset=4;offset<=0x20;offset+=4) {
                    void* value=field<void*>(msg,offset);
                    if(!value||field<void*>(value,0)!=field<void*>(field<void*>(msg,8),0))continue;
                    const auto clip=stringText(value);
                    if(clip==L"neighbor_enter"||clip==L"neighbor_leave"||clip==L"neighbor2_enter"||clip==L"neighbor2_leave")
                        parsedClips.emplace_back(actor,clip);
                }
            }
            const std::vector<std::pair<std::wstring,std::wstring>> expected{
                {L"neighbor",L"neighbor_enter"},{L"neighbor2",L"neighbor2_enter"},
                {L"neighbor",L"neighbor_leave"},{L"neighbor2",L"neighbor2_leave"}};
            check(parsedClips.size()==8&&std::equal(expected.begin(),expected.end(),parsedClips.begin())
                &&std::equal(expected.begin(),expected.end(),parsedClips.begin()+4),
                "real Loader decodes isolated door clips for neighbor2 and original clips for neighbor");
            dispatch();find(doors[0],doorNames[0].value);find(doors[1],doorNames[1].value);
            check(doors[0].value!=doors[1].value&&field<void*>(doors[0].value,0x24)==field<void*>(doors[1].value,0x24),
                "different native doors retain the same original door graphics template");
            for(unsigned action=0;action<4;action+=2) {
                release(clipName.value);clipName.value=makeString(parsedClips[action].second.c_str());select(doorNames[0].value);
                release(clipName.value);clipName.value=makeString(parsedClips[action+1].second.c_str());select(doorNames[1].value);
                void* a=field<void*>(doors[0].value,0x28),*b=field<void*>(doors[1].value,0x28);
                check(a&&b&&a!=b,"native enter/leave actions select separate mutable clips on shared door graphics");
                check(field<int>(a,0x18)==0&&field<int>(b,0x18)==0,"door cursor fixture uses empty native clips");
                field<int>(a,0x18)=field<int>(b,0x18)=4;
                advance(a);const int before=field<int>(a,0x14);advance(b);
                check(field<int>(a,0x14)==before&&field<int>(b,0x14)==before,"two simultaneous doors do not accelerate each other's animation");
                select(doorNames[1].value);
                check(field<int>(a,0x14)==before&&field<int>(b,0x14)==-1,"neighbor2's door transition cannot restart the first neighbor's clip");
                field<int>(a,0x18)=field<int>(b,0x18)=0;
            }
        }
        {
            void* unchanged=field<void*>(first.value,0x28);
            fs.text="<?xml version='1.0'?><all_objects><object name='neighbor2'>"
                "<animation name='own_level' type='loop'></animation></object></all_objects>";
            reinterpret_cast<void(__thiscall*)(void*,void*,const char*)>(loader+0x4b70)(gameLoader.value,list.value,"level_test\\anims.xml");
            dispatch();release(clipName.value);clipName.value=makeString(L"own_level");select(secondName.value);
            check(field<void*>(second.value,0x28)&&field<void*>(first.value,0x28)==unchanged,
                "native graphics receiver accepts authored level animations from the standard archive XML");
        }
        {
            stage="native custom gfx group and image folder";
            const ImageLoad saved=imageLoadOriginal;
            imageLoadOriginal=reinterpret_cast<ImageLoad>(&captureNativePixelPath);
            nativePixelPaths.clear();
            fs.text="<?xml version='1.0'?><all_objects><object name='neighbor_blue'><gfxdata>"
                "<file image='skin_idle.tga' offset='412/316'/></gfxdata></object></all_objects>";
            reinterpret_cast<void(__thiscall*)(void*,void*,const char*)>(loader+0x4b70)(gameLoader.value,list.value,"generic\\gfxdata.xml");
            dispatch();imageLoadOriginal=saved;
            check(nativePixelPaths==std::vector<std::wstring>{L"neighbor_blue/skin_idle.tga"},
                "real Loader and GFXEngine build the pixel path from the authored graphics group");
            fs.text="<?xml version='1.0'?><all_objects><object name='neighbor_blue'>"
                "<animation name='blue_idle' type='loop'/></object></all_objects>";
            reinterpret_cast<void(__thiscall*)(void*,void*,const char*)>(loader+0x4b70)(gameLoader.value,list.value,"generic\\anims.xml");dispatch();
            fs.text="<?xml version='1.0'?><actor name='neighbor2' gfx='neighbor_blue'/>";
            reinterpret_cast<void(__thiscall*)(void*,void*,const char*)>(loader+0x4f70)(gameLoader.value,list.value,"generic\\objects.xml");dispatch();
            release(second.value);second.value=nullptr;find(second,secondName.value);
            release(clipName.value);clipName.value=makeString(L"blue_idle");select(secondName.value);
            check(field<void*>(second.value,0x28)&&field<void*>(second.value,0x24)!=field<void*>(first.value,0x24),
                "neighbor2 binds its custom gfx group and animation independently of the first actor");
        }
        release(field<void*>(receiver,8));release(field<void*>(receiver,0xc));release(field<void*>(receiver,0x10));
    }
    FreeLibrary(reinterpret_cast<HMODULE>(gfx));
}
