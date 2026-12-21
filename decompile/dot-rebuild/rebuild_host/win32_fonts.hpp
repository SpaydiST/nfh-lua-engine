#pragma once
#include "game_fonts.hpp"
#include <windows.h>
#include <array>

namespace nfh::rebuild::font {
class Win32Set {
public:
    Win32Set()=default;
    Win32Set(const Win32Set&)=delete;
    Win32Set& operator=(const Win32Set&)=delete;
    ~Win32Set(){
        for(std::size_t i=count_;i>0;--i)RemoveFontResourceExW(loaded_[i-1].c_str(),FR_PRIVATE,nullptr);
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
                    // Store the path before registering so no later throwing
                    // allocation can lose ownership of a registered face.
                    loaded_[count_]=*path;
                    if(AddFontResourceExW(loaded_[count_].c_str(),FR_PRIVATE,nullptr)>0)++count_;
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
private:
    std::array<std::filesystem::path,manifestLimit> loaded_{};
    std::size_t count_=0;
    BYTE charset_=DEFAULT_CHARSET;
    bool tried_=false;
};
} // namespace nfh::rebuild::font
