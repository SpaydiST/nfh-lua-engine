#pragma once
#include "StuckActions.h"
#include <cassert>

inline void testStuckActionsXml() {
    using namespace StuckActions;
    const std::string triggers="<triggers><actor name='neighbor&amp;other'><behavior name='stuck' anims='idle&amp;loop'>"
        "<trigger object='x'/><trigger object='y' anims='walk'/></behavior>"
        "<actor name='neighbor'><behavior name='alarm' anims='unused'><trigger anims='no'/></behavior></actor></actor></triggers>";
    std::vector<Action> parsed;
    assert(parseTriggerXml(triggers,parsed)&&parsed.size()==2);
    assert(parsed[0].actor==L"neighbor&other"&&parsed[0].animation==L"idle&loop");
    assert(parsed[1].actor==L"neighbor&other"&&parsed[1].animation==L"walk");
    assert(actionName(parsed[0].actor,parsed[0].animation)==actionName(L"neighbor&other",L"idle&loop"));
    assert(actionName(parsed[0].actor,parsed[0].animation)!=actionName(parsed[0].actor,L"walk"));

    actions=parsed;
    const auto first=actionName(L"neighbor&other",L"idle&loop");
    Xml::Text<char> firstUtf8;
    assert(narrow(first,firstUtf8));
    const std::string objects="<objects><actor name='neighbor&amp;other'><action name='"+
        firstUtf8+"'/></actor><actor name='neighbor&amp;other'/></objects>";
    const auto injected=inject(objects);
    assert(injected.valid&&injected.inserted==3);
    assert(injected.text.find("actoranim=\"idle&amp;loop\"")!=injected.text.npos);
    assert(injected.text.find("time=\"auto\" noise=\"0\"")!=injected.text.npos);
    std::vector<Xml::Node> nodes;
    assert(Xml::parse(injected.text,nodes));
    const auto again=inject(injected.text);
    assert(again.valid&&again.inserted==0&&again.text==injected.text);

    const std::string malformed="<objects><actor name='neighbor'/>";
    const auto rejected=inject(malformed);
    assert(!rejected.valid&&rejected.text==malformed&&rejected.inserted==0);

    const std::string ascii="<actor name='neighbor'><behavior name='stuck' anims='idle'><trigger/></behavior></actor>";
    std::vector<BYTE> utf16{0xff,0xfe};
    for(unsigned char c:ascii) { utf16.push_back(c); utf16.push_back(0); }
    parsed.clear();
    assert(parseBytes(utf16,parsed)&&parsed.size()==1&&parsed[0].actor==L"neighbor"&&parsed[0].animation==L"idle");
}
