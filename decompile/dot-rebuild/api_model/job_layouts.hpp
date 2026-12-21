#pragma once
// Build 84: fixed-width layout hypotheses, NOT live process pointers or an ABI.
// Addresses are static virtual addresses in the unmodified Build 84 listing.
#include <cstddef>
#include <cstdint>

namespace nfh84::jobs {
using u8 = std::uint8_t;
using u32 = std::uint32_t;
using i32 = std::int32_t;
using Ref = u32; // opaque x86 ID; 0 = null

// ScriptActors.h:339-346, ObjectWaiting.h:163-171.
struct Header {
    u32 vtable;
    u8 interruptible, reserved[3];
    u32 priority;
};
static_assert(sizeof(Header)==12 && offsetof(Header,interruptible)==4 &&
              offsetof(Header,priority)==8);

// 0x4737a0, 0x473cf0, 0x473a60, 0x473d90.
struct Enter { Header job; Ref target, alternative; u32 refs; };
struct Leave { Header job; Ref target; u32 refs; };
static_assert(sizeof(Enter)==0x18 && offsetof(Enter,alternative)==0x10);
static_assert(sizeof(Leave)==0x14 && offsetof(Leave,target)==0x0c);

// 0x476620/0x476660 and 0x477d50/0x477ed0.
struct List { u32 unknown; Ref sentinel; u32 size; };
struct Sequence { Header job; List children; u32 refs; };
struct Use {
    Header job;
    List entries;
    Ref auxA, auxB;
    i32 startOffset;
    u8 started, wantProgress, reserved[2];
    u32 refs;
};
// 0x476b20: two link fields and a copy of the four-reference entry.
struct UseNode { Ref next, previous, target, action, savedActorAnim, savedObjectAnim; };
static_assert(sizeof(Sequence)==0x1c && offsetof(Sequence,children)+offsetof(List,size)==0x14);
static_assert(sizeof(Use)==0x2c && offsetof(Use,entries)+offsetof(List,sentinel)==0x10 &&
              offsetof(Use,auxA)==0x18 && offsetof(Use,startOffset)==0x20 &&
              offsetof(Use,started)==0x24 && offsetof(Use,wantProgress)==0x25 &&
              offsetof(Use,refs)==0x28);
static_assert(sizeof(UseNode)==0x18 && offsetof(UseNode,target)==8 &&
              offsetof(UseNode,action)==0x0c && offsetof(UseNode,savedObjectAnim)==0x14);

// 0x475540, 0x4755e0, 0x475680, 0x475710.
struct Move {
    Header job;
    i32 x, y;
    u8 roomOnly, routePrepared, state16, reserved;
    Ref room;
    List route;
    u32 refs;
};
static_assert(sizeof(Move)==0x2c && offsetof(Move,roomOnly)==0x14 &&
              offsetof(Move,room)==0x18 && offsetof(Move,route)==0x1c);

// 0x47f240, 0x47f2f0, 0x47f4b0.
struct ProgressBar { Header job; i32 duration, elapsed; Ref target; u32 refs; };
static_assert(sizeof(ProgressBar)==0x1c && offsetof(ProgressBar,duration)==0xc &&
              offsetof(ProgressBar,elapsed)==0x10 && offsetof(ProgressBar,target)==0x14);

// Pure branch models. No calls into the engine; inputs represent resolved data.
// 0x473830: an alternative is eligible only if supplied and the primary is
// absent or out of the world. The caller handles the already-occupied case.
constexpr Ref enterTarget(const Enter& e, bool primaryFound, u32 primaryFlags) {
    return e.alternative && (!primaryFound || !(primaryFlags & 0x20u)) ? e.alternative : e.target;
}

// 0x4772f0: candidate delay is a max, never a sum, using signed x86 subtraction.
// Caller starts at zero and passes one duration per successfully resolved action.
constexpr i32 extendDelay(i32 nonnegativeBest, i32 duration, i32 offset) {
    const auto bits = u32(duration) - u32(offset);
    return (bits & 0x80000000u) || bits <= u32(nonnegativeBest) ? nonnegativeBest : i32(bits);
}

enum class Child { none, timedWait, progressBar };
// 0x4772f0 first pass, before setting started. target is the resolved reference,
// not necessarily the original object's name. Other side effects omitted.
constexpr Child firstUseChild(const Use& use, i32 delay, Ref target) {
    if (use.started || delay == 0) return Child::none;
    return use.wantProgress && target ? Child::progressBar : Child::timedWait;
}

// 0x47ae70: plan only. The callback still follows if neither action is present.
enum class RepairAction { none, repair, clean };
struct RepairPlan {
    bool approach;
    RepairAction action;
    bool appendCallback;
};
constexpr RepairPlan repairPlan(bool atObject, bool canRepair, bool canClean) {
    return {!atObject, canRepair ? RepairAction::repair :
        (canClean ? RepairAction::clean : RepairAction::none), true};
}

// 0x47ad20 checks this field on a *resolved* trick; missing lookup asserts.
constexpr bool trickExecuted(i32 field18) { return field18 > 0; }
} // namespace nfh84::jobs
