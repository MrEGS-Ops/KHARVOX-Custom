#pragma once
#include <cstdint>
#include <algorithm>
#include <cstdio>
#include <string>

namespace kharvox {
struct CampaignRunTime {
    std::uint64_t elapsedMs{};
    std::uint64_t lastSampleMs{};
    bool activeLastSample{};
};
inline constexpr void advanceCampaignRunTime(
    CampaignRunTime& timer,bool active,std::uint64_t nowMs) noexcept {
    if(timer.activeLastSample&&active&&timer.lastSampleMs
        &&nowMs>timer.lastSampleMs){
        // Prevent a blocked rendering frame or a suspended headset from
        // silently adding seconds of non-playable time.
        const auto delta=nowMs-timer.lastSampleMs;
        timer.elapsedMs+=delta<250ULL?delta:250ULL;
    }
    timer.lastSampleMs=nowMs;
    timer.activeLastSample=active;
}
inline constexpr void resetCampaignRunTime(CampaignRunTime& timer) noexcept {
    timer.elapsedMs=0;
    timer.lastSampleMs=0;
    timer.activeLastSample=false;
}
inline constexpr bool campaignStatsCanDraw(bool gameplay,bool menuClosed,
    bool onboarding,bool disconnected) noexcept {
    return gameplay&&menuClosed&&!onboarding&&!disconnected;
}
inline constexpr bool campaignStatsDrawItem(bool enabled,bool canDraw) noexcept {
    return enabled&&canDraw;
}
inline std::string campaignRunTimeText(std::uint64_t milliseconds){
    const auto seconds=milliseconds/1000ULL;
    const auto hours=seconds/3600ULL;
    const auto minutes=(seconds/60ULL)%60ULL;
    const auto secs=seconds%60ULL;
    char result[64]{};
    std::snprintf(result,sizeof(result),"%02llu:%02llu:%02llu",
        static_cast<unsigned long long>(hours),
        static_cast<unsigned long long>(minutes),
        static_cast<unsigned long long>(secs));
    return result;
}
// Gameplay counters use compact duration strings; record files and summary
// formatting retain their existing format.
inline std::string compactStatsTime(std::uint64_t milliseconds){
    const auto seconds=milliseconds/1000ULL;
    char result[64]{};
    if(seconds>=3600ULL)std::snprintf(result,sizeof(result),"%llu:%02llu:%02llu",
        static_cast<unsigned long long>(seconds/3600ULL),
        static_cast<unsigned long long>((seconds/60ULL)%60ULL),
        static_cast<unsigned long long>(seconds%60ULL));
    else std::snprintf(result,sizeof(result),"%llu:%02llu",
        static_cast<unsigned long long>(seconds/60ULL),
        static_cast<unsigned long long>(seconds%60ULL));
    return result;
}
inline constexpr int statsCompactHeight=40;
inline constexpr int statsCompactMinWidth=112;
inline constexpr int statsCompactMaxWidth=306;
inline constexpr int statsCompactReferenceWidth=226;
inline constexpr int statsCompactDesiredWidth(int measured) noexcept {
    return std::clamp(measured-6,statsCompactMinWidth,statsCompactMaxWidth);
}
// Preserve left/centre/right anchoring as the shared panel width changes.
inline constexpr int statsCompactAnchoredX(int legacyX,int width) noexcept {
    return std::clamp(legacyX,0,960-statsCompactReferenceWidth)
        *(960-width)/(960-statsCompactReferenceWidth);
}
inline constexpr int statsCompactStoredX(int renderedX,int width) noexcept {
    const int travel=960-width;
    return travel>0?(std::clamp(renderedX,0,travel)*(960-statsCompactReferenceWidth)+travel/2)/travel:0;
}
inline constexpr const char* statsCompactLabel(int i) noexcept {
    switch(i){case 0:case 2:case 9:return "CMP";
        case 1:case 3:case 8:return "RUN";
        case 4:return "TIME";case 5:case 11:return "BEST";
        case 6:return "DEATHS";case 7:return "KILLS";case 10:return "LIFE";
        default:return "";}
}
inline constexpr float statsKillFlash(std::uint64_t lastKill,std::uint64_t now) noexcept {
    return lastKill&&now>=lastKill&&now-lastKill<350?1.f-float(now-lastKill)/350.f:0.f;
}
inline constexpr int campaignStatsPanelWidth(int item) noexcept {
    // All four compact readouts use the same width, allowing clean
    // left-edge alignment of Campaign/Session Deaths and both timers.
    (void)item;
    return 226;
}
} // namespace kharvox
