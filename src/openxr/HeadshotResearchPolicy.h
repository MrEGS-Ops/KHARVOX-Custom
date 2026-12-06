#pragma once
#include <cstdint>
namespace kharvox::headshotResearch {
// Historical Dec 2 leads failed the Dec 3 full-action controls.
inline constexpr unsigned priorOffsets[]{15528u,15532u};
inline constexpr unsigned rejectedFullActionOffsets[]{15528u,15532u,4936u,4940u,5992u,5996u,6408u,6412u};
inline constexpr unsigned eventSettleMs=1000;
inline constexpr unsigned samplePeriodMs=75;
inline constexpr unsigned baseSteps=7,maxSteps=8,focusedSteps=5;
inline constexpr unsigned confirmedLeads[]{4936u,4940u}; // correlated, not validated
inline constexpr bool focusedLead(unsigned offset) noexcept {return offset==4936u||offset==4940u;}
inline constexpr int expectedKills(unsigned step,bool focused=false) noexcept {return step==1||step==4?0:focused&&step==3?2:1;}
inline constexpr int expectedHeadshots(unsigned step) noexcept {return step==2||step==3||step==6||step==7?1:0;}
inline constexpr bool matches(std::int32_t before,std::int32_t after,unsigned step) noexcept {
    return before>=0&&after>=0&&before<=100000000&&after<=100000000
        &&std::int64_t(after)-before==expectedHeadshots(step);
}
inline constexpr bool extraTrial(unsigned remaining,unsigned recordedMask) noexcept {
    return remaining>1&&(recordedMask&0x7fu)==0x7fu;
}
inline constexpr bool eventWindowMatches(std::int32_t actionBefore,std::int32_t eventBefore,
    std::int32_t settledAfter,unsigned step,bool eventCaptured) noexcept {
    return expectedKills(step)==0?matches(actionBefore,settledAfter,step):
        eventCaptured&&matches(eventBefore,settledAfter,step);
}
inline constexpr bool eventSettled(bool captured,std::uint64_t at,std::uint64_t now) noexcept {
    return captured&&now>=at&&now-at>=eventSettleMs;
}
}
