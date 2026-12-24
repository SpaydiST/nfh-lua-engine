#pragma once
#include <cstdint>
#include <filesystem>
#include <map>
#include <memory>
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
    // The archive's bytes, in memory or mapped from its file.
    struct View {
        std::shared_ptr<const void> owner;
        const std::uint8_t* at = nullptr;
        std::size_t length = 0;
        [[nodiscard]] std::size_t size() const noexcept { return length; }
        [[nodiscard]] const std::uint8_t* data() const noexcept { return at; }
        std::uint8_t operator[](std::size_t i) const noexcept { return at[i]; }
        [[nodiscard]] const std::uint8_t* begin() const noexcept { return at; }
    };
    explicit Archive(View view);
    struct Entry {
        std::uint32_t crc, compressed, length, local;
        std::uint16_t method, flags;
    };
    View bytes_;
    std::map<std::string, Entry> entries_;
    std::map<std::string, std::string> media_keys_;
    std::size_t directory_start_ = 0;
};
}
