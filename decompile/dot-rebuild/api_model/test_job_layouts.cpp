#include "job_layouts.hpp"
#include <limits>
#include <array>
using namespace nfh84::jobs;
constexpr bool test() {
    Enter e{};
    e.target=10; e.alternative=11;
    if (enterTarget(e,true,0x24u)!=10 || enterTarget(e,true,4)!=11 ||
        enterTarget(e,false,0x20u)!=11) return false;
    e.alternative=0;
    if (enterTarget(e,false,0)!=10) return false;
    i32 delay=0;
    for (i32 n : std::array<i32,4>{3,12,17,14}) delay=extendDelay(delay,n,5);
    if (delay!=12 || extendDelay(0,4,5)!=0 || extendDelay(0,5,5)!=0 ||
        extendDelay(0,std::numeric_limits<i32>::max(),-1)!=0) return false;
    Use use{};
    if (firstUseChild(use,delay,14)!=Child::timedWait) return false;
    use.wantProgress=1;
    if (firstUseChild(use,delay,0)!=Child::timedWait ||
        firstUseChild(use,delay,14)!=Child::progressBar ||
        firstUseChild(use,0,14)!=Child::none) return false;
    use.started=1;
    if (firstUseChild(use,delay,14)!=Child::none) return false;
    for (int mask=0; mask<8; ++mask) {
        const auto plan=repairPlan(mask&1,mask&2,mask&4);
        if (plan.approach==bool(mask&1) || !plan.appendCallback) return false;
        if ((plan.action==RepairAction::repair)!=bool(mask&2)) return false;
        if ((plan.action==RepairAction::clean)!=((mask&6)==4)) return false;
        if ((plan.action==RepairAction::none)!=((mask&6)==0)) return false;
    }
    return !trickExecuted(-1) && !trickExecuted(0) && trickExecuted(1);
}
static_assert(test());
int main() { return test() ? 0 : 1; }
