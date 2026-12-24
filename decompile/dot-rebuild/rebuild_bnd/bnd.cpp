#include "bnd.hpp"
#include <fstream>
#include <stdexcept>
#include <utility>
#include <zlib.h>
#ifdef __ANDROID__
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace nfh::bnd {
namespace {
constexpr std::size_t max_file = 512u << 20;
constexpr std::size_t max_entry = 128u << 20;
constexpr std::uint16_t supported_flags = 0x080e; // UTF-8, descriptor, compression bits
[[noreturn]] void reject(const char* reason) { throw std::runtime_error(reason); }
void bounds(std::size_t at, std::size_t n, std::size_t end) {
    if (at > end || n > end - at) reject("truncated BND record");
}
template<class B> std::uint16_t u16(const B& b, std::size_t p) {
    bounds(p, 2, b.size());
    return static_cast<std::uint16_t>(b[p] | (b[p+1] << 8));
}
template<class B> std::uint32_t u32(const B& b, std::size_t p) {
    return static_cast<std::uint32_t>(u16(b, p)) | (std::uint32_t{u16(b, p+2)} << 16);
}
// Windows repackers may emit literal backslashes in ZIP member names.
// Only the opt-in media index uses this key. Do not elide path segments,
// infer a directory or change the names passed to the ZIP reader.
std::string media_key(std::string name) {
    for (auto& c:name) {
        if (c>='A' && c<='Z') c+='a'-'A';
        else if (c=='\\') c='/';
    }
    return name;
}
template<class B> std::string name_at(const B& b, std::size_t off, std::size_t len) {
    bounds(off, len, b.size());
    const std::string name(reinterpret_cast<const char*>(b.data()+off), len);
    if (name.empty() || name.find('\0') != std::string::npos) reject("invalid entry name");
    return name;
}
}

Archive Archive::open(const std::filesystem::path& path) {
#ifdef __ANDROID__
    // Eighty megabytes of pictures and sounds stay in the file: the system
    // reads the pages in use and drops them when a phone runs short.
    const int file = ::open(path.c_str(), O_RDONLY | O_CLOEXEC);
    if (file < 0) reject("cannot open BND");
    struct stat info{};
    const bool known = ::fstat(file, &info) == 0;
    const auto length = known && info.st_size > 0 ? static_cast<std::uint64_t>(info.st_size) : 0;
    void* at = length && length <= max_file ? ::mmap(nullptr, length, PROT_READ, MAP_PRIVATE, file, 0) : MAP_FAILED;
    ::close(file);
    if (at == MAP_FAILED) reject(length > max_file ? "oversized BND" : "cannot read BND");
    const auto size = static_cast<std::size_t>(length);
    return Archive(View{std::shared_ptr<const void>(at, [size](const void* p) { ::munmap(const_cast<void*>(p), size); }),
                        static_cast<const std::uint8_t*>(at), size});
#else
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in) reject("cannot open BND");
    const auto size = in.tellg();
    if (size < 0 || static_cast<std::uintmax_t>(size) > max_file) reject("oversized BND");
    Bytes bytes(static_cast<std::size_t>(size));
    in.seekg(0);
    if (!bytes.empty() && !in.read(reinterpret_cast<char*>(bytes.data()), size))
        reject("cannot read BND");
    return Archive(std::move(bytes));
#endif
}

Archive::Archive(Bytes bytes) : Archive([&] {
    auto kept = std::make_shared<const Bytes>(std::move(bytes));
    return View{kept, kept->data(), kept->size()};
}()) {}

Archive::Archive(View view) : bytes_(std::move(view)) {
    const auto n = bytes_.size();
    if (n < 22 || n > max_file) reject("invalid BND size");
    bool found = false;
    std::size_t e = n - 22;
    const auto lower = n > 22 + 65535 ? n - 22 - 65535 : 0;
    for (;;) {
        if (u32(bytes_, e)==0x06054b50 && u16(bytes_, e+20) == n-e-22) {
            found=true;
            break;
        }
        if (e == lower) break;
        --e;
    }
    if (!found) reject("no ZIP end record");
    const auto count = u16(bytes_,e+10);
    if (u16(bytes_,e+4) || u16(bytes_,e+6) || u16(bytes_,e+8)!=count || count==0xffff)
        reject("multi-disk or ZIP64 BND not supported");
    const auto cs=u32(bytes_,e+12);
    directory_start_=u32(bytes_,e+16);
    bounds(directory_start_,cs,e);
    if (cs != e-directory_start_) reject("unsupported central-directory suffix");
    auto p=directory_start_;
    for (unsigned i=0;i<count;++i) {
        bounds(p,46,e);
        if (u32(bytes_,p)!=0x02014b50 || u16(bytes_,p+34)) reject("invalid central entry");
        const auto m=u16(bytes_,p+10), f=u16(bytes_,p+8);
        if ((f & ~supported_flags) || (m!=0 && m!=8)) reject("unsupported entry encoding");
        const auto len=u32(bytes_,p+24), comp=u32(bytes_,p+20), local=u32(bytes_,p+42);
        if (len>max_entry || comp>max_file) reject("oversized entry");
        const std::size_t nl=u16(bytes_,p+28), el=u16(bytes_,p+30), cl=u16(bytes_,p+32);
        bounds(p+46,nl+el+cl,e);
        auto name=name_at(bytes_,p+46,nl);
        if (!entries_.emplace(std::move(name),Entry{u32(bytes_,p+16),comp,len,local,m,f}).second)
            reject("duplicate entry");
        p+=46+nl+el+cl;
    }
    if (p!=e) reject("invalid central-directory count");
}

std::vector<std::string> Archive::names() const {
    std::vector<std::string> out;
    out.reserve(entries_.size());
    for(const auto& item:entries_)out.push_back(item.first);
    return out;
}

void Archive::index_media() {
    decltype(media_keys_) keys;
    for (const auto& entry:entries_) {
        const auto result=keys.emplace(media_key(entry.first),entry.first);
        if (!result.second) result.first->second.clear(); // Empty ZIP names are rejected at open.
    }
    media_keys_.swap(keys);
}

std::string Archive::media_member(const std::string& logical) const {
    if (contains(logical)) return logical;
    if (media_keys_.empty()) return {};
    const auto at=media_keys_.find(media_key(logical));
    if (at==media_keys_.end()) return {};
    if (at->second.empty()) throw AmbiguousMediaMember("ambiguous full media path");
    return at->second;
}

Bytes Archive::read(const std::string& name) const {
    const auto& f=entries_.at(name);
    const std::size_t p=f.local;
    bounds(p,30,directory_start_);
    if (u32(bytes_,p)!=0x04034b50 || u16(bytes_,p+6)!=f.flags || u16(bytes_,p+8)!=f.method)
        reject("inconsistent local header");
    const std::size_t nl=u16(bytes_,p+26), el=u16(bytes_,p+28);
    bounds(p+30,nl+el,directory_start_);
    if (name_at(bytes_,p+30,nl)!=name) reject("inconsistent local name");
    const bool streamed=(f.flags & 8)!=0;
    const auto agrees=[streamed](std::uint32_t local, std::uint32_t central) {
        return (streamed && local==0) || local==central;
    };
    if (!agrees(u32(bytes_,p+14),f.crc) || !agrees(u32(bytes_,p+18),f.compressed) ||
        !agrees(u32(bytes_,p+22),f.length))
        reject("inconsistent local sizes");
    const auto data=p+30+nl+el;
    bounds(data,f.compressed,directory_start_);
    if (streamed) {
        // A ZIP32 descriptor directly follows the payload. Its optional
        // signature can also occur as the CRC of an unsigned descriptor.
        const auto end=data+f.compressed;
        bounds(end,12,directory_start_);
        const auto matches=[&](std::size_t at) {
            return u32(bytes_,at)==f.crc && u32(bytes_,at+4)==f.compressed &&
                   u32(bytes_,at+8)==f.length;
        };
        if (!matches(end) && !(directory_start_-end>=16 &&
            u32(bytes_,end)==0x08074b50 && matches(end+4)))
            reject("inconsistent ZIP data descriptor");
    }
    Bytes output(f.length);
    if (f.method==0) {
        if (f.compressed!=f.length) reject("invalid stored length");
        if (f.compressed) output.assign(bytes_.begin()+data,bytes_.begin()+data+f.compressed);
    } else {
        z_stream z{};
        std::uint8_t scratch=0;
        z.next_in=const_cast<Bytef*>(bytes_.data()+data);
        z.avail_in=f.compressed;
        z.next_out=output.empty()?&scratch:output.data();
        z.avail_out=output.empty()?1u:f.length;
        if (inflateInit2(&z,-MAX_WBITS) != Z_OK) reject("inflate initialization failed");
        const auto result=inflate(&z,Z_FINISH);
        const auto output_size=z.total_out, input_size=z.total_in;
        inflateEnd(&z);
        if (result!=Z_STREAM_END || output_size!=f.length || input_size!=f.compressed)
            reject("invalid deflate entry");
    }
    if (crc32(0,output.data(),static_cast<uInt>(output.size()))!=f.crc)
        reject("entry CRC mismatch");
    return output;
}
}
