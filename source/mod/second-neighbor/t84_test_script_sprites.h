#pragma once
// World sprites from scripts: XML injection with pictures from gfxdata.bnd, reuse
// of existing graphics, and the real Loader parse of the injected objects.xml.
static std::vector<BYTE> spriteTga(int w,int h) {
    std::vector<BYTE> b(18+size_t(w)*h*2,0);
    b[2]=2;b[12]=BYTE(w);b[13]=BYTE(w>>8);b[14]=BYTE(h);b[15]=BYTE(h>>8);b[16]=16;b[17]=0x24;   // as stock world frames
    for(size_t i=18;i<b.size();i+=2) { b[i]=0x34;b[i+1]=0xf2; }
    return b;
}
static std::vector<BYTE> spritePictures(const std::wstring& relative) {
    if(relative==L"lir/ghost/g1.tga"||relative==L"lir/ghost/g2.tga")return spriteTga(3,2);
    if(relative==L"lir/ghost/fly.tga")return spriteTga(5,4);
    if(relative==L"lir/broken/b1.tga")return {1,2,3};
    return {};
}
static std::set<std::wstring> spriteFolders() { return {L"lir/tv",L"lir/ghost"}; }
static void testScriptBorrow();
static void testScriptSprites() {
    stage="script world sprites";
    ScriptSprites::pictureOverride=&spritePictures;
    ScriptSprites::foldersOverride=&spriteFolders;
    const auto sprites=ScriptSprites::parse(
        L"lir/ghost\tlir/ghost\tlir\t12\t300\t280\t0\t0\t0\t0\t0\tms:loop:g1.tga,g2.tga;fly:oneshot:fly.tga\n"
        L"lir/tv_copy\tlir/tv\tkit\t3\t0\t0\t0\t0\t0\t0\t0\t\n"                          // reuses the stock TV graphics
        L"lir/missing\tlir/missing\tlir\t5\t0\t0\t0\t0\t0\t0\t0\tms:loop:none.tga\n"
        L"lir/broken\tlir/broken\tlir\t5\t0\t0\t0\t0\t0\t0\t0\tms:loop:b1.tga\n"
        L"lir/nogfx\tlir/nothere\tlir\t5\t0\t0\t0\t0\t0\t0\t0\t\n"                       // reuse of graphics that do not exist
        L"lir/away\tlir/ghost\tnowhere\t5\t0\t0\t1\t1\t2\t3\t4\tms:loop:g1.tga\n"
        L"lir/self\tlir/self\tlir\t5\t0\t0\t0\t0\t0\t0\t0\t\n"                           // no frames and no other graphics: dropped
        L"lir/bad\tlir/bad\tlir\t5\t0\t0\t0\t0\t0\t0\t0\tms:loop:../x.tga\n");           // path in a frame: dropped
    check(sprites.size()==6&&sprites[0].anims.size()==2&&sprites[1].anims.empty()&&sprites[1].gfx==L"lir/tv","sprite records parse; unsafe ones are dropped");
    std::vector<std::string> report;
    const std::string objects="<object name=\"lir/tv\" gfx=\"lir/tv\">\r\n</object>\r\n";
    auto o=ScriptSprites::inject(objects,sprites,ScriptSprites::File::Objects,report);
    check(o.valid&&o.added==3&&o.text.find("<object name=\"lir/ghost\" gfx=\"lir/ghost\">")!=std::string::npos
        &&o.text.find("<object name=\"lir/tv_copy\" gfx=\"lir/tv\">")!=std::string::npos&&o.text.find("<object name=\"lir/away\" gfx=\"lir/ghost\">")!=std::string::npos
        &&o.text.find("lir/missing")==std::string::npos&&o.text.find("lir/broken")==std::string::npos&&o.text.find("lir/nogfx")==std::string::npos
        &&o.text.find(objects)==0,"objects.xml gets complete sprites and graphics reuse, after the stock objects");
    std::string all;for(const auto& r:report)all+=r+"\n";
    check(all.find("lir/ghost: added (3x2)")!=std::string::npos&&all.find("lir/missing: left out, frame lir/missing/none.tga not found in gfxdata.bnd")!=std::string::npos
        &&all.find("lir/broken: left out, frame b1.tga is not a readable")!=std::string::npos&&all.find("lir/nogfx: left out, gfx lir/nothere is not a picture folder")!=std::string::npos,
        "objects.xml reports every sprite once");
    report.clear();
    auto g=ScriptSprites::inject(std::string("<?xml version=\"1.0\"?>\r\n<object name=\"lir/tv\">\r\n\t<gfxdata>\r\n\t</gfxdata>\r\n</object>\r\n"),sprites,ScriptSprites::File::Graphics,report);
    check(g.valid&&g.added==1&&g.text.find("<object name=\"lir/ghost\">\r\n\t<gfxdata>\r\n\t\t<file image=\"g1.tga\" offset=\"300/280\"/>\r\n\t\t<file image=\"g2.tga\" offset=\"300/280\"/>\r\n\t\t<file image=\"fly.tga\" offset=\"300/280\"/>")!=std::string::npos
        &&report.empty(),"gfxdata.xml: keyed by graphics, every frame once; reused and shared graphics are not repeated");
    auto a=ScriptSprites::inject(std::string("<?xml version=\"1.0\"?>\r\n<all_objects>\r\n\t<object name=\"lir/tv\"></object>\r\n</all_objects>\r\n"),sprites,ScriptSprites::File::Animations,report);
    const size_t ghost=a.text.find("<object name=\"lir/ghost\">"),closing=a.text.find("</all_objects>");
    check(a.valid&&a.added==1&&ghost!=std::string::npos&&ghost<closing&&a.text.find("<region position=\"300/280\" size=\"3/2\"/>")!=std::string::npos
        &&a.text.find("<animation name=\"ms\" type=\"loop\">\r\n\t\t\t<frame gfx=\"g1.tga\"/>\r\n\t\t\t<frame gfx=\"g2.tga\"/>")!=std::string::npos
        &&a.text.find("<animation name=\"fly\" type=\"oneshot\">")!=std::string::npos,"anims.xml: inside <all_objects>, default region = first frame, ms first");
    std::vector<SecondNeighborXml::Node> nodes;
    check(SecondNeighborXml::parse(o.text,nodes)&&SecondNeighborXml::parse(g.text,nodes)&&SecondNeighborXml::parse(a.text,nodes),"injected files stay well-formed");
    report.clear();
    const std::string level="<level name=\"x\">\r\n<room name=\"lir\" offset=\"0/0\">\r\n\t<object name=\"lir/tv\" layer=\"1\" position=\"522/-65\"/>\r\n</room>\r\n"
        "<room name=\"kit\" offset=\"0/0\">\r\n</room>\r\n</level>\r\n";
    auto l=ScriptSprites::inject(level,sprites,ScriptSprites::File::Level,report);
    all.clear();for(const auto& r:report)all+=r+"\n";
    check(l.valid&&l.text.find("\t<object name=\"lir/ghost\" layer=\"12\" position=\"0/0\"/>\r\n</room>")!=std::string::npos
        &&l.text.find("<room name=\"kit\" offset=\"0/0\">\r\n\t<object name=\"lir/tv_copy\" layer=\"3\" position=\"0/0\"/>")!=std::string::npos
        &&all.find("lir/ghost: placed in room lir, layer 12")!=std::string::npos&&all.find("lir/away: not placed, room nowhere")!=std::string::npos
        &&l.text.find("lir/missing")==std::string::npos,"level.xml: placed inside the room with layer, position 0/0");
    auto again=ScriptSprites::inject(l.text,sprites,ScriptSprites::File::Level,report);
    auto oAgain=ScriptSprites::inject(o.text,sprites,ScriptSprites::File::Objects,report);
    check(again.added==0&&again.text==l.text&&oAgain.added==0&&oAgain.text==o.text,"a second pass adds nothing");
    check(expandBytes({level.begin(),level.end()},Kind::Level,true,L"level_test")==std::vector<BYTE>(level.begin(),level.end()),
        "level.xml without declared sprites comes back byte for byte");
    // The real Loader parses the injected objects.xml and creates both objects.
    {
        NativeStrings strings;ResourceFileSystem fs;Screen screen;Ref gameLoader,list,level2,ghostName,copyName,ghost2,copy;
        fs.text="<?xml version='1.0'?>"+o.text;
        native<void*(__thiscall*)(void**)>(0x41cc30)(&level2.value);
        World world;field<void*>(&world,4)=level2.value;
        reinterpret_cast<void**(__cdecl*)(void**,void*,void*)>(loader+0x5680)(&gameLoader.value,&fs,&screen);
        reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&list.value);
        reinterpret_cast<void(__thiscall*)(void*,void*,const char*)>(loader+0x4f70)(gameLoader.value,list.value,"level_test\\objects.xml");
        void* table[128];for(auto& entry:table)entry=reinterpret_cast<void*>(&ignoreMessage);
        for(unsigned offset=0;offset<(GameBuild::b84?0x1b0u:0x1a8u);offset+=4) {
            void* fn=field<void*>(native<void*>(0x4e6cc8),offset);
            if(fn!=native<void*>(0x401000))table[offset/4]=fn;
        }
        BYTE receiver[0x18]{};field<void*>(receiver,0)=table;field<void*>(receiver,0x14)=&world;
        void* head=field<void*>(list.value,8);
        for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
            void* message=field<void*>(node,8);method<bool(__thiscall*)(void*,void*)>(message,8)(message,receiver);
        }
        ghostName.value=makeString(L"lir/ghost");copyName.value=makeString(L"lir/tv_copy");
        native<Lookup>(0x433030)(level2.value,&ghost2.value,ghostName.value);
        native<Lookup>(0x433030)(level2.value,&copy.value,copyName.value);
        check(ghost2.value&&copy.value,"the real Loader creates the script objects from the injected objects.xml");
        release(field<void*>(receiver,8));
    }
    ScriptSprites::pictureOverride=nullptr;ScriptSprites::foldersOverride=nullptr;
    // Level names for the console: top-level objects, doors and actors of objects.xml, per level folder.
    ScriptXmlInfo::scanNames(std::string("<object name=\"lir/tv\" gfx=\"lir/tv\"><action name=\"use\"/></object>\r\n<door name=\"room3/room2\"/>\r\n"
        "<actor name=\"woody\"/>\r\n<object name=\"lir/tv\"/>\r\n"),std::wstring(L"Level_Names"));
    check(ScriptXmlInfo::names(L"level_names")==L"lir/tv\nroom3/room2\nwoody\n"&&ScriptXmlInfo::names(L"other").empty(),
        "the level's object, door and actor names are kept per level, once each");
    // Action names of an object for an actor (actions without an actor count for everyone).
    ScriptXmlInfo::scanObjects<char>(std::string("<object name=\"lir/sofa\"><action name=\"sit\"/><action name=\"nap\" actor=\"neighbor\"/>"
        "<action name=\"use\" actor=\"woody\"/><action name=\"reuse\" actor=\"neighbor\"/><action name=\"use\" actor=\"neighbor\"/></object>"));
    check(ScriptXmlInfo::actionNames(L"lir/sofa",L"neighbor")==L"nap\nreuse\nuse\nsit\n"&&ScriptXmlInfo::actionNames(L"lir/sofa",L"woody")==L"use\nsit\n"&&ScriptXmlInfo::actionNames(L"none",L"").empty(),
        "action names are listed per actor, without repeats and without look-alike suffixes");
    {   // door.define: the door pair goes to doorObjects.xml, the door and neighbor link into both rooms of doorLevel.xml
        const auto doorList=ScriptDoors::parse(L"@door\tkit\tbal\tdoorleft\t1\t300\t0\t-250\t0\t1000\n@door\tkit\tkit\tdoorleft\t1\t0\t0\t0\t0\t1000\n@door\tkit\tlir\tdoorup\t1\t0\t0\t0\t0\t1000\n");
        std::vector<std::string> doorReport;
        const auto doorObjects=ScriptDoors::inject<char>(std::string("<object name=\"lir/tv\"/>"),doorList,ScriptDoors::File::Objects,doorReport);
        const auto doorLevel=ScriptDoors::inject<char>(std::string("<level><room name=\"kit\" path1=\"1/2\"><object name=\"a\"/></room><room name=\"bal\"><door name=\"bal/kit\" layer=\"2\" position=\"1/1\"/></room></level>"),doorList,ScriptDoors::File::Level,doorReport);
        check(doorList.size()==1&&doorObjects.valid&&doorObjects.added==2&&doorObjects.text.find("<door name=\"kit/bal\" gfx=\"doorleft\">")!=std::string::npos&&doorObjects.text.find("<door name=\"bal/kit\" gfx=")!=std::string::npos,
            "door.define writes both doorList of a pair to doorObjects.xml and drops unusable records");
        check(doorLevel.valid&&doorLevel.added==1&&doorLevel.text.find("<door name=\"kit/bal\" layer=\"1\" position=\"300/0\"/>")!=std::string::npos&&doorLevel.text.find("<neighbor name=\"bal\" costs=\"1000\" doorin=\"kit/bal\" doorout=\"bal/kit\"/>")!=std::string::npos
            &&doorLevel.text.find("<neighbor name=\"kit\"")==std::string::npos,"door.define places the door and neighbor link in the room, once (a stock door is left alone)");
    }
    {   // the real Loader creates script doors: stock-shaped (doorleft/doorback) and without any gfx attribute
        auto narrowText=[](const std::wstring& w) { std::string o;for(wchar_t c:w)o.push_back(static_cast<char>(c));return o; };
        const std::string noGfx=narrowText(ScriptDoors::block(L"nog/fx",L"none"));
        check(noGfx.find("gfx=")==std::string::npos&&noGfx.find("<door name=")==0,"gfx none writes a door without a gfx attribute");
        const std::string xml="<?xml version='1.0'?>"+narrowText(ScriptDoors::block(L"kit/bal",L"doorleft"))+narrowText(ScriptDoors::block(L"bal/kit",L"doorback"))+noGfx;
        NativeStrings strings;ResourceFileSystem fs;Screen screen;Ref gameLoader,list,level3,aName,bName,cName,doorA,bb,c;
        fs.text=xml;
        native<void*(__thiscall*)(void**)>(0x41cc30)(&level3.value);
        World world;field<void*>(&world,4)=level3.value;
        reinterpret_cast<void**(__cdecl*)(void**,void*,void*)>(loader+0x5680)(&gameLoader.value,&fs,&screen);
        reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&list.value);
        reinterpret_cast<void(__thiscall*)(void*,void*,const char*)>(loader+0x4f70)(gameLoader.value,list.value,"level_test\\objects.xml");
        void* table[128];for(auto& entry:table)entry=reinterpret_cast<void*>(&ignoreMessage);
        for(unsigned offset=0;offset<(GameBuild::b84?0x1b0u:0x1a8u);offset+=4) {
            void* fn=field<void*>(native<void*>(0x4e6cc8),offset);
            if(fn!=native<void*>(0x401000))table[offset/4]=fn;
        }
        BYTE receiver[0x18]{};field<void*>(receiver,0)=table;field<void*>(receiver,0x14)=&world;
        void* head=field<void*>(list.value,8);
        for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
            void* message=field<void*>(node,8);method<bool(__thiscall*)(void*,void*)>(message,8)(message,receiver);
        }
        aName.value=makeString(L"kit/bal");bName.value=makeString(L"bal/kit");cName.value=makeString(L"nog/fx");
        native<Lookup>(0x433030)(level3.value,&doorA.value,aName.value);
        native<Lookup>(0x433030)(level3.value,&bb.value,bName.value);
        native<Lookup>(0x433030)(level3.value,&c.value,cName.value);
        check(doorA.value&&bb.value,"the real Loader creates the script door pair (doorleft, doorback)");
        check(c.value,"the real Loader also creates a door that has no gfx attribute");
        release(field<void*>(receiver,8));
    }
    testScriptBorrow();
}
// Borrowed objects: copied from another level's own files.
static void testScriptBorrow() {
    ScriptBorrow::sourceOverride=[](const std::wstring& level,const std::wstring& file)->std::wstring {
        if(level!=L"level_peep")return {};
        if(file==L"objects.xml")return L"<object name=\"lir/sofa\"/>\r\n<object name=\"lir/tv\" gfx=\"lir/tvset\">\r\n\t<action name=\"use\" actor=\"woody\"/>\r\n</object>\r\n";
        if(file==L"gfxdata.xml")return L"<object name=\"lir/tvset\">\r\n\t<gfxdata><file image=\"tv.tga\" offset=\"10/20\"/></gfxdata>\r\n</object>\r\n";
        if(file==L"anims.xml")return L"<all_objects>\r\n<object name=\"lir/tvset\"><anim name=\"ms\"/></object>\r\n</all_objects>\r\n";
        if(file==L"level.xml")return L"<level><room name=\"lir\">\r\n\t<object name=\"lir/tv\" layer=\"7\" position=\"5/6\"/>\r\n</room></level>\r\n";
        return {};
    };
    {
        const auto borrows=ScriptBorrow::parse(L"lir/ghost\tx\t\t4\t0\t0\t0\t0\t0\t0\t0\t\n@borrow\tlevel_peep\tlir/tv\tlir/tv2\tkitchen\t-1\n"
            L"@borrow\tlevel_peep\tlir/none\tlir/none\t\t-1\n@borrow\tlev\"el\tx\tx\t\t-1\n@borrow\t..\\a\tx\tx\t\t-1\n");
        check(borrows.size()==2&&borrows[0].fromName==L"lir/tv"&&borrows[0].name==L"lir/tv2"&&borrows[0].room==L"kitchen"&&borrows[0].layer==-1,
            "borrow records parse; unsafe ones and sprite lines are skipped");
        std::vector<std::string> report;
        const std::string objects="<object name=\"kit/fridge\"/>\r\n";
        auto o=ScriptBorrow::inject(objects,borrows,ScriptBorrow::File::Objects,report);
        check(o.valid&&o.added==1&&o.text.find("<object name=\"lir/tv2\" gfx=\"lir/tvset\">\r\n\t<action name=\"use\" actor=\"woody\"/>\r\n</object>")!=std::string::npos
            &&o.text.find("kit/fridge")<o.text.find("lir/tv2"),"the object block is copied with its actions and its new name");
        std::string all;for(const auto& r:report)all+=r+"\n";
        check(all.find("lir/none as lir/none: left out")!=std::string::npos,"a missing source object is reported");
        const std::vector<ScriptBorrow::Borrow> sofa{{L"level_peep",L"lir/sofa",L"kit/sofa2",L"",-1}};
        auto s=ScriptBorrow::inject(objects,sofa,ScriptBorrow::File::Objects,report);
        check(s.valid&&s.text.find("<object name=\"kit/sofa2\" gfx=\"lir/sofa\"/>")!=std::string::npos,"a renamed object without gfx keeps its old graphics key");
        auto g=ScriptBorrow::inject(std::string("<object name=\"kit/fridge\"/>\r\n"),borrows,ScriptBorrow::File::Graphics,report);
        check(g.valid&&g.added==1&&g.text.find("<object name=\"lir/tvset\">")!=std::string::npos,"its graphics block comes along");
        auto g2=ScriptBorrow::inject(g.text,borrows,ScriptBorrow::File::Graphics,report);
        check(g2.added==0&&g2.text==g.text,"graphics the level already has are not copied twice");
        auto a=ScriptBorrow::inject(std::wstring(L"<all_objects>\r\n<object name=\"kit/fridge\"/>\r\n</all_objects>\r\n"),borrows,ScriptBorrow::File::Animations,report);
        const size_t tvset=a.text.find(L"<object name=\"lir/tvset\"><anim name=\"ms\"/></object>");
        check(a.valid&&a.added==1&&tvset!=std::wstring::npos&&tvset<a.text.find(L"</all_objects>"),"its animations go inside all_objects");
        auto l=ScriptBorrow::inject(std::string("<level><room name=\"kitchen\">\r\n</room></level>"),borrows,ScriptBorrow::File::Level,report);
        check(l.valid&&l.text.find("\t<object name=\"lir/tv2\" layer=\"7\" position=\"5/6\"/>\r\n</room>")!=std::string::npos,"it is placed with its own layer and position");
        auto l2=ScriptBorrow::inject(l.text,borrows,ScriptBorrow::File::Level,report);
        check(l2.added==0&&l2.text==l.text,"placing twice adds nothing");
        std::vector<SecondNeighborXml::Node> nodes;
        check(SecondNeighborXml::parse(o.text,nodes)&&SecondNeighborXml::parse(g.text,nodes)&&SecondNeighborXml::parse(a.text,nodes)&&SecondNeighborXml::parse(l.text,nodes),
            "files with borrowed objects stay well-formed");
    }
    ScriptBorrow::sourceOverride=nullptr;
    // The same from the game's own data\gamedata.bnd (level_peep/<file>.xml).
    if(!ScriptBorrow::dataOverride.empty()) {
        const std::vector<ScriptBorrow::Borrow> real{{L"level_peep",L"lir/tv",L"test/tv",L"lir",-1},{L"level_peep",L"anc/fro",L"anc/fro2",L"",-1}};
        std::vector<std::string> report;
        auto o=ScriptBorrow::inject(std::string("<object name=\"x\"/>\r\n"),real,ScriptBorrow::File::Objects,report);
        auto g=ScriptBorrow::inject(std::string("<object name=\"x\"/>\r\n"),real,ScriptBorrow::File::Graphics,report);
        auto a=ScriptBorrow::inject(std::string("<all_objects>\r\n</all_objects>\r\n"),real,ScriptBorrow::File::Animations,report);
        auto l=ScriptBorrow::inject(std::string("<level><room name=\"lir\">\r\n</room></level>"),real,ScriptBorrow::File::Level,report);
        std::string all;for(const auto& r:report)all+=r+"\n";
        std::vector<SecondNeighborXml::Node> nodes;
        check(o.added==1&&o.text.find("<object name=\"test/tv\"")!=std::string::npos&&g.added==1&&a.added==1&&l.added==1
            &&SecondNeighborXml::parse(o.text,nodes)&&SecondNeighborXml::parse(g.text,nodes)&&SecondNeighborXml::parse(a.text,nodes)&&SecondNeighborXml::parse(l.text,nodes),
            "lir/tv is borrowed from the real level_peep files");
        check(all.find("anc/fro as anc/fro2: left out, only objects can be borrowed")!=std::string::npos,"doors and actors are not borrowed, with the reason in the log");
        if(o.added!=1||g.added!=1)std::cerr<<all;
    }
}
