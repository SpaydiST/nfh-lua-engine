#pragma once

#include "bnd.hpp"
#include <algorithm>
#include <optional>
#include <stdexcept>
#include <string_view>

namespace nfh::bnd {

enum class MediaRole { graphics, sound };
enum class MediaStatus { missing, ambiguous, invalid, wrong_role, opened };

struct MediaSource {
    std::filesystem::path path;
    MediaStatus status = MediaStatus::missing;
    std::string detail;
    std::optional<Archive> archive;
    const Archive* get() const noexcept { return archive ? &*archive : nullptr; }
};

namespace media_detail {
// Compare physical Windows filenames only. Never normalize a logical BND key.
template<class String>
bool same_ascii(const String& name, std::string_view lower) {
    if (name.size()!=lower.size()) return false;
    for (std::size_t i=0;i<name.size();++i) {
        auto c=name[i];
        if (c>='A' && c<='Z') c+='a'-'A';
        if (c!=lower[i]) return false;
    }
    return true;
}

inline bool has_kind(const Archive& archive, MediaRole role) {
    const std::string_view ext=role==MediaRole::graphics?".tga":".wav";
    const auto names=archive.names();
    return std::any_of(names.begin(),names.end(),[&](std::string_view name){
        return name.size()>ext.size() && same_ascii(name.substr(name.size()-ext.size()),ext);
    });
}

// Only look at the supplied directory, data/, build/, and build/data/.
// Never search the working directory or a second installation implicitly.
inline MediaSource locate(MediaRole role, const std::filesystem::path& root) {
    namespace fs=std::filesystem;
    const auto filename=role==MediaRole::graphics?"gfxdata.bnd":"sfxdata.bnd";
    std::vector<fs::path> standard, high;
    const auto scan=[&](auto& self, const fs::path& dir, bool allowBuild, bool allowData)->void {
        for (const auto& entry:fs::directory_iterator(dir)) {
            const auto leaf=entry.path().filename().native();
            if (same_ascii(leaf,filename)) standard.push_back(entry.path());
            else if (role==MediaRole::sound && same_ascii(leaf,"sfxdatahigh.bnd"))
                high.push_back(entry.path());
            else if (allowBuild && same_ascii(leaf,"build") && fs::is_directory(entry.symlink_status()))
                self(self,entry.path(),false,true);
            else if (allowData && same_ascii(leaf,"data") && fs::is_directory(entry.symlink_status()))
                self(self,entry.path(),false,false);
        }
    };
    if (fs::exists(root)) scan(scan,root,true,true);
    // Fan mods may ship a stub or an outdated standard pack beside the complete high
    // one: the pack with more files is the one the mod was made with. Equal packs (the
    // original game) and a damaged one keep the standard.
    if (standard.size()==1 && high.size()==1 && standard[0].parent_path()==high[0].parent_path()) {
        try {
            if (Archive::open(high[0]).count()>Archive::open(standard[0]).count()) standard.clear();
        } catch (const std::runtime_error&) {
        }
    }
    const auto& matches=standard.empty()?high:standard;
    if (matches.empty())
        return {root/filename,MediaStatus::missing,std::string("missing ")+filename,{}};
    if (matches.size()>1)
        return {root,MediaStatus::ambiguous,std::string("multiple candidates for ")+filename+"; select one explicitly",{}};
    const auto& path=matches.front();
    if (!fs::is_regular_file(fs::symlink_status(path)))
        return {path,MediaStatus::invalid,"expected a regular media file",{}};
    return {path,MediaStatus::opened,{},{}};
}
} // namespace media_detail

// Explicit files are used as supplied, even if renamed or in unrelated directories.
// A bad explicit selection or bad primary archive is never masked by a fallback.
// 'opened' means the index has the required media kind. Compatibility is determined
// for each requested full path by the BND reader and TGA/PCM decoders.
inline MediaSource open_media(MediaRole role, const std::filesystem::path& root,
                              const std::filesystem::path& overrideFile={}) {
    namespace fs=std::filesystem;
    MediaSource result;
    result.path=overrideFile.empty()?root:overrideFile;
    try {
        if (overrideFile.empty()) {
            result=media_detail::locate(role,root);
            if (result.status!=MediaStatus::opened) return result;
        } else {
            if (!fs::exists(overrideFile))
                return {overrideFile,MediaStatus::missing,"selected media file not found",{}};
            if (!fs::is_regular_file(overrideFile))
                return {overrideFile,MediaStatus::invalid,"selected media is not a regular file",{}};
        }
        auto archive=Archive::open(result.path);
        if (!media_detail::has_kind(archive,role))
            return {result.path,MediaStatus::wrong_role,
                    role==MediaRole::graphics?"no TGA entries":"no WAV entries",{}};
        archive.index_media();
        result.archive.emplace(std::move(archive));
        result.status=MediaStatus::opened;
    } catch (const std::runtime_error& error) {
        result.status=MediaStatus::invalid;
        result.detail=error.what();
    }
    return result;
}

} // namespace nfh::bnd
