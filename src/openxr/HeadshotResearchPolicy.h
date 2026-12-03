#pragma once
#include <cstdint>
namespace kharvox::headshotResearch {
inline constexpr unsigned priorOffsets[]{15528u,15532u};
inline constexpr unsigned baseSteps=7,maxSteps=8;
inline constexpr int expectedKills(unsigned step) noexcept {return step==1||step==4?0:1;}
inline constexpr int expectedHeadshots(unsigned step) noexcept {return step==2||step==3||step==6||step==7?1:0;}
inline constexpr bool matches(std::int32_t before,std::int32_t after,unsigned step) noexcept {
    return before>=0&&after>=0&&before<=100000000&&after<=100000000
        &&std::int64_t(after)-before==expectedHeadshots(step);
}
inline constexpr bool extraTrial(unsigned remaining,unsigned recordedMask) noexcept {
    return remaining!=1||(recordedMask&0x7fu)!=0x7fu;
}
}
