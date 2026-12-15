#pragma once
#include <cstdint>
#include <filesystem>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace nfh::bnd {
using Bytes = std::vector<std::uint8_t>;
class AmbiguousMediaMember : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};
// Classic single-volume ZIP as used by the existing mod BND packer.
// Exact archive-name lookup. This class never extracts to the filesystem.
class Archive {
public:
    explicit Archive(Bytes bytes);
    static Archive open(const std::filesystem::path& path);
    [[nodiscard]] std::size_t count() const noexcept { return entries_.size(); }
    [[nodiscard]] bool contains(const std::string& path) const { return entries_.find(path)!=entries_.end(); }
    [[nodiscard]] std::vector<std::string> names() const;

    // Only host-mounted media opt into the secondary full-path index
    // (ASCII case and Windows directory separators).
    // read(), contains(), and names() always use literal physical ZIP names.
    void index_media();
    // Exact first; an empty key means absent. Never break ties by ZIP order.
    [[nodiscard]] std::string media_member(const std::string& logical) const;
    [[nodiscard]] Bytes read(const std::string& path) const;
private:
    struct Entry {
        std::uint32_t crc, compressed, length, local;
        std::uint16_t method, flags;
    };
    Bytes bytes_;
    std::map<std::string, Entry> entries_;
    std::map<std::string, std::string> media_keys_;
    std::size_t directory_start_ = 0;
};
}
