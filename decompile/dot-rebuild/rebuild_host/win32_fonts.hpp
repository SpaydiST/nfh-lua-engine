#pragma once
#include "game_fonts.hpp"
#include <windows.h>
#include <array>
#include <fstream>

namespace nfh::rebuild::font {
class Win32Set {
public:
    Win32Set()=default;
    Win32Set(const Win32Set&)=delete;
    Win32Set& operator=(const Win32Set&)=delete;
    ~Win32Set(){
        for(std::size_t i=count_;i>0;--i)RemoveFontMemResourceEx(loaded_[i-1]);
    }
    void load(const bnd::Archive& game,const std::filesystem::path& data) noexcept {
        if(tried_)return;
        tried_=true;
        try {
            const auto manifest=read(game);
            charset_=static_cast<BYTE>(manifest.charset.value_or(DEFAULT_CHARSET));
            for(const auto& name:manifest.installs) {
                try {
                    const auto path=locate(data,name);
                    if(!path)continue;
                    std::ifstream in(*path,std::ios::binary);
                    std::vector<std::uint8_t> bytes{std::istreambuf_iterator<char>(in),{}};
                    if(bytes.empty() || bytes.size()>fontLimit)continue;
                    auto names=makePrivate(bytes);
                    DWORD faces=0;
                    // Windows copies the bytes. A face without readable names cannot be asked for.
                    if(names.empty())continue;
                    if(const auto font=AddFontMemResourceEx(bytes.data(),static_cast<DWORD>(bytes.size()),nullptr,&faces)){
                        loaded_[count_++]=font;
                        names_.merge(names);
                    }
                } catch(const std::exception&) {
                    // A missing/unusable face does not disable the others.
                }
            }
        } catch(const std::exception&) {
            // Leave fallback fonts usable with older or malformed asset sets.
        }
    }
    BYTE charset() const noexcept {return charset_;}
    std::size_t loaded() const noexcept {return count_;}
    // The game's own face when it was loaded, else the name for GDI to look up.
    std::wstring family(std::wstring name) const {
        if(name.empty())return name;
        auto own=name;
        own.front()=static_cast<wchar_t>(privateMark);
        std::u16string key(own.begin(),own.end());
        for(auto& c:key)if(c>=u'A'&&c<=u'Z')c=static_cast<char16_t>(c-u'A'+u'a');
        return names_.count(key)?own:name;
    }
private:
    std::array<HANDLE,manifestLimit> loaded_{};
    std::set<std::u16string> names_;
    std::size_t count_=0;
    BYTE charset_=DEFAULT_CHARSET;
    bool tried_=false;
};
} // namespace nfh::rebuild::font
