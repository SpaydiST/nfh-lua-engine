#pragma once
#include "ModStorage.h"
#include <algorithm>
#include <cstdio>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <vector>

// A pinned ZIP implementation, compiled into each resource-using mod: no DLL
// dependency or reliance on undocumented Loader.dll ZIP internals.
#pragma warning(push,0)
#define MINIZ_NO_ZLIB_COMPATIBLE_NAMES
#include "vendor/miniz/miniz.c"
#include "vendor/miniz/miniz_tdef.c"
#include "vendor/miniz/miniz_tinfl.c"
#include "vendor/miniz/miniz_zip.c"
#pragma warning(pop)

namespace ModResources {
struct Handle {
    HANDLE value=INVALID_HANDLE_VALUE;
    explicit Handle(HANDLE h=INVALID_HANDLE_VALUE):value(h){}
    Handle(const Handle&)=delete;
    ~Handle(){if(value!=INVALID_HANDLE_VALUE&&value)CloseHandle(value);}
};
inline bool archive(const std::wstring& path) {return path.size()>4&&!_wcsicmp(path.c_str()+path.size()-4,L".bnd");}
inline std::wstring root() {const auto data=ModStorage::dataRoot();return data.empty()?L"":ModStorage::nativePath(data+L"\\modloader.bnd");}
inline std::wstring writable(const std::wstring& source) {return archive(source)?ModStorage::root():source;}
inline std::string key(const std::wstring& path) {
    if(!ModStorage::relative(path))return {};
    const int size=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,path.data(),static_cast<int>(path.size()),nullptr,0,nullptr,nullptr);
    if(!size)return {};
    std::string out(size,'\0');
    if(!WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,path.data(),static_cast<int>(path.size()),out.data(),size,nullptr,nullptr))return {};
    std::replace(out.begin(),out.end(),'\\','/');return out;
}
inline size_t transfer(HANDLE handle,uint64_t offset,void* data,size_t size,bool write) {
    if(size>MAXDWORD||offset>INT64_MAX)return 0;
    LARGE_INTEGER position{};position.QuadPart=static_cast<LONGLONG>(offset);DWORD done=0;
    if(!SetFilePointerEx(handle,position,nullptr,FILE_BEGIN))return 0;
    const BOOL ok=write?WriteFile(handle,data,static_cast<DWORD>(size),&done,nullptr):ReadFile(handle,data,static_cast<DWORD>(size),&done,nullptr);
    return ok?done:0;
}
inline size_t readZip(void* context,mz_uint64 offset,void* data,size_t size) {return transfer(static_cast<Handle*>(context)->value,offset,data,size,false);}
inline size_t writeZip(void* context,mz_uint64 offset,const void* data,size_t size) {return transfer(static_cast<Handle*>(context)->value,offset,const_cast<void*>(data),size,true);}
struct Reader {
    Handle file;mz_zip_archive zip{};bool ready=false;
    explicit Reader(const std::wstring& path):file(CreateFileW(ModStorage::nativePath(path).c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,0,nullptr)) {
        LARGE_INTEGER size{};
        if(file.value==INVALID_HANDLE_VALUE||!GetFileSizeEx(file.value,&size)||size.QuadPart<0)return;
        zip.m_pRead=&readZip;zip.m_pIO_opaque=&file;
        ready=mz_zip_reader_init(&zip,static_cast<mz_uint64>(size.QuadPart),0)!=0;
    }
    void close(){if(ready){mz_zip_reader_end(&zip);ready=false;}if(file.value!=INVALID_HANDLE_VALUE){CloseHandle(file.value);file.value=INVALID_HANDLE_VALUE;}}
    ~Reader(){close();}
    int locate(const std::wstring& relative) {
        const auto name=key(relative);return ready&&!name.empty()?mz_zip_reader_locate_file(&zip,name.c_str(),nullptr,0):-1;
    }
    bool stat(const std::wstring& relative,mz_zip_archive_file_stat& info) {
        const int index=locate(relative);
        return index>=0&&mz_zip_reader_file_stat(&zip,static_cast<mz_uint>(index),&info)
            &&!info.m_is_directory&&!info.m_is_encrypted&&info.m_is_supported;
    }
};
// Cross-process lock: a byte-range lock on a small file in the profile. With a
// zero wait it is a try-lock; `held` says whether the caller owns it.
struct FileLock {
    Handle file;OVERLAPPED region{};bool held=false;
    FileLock(const std::wstring& path,DWORD waitMs) {
        if(!ModStorage::ensureDirectory(ModStorage::directory(path)))return;
        file.value=CreateFileW(ModStorage::nativePath(path).c_str(),GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_ALWAYS,0,nullptr);
        if(file.value==INVALID_HANDLE_VALUE)return;
        const auto deadline=GetTickCount64()+waitMs;
        while(!(held=LockFileEx(file.value,LOCKFILE_EXCLUSIVE_LOCK|LOCKFILE_FAIL_IMMEDIATELY,0,1,0,&region)!=FALSE)) {
            if(GetLastError()!=ERROR_LOCK_VIOLATION||GetTickCount64()>=deadline)return;Sleep(10);
        }
    }
    FileLock(const FileLock&)=delete;
    ~FileLock(){if(held)UnlockFileEx(file.value,0,1,0,&region);}
};
inline std::vector<BYTE> read(const std::wstring& source,const std::wstring& relative,size_t limit=64u*1024u*1024u) {
    if(source.empty()||key(relative).empty())return {};
    if(archive(source)) {
        Reader reader(source);mz_zip_archive_file_stat info{};
        if(!reader.stat(relative,info)||info.m_uncomp_size>limit)return {};
        std::vector<BYTE> bytes(static_cast<size_t>(info.m_uncomp_size));
        if(!mz_zip_reader_extract_to_mem(&reader.zip,info.m_file_index,bytes.data(),bytes.size(),0))return {};
        return bytes;
    }
    Handle file(CreateFileW(ModStorage::nativePath(source+L"\\"+relative).c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,0,nullptr));
    LARGE_INTEGER size{};
    if(file.value==INVALID_HANDLE_VALUE||!GetFileSizeEx(file.value,&size)||size.QuadPart<0||static_cast<uint64_t>(size.QuadPart)>limit)return {};
    std::vector<BYTE> bytes(static_cast<size_t>(size.QuadPart));
    if(transfer(file.value,0,bytes.data(),bytes.size(),false)!=bytes.size())return {};
    return bytes;
}
inline std::vector<BYTE> readPath(const std::wstring& path,size_t limit=64u*1024u*1024u) {
    for(size_t i=4;i<path.size();++i)if((path[i]==L'\\'||path[i]==L'/')&&archive(path.substr(0,i)))return read(path.substr(0,i),path.substr(i+1),limit);
    const auto slash=path.find_last_of(L"\\/");return slash==path.npos?std::vector<BYTE>{}:read(path.substr(0,slash),path.substr(slash+1),limit);
}
inline bool exists(const std::wstring& source,const std::wstring& relative) {
    if(source.empty()||key(relative).empty())return false;
    if(!archive(source))return ModStorage::isFile(source+L"\\"+relative);
    Reader reader(source);mz_zip_archive_file_stat info{};return reader.stat(relative,info);
}
// Defaults are added only when absent. Rewrite through a sibling temporary ZIP
// and retain every existing compressed entry; a failed update keeps the old ZIP.
inline bool ensure(const std::wstring& source,const std::wstring& relative,const std::string& bytes) {
    const auto name=key(relative);if(name.empty()||source.empty())return false;
    if(!archive(source))return ModStorage::createOnce(source+L"\\"+relative,bytes);
    Handle mutex(CreateMutexW(nullptr,FALSE,(L"Local\\WoodyMods.BND."+ModStorage::installId(source)).c_str()));
    if(!mutex.value)return false;
    DWORD waited=WaitForSingleObject(mutex.value,30000);if(waited!=WAIT_OBJECT_0&&waited!=WAIT_ABANDONED)return false;
    struct Unlock {HANDLE h;~Unlock(){ReleaseMutex(h);}} unlock{mutex.value};
    const auto profile=ModStorage::root();if(profile.empty())return false;
    FileLock lock(profile+L"\\cache\\ResourceLocks\\"+ModStorage::installId(source)+L".lock",30000);
    if(!lock.held)return false;
    Reader old(source);mz_zip_archive_file_stat found{};
    if(old.locate(relative)>=0)return old.stat(relative,found);
    if(ModStorage::isFile(source)&&!old.ready)return false;
    if(!ModStorage::ensureDirectory(ModStorage::directory(source)))return false;
    const auto temporary=ModStorage::temporaryPath(source);
    bool complete=false;
    {
        Handle output(CreateFileW(ModStorage::nativePath(temporary).c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,0,nullptr));
        if(output.value==INVALID_HANDLE_VALUE)return false;
        mz_zip_archive writer{};writer.m_pWrite=&writeZip;writer.m_pIO_opaque=&output;
        if(mz_zip_writer_init_v2(&writer,0,MZ_ZIP_FLAG_WRITE_ZIP64)) {
            complete=true;
            if(old.ready)for(mz_uint i=0;i<mz_zip_reader_get_num_files(&old.zip)&&complete;++i)complete=mz_zip_writer_add_from_zip_reader(&writer,&old.zip,i)!=0;
            const bool movie=name.size()>=4&&!_stricmp(name.c_str()+name.size()-4,".mp4");
            if(complete)complete=mz_zip_writer_add_mem(&writer,name.c_str(),bytes.data(),bytes.size(),movie?MZ_NO_COMPRESSION:MZ_BEST_SPEED)!=0;
            if(complete)complete=mz_zip_writer_finalize_archive(&writer)!=0;
#ifdef MOD_STORAGE_TEST
            if(!complete)fprintf(stderr,"ZIP writer: %s\n",mz_zip_get_error_string(mz_zip_get_last_error(&writer)));
#endif
            mz_zip_writer_end(&writer);
        }
        if(complete)complete=FlushFileBuffers(output.value)!=FALSE;
    }
    old.close();
    if(complete)complete=MoveFileExW(ModStorage::nativePath(temporary).c_str(),ModStorage::nativePath(source).c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=FALSE;
    if(!complete)DeleteFileW(ModStorage::nativePath(temporary).c_str());return complete;
}
inline bool importFile(const std::wstring& source,const std::wstring& relative,const std::wstring& legacy,size_t limit) {
    WIN32_FILE_ATTRIBUTE_DATA info{};
    if(!GetFileAttributesExW(ModStorage::nativePath(legacy).c_str(),GetFileExInfoStandard,&info)||info.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY||info.nFileSizeHigh||info.nFileSizeLow>limit)return false;
    auto bytes=readPath(legacy,limit);if(bytes.size()!=info.nFileSizeLow)return false;
    return ensure(source,relative,std::string(bytes.begin(),bytes.end()));
}
inline bool cached(const std::wstring& path,const mz_zip_archive_file_stat& info) {
    Handle file(CreateFileW(ModStorage::nativePath(path).c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,0,nullptr));
    LARGE_INTEGER size{};if(file.value==INVALID_HANDLE_VALUE||!GetFileSizeEx(file.value,&size)||static_cast<uint64_t>(size.QuadPart)!=info.m_uncomp_size)return false;
    BYTE buffer[65536];uint64_t offset=0;mz_ulong crc=MZ_CRC32_INIT;
    while(offset<info.m_uncomp_size) {
        const auto n=static_cast<size_t>(std::min<uint64_t>(sizeof(buffer),info.m_uncomp_size-offset));
        if(transfer(file.value,offset,buffer,n,false)!=n)return false;
        crc=mz_crc32(crc,buffer,n);offset+=n;
    }
    return crc==info.m_crc32;
}
// Cache layout: <profile>/cache/Resources/<archive id>/<crc>-<size>/<entry>.
// The identity folder keeps every published copy immutable, so a file the game
// still holds open is never replaced. Old generations are removed by prune().
struct Stamp {uint64_t size=0;FILETIME written{};};
inline bool stamp(const std::wstring& path,Stamp& out) {
    WIN32_FILE_ATTRIBUTE_DATA data{};
    if(!GetFileAttributesExW(ModStorage::nativePath(path).c_str(),GetFileExInfoStandard,&data)||(data.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY))return false;
    out.size=(static_cast<uint64_t>(data.nFileSizeHigh)<<32)|data.nFileSizeLow;out.written=data.ftLastWriteTime;return true;
}
inline std::map<std::wstring,Stamp>& seenCopies() {static std::map<std::wstring,Stamp> seen;return seen;}
inline std::mutex& seenLock() {static std::mutex lock;return lock;}
inline void remember(const std::wstring& path) {
    Stamp now;if(!stamp(path,now))return;
    std::lock_guard<std::mutex> guard(seenLock());seenCopies()[path]=now;
}
// A copy is hashed once per process; later requests only compare size and write
// time, so repeated lookups of a large video no longer re-read the whole file.
inline bool verified(const std::wstring& path,const mz_zip_archive_file_stat& info) {
    Stamp now;if(!stamp(path,now)||now.size!=info.m_uncomp_size)return false;
    {
        std::lock_guard<std::mutex> guard(seenLock());const auto found=seenCopies().find(path);
        if(found!=seenCopies().end()&&found->second.size==now.size&&!CompareFileTime(&found->second.written,&now.written))return true;
    }
    if(!cached(path,info))return false;
    std::lock_guard<std::mutex> guard(seenLock());seenCopies()[path]=now;return true;
}
struct NameLess {
    bool operator()(const std::wstring& a,const std::wstring& b) const {return CompareStringOrdinal(a.c_str(),-1,b.c_str(),-1,TRUE)==CSTR_LESS_THAN;}
};
inline std::wstring wide(const char* text) {
    const int size=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,text,-1,nullptr,0);
    if(size<=1)return {};
    std::wstring out(static_cast<size_t>(size-1),L'\0');
    return MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,text,-1,out.data(),size)?out:std::wstring{};
}
inline size_t sweep(const std::wstring& folder,const std::wstring& prefix,const std::set<std::wstring,NameLess>& keep,unsigned depth) {
    size_t removed=0;WIN32_FIND_DATAW entry{};
    HANDLE search=FindFirstFileW(ModStorage::nativePath(folder+L"\\*").c_str(),&entry);
    if(search==INVALID_HANDLE_VALUE)return 0;
    FILETIME now{};GetSystemTimeAsFileTime(&now);
    ULARGE_INTEGER limit{};limit.LowPart=now.dwLowDateTime;limit.HighPart=now.dwHighDateTime;limit.QuadPart-=36000000000ull;
    do {
        const std::wstring name=entry.cFileName;
        if(name==L"."||name==L"..")continue;
        const auto path=folder+L"\\"+name,key=prefix.empty()?name:prefix+L"\\"+name;
        if(entry.dwFileAttributes&FILE_ATTRIBUTE_REPARSE_POINT) {if(ModStorage::removeTree(path))++removed;continue;}
        if(entry.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY) {
            if(depth<16)removed+=sweep(path,key,keep,depth+1);
            RemoveDirectoryW(ModStorage::nativePath(path).c_str()); // succeeds only when empty
            continue;
        }
        if(keep.count(key))continue;
        // An unfinished extraction by another process is not stale until it is an hour old.
        ULARGE_INTEGER written{};written.LowPart=entry.ftLastWriteTime.dwLowDateTime;written.HighPart=entry.ftLastWriteTime.dwHighDateTime;
        if(name.size()>4&&!_wcsicmp(name.c_str()+name.size()-4,L".tmp")&&written.QuadPart>limit.QuadPart)continue;
        if(ModStorage::removeTree(path))++removed;
    } while(FindNextFileW(search,&entry));
    FindClose(search);return removed;
}
// Remove every cached copy that the archive no longer lists with the same CRC
// and size: replaced versions, deleted entries and abandoned temporary files.
// Another process already pruning this archive makes this a no-op.
inline size_t prune(const std::wstring& source,Reader& reader) {
    const auto profile=writable(source),id=ModStorage::installId(source);
    if(profile.empty()||id.empty()||!reader.ready)return 0;
    const auto cache=ModStorage::cacheRoot();if(cache.empty())return 0;
    const auto base=cache+L"\\Resources\\"+id;
    if(!ModStorage::isDirectory(base))return 0;
    FileLock lock(profile+L"\\cache\\ResourceLocks\\"+id+L".cache.lock",0);
    if(!lock.held)return 0;
    std::set<std::wstring,NameLess> keep;
    for(mz_uint i=0;i<mz_zip_reader_get_num_files(&reader.zip);++i) {
        mz_zip_archive_file_stat item{};
        if(!mz_zip_reader_file_stat(&reader.zip,i,&item)||item.m_is_directory)continue;
        auto name=wide(item.m_filename);if(name.empty())continue;
        for(auto& c:name)if(c==L'/')c=L'\\';
        wchar_t identity[64]{};swprintf_s(identity,L"%08x-%llu",item.m_crc32,item.m_uncomp_size);
        keep.insert(std::wstring(identity)+L"\\"+name);
    }
    return sweep(base,L"",keep,0);
}
inline void pruneOnce(const std::wstring& source,Reader& reader) {
    static std::mutex lock;static std::set<std::wstring> done;
    {std::lock_guard<std::mutex> guard(lock);if(!done.insert(ModStorage::installId(source)).second)return;}
    ModStorage::removeLegacyCache(L"Resources");
    prune(source,reader);
}
inline std::wstring file(const std::wstring& source,const std::wstring& relative,uint64_t limit=64u*1024u*1024u) {
    if(!archive(source))return exists(source,relative)?source+L"\\"+relative:L"";
    Reader reader(source);mz_zip_archive_file_stat info{};
    if(!reader.stat(relative,info)||info.m_uncomp_size>limit)return {};
    pruneOnce(source,reader);
    wchar_t identity[64]{};swprintf_s(identity,L"%08x-%llu",info.m_crc32,info.m_uncomp_size);
    const auto cache=ModStorage::cacheRoot();if(cache.empty())return {};
    const auto target=ModStorage::nativePath(cache+L"\\Resources\\"+ModStorage::installId(source)+L"\\"+identity+L"\\"+relative);
    if(verified(target,info))return target;
    if(!ModStorage::ensureDirectory(ModStorage::directory(target)))return {};
    const auto temporary=ModStorage::temporaryPath(target);bool ok=false;
    {
        Handle output(CreateFileW(ModStorage::nativePath(temporary).c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,0,nullptr));
        if(output.value==INVALID_HANDLE_VALUE)return {};
        ok=mz_zip_reader_extract_to_callback(&reader.zip,info.m_file_index,&writeZip,&output,0)!=0&&FlushFileBuffers(output.value)!=FALSE;
    }
    if(ok)ok=MoveFileExW(ModStorage::nativePath(temporary).c_str(),target.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=FALSE;
    if(!ok){DeleteFileW(ModStorage::nativePath(temporary).c_str());return {};}
    remember(target); // miniz checked the CRC while extracting
    return target;
}
struct Video {std::wstring path;uint64_t offset=0,length=0;std::shared_ptr<Handle> handle;};
inline Video video(const std::wstring& source,const std::wstring& relative) {
    if(!archive(source))return {file(source,relative),0,0};
    Reader reader(source);mz_zip_archive_file_stat info{};
    if(!reader.stat(relative,info)||!info.m_uncomp_size)return {};
    if(info.m_method!=0)return {file(source,relative,2ull<<30),0,0};
    BYTE header[30]{};
    if(readZip(&reader.file,info.m_local_header_ofs,header,sizeof(header))!=sizeof(header)||MZ_READ_LE32(header)!=0x04034b50)return {};
    const uint64_t offset=info.m_local_header_ofs+30+MZ_READ_LE16(header+26)+MZ_READ_LE16(header+28);
    if(info.m_comp_size!=info.m_uncomp_size||offset>reader.zip.m_archive_size||info.m_uncomp_size>reader.zip.m_archive_size-offset)return {};
    auto handle=std::make_shared<Handle>();
    if(!DuplicateHandle(GetCurrentProcess(),reader.file.value,GetCurrentProcess(),&handle->value,0,TRUE,DUPLICATE_SAME_ACCESS))return {};
    return {ModStorage::nativePath(source),offset,info.m_uncomp_size,std::move(handle)};
}
}
