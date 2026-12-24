#pragma once
#include "../rebuild_loader/level_config.hpp"
#include <cstddef>
#include <map>
#include <utility>

namespace nfh::rebuild {
class LiveDoors {
public:
    static std::optional<LiveDoors> load(const nfh84::config::Layout& layout) {
        LiveDoors doors;
        for(const auto& room:layout.rooms)for(const auto& p:room.placements) {
            if(p.kind!=nfh84::config::Placement::Kind::door)continue;
            const auto initial=nfh84::config::initializeRoomPlacement(p);
            if(!doors.entries_.emplace(p.name,Entry{room.name,initial.visible,doors.entries_.size(),std::nullopt}).second)
                return std::nullopt;
        }
        return doors;
    }
    bool active(std::string_view door,std::string_view room) const noexcept {
        const auto i=entries_.find(door);
        return i!=entries_.end() && i->second.room==room && i->second.active;
    }
    std::optional<std::uint32_t> flags(std::string_view door,std::string_view room) const noexcept {
        const auto i=entries_.find(door);
        if(i==entries_.end() || i->second.room!=room)return std::nullopt;
        return (i->second.active?0x20u:0u)|(i->second.owner?0x08u:0u);
    }
    // A door put into the house or taken out of it during play.
    void setActive(std::string_view door,std::string_view room,bool active) {
        const auto i=entries_.find(door);
        if(i==entries_.end())return;
        i->second.active=active;
        if(active)i->second.room=room;
    }
    bool busy(std::string_view door) const noexcept {
        const auto i=entries_.find(door);
        return i!=entries_.end() && i->second.owner.has_value();
    }
    bool reserve(std::string_view a,std::string_view b,std::uint32_t actor) noexcept {
        auto x=entries_.find(a), y=entries_.find(b);
        // Explicit conservative concurrency rule: both endpoints must be
        // free. Native transition tests departure only; routing itself tests
        // both active bits. These are deliberately separate choices here.
        if(x==entries_.end() || y==entries_.end() || x==y || x->second.owner || y->second.owner)
            return false;
        x->second.owner=Owner{actor,y->second.index};
        y->second.owner=Owner{actor,x->second.index};
        return true;
    }
    bool release(std::string_view a,std::string_view b,std::uint32_t actor) noexcept {
        auto x=entries_.find(a), y=entries_.find(b);
        if(x==entries_.end() || y==entries_.end() || x==y || !x->second.owner || !y->second.owner ||
           x->second.owner->actor!=actor || y->second.owner->actor!=actor ||
           x->second.owner->peer!=y->second.index || y->second.owner->peer!=x->second.index)
            return false;
        x->second.owner.reset();y->second.owner.reset();
        return true;
    }
private:
    // An actor ID alone does not identify a lease. Pair by immutable local
    // indices so release is allocation-free and copies never borrow pointers.
    struct Owner { std::uint32_t actor; std::size_t peer; };
    struct Entry { std::string room; bool active; std::size_t index; std::optional<Owner> owner; };
    std::map<std::string,Entry,std::less<>> entries_;
};
}
