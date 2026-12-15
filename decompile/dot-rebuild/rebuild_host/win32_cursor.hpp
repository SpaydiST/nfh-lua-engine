#pragma once
#include "resource_cursors.hpp"
#include <windows.h>
#include <cstring>

namespace nfh::rebuild::cursor {
class Win32Set {
public:
    Win32Set()=default;
    Win32Set(const Win32Set&)=delete;
    Win32Set& operator=(const Win32Set&)=delete;
    ~Win32Set(){
        for(auto image:set_)release(image);
        for(auto image:resources_)release(image);
    }
    bool load(const SceneAssets& art,const std::filesystem::path& data) noexcept {
        for(std::size_t i=0;i<entries.size();++i)if(!set_[i]) {
            if(const auto decoded=read(art,entries[i]))set_[i]=create(entries[i],*decoded);
        }
        auto bank=adjacentResources(data);
        if(!bank)return false;
        for(std::size_t i=0;i<bank->size();++i)if(!resources_[i]) {
            auto& raw=(*bank)[i].bytes;
            resources_[i]=CreateIconFromResourceEx(raw.data(),static_cast<DWORD>(raw.size()),
                FALSE,0x00030000,Pixels::side,Pixels::side,LR_DEFAULTCOLOR);
        }
        // Never allow a partial bank switch; the independent wait slot
        // does not prevent toggling the twelve gameplay pointers.
        for(std::size_t i=0;i<set_.size();++i)if(!set_[i] || !resources_[i])return false;
        return true;
    }
    void select(Shape which,bool colored) const noexcept {
        const auto image=bankImage(which,colored,set_,resources_);
        const auto handle=image?image:system(which==Shape::wait);
        if(handle && GetCursor()!=handle)SetCursor(handle);
    }
private:
    std::array<HCURSOR,entries.size()> set_{};
    std::array<HCURSOR,entries.size()+1> resources_{};
    static void release(HCURSOR image) noexcept {
        if(!image)return;
        if(GetCursor()==image)SetCursor(system(false));
        DestroyCursor(image);
    }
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
