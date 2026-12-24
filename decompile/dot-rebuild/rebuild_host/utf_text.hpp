#pragma once
#include <cstdint>
#include <string>
#include <string_view>

// UTF-8 <-> wchar_t (UTF-16 on Windows, UTF-32 elsewhere) without an OS call.
namespace nfh::rebuild::utf {
inline std::wstring wide(std::string_view s) {
    if(s.size()>65535)return L"(text too long)";
    std::wstring out;
    out.reserve(s.size());
    for(std::size_t i=0;i<s.size();) {
        const auto lead=static_cast<unsigned char>(s[i++]);
        const unsigned more=lead<0x80?0u:lead>=0xc2 && lead<0xe0?1u:lead>=0xe0 && lead<0xf0?2u:lead>=0xf0 && lead<0xf5?3u:4u;
        if(more==4 || more>s.size()-i)return L"(invalid UTF-8)";
        std::uint32_t c=more?lead&(0x3fu>>more):lead;
        for(unsigned n=0;n<more;++n) {
            const auto next=static_cast<unsigned char>(s[i++]);
            if((next&0xc0u)!=0x80u)return L"(invalid UTF-8)";
            c=c<<6|(next&0x3fu);
        }
        if((more==2 && c<0x800) || (more==3 && (c<0x10000 || c>0x10ffff)) || (c>=0xd800 && c<0xe000))
            return L"(invalid UTF-8)";
        if(sizeof(wchar_t)==2 && c>=0x10000) {
            out.push_back(static_cast<wchar_t>(0xd800+((c-0x10000)>>10)));
            out.push_back(static_cast<wchar_t>(0xdc00+((c-0x10000)&0x3ffu)));
        } else out.push_back(static_cast<wchar_t>(c));
    }
    return out;
}
inline std::string narrow(std::wstring_view s) {
    if(s.size()>65535)return {};
    std::string out;
    out.reserve(s.size());
    for(std::size_t i=0;i<s.size();++i) {
        auto c=static_cast<std::uint32_t>(s[i]);
        if(sizeof(wchar_t)==2)c&=0xffffu;
        if(c>=0xd800 && c<0xdc00 && i+1<s.size()) {
            const auto low=static_cast<std::uint32_t>(s[i+1])&0xffffu;
            if(low>=0xdc00 && low<0xe000){c=0x10000+((c-0xd800)<<10)+(low-0xdc00);++i;}
        }
        if((c>=0xd800 && c<0xe000) || c>0x10ffff)c=0xfffd;
        if(c<0x80)out.push_back(static_cast<char>(c));
        else {
            const unsigned more=c<0x800?1u:c<0x10000?2u:3u;
            out.push_back(static_cast<char>((0xf00u>>more&0xffu)|(c>>(6*more))));
            for(unsigned n=more;n-->0;)out.push_back(static_cast<char>(0x80|(c>>(6*n)&0x3f)));
        }
    }
    return out;
}
}
