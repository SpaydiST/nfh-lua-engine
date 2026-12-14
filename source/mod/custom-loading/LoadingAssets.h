#pragma once
#include "../ModResources.h"
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <memory>
#include <vector>

namespace CustomLoading {
inline unsigned word(const BYTE* p) { return unsigned(p[0])|(unsigned(p[1])<<8); }
inline uint32_t dword(const BYTE* p) {
    return uint32_t(p[0])|(uint32_t(p[1])<<8)|(uint32_t(p[2])<<16)|(uint32_t(p[3])<<24);
}
inline std::vector<BYTE> readAsset(const std::wstring& path) {
    return ModResources::readPath(path);
}
// Validate before handing data to the legacy decoder, which trusts RLE counts.
// Support the game's true-color TGA formats, including its stock 24-bit RLE.
inline bool validTga(const std::vector<BYTE>& bytes) {
    if(bytes.size()<18||bytes[1]||(bytes[2]!=2&&bytes[2]!=10)
        ||(bytes[16]!=24&&bytes[16]!=32)||(bytes[17]&0xd0))return false;
    const size_t width=word(bytes.data()+12),height=word(bytes.data()+14),pixel=bytes[16]/8;
    if(!width||!height||width>4096||height>4096)return false;
    size_t position=18u+bytes[0],remaining=width*height;
    if(position>bytes.size())return false;
    if(bytes[2]==2)return remaining<=(bytes.size()-position)/pixel;
    while(remaining) {
        if(position==bytes.size())return false;
        const BYTE packet=bytes[position++];
        const size_t count=(packet&0x7f)+1u,size=(packet&0x80)?pixel:count*pixel;
        if(count>remaining||size>bytes.size()-position)return false;
        position+=size;remaining-=count;
    }
    return true;
}
inline bool validWav(const std::vector<BYTE>& bytes) {
    if(bytes.size()<44||memcmp(bytes.data(),"RIFF",4)||memcmp(bytes.data()+8,"WAVE",4))return false;
    const uint64_t end64=uint64_t(dword(bytes.data()+4))+8;
    if(end64>bytes.size()||end64<12)return false;
    const size_t end=static_cast<size_t>(end64);
    unsigned block=0;size_t samples=0;
    for(size_t position=12;position<end;) {
        if(end-position<8)return false;
        const BYTE* chunk=bytes.data()+position;
        const size_t size=dword(chunk+4);position+=8;
        if(size>end-position)return false;
        if(!memcmp(chunk,"fmt ",4)) {
            if(block||size<16)return false;
            const BYTE* format=bytes.data()+position;
            const unsigned channels=word(format+2),rate=dword(format+4),bits=word(format+14);
            if(word(format)!=1||(channels!=1&&channels!=2)||(bits!=8&&bits!=16)
                ||rate<8000||rate>48000||word(format+12)!=channels*(bits/8)
                ||dword(format+8)!=rate*channels*(bits/8))return false;
            block=channels*(bits/8);
        } else if(!memcmp(chunk,"data",4)) {
            if(samples||!size)return false;
            samples=size;
        }
        position+=size;
        if(size&1) { if(position==end)return false;++position; }
    }
    return block&&samples&&samples%block==0;
}
struct Assets {
    std::wstring pictureName;
    std::vector<BYTE> picture,sound;
};
inline Assets loadAssets(const std::wstring& root,const std::wstring& level) {
    Assets result;
    if(root.empty()||!ModStorage::levelName(level))return result;
    const auto folder=root+L"\\"+level+L"\\";
    for(const wchar_t* name:{L"lodaing.tga",L"loading.tga"}) {
        auto bytes=readAsset(folder+name);
        if(validTga(bytes)) { result.pictureName=name;result.picture=std::move(bytes);break; }
    }
    auto sound=readAsset(folder+L"loading.wav");
    if(validWav(sound))result.sound=std::move(sound);
    return result;
}
// Native File slots used by the decoder: 0/4 refs, 8 seek, 18 read, 1C size.
// The image decoder
// rewinds its format probe and may skip a TGA's image-ID bytes.
struct MemoryFile {
    virtual void addRef(){InterlockedIncrement(&references);}
    virtual void dropRef(){if(!InterlockedDecrement(&references))delete this;}
    virtual unsigned seek(int offset,unsigned origin) {
        int64_t start=origin==0?0:origin==1?static_cast<int64_t>(position):
            origin==2?static_cast<int64_t>(bytes.size()):-1;
        const int64_t next=start+offset;
        if(start>=0&&next>=0&&uint64_t(next)<=bytes.size())position=static_cast<size_t>(next);
        return static_cast<unsigned>(position);
    }
    virtual unsigned tell(){return static_cast<unsigned>(position);}
    virtual unsigned size(){return static_cast<unsigned>(bytes.size());}
    virtual unsigned write(const void*,unsigned){return 0;}
    virtual unsigned read(void* out,unsigned requested) {
        const auto count=static_cast<unsigned>(std::min<size_t>(requested,bytes.size()-position));
        if(count)memcpy(out,bytes.data()+position,count);
        position+=count;return count;
    }
    virtual unsigned length(){return static_cast<unsigned>(bytes.size());}
    volatile LONG references=1;
    std::shared_ptr<const std::vector<BYTE>> owner;
    const std::vector<BYTE>& bytes;
    size_t position=0;
    explicit MemoryFile(const std::vector<BYTE>& value):bytes(value){}
    explicit MemoryFile(std::shared_ptr<const std::vector<BYTE>> value):owner(std::move(value)),bytes(*owner){}
};
}
