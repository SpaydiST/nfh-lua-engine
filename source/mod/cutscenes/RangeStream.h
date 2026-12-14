#pragma once
#include <windows.h>
#include <atomic>
#include <cstdint>
#include <objidl.h>
#include <memory>
#include <mutex>
#include <algorithm>

// A seekable view of one stored ZIP entry. Every cursor is bounded by the
// entry, and clones share the same open file snapshot across archive updates.
class RangeStream final:public IStream {
    struct Backing {
        HANDLE file;uint64_t start,length;std::mutex mutex;
        Backing(HANDLE h,uint64_t s,uint64_t n):file(h),start(s),length(n){}
        ~Backing(){CloseHandle(file);}
    };
    std::shared_ptr<Backing> backing;
    std::atomic<ULONG> references{1};
    uint64_t position=0;
    explicit RangeStream(std::shared_ptr<Backing> value,uint64_t cursor=0):backing(std::move(value)),position(cursor){}
public:
    static HRESULT fromHandle(HANDLE original,uint64_t start,uint64_t length,IStream** out) {
        HANDLE file=nullptr;
        if(!DuplicateHandle(GetCurrentProcess(),original,GetCurrentProcess(),&file,0,FALSE,DUPLICATE_SAME_ACCESS))return HRESULT_FROM_WIN32(GetLastError());
        return adopt(file,start,length,out);
    }
    static HRESULT open(const wchar_t* path,uint64_t start,uint64_t length,IStream** out) {
        if(!out)return E_POINTER;*out=nullptr;
        HANDLE file=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,0,nullptr);
        if(file==INVALID_HANDLE_VALUE)return HRESULT_FROM_WIN32(GetLastError());
        return adopt(file,start,length,out);
    }
private:
    static HRESULT adopt(HANDLE file,uint64_t start,uint64_t length,IStream** out) {
        if(!out){CloseHandle(file);return E_POINTER;}*out=nullptr;
        LARGE_INTEGER size{};
        if(!GetFileSizeEx(file,&size)||size.QuadPart<0||start>static_cast<uint64_t>(size.QuadPart)) {CloseHandle(file);return E_INVALIDARG;}
        if(!length)length=static_cast<uint64_t>(size.QuadPart)-start;
        if(!length||length>static_cast<uint64_t>(size.QuadPart)-start) {CloseHandle(file);return E_INVALIDARG;}
        std::shared_ptr<Backing> owner;
        try {owner=std::make_shared<Backing>(file,start,length);*out=new RangeStream(owner);return S_OK;}
        catch(...) {if(!owner)CloseHandle(file);return E_OUTOFMEMORY;}
    }
public:
    STDMETHODIMP QueryInterface(REFIID iid,void** out) override {
        if(!out)return E_POINTER;*out=nullptr;
        if(iid!=__uuidof(IUnknown)&&iid!=__uuidof(ISequentialStream)&&iid!=__uuidof(IStream))return E_NOINTERFACE;
        *out=static_cast<IStream*>(this);AddRef();return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override{return ++references;}
    STDMETHODIMP_(ULONG) Release() override {const ULONG n=--references;if(!n)delete this;return n;}
    STDMETHODIMP Read(void* out,ULONG requested,ULONG* read) override {
        if(read)*read=0;if(!out&&requested)return STG_E_INVALIDPOINTER;
        if(!requested)return S_OK;
        std::lock_guard<std::mutex> lock(backing->mutex);
        if(position>=backing->length)return requested?S_FALSE:S_OK;
        const auto count=static_cast<DWORD>(std::min<uint64_t>(requested,backing->length-position));
        LARGE_INTEGER offset{};offset.QuadPart=static_cast<LONGLONG>(backing->start+position);DWORD got=0;
        if(!SetFilePointerEx(backing->file,offset,nullptr,FILE_BEGIN)||!ReadFile(backing->file,out,count,&got,nullptr))return HRESULT_FROM_WIN32(GetLastError());
        position+=got;if(read)*read=got;return got==requested?S_OK:S_FALSE;
    }
    STDMETHODIMP Seek(LARGE_INTEGER move,DWORD origin,ULARGE_INTEGER* result) override {
        std::lock_guard<std::mutex> lock(backing->mutex);
        const uint64_t base=origin==STREAM_SEEK_SET?0:origin==STREAM_SEEK_CUR?position:origin==STREAM_SEEK_END?backing->length:UINT64_MAX;
        if(base==UINT64_MAX)return STG_E_INVALIDFUNCTION;
        if(move.QuadPart<0) {
            const auto distance=static_cast<uint64_t>(-(move.QuadPart+1))+1;
            if(distance>base)return STG_E_INVALIDFUNCTION;position=base-distance;
        } else {
            const auto distance=static_cast<uint64_t>(move.QuadPart);
            if(distance>INT64_MAX-base)return STG_E_INVALIDFUNCTION;position=base+distance;
        }
        if(result)result->QuadPart=position;return S_OK;
    }
    STDMETHODIMP Stat(STATSTG* stat,DWORD) override {
        if(!stat)return E_POINTER;*stat={};stat->type=STGTY_STREAM;stat->cbSize.QuadPart=backing->length;stat->grfMode=STGM_READ;return S_OK;
    }
    STDMETHODIMP Clone(IStream** out) override {
        if(!out)return E_POINTER;*out=nullptr;std::lock_guard<std::mutex> lock(backing->mutex);
        try {*out=new RangeStream(backing,position);return S_OK;}catch(...){return E_OUTOFMEMORY;}
    }
    STDMETHODIMP Write(const void*,ULONG,ULONG*) override{return STG_E_ACCESSDENIED;}
    STDMETHODIMP SetSize(ULARGE_INTEGER) override{return STG_E_ACCESSDENIED;}
    STDMETHODIMP CopyTo(IStream*,ULARGE_INTEGER,ULARGE_INTEGER*,ULARGE_INTEGER*) override{return E_NOTIMPL;}
    STDMETHODIMP Commit(DWORD) override{return S_OK;}
    STDMETHODIMP Revert() override{return STG_E_ACCESSDENIED;}
    STDMETHODIMP LockRegion(ULARGE_INTEGER,ULARGE_INTEGER,DWORD) override{return STG_E_INVALIDFUNCTION;}
    STDMETHODIMP UnlockRegion(ULARGE_INTEGER,ULARGE_INTEGER,DWORD) override{return STG_E_INVALIDFUNCTION;}
};
