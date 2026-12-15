#pragma once

#include "script_queue.hpp"
#include <string_view>

namespace nfh::b84::rebuild {

// Owned by one WalkStep. The world outlives its jobs and destroys them
// before destroying ScriptQueue. A noisy retarget releases the old step.
class WalkRoomNoise {
public:
    explicit WalkRoomNoise(ScriptQueue* queue) noexcept : queue_(queue) {}
    WalkRoomNoise(const WalkRoomNoise&) = delete;
    WalkRoomNoise& operator=(const WalkRoomNoise&) = delete;
    ~WalkRoomNoise() { clear(); }

    void publish(std::string_view room, std::int32_t level) {
        if(!queue_ || room_ || level<=0 || room.empty())return;
        Name key{std::u16string(room.begin(),room.end())};
        // 47cf36 -> 4729c0: the room name, not Woody or the sound sample.
        queue_->insert_sorted({key,level,0x100u});
        room_=std::move(key);
    }
    void clear() noexcept {
        // 47cae5 -> 472120: remove the FIRST record of that name.
        if(room_)queue_->remove_first_by_name(std::move(room_));
        room_.reset();
    }
private:
    ScriptQueue* queue_;
    Name room_;
};

} // namespace nfh::b84::rebuild
