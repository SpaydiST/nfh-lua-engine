#define NOMINMAX
#define MOD_STORAGE_TEST
#include "ModResources.h"
#include <filesystem>
#include <iostream>
#include <cassert>
#include <thread>

int wmain(int count,wchar_t** args) {
    if(count==5&&!wcscmp(args[1],L"--ensure")) {
        std::cout<<"READY\n"<<std::flush;
        const auto text=ModResources::key(args[4]);
        return ModResources::ensure(args[2],args[3],text)?0:1;
    }
    assert(count==2);const std::wstring base=args[1];
    ModStorage::testDocuments=base+L"\\Documents";ModStorage::testLocalAppData=base+L"\\Local";
    const auto exe=base+L"\\one\\bin\\game.exe",data=ModStorage::dataRoot(exe);
    assert(ModStorage::legacyRoot(exe)==base+L"\\one\\data\\modloader");
    assert(ModStorage::createOnce(data+L"\\game.xml","<?xml version=\"1.0\"?><game><appdata folder=\"NFH1\" path=\"JoWooD\"/></game>"));
    const auto profile=ModStorage::root(exe);
    assert(profile==base+L"\\Documents\\JoWooD\\NFH1\\modloader");
    assert(ModStorage::cacheRoot(exe,base+L"\\AppLocal")==base+L"\\AppLocal\\JoWooD\\NFH1\\modloader\\cache");
    assert(ModStorage::cacheRoot(exe)==base+L"\\Local\\JoWooD\\NFH1\\modloader\\cache");
    assert(ModStorage::installId(exe)!=ModStorage::installId(base+L"\\two\\bin\\game.exe"));
    assert(ModStorage::installId(exe)==ModStorage::installId(base+L"\\ONE\\BIN\\GAME.EXE"));
    for(auto bad:{L"../outside",L"C:\\out",L"\\\\host\\file",L"a//b",L"a/../b",L"nul.txt",L"con",L"a. ",L"a:stream"})assert(!ModStorage::relative(bad));
    assert(ModStorage::relative(L"JoWooD\\Custom Mod"));
    const auto utf16=data+L"\\utf16.xml";
    const std::wstring xml=L"\ufeff<?xml version=\"1.0\" encoding=\"UTF-16\"?><game><appdata path=\"Foo&amp;Bar\" folder=\"Test\"/></game>";
    assert(ModStorage::createOnce(utf16,std::string(reinterpret_cast<const char*>(xml.data()),xml.size()*2)));
    std::wstring path,folder;assert(ModStorage::profileNames(utf16,path,folder)&&path==L"Foo&Bar"&&folder==L"Test");
    for(const auto& pair:{std::pair<const wchar_t*,const char*>(L"bad.xml","<game><appdata path=\"..\" folder=\"x\"/></game>"),
        {L"dtd.xml","<!DOCTYPE game [<!ENTITY a SYSTEM 'file:///C:/private'>]><game><appdata path=\"&a;\" folder=\"x\"/></game>"},
        {L"duplicate.xml","<game><appdata path=\"a\" folder=\"b\"/><appdata path=\"a\" folder=\"c\"/></game>"}}) {
        assert(ModStorage::createOnce(data+L"\\"+pair.first,pair.second));assert(!ModStorage::profileNames(data+L"\\"+pair.first,path,folder));
    }
    const auto archive=base+L"\\modloader.bnd";
    const auto unsupported=base+L"\\unsupported.bnd";
    assert(ModResources::read(unsupported,L"level_test/99Layer.xml").empty());
    assert(!ModResources::ensure(unsupported,L"level_test/99Layer.xml","<layers/>"));
    assert(ModResources::exists(archive,L"level_test/deflated.json"));
    auto bytes=ModResources::read(archive,L"level_test/deflated.json",1024);
    assert(std::string(bytes.begin(),bytes.end())=="{\"original\":true}");
    assert(ModResources::read(archive,L"level_test/deflated.json",2).empty());
    assert(ModResources::read(archive,L"../escape").empty());
    assert(!ModResources::exists(archive,L"level_test/missing.json"));
    assert(ModResources::ensure(archive,L"level_test/deflated.json","do not overwrite"));
    const auto original=ModResources::read(archive,L"level_test/deflated.json");assert(original==bytes);
    std::thread a([&]{assert(ModResources::ensure(archive,L"level_new/a.json","a"));});
    std::thread b([&]{assert(ModResources::ensure(archive,L"level_new/b.json","b"));});a.join();b.join();
    assert(ModResources::read(archive,L"level_new/a.json")==std::vector<BYTE>{'a'});
    assert(ModResources::read(archive,L"level_new/b.json")==std::vector<BYTE>{'b'});
    auto media=ModResources::video(archive,L"level_test/intro.mp4");
    assert(media.path==archive&&media.offset&&media.length==12);
    ModResources::Handle handle(CreateFileW(archive.c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,0,nullptr));
    BYTE content[12]{};assert(ModResources::transfer(handle.value,media.offset,content,sizeof(content),false)==12);
    assert(!memcmp(content,"video-bytes!",12));
    assert(media.handle&&!ModResources::ensure(archive,L"late/data.json","later"));
    memset(content,0,sizeof(content));assert(ModResources::transfer(media.handle->value,media.offset,content,sizeof(content),false)==12);
    assert(!memcmp(content,"video-bytes!",12));
    media.handle.reset();CloseHandle(handle.value);handle.value=INVALID_HANDLE_VALUE;
    assert(ModResources::ensure(archive,L"late/data.json","later"));
    // Copies left by earlier builds under the profile are dropped; locks stay there.
    const auto legacy=ModStorage::root()+L"\\cache\\Resources\\00\\old.bin";
    assert(ModStorage::createOnce(legacy,"old"));
    const auto cached=ModResources::file(archive,L"level_test/deflated.json",1024);assert(!cached.empty());
    assert(!ModStorage::isFile(legacy)&&ModStorage::isDirectory(ModStorage::root()+L"\\cache\\ResourceLocks"));
    // Regenerable data goes to the local cache, never to Documents.
    assert(cached.find(ModStorage::testLocalAppData)==0&&cached.find(ModStorage::testDocuments)==std::wstring::npos&&ModResources::readPath(cached)==bytes);
    assert(DeleteFileW(cached.c_str()));assert(ModStorage::createOnce(cached,"broken"));
    assert(ModResources::file(archive,L"level_test/deflated.json",1024)==cached&&ModResources::readPath(cached)==bytes);
    assert(ModResources::readPath(archive+L"\\level_test\\deflated.json")==bytes);
    {   // a second request is answered from the per-process record, and stale generations are pruned
        assert(ModResources::file(archive,L"level_test/deflated.json",1024)==cached);
        const auto generations=cached.substr(0,cached.rfind(L"\\level_test\\"));
        const auto store=generations.substr(0,generations.rfind(L'\\'));
        const auto stale=store+L"\\deadbeef-7\\level_test\\deflated.json",gone=store+L"\\00000001-9\\level_old\\a.json";
        const auto abandoned=store+L"\\deadbeef-7\\level_test\\deflated.json.1.2.tmp";
        assert(ModStorage::createOnce(stale,"old")&&ModStorage::createOnce(gone,"gone")&&ModStorage::createOnce(abandoned,"half"));
        {   // an unfinished extraction is kept for an hour, then it is stale as well
            ModResources::Handle h(CreateFileW(abandoned.c_str(),GENERIC_WRITE,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr));
            FILETIME t{};GetSystemTimeAsFileTime(&t);ULARGE_INTEGER u{};u.LowPart=t.dwLowDateTime;u.HighPart=t.dwHighDateTime;u.QuadPart-=2*36000000000ull;
            t.dwLowDateTime=u.LowPart;t.dwHighDateTime=u.HighPart;assert(SetFileTime(h.value,nullptr,nullptr,&t));
        }
        const auto fresh=store+L"\\deadbeef-7\\level_test\\fresh.tmp";assert(ModStorage::createOnce(fresh,"new"));
        ModResources::Reader reader(archive);assert(reader.ready);
        assert(ModResources::prune(archive,reader)==3);
        assert(!ModStorage::isFile(stale)&&!ModStorage::isFile(gone)&&!ModStorage::isFile(abandoned)&&!ModStorage::isDirectory(store+L"\\00000001-9"));
        assert(ModStorage::isFile(fresh)&&ModStorage::isFile(cached)&&ModResources::readPath(cached)==bytes);
        assert(ModResources::prune(archive,reader)==0);
        assert(ModStorage::removeTree(store+L"\\deadbeef-7")&&!ModStorage::isDirectory(store+L"\\deadbeef-7"));
        const auto probe=store+L"\\keepcheck";
        assert(ModStorage::createOnce(probe+L"\\A\\f","a")&&ModStorage::createOnce(probe+L"\\b\\f","b")&&ModStorage::createOnce(probe+L"\\c\\g\\f","c"));
        assert(ModStorage::pruneChildren(probe,L"a")==2&&ModStorage::isFile(probe+L"\\A\\f")&&!ModStorage::isDirectory(probe+L"\\b")&&!ModStorage::isDirectory(probe+L"\\c"));
        assert(ModStorage::removeTree(probe));
    }
    const auto compressed=ModResources::video(archive,L"level_test/outro.mp4");
    assert(!compressed.path.empty()&&compressed.path!=archive&&compressed.offset==0&&compressed.length==0);
    assert(ModResources::readPath(compressed.path)==std::vector<BYTE>({'v','i','d','e','o','-','b','y','t','e','s','!'}));
    ModStorage::testDocuments=base+L"\\"+std::wstring(170,L'x')+L"\\\x0414\x043e\x043a\x0443\x043c\x0435\x043d\x0442\x044b";
    ModStorage::testLocalAppData=ModStorage::testDocuments;
    const auto longCached=ModResources::file(archive,L"level_test/deflated.json",1024);
    assert(!longCached.empty()&&longCached.size()>260&&longCached.compare(0,4,L"\\\\?\\")==0);
    assert(ModResources::readPath(longCached)==bytes);
    std::cout<<"PASS dynamic profile UTF8/UTF16/entities, validation/DTD, per-install IDs, ZIP stored/deflated/ZIP64, size bounds, atomic generation/concurrent writers, cache repair, direct video range and compressed fallback\n";
}
