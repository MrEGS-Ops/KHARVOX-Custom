#pragma once
#include <algorithm>
#include <cstdint>
namespace kharvox {
// Counts observed positive deltas, never credits a loaded baseline.
// Native level total is displayed separately; re-kills are new observed
// events for session/campaign/lifetime, not extra level-record points.
struct KillStats {
    bool valid{},baseline{},loaded{},dirty{};
    std::uintptr_t identity{};
    std::uint64_t generation{},current{},session{},campaign{},lifetime{},streak{},streakStarted{},lastKill{},lastPoll{},lastSave{};
};
inline void clearKillStreak(KillStats& s){s.streak=s.streakStarted=s.lastKill=0;}
inline void invalidateKillStats(KillStats& s){s.valid=s.baseline=false;clearKillStreak(s);}
inline void observeKillStats(KillStats& s,std::uintptr_t identity,std::uint64_t generation,
    std::uint64_t total,std::uint64_t now){
    if(!identity||total>1000000000ULL){invalidateKillStats(s);return;}
    const bool continuous=s.baseline&&s.identity==identity&&s.generation==generation&&total>=s.current;
    if(!continuous)clearKillStreak(s);
    else if(total>s.current){
        const auto delta=total-s.current;
        s.session+=delta;s.campaign+=delta;s.lifetime+=delta;s.dirty=true;
        if(!s.streak||now<s.lastKill||now-s.lastKill>=1000){s.streak=0;s.streakStarted=now;}
        s.streak+=delta;s.lastKill=now;
    }
    s.current=total;s.identity=identity;s.generation=generation;s.valid=s.baseline=true;
}
inline float killStreakOpacity(const KillStats& s,std::uint64_t now){
    if(!s.streak||now<s.lastKill||now<s.streakStarted||now-s.lastKill>=1650)return 0.f;
    const auto age=now-s.lastKill;
    const float fadeIn=std::min(1.f,float(now-s.streakStarted)/100.f);
    return fadeIn*(age<=1000?1.f:1.f-float(age-1000)/650.f);
}
inline int killStreakLift(const KillStats& s,std::uint64_t now){
    if(!s.streak||now<s.lastKill)return 0;
    const auto age=now-s.lastKill;
    return age<=1000?0:int(std::min<std::uint64_t>(650,age-1000)*12/650);
}
}
