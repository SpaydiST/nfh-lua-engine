#pragma once

#include "episode_settings.hpp"
#include "../rebuild_assetmap/asset_map.hpp"
#include <atomic>
#include <charconv>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace nfh::rebuild::ui {
class SettingsFile {
    static bool regularOrMissing(const std::filesystem::path& file) {
        namespace fs=std::filesystem;
        std::error_code ec;
        const auto status=fs::symlink_status(file,ec);
        if(ec==std::errc::no_such_file_or_directory || (!ec && !fs::exists(status)))return false;
        if(ec || !fs::is_regular_file(status))
            throw std::runtime_error("Rebuilt settings path is not a regular file");
        return true;
    }
    static Preferences decode(std::string_view xml) {
        const auto rows=nfh84::assets::parseAttributeXml(xml);
        // Files written before the trick camera existed have six values.
        const bool camera=!rows.empty() && rows[0].attrs.count("trick_camera")!=0;
        if(rows.size()!=1 || rows[0].tag!="rebuilt_options_v1" || !rows[0].children.empty() ||
           rows[0].attrs.size()!=(camera?7u:6u))throw std::runtime_error("Invalid rebuilt settings");
        const auto value=[&](const char* key,int maximum){
            const auto v=rows[0].attrs.find(key);
            if(v==rows[0].attrs.end())throw std::runtime_error("Missing rebuilt setting");
            const auto& text=v->second;
            int n=0;
            const auto parsed=std::from_chars(text.data(),text.data()+text.size(),n);
            if(parsed.ec!=std::errc{} || parsed.ptr!=text.data()+text.size() || n<0 || n>maximum)
                throw std::runtime_error("Invalid rebuilt setting value");
            return n;
        };
        return {value("time_limit",1)!=0,value("colored_cursors",1)!=0,
                value("master_mute",1)!=0,value("music_mute",1)!=0,
                value("master_volume",100),value("music_volume",100),
                camera && value("trick_camera",1)!=0};
    }
public:
    static constexpr auto filename="gameoptions.rebuild.xml";
    static std::optional<Preferences> load(const std::filesystem::path& directory) {
        const auto file=directory/filename;
        if(!regularOrMissing(file))return {};
        std::ifstream input(file,std::ios::binary);
        std::string bytes(1025,'\0');
        input.read(bytes.data(),static_cast<std::streamsize>(bytes.size()));
        if(input.bad() || !input.eof() || input.gcount()<=0)
            throw std::runtime_error("Cannot read rebuilt settings (1 KiB maximum)");
        bytes.resize(static_cast<std::size_t>(input.gcount()));
        return decode(bytes);
    }
    static void save(const std::filesystem::path& directory,const Preferences& p) {
        namespace fs=std::filesystem;
        const auto dest=directory/filename;
        // Don't replace a damaged, unrecognized, or non-regular file.
        (void)load(directory);
        const auto attr=[](const char* key,int n){
            return std::string(" ")+key+"=\""+std::to_string(n)+"\"";
        };
        const auto xml=std::string("<rebuilt_options_v1")+attr("time_limit",p.timeLimit)+
            attr("colored_cursors",p.coloredCursors)+attr("master_mute",p.masterMute)+
            attr("music_mute",p.musicMute)+attr("master_volume",p.masterVolume)+
            attr("music_volume",p.musicVolume)+attr("trick_camera",p.trickCamera)+"/>\n";
        (void)decode(xml);
        static std::atomic<unsigned> counter{0};
        const auto nonce=std::chrono::steady_clock::now().time_since_epoch().count();
        for(unsigned i=0;i<16;++i){
            const auto staged=directory/(".nfh-settings-"+std::to_string(nonce)+"-"+
                                       std::to_string(counter.fetch_add(1,std::memory_order_relaxed)));
            std::error_code ec;
            if(!fs::create_directory(staged,ec)){
                if(ec && ec!=std::errc::file_exists)throw std::runtime_error("Cannot stage rebuilt settings");
                continue;
            }
            struct Stage {
                fs::path directory,file;
                ~Stage(){std::error_code ignored;fs::remove(file,ignored);fs::remove(directory,ignored);}
            } stage{staged,staged/filename};
            std::ofstream out(stage.file,std::ios::binary);
            out.write(xml.data(),static_cast<std::streamsize>(xml.size()));
            out.close();
            if(!out)throw std::runtime_error("Cannot write rebuilt settings");
            fs::rename(stage.file,dest,ec);
            if(ec)throw std::runtime_error("Cannot publish rebuilt settings");
            return;
        }
        throw std::runtime_error("Cannot reserve rebuilt settings staging directory");
    }
};
} // namespace nfh::rebuild::ui
