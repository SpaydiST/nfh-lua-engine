#pragma once
#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_peep/container_flow.hpp"
#include <algorithm>
#include <limits>

namespace nfh::rebuild {
struct ArkLedger {
    nfh84::peep::ark::Contents stock{};
    std::array<std::int32_t,3> woody{};
    static constexpr std::array<std::string_view,3> keys{"egg","fartbag","superglue"};

    static std::optional<ArkLedger> bind(const nfh84::assets::Object& authored) {
        if(authored.kind!=nfh84::assets::DefKind::object ||
           std::count(authored.flags.begin(),authored.flags.end(),"container")!=1 ||
           authored.defaultActions!=std::vector<std::string>{"open"})return std::nullopt;
        ArkLedger out;
        std::array<bool,3> seen{};
        for(const auto& [key,count]:authored.contents) {
            const auto idx=slot(key);
            if(!idx || seen[*idx] || count<0)return std::nullopt;
            seen[*idx]=true;
            out.stock.amounts[*idx]=count;
        }
        if(!std::all_of(seen.begin(),seen.end(),[](bool x){return x;}))return std::nullopt;
        return out;
    }
    std::int32_t held(std::string_view item) const noexcept {
        const auto i=slot(item);
        return i?woody[*i]:0;
    }

    // Take completion is the only credit path. Validate the entire ordered
    // debit/credit pair set against a snapshot, then commit all or nothing.
    bool applyTake(const nfh84::peep::ark::Result& result) noexcept {
        namespace a=nfh84::peep::ark;
        if(result.phase!=a::Phase::finalizing || result.count>result.events.size())return false;
        auto next=*this;
        std::size_t n=0;
        for(std::size_t i=0;i<keys.size();++i)if(stock.amounts[i]>0) {
            if(result.status!=a::Status::emitted || n+2>result.count ||
               next.woody[i]==std::numeric_limits<std::int32_t>::max())return false;
            const auto& credit=result.events[n++];
            const auto& debit=result.events[n++];
            if(credit.kind!=a::Kind::inventoryDelta || debit.kind!=a::Kind::inventoryDelta ||
               credit.target!="woody" || debit.target!="anc/ark" || credit.actionOrItem!=keys[i] ||
               debit.actionOrItem!=keys[i] || credit.amount!=1 || debit.amount!=-1)return false;
            ++next.woody[i];--next.stock.amounts[i];
        }
        if(n!=result.count || (n==0 && result.status!=a::Status::advanced))return false;
        *this=next;
        return true;
    }
    bool spend(std::string_view item) noexcept {
        const auto i=slot(item);
        if(!i || woody[*i]<=0)return false;
        --woody[*i];
        return true;
    }
private:
    static std::optional<std::size_t> slot(std::string_view key) noexcept {
        for(std::size_t i=0;i<keys.size();++i)if(keys[i]==key)return i;
        return std::nullopt;
    }
};
}
