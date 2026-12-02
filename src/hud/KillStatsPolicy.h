#pragma once
#include <algorithm>
#include <cstdint>
namespace kharvox {
// Credit new native high-water progress even before the map name resolves.
// Unknown map identity never proves a fresh mission or invalidates a valid counter.
// Preserve the high-water guard across ambiguous reloads.
// Native totals are aggregate counts, not unique entity identities.
struct KillStats {
    bool valid{},baseline{},loaded{},dirty{},deathBaseline{},awaitingRollback{},hasObservation{};
    int mission{-1};
    std::uintptr_t identity{};
    std::uint64_t generation{},current{},highWater{},rollbackFrom{},observedDeaths{},session{},campaign{},lifetime{},streak{},streakStarted{},lastKill{},lastPoll{},lastSave{};
};
// Shared value for the live HUD and end-of-level snapshot.
inline std::uint64_t levelHudKillValue(const KillStats& s,bool ranked,std::uint64_t baseline){
    return ranked?(s.session>=baseline?s.session-baseline:0):(s.awaitingRollback?s.rollbackFrom:s.current);
}
inline void clearKillStreak(KillStats& s){s.streak=s.streakStarted=s.lastKill=0;}
inline void invalidateKillStats(KillStats& s){s.valid=s.baseline=false;clearKillStreak(s);}
inline void observeKillDeaths(KillStats& s,std::uint64_t deaths){
    if(s.deathBaseline&&deaths>s.observedDeaths&&s.hasObservation){
        if(!s.awaitingRollback)s.rollbackFrom=s.current;
        s.awaitingRollback=s.rollbackFrom>0;
        clearKillStreak(s);
    }
    s.observedDeaths=deaths;s.deathBaseline=true;
}
inline void observeKillStats(KillStats& s,std::uintptr_t identity,std::uint64_t generation,
    int mission,std::uint64_t total,std::uint64_t now){
    if(!identity||total>1000000000ULL){invalidateKillStats(s);return;}
    const bool newMission=mission>=0&&s.mission>=0&&s.mission!=mission;
    if(!s.hasObservation||newMission){
        s.highWater=total;s.awaitingRollback=false;s.rollbackFrom=0;
        clearKillStreak(s);
    }else{
        const bool continuous=s.baseline&&s.identity==identity&&s.generation==generation;
        // A generation change alone is not proof of a new mission.
        // A same-mission reload with a monotonic native counter is ambiguous.
        if(s.generation!=generation&&!s.awaitingRollback&&s.current>0&&total>=s.current){
            s.awaitingRollback=true;s.rollbackFrom=s.current;
        }
        if(s.awaitingRollback&&total<s.rollbackFrom)s.awaitingRollback=false;
        if(!continuous||total<s.current||s.awaitingRollback)clearKillStreak(s);
        if(!s.awaitingRollback){
            if(!continuous)s.highWater=std::max(s.highWater,total); // no credit for unseen interval
            else if(total>s.highWater){
                const auto delta=total-s.highWater;
                s.highWater=total;
                s.session+=delta;s.campaign+=delta;s.lifetime+=delta;s.dirty=true;
                if(!s.streak||now<s.lastKill||now-s.lastKill>=1000){s.streak=0;s.streakStarted=now;}
                s.streak+=delta;s.lastKill=now;
            }
        }
    }
    // A temporarily missing name must not discard the last known mission.
    // First resolution labels the existing baseline; it does not reset credit.
    if(mission>=0)s.mission=mission;
    s.current=total;s.identity=identity;s.generation=generation;s.valid=s.baseline=s.hasObservation=true;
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
