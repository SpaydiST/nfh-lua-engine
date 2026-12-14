#define NOMINMAX
#include "RangeStream.h"
#include <wrl/client.h>
#include <cassert>
#include <iostream>
using Microsoft::WRL::ComPtr;
int main() {
    wchar_t temporary[MAX_PATH]{},file[MAX_PATH]{};
    assert(GetTempPathW(MAX_PATH,temporary)&&GetTempFileNameW(temporary,L"RNG",0,file));
    HANDLE output=CreateFileW(file,GENERIC_WRITE,0,nullptr,TRUNCATE_EXISTING,0,nullptr);assert(output!=INVALID_HANDLE_VALUE);
    DWORD wrote=0;assert(WriteFile(output,"prefixVIDEOtail",15,&wrote,nullptr)&&wrote==15);CloseHandle(output);
    {
        ComPtr<IStream> stream;assert(SUCCEEDED(RangeStream::open(file,6,5,&stream)));
        STATSTG stat{};assert(SUCCEEDED(stream->Stat(&stat,STATFLAG_NONAME))&&stat.cbSize.QuadPart==5);
        char bytes[16]{};ULONG got=0;
        assert(stream->Read(bytes,16,&got)==S_FALSE&&got==5&&!memcmp(bytes,"VIDEO",5));
        LARGE_INTEGER at{};at.QuadPart=8;assert(SUCCEEDED(stream->Seek(at,STREAM_SEEK_SET,nullptr)));
        assert(stream->Read(bytes,1,&got)==S_FALSE&&got==0);
        ComPtr<IStream> clone;assert(SUCCEEDED(stream->Clone(&clone)));
        assert(clone->Read(bytes,1,&got)==S_FALSE&&got==0);
        at.QuadPart=-2;assert(SUCCEEDED(stream->Seek(at,STREAM_SEEK_END,nullptr)));
        assert(stream->Read(bytes,2,&got)==S_OK&&got==2&&!memcmp(bytes,"EO",2));
        at.QuadPart=0;assert(SUCCEEDED(clone->Seek(at,STREAM_SEEK_SET,nullptr)));
        assert(clone->Read(bytes,1,&got)==S_OK&&got==1&&bytes[0]=='V');
        assert(stream->Read(nullptr,0,&got)==S_OK&&got==0);
        at.QuadPart=INT64_MIN;assert(FAILED(stream->Seek(at,STREAM_SEEK_CUR,nullptr)));
        assert(stream->Write(bytes,1,&got)==STG_E_ACCESSDENIED);
    }
    assert(DeleteFileW(file));
    std::cout<<"PASS archive range boundaries, seeks past EOF, negative/overflow seeks, independent clones, read-only COM stream\n";
}
