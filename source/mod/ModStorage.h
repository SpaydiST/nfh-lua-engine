#pragma once
#include <windows.h>
#include <shlobj.h>
#include <xmllite.h>
#include <wrl/client.h>
#include <cstdint>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <vector>
#pragma comment(lib,"shell32.lib")
#pragma comment(lib,"ole32.lib")
#pragma comment(lib,"xmllite.lib")
#pragma comment(lib,"uuid.lib")

// Writable files follow the game's Documents/appdata profile. Resources stay
// beside the game in data/modloader.bnd; DLLs stay beside the executable.
namespace ModStorage {
#ifdef MOD_STORAGE_TEST
inline std::wstring testDocuments;
inline std::wstring testLocalAppData;
#endif
inline std::wstring modulePath(HMODULE module=nullptr) {
    wchar_t buffer[32768]{};
    DWORD size=GetModuleFileNameW(module,buffer,_countof(buffer));
    return size&&size<_countof(buffer)?std::wstring(buffer,size):std::wstring{};
}
inline std::wstring directory(const std::wstring& path) {
    auto slash=path.find_last_of(L"\\/");
    return slash==path.npos?std::wstring{}:path.substr(0,slash);
}
inline std::wstring nativePath(const std::wstring& path) {
    if(path.find(L'/')!=path.npos) {
        auto normalized=path;for(auto& c:normalized)if(c==L'/')c=L'\\';return nativePath(normalized);
    }
    if(path.size()<248||path.compare(0,4,L"\\\\?\\")==0)return path;
    wchar_t absolute[32768]{};DWORD n=GetFullPathNameW(path.c_str(),_countof(absolute),absolute,nullptr);
    if(!n||n>=_countof(absolute)-8)return {};
    const std::wstring full(absolute,n);
    return full.compare(0,2,L"\\\\")==0?L"\\\\?\\UNC\\"+full.substr(2):L"\\\\?\\"+full;
}
inline bool isDirectory(const std::wstring& path) {
    const DWORD attributes=GetFileAttributesW(nativePath(path).c_str());
    return attributes!=INVALID_FILE_ATTRIBUTES&&(attributes&FILE_ATTRIBUTE_DIRECTORY)!=0;
}
// "bin" is the game's executable folder. Test copies such as "bin84" or "bin_2"
// share the data folder beside them unless they carry a data folder of their own.
inline bool binFolder(const std::wstring& name,const std::wstring& folder) {
    if(CompareStringOrdinal(name.c_str(),-1,L"bin",-1,TRUE)==CSTR_EQUAL)return true;
    if(name.size()<4||CompareStringOrdinal(name.c_str(),3,L"bin",3,TRUE)!=CSTR_EQUAL)return false;
    for(size_t i=3;i<name.size();++i)if(!(name[i]>=L'0'&&name[i]<=L'9')&&name[i]!=L'_'&&name[i]!=L'-')return false;
    return !isDirectory(folder+L"\\data");
}
inline std::wstring dataRoot(const std::wstring& exe=modulePath()) {
    auto folder=directory(exe);
    if(folder.empty())return {};
    auto slash=folder.find_last_of(L"\\/");
    const auto name=slash==folder.npos?folder:folder.substr(slash+1);
    if(binFolder(name,folder))folder=directory(folder);
    return folder.empty()?std::wstring{}:folder+L"\\data";
}
inline std::wstring legacyRoot(const std::wstring& exe=modulePath()) {
    auto data=dataRoot(exe);return data.empty()?std::wstring{}:data+L"\\modloader";
}
inline std::wstring installId(const std::wstring& exe=modulePath()) {
    wchar_t absolute[32768]{};
    DWORD n=GetFullPathNameW(exe.c_str(),_countof(absolute),absolute,nullptr);
    if(!n||n>=_countof(absolute))return {};
    uint64_t hash=14695981039346656037ull;
    std::wstring canonical(absolute,n);
    if(canonical.compare(0,8,L"\\\\?\\UNC\\")==0)canonical=L"\\\\"+canonical.substr(8);
    else if(canonical.compare(0,4,L"\\\\?\\")==0)canonical.erase(0,4);
    for(wchar_t c:canonical) {
        if(c==L'/')c=L'\\';if(c>=L'A'&&c<=L'Z')c+=L'a'-L'A';
        hash=(hash^static_cast<unsigned char>(c))*1099511628211ull;
        hash=(hash^static_cast<unsigned char>(c>>8))*1099511628211ull;
    }
    wchar_t id[17]{};swprintf_s(id,L"%016llx",hash);return id;
}
inline bool relative(const std::wstring& value) {
    if(value.empty()||value.size()>240||value.front()==L'/'||value.front()==L'\\')return false;
    size_t start=0;
    for(size_t i=0;i<=value.size();++i)if(i==value.size()||value[i]==L'/'||value[i]==L'\\') {
        const auto part=value.substr(start,i-start);
        if(part.empty()||part==L"."||part==L".."||part.back()==L' '||part.back()==L'.')return false;
        for(wchar_t c:part)if(c<32||c==L':'||c==L'*'||c==L'?'||c==L'"'||c==L'<'||c==L'>'||c==L'|')return false;
        auto device=part.substr(0,part.find(L'.'));
        for(auto& c:device)if(c>=L'a'&&c<=L'z')c-=L'a'-L'A';
        if(device==L"CON"||device==L"PRN"||device==L"AUX"||device==L"NUL"
            ||(device.size()==4&&(device.substr(0,3)==L"COM"||device.substr(0,3)==L"LPT")&&device[3]>=L'0'&&device[3]<=L'9'))return false;
        start=i+1;
    }
    return true;
}
inline bool profileNames(const std::wstring& file,std::wstring& path,std::wstring& folder) {
    HANDLE input=CreateFileW(nativePath(file).c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,0,nullptr);
    if(input==INVALID_HANDLE_VALUE)return false;
    LARGE_INTEGER size{};DWORD got=0;
    const bool sized=GetFileSizeEx(input,&size)&&size.QuadPart>0&&size.QuadPart<=256*1024;
    std::vector<char> bytes(sized?static_cast<size_t>(size.QuadPart):0);
    const bool read=sized&&ReadFile(input,bytes.data(),static_cast<DWORD>(bytes.size()),&got,nullptr)&&got==bytes.size();
    CloseHandle(input);if(!read)return false;
    Microsoft::WRL::ComPtr<IStream> stream;Microsoft::WRL::ComPtr<IXmlReader> xml;ULONG wrote=0;
    if(FAILED(CreateStreamOnHGlobal(nullptr,TRUE,&stream))||FAILED(stream->Write(bytes.data(),got,&wrote))||wrote!=got)return false;
    LARGE_INTEGER zero{};
    if(FAILED(stream->Seek(zero,STREAM_SEEK_SET,nullptr))||FAILED(CreateXmlReader(__uuidof(IXmlReader),reinterpret_cast<void**>(xml.GetAddressOf()),nullptr))
        ||FAILED(xml->SetProperty(XmlReaderProperty_DtdProcessing,DtdProcessing_Prohibit))
        ||FAILED(xml->SetProperty(XmlReaderProperty_XmlResolver,0))||FAILED(xml->SetProperty(XmlReaderProperty_MaxElementDepth,16))
        ||FAILED(xml->SetInput(stream.Get())))return false;
    bool game=false,found=false;XmlNodeType type;HRESULT hr;
    while((hr=xml->Read(&type))==S_OK)if(type==XmlNodeType_Element) {
        UINT depth=0,n=0,u=0;const wchar_t *name=nullptr,*uri=nullptr;
        if(FAILED(xml->GetDepth(&depth))||FAILED(xml->GetLocalName(&name,&n))||FAILED(xml->GetNamespaceUri(&uri,&u))||u)return false;
        const std::wstring tag(name,n);
        if(depth==0) {if(game||tag!=L"game")return false;game=true;}
        if(depth!=1||tag!=L"appdata")continue;
        if(!game||found)return false;found=true;
        const wchar_t* value=nullptr;UINT length=0;
        if(xml->MoveToAttributeByName(L"path",nullptr)!=S_OK||FAILED(xml->GetValue(&value,&length)))return false;
        path.assign(value,length);if(FAILED(xml->MoveToElement()))return false;
        if(xml->MoveToAttributeByName(L"folder",nullptr)!=S_OK||FAILED(xml->GetValue(&value,&length)))return false;
        folder.assign(value,length);if(FAILED(xml->MoveToElement()))return false;
    }
    return hr==S_FALSE&&game&&found&&relative(path)&&relative(folder);
}
// <known folder>/<appdata path>/<appdata folder>/<tail>, with the two names read
// from the game's own data/game.xml. `base` replaces the known folder when set.
inline std::wstring locateUnder(const std::wstring& exe,std::wstring documents,const KNOWNFOLDERID& known,const wchar_t* tail) {
    if(documents.empty()) {
        const HRESULT initialized=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
        if(FAILED(initialized)&&initialized!=RPC_E_CHANGED_MODE)return {};
        PWSTR path=nullptr;const HRESULT result=SHGetKnownFolderPath(known,0,nullptr,&path);
        if(SUCCEEDED(result)&&path)documents=path;
        CoTaskMemFree(path);if(SUCCEEDED(initialized))CoUninitialize();
        if(documents.empty())return {};
    }
    std::wstring path,folder;const auto data=dataRoot(exe);if(data.empty())return {};
    const auto xml=data+L"\\game.xml";
    if(!profileNames(xml,path,folder)) {
        const DWORD attributes=GetFileAttributesW(nativePath(xml).c_str()),error=GetLastError();
        if(attributes!=INVALID_FILE_ATTRIBUTES||(error!=ERROR_FILE_NOT_FOUND&&error!=ERROR_PATH_NOT_FOUND))return {};
        // Generic loader fixtures/apps without game.xml get a separate profile.
        path=L"WoodyMods";folder=installId(exe);if(folder.empty())return {};
    }
    return nativePath(documents+L"\\"+path+L"\\"+folder+tail);
}
inline std::wstring locateRoot(const std::wstring& exe,std::wstring documents) {
#ifdef MOD_STORAGE_TEST
    if(documents.empty())documents=testDocuments;
#endif
    return locateUnder(exe,documents,FOLDERID_Documents,L"\\modloader");
}
// The profile cannot change while the process runs, but locating it costs a COM
// call, a known-folder lookup and an XML parse; every cache request needs it.
// Only successful lookups are remembered, so a missing game.xml is retried.
inline std::wstring root(const std::wstring& exe=modulePath(),const std::wstring& documentsOverride={}) {
    static std::mutex lock;static std::map<std::wstring,std::wstring> known;
    std::wstring documents=documentsOverride;
#ifdef MOD_STORAGE_TEST
    if(documents.empty())documents=testDocuments;
#endif
    const auto key=exe+L"|"+documents;
    {std::lock_guard<std::mutex> guard(lock);const auto found=known.find(key);if(found!=known.end())return found->second;}
    auto value=locateRoot(exe,documentsOverride);
    if(!value.empty()){std::lock_guard<std::mutex> guard(lock);known.emplace(key,value);}
    return value;
}
// Regenerable data (extracted resources, helper executables) lives in the
// per-machine local app data, not in Documents: it is not user work, must not be
// synced or backed up with the profile, and may be deleted at any time.
// Settings, the log and the lock files stay in root().
inline std::wstring cacheRoot(const std::wstring& exe=modulePath(),const std::wstring& localOverride={}) {
    static std::mutex lock;static std::map<std::wstring,std::wstring> known;
    std::wstring local=localOverride;
#ifdef MOD_STORAGE_TEST
    if(local.empty())local=testLocalAppData;
#endif
    const auto key=exe+L"|"+local;
    {std::lock_guard<std::mutex> guard(lock);const auto found=known.find(key);if(found!=known.end())return found->second;}
    auto value=locateUnder(exe,local,FOLDERID_LocalAppData,L"\\modloader\\cache");
    if(!value.empty()){std::lock_guard<std::mutex> guard(lock);known.emplace(key,value);}
    return value;
}
inline std::wstring instance(const wchar_t* category,const std::wstring& exe=modulePath()) {
    const auto folder=root(exe),id=installId(exe);return folder.empty()||id.empty()?L"":folder+L"\\"+category+L"\\"+id;
}
inline bool isFile(const std::wstring& path) {
    DWORD attributes=GetFileAttributesW(nativePath(path).c_str());
    return attributes!=INVALID_FILE_ATTRIBUTES&&!(attributes&FILE_ATTRIBUTE_DIRECTORY);
}
inline bool ensureDirectory(const std::wstring& path) {
    if(path.empty())return false;
    DWORD attributes=GetFileAttributesW(nativePath(path).c_str());
    if(attributes!=INVALID_FILE_ATTRIBUTES)return (attributes&FILE_ATTRIBUTE_DIRECTORY)!=0;
    auto parent=directory(path);
    if(parent!=path&&!parent.empty()&&!ensureDirectory(parent))return false;
    if(CreateDirectoryW(nativePath(path).c_str(),nullptr))return true;
    attributes=GetFileAttributesW(nativePath(path).c_str());
    return attributes!=INVALID_FILE_ATTRIBUTES&&(attributes&FILE_ATTRIBUTE_DIRECTORY)!=0;
}
inline bool levelName(const std::wstring& name) {
    if(name.empty()||name.size()>120)return false;
    std::wstring upper;
    for(wchar_t c:name) {
        if(!((c>=L'a'&&c<=L'z')||(c>=L'A'&&c<=L'Z')||(c>=L'0'&&c<=L'9')||c==L'_'||c==L'-'))return false;
        upper+=c>=L'a'&&c<=L'z'?c-L'a'+L'A':c;
    }
    if(upper==L"CON"||upper==L"PRN"||upper==L"AUX"||upper==L"NUL")return false;
    return !(upper.size()==4&&(upper.substr(0,3)==L"COM"||upper.substr(0,3)==L"LPT")&&upper[3]>=L'0'&&upper[3]<=L'9');
}
// Copy only on first use. Existing authored files always win, even if invalid.
inline std::wstring temporaryPath(const std::wstring& path) {
    static volatile LONG serial;
    return path+L"."+std::to_wstring(GetCurrentProcessId())+L"."+
        std::to_wstring(InterlockedIncrement(&serial))+L".tmp";
}
inline bool migrateFile(const std::wstring& oldPath,const std::wstring& newPath) {
    if(isFile(newPath))return true;
    DWORD attributes=GetFileAttributesW(nativePath(oldPath).c_str());
    if(attributes==INVALID_FILE_ATTRIBUTES) {
        DWORD error=GetLastError();return error==ERROR_FILE_NOT_FOUND||error==ERROR_PATH_NOT_FOUND;
    }
    if(attributes&FILE_ATTRIBUTE_DIRECTORY)return false;
    if(!ensureDirectory(directory(newPath)))return false;
    const auto temporary=temporaryPath(newPath);
    bool copied=CopyFileW(nativePath(oldPath).c_str(),nativePath(temporary).c_str(),TRUE)!=FALSE;
    bool moved=copied&&MoveFileExW(nativePath(temporary).c_str(),nativePath(newPath).c_str(),MOVEFILE_WRITE_THROUGH)!=FALSE;
    if(copied&&!moved)DeleteFileW(nativePath(temporary).c_str());
    return moved||isFile(newPath);
}
inline bool createOnce(const std::wstring& path,const std::string& bytes) {
    if(isFile(path))return true;
    if(!ensureDirectory(directory(path)))return false;
    const auto temporary=temporaryPath(path);
    HANDLE file=CreateFileW(nativePath(temporary).c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(file==INVALID_HANDLE_VALUE)return false;
    DWORD written=0;
    bool ok=bytes.size()<=MAXDWORD&&WriteFile(file,bytes.data(),static_cast<DWORD>(bytes.size()),&written,nullptr)
        &&written==bytes.size()&&FlushFileBuffers(file);
    CloseHandle(file);
    if(ok)ok=MoveFileExW(nativePath(temporary).c_str(),nativePath(path).c_str(),MOVEFILE_WRITE_THROUGH)!=FALSE;
    if(!ok)DeleteFileW(nativePath(temporary).c_str());
    return ok||isFile(path);
}
inline std::wstring config(const wchar_t* filename,const std::wstring& legacyFolder={}) {
    auto folder=root();if(folder.empty())return {};
    const auto path=folder+L"\\"+filename;
    for(const auto& legacy:{legacyRoot(),directory(modulePath()),legacyFolder})
        if(!legacy.empty()&&!migrateFile(legacy+L"\\"+filename,path))return {};
    return nativePath(path);
}
// Best-effort removal for cache folders only. Links are removed, never followed,
// and a file another process still holds open is simply left for the next run.
inline bool removeTree(const std::wstring& path,unsigned depth=0) {
    const auto native=nativePath(path);
    const DWORD attributes=GetFileAttributesW(native.c_str());
    if(attributes==INVALID_FILE_ATTRIBUTES)return true;
    if(!(attributes&FILE_ATTRIBUTE_DIRECTORY)) {
        if(attributes&FILE_ATTRIBUTE_READONLY)SetFileAttributesW(native.c_str(),FILE_ATTRIBUTE_NORMAL);
        return DeleteFileW(native.c_str())!=FALSE;
    }
    if(attributes&FILE_ATTRIBUTE_REPARSE_POINT)return RemoveDirectoryW(native.c_str())!=FALSE;
    if(depth>16)return false;
    WIN32_FIND_DATAW entry{};
    HANDLE search=FindFirstFileW(nativePath(path+L"\\*").c_str(),&entry);
    if(search!=INVALID_HANDLE_VALUE) {
        do {
            if(!wcscmp(entry.cFileName,L".")||!wcscmp(entry.cFileName,L".."))continue;
            removeTree(path+L"\\"+entry.cFileName,depth+1);
        } while(FindNextFileW(search,&entry));
        FindClose(search);
    }
    return RemoveDirectoryW(native.c_str())!=FALSE;
}
// Earlier builds cached under <profile>/cache. Those folders hold only
// regenerable copies, so they are dropped once per process (locks stay there).
inline void removeLegacyCache(const wchar_t* name) {
    static std::mutex lock;static std::set<std::wstring> done;
    const auto profile=root();if(profile.empty())return;
    const auto path=profile+L"\\cache\\"+name;
    {std::lock_guard<std::mutex> guard(lock);if(!done.insert(path).second)return;}
    removeTree(path);
}
// Keep one child of a cache folder and drop its siblings (older generations).
inline size_t pruneChildren(const std::wstring& parent,const std::wstring& keep) {
    size_t removed=0;WIN32_FIND_DATAW entry{};
    HANDLE search=FindFirstFileW(nativePath(parent+L"\\*").c_str(),&entry);
    if(search==INVALID_HANDLE_VALUE)return 0;
    do {
        if(!wcscmp(entry.cFileName,L".")||!wcscmp(entry.cFileName,L".."))continue;
        if(CompareStringOrdinal(entry.cFileName,-1,keep.c_str(),-1,TRUE)==CSTR_EQUAL)continue;
        if(removeTree(parent+L"\\"+entry.cFileName))++removed;
    } while(FindNextFileW(search,&entry));
    FindClose(search);return removed;
}
}
