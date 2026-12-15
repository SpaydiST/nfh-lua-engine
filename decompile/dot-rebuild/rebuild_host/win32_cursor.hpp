#pragma once
#include "native_cursor.hpp"
#include <windows.h>
#include <cstring>

namespace nfh::rebuild::cursor {
class Win32Set {
public:
    Win32Set()=default;
    Win32Set(const Win32Set&)=delete;
    Win32Set& operator=(const Win32Set&)=delete;
    ~Win32Set(){
        for(auto cursor:set_)if(cursor) {
            if(GetCursor()==cursor)SetCursor(system(false));
            DestroyCursor(cursor);
        }
    }
    void load(const SceneAssets& art) noexcept {
        for(std::size_t i=0;i<entries.size();++i)if(!set_[i]) {
            if(const auto decoded=read(art,entries[i]))set_[i]=create(entries[i],*decoded);
        }
    }
    void select(Shape which) const noexcept {
        const auto index=static_cast<unsigned>(which);
        const auto image=index<set_.size()?set_[index]:nullptr;
        // Never install a null handle for a missing/malformed colored sprite.
        const auto handle=image?image:system(which==Shape::wait);
        if(handle && GetCursor()!=handle)SetCursor(handle);
    }
private:
    std::array<HCURSOR,entries.size()> set_{};
    static HCURSOR system(bool waiting) noexcept {
        return LoadCursorW(nullptr,MAKEINTRESOURCEW(waiting?32514:32512)); // IDC_WAIT/ARROW
    }
    static HCURSOR create(const Entry& entry,const Pixels& pixels) noexcept {
        constexpr int side=Pixels::side;
        BITMAPINFO dib{};
        dib.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
        dib.bmiHeader.biWidth=side;
        dib.bmiHeader.biHeight=-side;
        dib.bmiHeader.biPlanes=1;
        dib.bmiHeader.biBitCount=32;
        dib.bmiHeader.biCompression=BI_RGB;
        void* bits=nullptr;
        auto color=CreateDIBSection(nullptr,&dib,DIB_RGB_COLORS,&bits,nullptr,0);
        if(!color || !bits) {
            if(color)DeleteObject(color);
            return nullptr;
        }
        std::memcpy(bits,pixels.bgra.data(),pixels.bgra.size());
        const std::array<BYTE,side*side/8> blank{};
        auto mask=CreateBitmap(side,side,1,1,blank.data());
        HCURSOR result=nullptr;
        if(mask) {
            ICONINFO info{FALSE,entry.x,entry.y,mask,color};
            result=CreateIconIndirect(&info);
            DeleteObject(mask);
        }
        DeleteObject(color);
        return result;
    }
};
} // namespace nfh::rebuild::cursor
