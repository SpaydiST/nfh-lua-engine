#pragma once
// Test-only. The retired XML schedule format: the old generated templates and the
// reader, kept so the stock tables can still be checked against the JSON compiler.
// Production code never includes this file.
#include "NeighborPathXmlReader.h"
static std::string legacyPathTemplate(const std::wstring& level) {
    const size_t route=pathRoute(level);std::wostringstream out;
    out<<L"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
        L"<!-- Generated once. Edit this file; restart the level to reload. -->\n"
        L"<neighbor_path version=\"1\" level=\""<<PathXml::escape(level)<<L"\">\n";
    for(int who=0;who<2;++who) {
        out<<L"  <actor name=\""<<(who?L"neighbor2":L"neighbor")<<L"\" loop=\"true\">\n";
        for(const auto& step:defaultPath(route,who).steps) {
            if(step.kind==PathXml::Kind::Native)out<<L"    <native activity=\""<<step.activity<<L"\"/>\n";
            else out<<L"    <wait time=\""<<step.time<<L"\"/>\n";
        }
        out<<L"  </actor>\n";
    }
    out<<L"</neighbor_path>\n";return PathXml::utf8(out.str());
}
static std::string pathTemplate(const std::wstring& level) {
    for(const auto& path:StockNeighborPaths::defaults)if(level==path.level)return path.xml;
    return legacyPathTemplate(level);
}
