#pragma once
#include <algorithm>
#include <string>
#include <string_view>
#include <vector>

// The text block behind every authored <text> of the menus (GFXEngine 84).
// 1002d0f0 splits and stacks the lines, 10038360 inserts the soft breaks.
namespace nfh::rebuild::text {
struct Size { int w=0,h=0; };
struct Line { std::wstring text; int y=0,w=0; };
struct Layout { std::vector<Line> lines; int w=0,h=0; };

inline bool space(wchar_t c) noexcept {return c==L' '||(c>=L'\t'&&c<=L'\r');}

// G:10038360. A line ends when it would leave less than two blanks of the
// box free. The break falls on the last blank, or inside a word without one.
template<class Measure>
std::wstring breakLines(std::wstring_view in,int width,const Measure& measure) {
    std::wstring out;
    const int margin=2*measure(L" ").w;
    std::size_t start=0,blank=std::wstring_view::npos;
    for(std::size_t p=0;p<in.size();++p){
        if(p<start)continue;
        const bool hard=in[p]==L'\n';
        if(!hard && measure(in.substr(start,p-start)).w+margin<=width){
            if(space(in[p]))blank=p;
            continue;
        }
        const auto end=hard||blank==std::wstring_view::npos?p:blank;
        out.append(in.substr(start,end-start));
        if(!hard)out.push_back(L'\n');
        for(start=end;start<in.size()&&space(in[start]);++start)
            if(in[start]==L'\n')out.push_back(L'\n');
        blank=std::wstring_view::npos;
    }
    if(start<in.size())out.append(in.substr(start));
    return out;
}

// G:1002d0f0. All lines share the tallest height; an empty one takes half.
template<class Measure>
Layout layout(std::wstring_view in,int width,bool wrap,const Measure& measure) {
    const auto text=wrap?breakLines(in,width,measure):std::wstring{in};
    Layout out;
    int height=0;
    for(std::size_t from=0;;){
        const auto to=std::min(text.find(L'\n',from),text.size());
        Line row{text.substr(from,to-from)};
        const auto size=measure(row.text);
        row.w=size.w;
        out.w=std::max(out.w,size.w);
        height=std::max(height,size.h);
        out.lines.push_back(std::move(row));
        if(to==text.size())break;
        from=to+1;
    }
    for(auto& row:out.lines){row.y=out.h;out.h+=row.text.empty()?height/2:height;}
    return out;
}
}
