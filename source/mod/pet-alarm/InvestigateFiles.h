#pragma once

enum class XmlKind { Other, Objects, Triggers };
static bool deferredBehaviorXml() {
#ifdef SECOND_NEIGHBOR_TEST
    return SecondNeighbor::xmlReady;
#else
    HMODULE second=GetModuleHandleW(L"SecondNeighbormod.dll");
    auto stage=second?reinterpret_cast<unsigned(__cdecl*)()>(GetProcAddress(second,"SecondNeighborXmlStage")):nullptr;
    return stage&&stage()==1;
#endif
}
static XmlKind xmlKind(const char* path) {
    if(!path)return XmlKind::Other;
    const char* name=path;
    for(const char* p=path;*p;++p)if(*p=='/'||*p=='\\')name=p+1;
    if(!_stricmp(name,"objects.xml"))return XmlKind::Objects;
    if(!_stricmp(name,"trigger.xml"))return XmlKind::Triggers;
    return XmlKind::Other;
}
static std::vector<BYTE> investigateBytes(const std::vector<BYTE>& bytes,XmlKind kind) {
    // Every independently loaded document gets its own rule namespace. Aliases
    // copy the encoded identity; the quota itself remains actor-local.
    static volatile LONG documentSerial;
    const unsigned document=static_cast<unsigned>(InterlockedIncrement(&documentSerial));
    if(bytes.size()>=2&&((bytes[0]==0xff&&bytes[1]==0xfe)||(bytes[0]==0xfe&&bytes[1]==0xff))) {
        if(bytes.size()%2)return bytes;
        const bool big=bytes[0]==0xfe;
        std::wstring text; text.reserve((bytes.size()-2)/2);
        for(size_t i=2;i<bytes.size();i+=2)
            text.push_back(static_cast<wchar_t>(big?(bytes[i]<<8)|bytes[i+1]:bytes[i]|(bytes[i+1]<<8)));
        auto result=InvestigateXml::transform(text,document,kind==XmlKind::Objects);
        if(!result.valid)return bytes;
        if(kind==XmlKind::Objects) {
            auto extra=StuckActions::inject(result.text);
            if(!extra.valid)return bytes;
            result.text.swap(extra.text);
            result.changes+=extra.inserted;
        }
        if(!result.changes)return bytes;
        std::vector<BYTE> out{bytes[0],bytes[1]}; out.reserve(2+result.text.size()*2);
        for(wchar_t c:result.text) { out.push_back(static_cast<BYTE>(big?c>>8:c)); out.push_back(static_cast<BYTE>(big?c:c>>8)); }
        return out;
    }
    auto result=InvestigateXml::transform(std::string(bytes.begin(),bytes.end()),document,kind==XmlKind::Objects);
    if(!result.valid)return bytes;
    if(kind==XmlKind::Objects) {
        auto extra=StuckActions::inject(result.text);
        if(!extra.valid)return bytes;
        result.text.swap(extra.text);
        result.changes+=extra.inserted;
    }
    if(!result.changes)return bytes;
    return std::vector<BYTE>(result.text.begin(),result.text.end());
}

// Only File's refcount and read slots are used by the supported XML parsers.
// Keep original bytes for replay if the bounded transformation cannot finish.
struct InvestigateFile {
    virtual void addRef() { ++references; }
    virtual void dropRef() { if(!--references)delete this; }
    // Build 84's decoder peeks a BOM and rewinds with seek(-2,SEEK_CUR); the
    // proxy owns the whole stream, so rewinding stays inside its buffer.
    virtual unsigned seek(int offset,unsigned origin) {
        if(!prepared)prepare();
        long long target=origin==1?static_cast<long long>(position)+offset
            :origin==2?static_cast<long long>(bytes.size())+offset:offset;
        if(target<0)target=0;
        if(static_cast<size_t>(target)>bytes.size())target=static_cast<long long>(bytes.size());
        position=static_cast<size_t>(target);return 0;
    }
    virtual unsigned unusedC() { return 0; }
    virtual unsigned unused10() { return 0; }
    virtual unsigned unused14() { return 0; }
    virtual unsigned read(void* output,unsigned size) {
        if(!prepared)prepare();
        size_t available=bytes.size()-position;
        unsigned count=static_cast<unsigned>(available<size?available:size);
        if(count)memcpy(output,bytes.data()+position,count);
        position+=count;
        if(!complete&&count<size)
            count+=method<unsigned(__thiscall*)(void*,void*,unsigned)>(original,0x18)(
                original,static_cast<BYTE*>(output)+count,size-count);
        return count;
    }
    unsigned references=1;
    void* original;
    XmlKind kind;
    std::vector<BYTE> bytes;
    size_t position=0;
    bool prepared=false,complete=false;
    InvestigateFile(void* file,XmlKind value):original(file),kind(value) { retain(original); }
    ~InvestigateFile() { release(original); }
    void prepare() {
        prepared=true;
        constexpr size_t limit=16*1024*1024,chunk=4096;
        try {
            while(bytes.size()<limit) {
                size_t old=bytes.size();
                bytes.resize(old+chunk);
                unsigned got=method<unsigned(__thiscall*)(void*,void*,unsigned)>(original,0x18)(original,bytes.data()+old,chunk);
                if(got>chunk) { bytes.resize(old); return; }
                bytes.resize(old+got);
                if(!got) { complete=true; break; }
            }
            if(complete) { auto expanded=investigateBytes(bytes,kind); bytes.swap(expanded); }
        } catch(const std::bad_alloc&) {
            // Allocate before reading, so consumed bytes remain replayable.
        }
    }
};
// GameLoader retains this filesystem. Opening at this layer preserves the
// native decoder's callsites used by SecondNeighbor's independent XML hook.
struct InvestigateFileSystem {
    virtual void addRef() { ++references; }
    virtual void dropRef() { if(!--references)delete this; }
    virtual unsigned unused8() { return 0; }
    virtual unsigned unusedC() { return 0; }
    virtual unsigned unused10() { return 0; }
    virtual void** open(void** output,const char* path) {
        Ref file;
        method<void**(__thiscall*)(void*,void**,const char*)>(original,0x14)(original,&file.value,path);
        XmlKind kind=xmlKind(path);
        auto* proxy=(file.value&&kind!=XmlKind::Other&&!deferredBehaviorXml())?new(std::nothrow) InvestigateFile(file.value,kind):nullptr;
        if(proxy)*output=proxy;
        else { *output=file.value; file.value=nullptr; }
        return output;
    }
    unsigned references=1;
    void* original;
    explicit InvestigateFileSystem(void* fs):original(fs) { retain(original); }
    ~InvestigateFileSystem() { release(original); }
};
using LoaderFactory=void**(__cdecl*)(void**,void*,void*);
static LoaderFactory loaderFactoryOriginal;
static void** __cdecl loaderFactoryHook(void** output,void* fs,void* screen) {
    auto* proxy=fs?new(std::nothrow) InvestigateFileSystem(fs):nullptr;
    if(!proxy)return loaderFactoryOriginal(output,fs,screen);
    Ref owner; owner.value=proxy;
    return loaderFactoryOriginal(output,proxy,screen);
}
