#pragma once
#include <bcrypt.h>
#include <cstring>
#include <cstdint>
#pragma comment(lib,"bcrypt.lib")

namespace HostGuard {
struct Expected { BYTE name[8]; DWORD rva, virtualSize, raw, rawSize, flags; const char* sha; };
// Fixed native section layout shared by the inspected StopWoody and JoWooD builds.
static const Expected expected[] = {
    {{0x2e,0x74,0x65,0x78,0x74,0x00,0x00,0x00}, 0x1000, 0xe3000, 0x1000, 0xe3000, 0x60000020, "5ec84acbf478c5ff95d8d44c97a6f90c93776c7dbb9c8b10aa5dd4f27088e6f8"},
    {{0x2e,0x72,0x64,0x61,0x74,0x61,0x00,0x00}, 0xe4000, 0x21684, 0xe4000, 0x22000, 0xc0000040, "73bfcc25b1aa71ca435bf02300a9300801b52005dcb87c09231e2e7546d00165"},
    {{0x2e,0x64,0x61,0x74,0x61,0x00,0x00,0x00}, 0x106000, 0x219b4, 0x106000, 0x17000, 0xc0000040, "5abb8fa195a74a3caf8313e8240e5fb255a13f6ed633d53c388bcb4f0f330c1c"},
    {{0x2e,0x63,0x6d,0x73,0x5f,0x74,0x00,0x01}, 0x128000, 0x33000, 0x11d000, 0x32000, 0xe0000020, "03f244dc5729eb6133a935479ae70db40a3c377c9eb3fddd0f6b4884a2417f7a"},
    {{0x2e,0x63,0x6d,0x73,0x5f,0x64,0x00,0x02}, 0x15b000, 0x83792, 0x14f000, 0x84000, 0xc0000040, "7c8bb44aeaaeb46e5409ec97a53e8ef0d4b57c963ddc883d38e68c34573c4f32"},
    {{0x2e,0x69,0x64,0x61,0x74,0x61,0x00,0x00}, 0x1df000, 0x6ab8, 0x1d3000, 0x2000, 0xc0000040, "9c8737ebe5c3ba68d2f139bb7ea9a7089f00da55629a8f990936f3e70beaf630"},
    {{0x2e,0x72,0x65,0x6c,0x6f,0x63,0x00,0x00}, 0x1e6000, 0x1c2b0, 0x1d5000, 0x1d000, 0x42000040, "50b10246a32b003cdca9e0a6328c57ca59d3d0e9edec14f4be380933e8d6c0b3"},
    {{0x2e,0x61,0x72,0x74,0x62,0x00,0x01,0x6c}, 0x203000, 0x20000, 0x1f2000, 0x11000, 0x60000020, "f32a27ccc3ad86a858f299ddff3f2f331817ffe42ac6885b6858bb993747aad0"},
    {{0x2e,0x6c,0x6f,0x78,0x35,0x00,0x01,0x01}, 0x223000, 0x10000, 0x203000, 0x6000, 0xc0000040, "ebc22102fe58a9c9fc04e41964ebf82a94da7157be3835ba3bc7867f8a103e56"},
    {{0x2e,0x72,0x65,0x6c,0x6f,0x63,0x31,0x00}, 0x233000, 0x10000, 0x209000, 0x1000, 0x42000040, "ad7facb2586fc6e966c004d7d1d16b024f5805ff7cb47c7a85dabd8b48892ca7"},
    {{0x2e,0x70,0x64,0x61,0x74,0x61,0x00,0x00}, 0x243000, 0x100000, 0x20a000, 0xf8000, 0xc0000040, "9aec1b844d6d03d65d57166f1bd3463494bea5a4b4f097def2c426180b9192e2"},
};
// Same native ABI, verified code variants. Resources and added import sections
// do not select a profile: their icons/strings/layout may legitimately differ.
static const Expected gfxExpected[] = {
    {{'.','t','e','x','t',0,0,0},0x1000,0xa301a,0x1000,0xa4000,0x60000020,"84f255f062e7c426e0def14406f67596d31617d76b94dbc2701ad1340fe6fba9"},
    {{'.','r','d','a','t','a',0,0},0xa5000,0x13373,0xa5000,0x14000,0x40000040,"0d000c6e1110dc9caaf703cfd36ce7e87fab2fa48daac423ece8bcdd68398b06"},
    {{'.','d','a','t','a',0,0,0},0xb9000,0x1f3f8,0xb9000,0x16000,0xc0000040,"05933f8fdc1d461904c5ae5552a2a514a3141cda86490c5ee83f4e2023332926"},
    {{'.','r','e','l','o','c',0,0},0xda000,0x16b9a,0xd0000,0x17000,0x42000040,"5e6aefb70daca97e4e5cbb24aa29855c317ca82b5ea2b367660113444c26f025"},
};

// Build 84 (JoWooD 1.0.0.84, 2004-11-05): plain compile, not wrapped by the
// protector used by the 78 builds. Code is mostly shared with 78, but every
// address differs, so each mod selects its own address table by Build.
static const Expected expected84[] = {
    {{'.','t','e','x','t',0,0,0},0x1000,0xda47a,0x1000,0xdb000,0x60000020,"34ca31da0569be22124bd1e6d7bf5fb9bdb2a553fcaefa5347c6324b23c220f6"},
    {{'.','r','d','a','t','a',0,0},0xdc000,0x20118,0xdc000,0x21000,0x40000040,"103a810019b68226601441869be634a26c249a055210e0c467c14c322295c2b1"},
    {{'.','d','a','t','a',0,0,0},0xfd000,0x219b4,0xfd000,0x17000,0xc0000040,"b4d00b90a4361701acda299c2253203495d520539ae0ebe649d5b2fa43e33156"},
    {{'.','r','e','l','o','c',0,0},0x124000,0x1aae6,0x119000,0x1b000,0x42000040,"feaa7680d8adc69acc8ecda32e280ac298b101f0c72fa2946e58578b6ca11bb1"},
};
static const Expected gfxExpected84[] = {
    {{'.','t','e','x','t',0,0,0},0x1000,0x9dd3a,0x1000,0x9e000,0x60000020,"2b05c4e69d2fcbf083922310dfc5cda551acd106eab4a87ae7841b0ae0478e0e"},
    {{'.','r','d','a','t','a',0,0},0x9f000,0x11dd3,0x9f000,0x12000,0x40000040,"efc0cca9f1c83f9659d445ea10c57f0de1e36908bd737e12a8301e6c689787c3"},
    {{'.','d','a','t','a',0,0,0},0xb1000,0x1f998,0xb1000,0x16000,0xc0000040,"114446fc766915aea100d501901dc75367c262e2c949dd355c6c26a0f2d1e6e3"},
    {{'.','r','e','l','o','c',0,0},0xd2000,0x166da,0xc8000,0x17000,0x42000040,"af1d52625e98dde9460de1e16e27bbad7d0f80dbea6790f1f033651369850dad"},
};
// Optional per-build layout. Directory entries not listed here must be empty,
// except resources (and the EXE import table, which ModLoader's installer extends).
struct Dir { DWORD rva, size; };
struct Layout { WORD characteristics; Dir dirs[IMAGE_NUMBEROF_DIRECTORY_ENTRIES]; };
static const Layout layoutExe84 = {0x010e,{ {},{},{},{},{},{0x124000,0x16350},{0xdc2a0,0x1c},{},{},{},{},{},{0xdc000,0x298},{},{},{} }};
static const Layout layoutGfx84 = {0x210e,{ {0xb0a30,0x3a3},{0xb0148,0x78},{},{},{},{0xd2000,0x12b20},{0x9f1a0,0x1c},{},{},{},{},{},{0x9f000,0x194},{},{},{} }};
inline std::wstring path(HMODULE handle) {
    std::wstring out(32768,L'\0');DWORD n=GetModuleFileNameW(handle,out.data(),static_cast<DWORD>(out.size()));
    if(!n||n>=out.size())return {};out.resize(n);return out;
}
inline std::vector<BYTE> read(const std::wstring& file) {
    HANDLE f=CreateFileW(file.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr);
    if(f==INVALID_HANDLE_VALUE)return {};
    LARGE_INTEGER size{};std::vector<BYTE> out;DWORD count=0;
    if(GetFileSizeEx(f,&size)&&size.QuadPart>0&&size.QuadPart<=256*1024*1024){
        out.resize(static_cast<size_t>(size.QuadPart));
        if(!ReadFile(f,out.data(),static_cast<DWORD>(out.size()),&count,nullptr)||count!=out.size())out.clear();
    }CloseHandle(f);return out;
}
inline bool hash(const BYTE* bytes,DWORD size,const char* wanted) {
    BCRYPT_ALG_HANDLE alg=nullptr;BCRYPT_HASH_HANDLE h=nullptr;BYTE digest[32]{};
    bool ok=BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,nullptr,0)>=0;
    if(ok)ok=BCryptCreateHash(alg,&h,nullptr,0,nullptr,0,0)>=0;
    if(ok)ok=BCryptHashData(h,const_cast<BYTE*>(bytes),size,0)>=0;
    if(ok)ok=BCryptFinishHash(h,digest,sizeof digest,0)>=0;
    if(h)BCryptDestroyHash(h);if(alg)BCryptCloseAlgorithmProvider(alg,0);
    char hex[65]{};for(int i=0;i<32;i++)sprintf_s(hex+i*2,3,"%02x",digest[i]);
    return ok&&strcmp(hex,wanted)==0;
}
inline bool exact(const std::wstring& file,const char* sha) {
    auto bytes=read(file);return !bytes.empty()&&hash(bytes.data(),static_cast<DWORD>(bytes.size()),sha);
}
template<class T> inline bool get(const std::vector<BYTE>& bytes,size_t offset,T& out) {
    if(offset>bytes.size()||sizeof(T)>bytes.size()-offset)return false;
    memcpy(&out,bytes.data()+offset,sizeof(T));return true;
}
// Validate the fixed native address/layout contract before any mod uses it.
// Additional non-overlapping PE sections and resource/overlay edits are allowed;
// changed native code still needs a separately inspected profile.
inline bool compatible(const std::vector<BYTE>& bytes,const Expected* required,size_t requiredCount,
    DWORD imageBase,DWORD entry,bool dll,const char* alternateText,const char* alternateRdata=nullptr,const Layout* layout=nullptr) {
    IMAGE_DOS_HEADER dos{}; IMAGE_NT_HEADERS32 nt{};
    if(!get(bytes,0,dos)||dos.e_magic!=IMAGE_DOS_SIGNATURE||dos.e_lfanew<0
        ||!get(bytes,static_cast<size_t>(dos.e_lfanew),nt)) return false;
    if(nt.Signature!=IMAGE_NT_SIGNATURE||nt.FileHeader.Machine!=IMAGE_FILE_MACHINE_I386
        ||nt.OptionalHeader.Magic!=IMAGE_NT_OPTIONAL_HDR32_MAGIC
        ||nt.OptionalHeader.ImageBase!=imageBase||nt.OptionalHeader.AddressOfEntryPoint!=entry
        ||nt.FileHeader.Characteristics!=(layout?layout->characteristics:(dll?0x210e:0x010f))
        ||nt.OptionalHeader.DllCharacteristics||nt.OptionalHeader.Subsystem!=IMAGE_SUBSYSTEM_WINDOWS_GUI
        ||nt.OptionalHeader.NumberOfRvaAndSizes!=IMAGE_NUMBEROF_DIRECTORY_ENTRIES
        ||nt.OptionalHeader.SectionAlignment!=0x1000||nt.OptionalHeader.FileAlignment!=0x1000
        ||!nt.OptionalHeader.SizeOfImage||nt.OptionalHeader.SizeOfImage>64*1024*1024
        ||nt.OptionalHeader.SizeOfImage%0x1000
        ||nt.FileHeader.NumberOfSections<requiredCount||nt.FileHeader.NumberOfSections>96
        ||nt.FileHeader.SizeOfOptionalHeader<sizeof(IMAGE_OPTIONAL_HEADER32)) return false;
    const size_t table=static_cast<size_t>(dos.e_lfanew)+24+nt.FileHeader.SizeOfOptionalHeader;
    const size_t tableEnd=table+size_t(nt.FileHeader.NumberOfSections)*sizeof(IMAGE_SECTION_HEADER);
    if(tableEnd>bytes.size()||tableEnd>nt.OptionalHeader.SizeOfHeaders
        ||nt.OptionalHeader.SizeOfHeaders>bytes.size()
        ||nt.OptionalHeader.SizeOfHeaders>nt.OptionalHeader.SizeOfImage
        ||nt.OptionalHeader.SizeOfHeaders%0x1000) return false;
    // Preserve loader behavior; only the EXE import table may be extended.
    for(unsigned i=0;i<IMAGE_NUMBEROF_DIRECTORY_ENTRIES;i++) {
        if(i==IMAGE_DIRECTORY_ENTRY_RESOURCE||(!dll&&i==IMAGE_DIRECTORY_ENTRY_IMPORT)) continue;
        DWORD rva=0,size=0;
        if(layout) { rva=layout->dirs[i].rva; size=layout->dirs[i].size; }
        else if(dll) {
            if(i==IMAGE_DIRECTORY_ENTRY_EXPORT) { rva=0xb7fd0; size=0x3a3; }
            if(i==IMAGE_DIRECTORY_ENTRY_IMPORT) { rva=0xb7748; size=0x64; }
            if(i==IMAGE_DIRECTORY_ENTRY_BASERELOC) { rva=0xda000; size=0x12c10; }
        }
        const auto& d=nt.OptionalHeader.DataDirectory[i];
        if(d.VirtualAddress!=rva||d.Size!=size) return false;
    }
    std::vector<IMAGE_SECTION_HEADER> sections;
    std::vector<bool> seen(requiredCount,false);
    for(WORD i=0;i<nt.FileHeader.NumberOfSections;i++) {
        IMAGE_SECTION_HEADER s{};
        if(!get(bytes,table+size_t(i)*sizeof(s),s)) return false;
        const uint64_t memorySize=s.Misc.VirtualSize>s.SizeOfRawData?s.Misc.VirtualSize:s.SizeOfRawData;
        const uint64_t memoryEnd=uint64_t(s.VirtualAddress)+((memorySize+0xfff)&~uint64_t(0xfff));
        if(s.VirtualAddress%0x1000||s.VirtualAddress<nt.OptionalHeader.SizeOfHeaders
            ||memoryEnd>nt.OptionalHeader.SizeOfImage
            ||(s.SizeOfRawData&&(s.PointerToRawData<nt.OptionalHeader.SizeOfHeaders
                ||s.PointerToRawData%0x1000||s.SizeOfRawData%0x1000))
            ||uint64_t(s.PointerToRawData)+s.SizeOfRawData>bytes.size()) return false;
        for(const auto& prior:sections) {
            const uint64_t priorSize=prior.Misc.VirtualSize>prior.SizeOfRawData?prior.Misc.VirtualSize:prior.SizeOfRawData;
            const uint64_t priorEnd=uint64_t(prior.VirtualAddress)+((priorSize+0xfff)&~uint64_t(0xfff));
            if(memorySize&&priorSize&&s.VirtualAddress<priorEnd&&prior.VirtualAddress<memoryEnd) return false;
            if(s.SizeOfRawData&&prior.SizeOfRawData
                &&s.PointerToRawData<uint64_t(prior.PointerToRawData)+prior.SizeOfRawData
                &&prior.PointerToRawData<uint64_t(s.PointerToRawData)+s.SizeOfRawData) return false;
        }
        sections.push_back(s);
        for(size_t j=0;j<requiredCount;j++) {
            const auto& e=required[j]; if(memcmp(s.Name,e.name,8)!=0) continue;
            if(seen[j]||s.VirtualAddress!=e.rva||s.Misc.VirtualSize!=e.virtualSize
                ||s.PointerToRawData!=e.raw||s.SizeOfRawData!=e.rawSize||s.Characteristics!=e.flags) return false;
            seen[j]=true; break;
        }
    }
    for(bool found:seen) if(!found) return false;
    const auto& text=required[0];
    const bool primary=hash(bytes.data()+text.raw,text.rawSize,text.sha);
    if(!primary&&(!alternateText||!hash(bytes.data()+text.raw,text.rawSize,alternateText))) return false;
    for(size_t j=1;j<requiredCount;j++) {
        const auto& e=required[j];
        const char* sha=j==1&&!primary&&alternateRdata?alternateRdata:e.sha;
        if(!hash(bytes.data()+e.raw,e.rawSize,sha)) return false;
    }
    return true;
}
inline bool exe(const std::wstring& file) {
    return compatible(read(file),expected,_countof(expected),0x400000,0x877db,false,
        "a22e7db3c173eaf767b62a6f944acd0aa5eca429acc190559ff0238d127c277a",
        "5aefbc3e2e4729a3154070d263e5c5e15861e77069933fee636f2d9c15da7618");
}
inline bool graphics(const std::wstring& file) {
    return compatible(read(file),gfxExpected,_countof(gfxExpected),0x10000000,0x4f8fd,true,
        "5f1a00c987e8880be825292dd1e9a636dc58cf0f402adb15c44cd2651dc2c922");
}
inline bool engine(HMODULE gfx) {
    return gfx&&graphics(path(gfx));
}
inline bool rooms(const std::wstring& root) {
    return exact(root+L"\\..\\data\\gamedata.bnd","441ea2ee26be6b35bb865c2cab37dd927d4ef1b195b341df929da2d720ab815e");
}

// ---- Build selection -------------------------------------------------------
// Build 78: StopWoody/JoWooD 1.0.0.78. Build 84: JoWooD 1.0.0.84 (NFHTEST\bin84).
enum class Build { None, B78, B84 };
static const char* const loaderSha78="01bfb40336e60b0f29657e4d7542b984276f0f9befd4f101be115e32b07c6f93";
static const char* const loaderSha84="14f4a18e498f14ecdcb928b70ac8b58a03e18a32019416155ff1500d4677866f";
inline bool exe84(const std::wstring& file) {
    return compatible(read(file),expected84,_countof(expected84),0x400000,0x80119,false,nullptr,nullptr,&layoutExe84);
}
inline bool graphics84(const std::wstring& file) {
    return compatible(read(file),gfxExpected84,_countof(gfxExpected84),0x10000000,0x488ad,true,nullptr,nullptr,&layoutGfx84);
}
// Build of the running (or given) executable; None when unsupported.
inline Build exeBuild(const std::wstring& file) {
    if(exe(file)) return Build::B78;
    if(exe84(file)) return Build::B84;
    return Build::None;
}
inline Build engineBuild(HMODULE gfx,Build wanted) {
    if(!gfx||wanted==Build::None) return Build::None;
    const auto file=path(gfx);
    if(wanted==Build::B78) return graphics(file)?Build::B78:Build::None;
    return graphics84(file)?Build::B84:Build::None;
}
// Loader.dll (XML loader) must match the same build as the executable.
inline bool loaderMatches(HMODULE loader,Build wanted) {
    if(!loader) return false;
    return exact(path(loader),wanted==Build::B84?loaderSha84:loaderSha78);
}
// Which supported GFXEngine.dll build is loaded (None when unsupported).
inline Build engineAny(HMODULE gfx) {
    if(engineBuild(gfx,Build::B78)==Build::B78) return Build::B78;
    return engineBuild(gfx,Build::B84);
}
}
