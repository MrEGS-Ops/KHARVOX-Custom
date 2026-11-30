#pragma once
#include <cmath>
#include <array>
#include <algorithm>
namespace kharvox {
struct PhysicalPunchMotion {float speed{};bool valid{};};
inline PhysicalPunchMotion classifyPhysicalPunch(float x,float y,float z,float threshold){
    if(!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(z)||!std::isfinite(threshold)||threshold<=0.f)return {};
    const float speed=std::hypot(std::hypot(x,y),z);
    return std::isfinite(speed)?PhysicalPunchMotion{speed,true}:PhysicalPunchMotion{};
}
struct PunchVec {float x{},y{},z{};};
inline float punchDot(PunchVec a,PunchVec b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float punchLength(PunchVec p){return std::hypot(std::hypot(p.x,p.y),p.z);}
inline bool punchFinite(PunchVec p){return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);}
inline constexpr float physicalPunchChestOffsetMeters=.30f;
inline constexpr float physicalPunchConeCos=.70710678f; // 45-degree half-angle
// All inputs use raw tracking space. Chest is below the head along gravity,
// while the cone follows the full HMD forward vector, including pitch.
// Both hand position and thrust may lie anywhere within the cone; no
// controller aim/wrist alignment is required. Reject inward motion.
inline bool physicalPunchInsideHeadCone(PunchVec handRelativeToHead,PunchVec headForward,PunchVec velocity){
    if(!punchFinite(handRelativeToHead)||!punchFinite(headForward)||!punchFinite(velocity))return false;
    handRelativeToHead.y+=physicalPunchChestOffsetMeters;
    const float r=punchLength(handRelativeToHead),f=punchLength(headForward),v=punchLength(velocity);
    if(!std::isfinite(r)||!std::isfinite(f)||!std::isfinite(v)||r<.0001f||f<.0001f||v<.0001f)return false;
    constexpr float tolerance=1e-6f;
    const float cone=physicalPunchConeCos-tolerance;
    return punchDot(handRelativeToHead,headForward)/(r*f)>=cone
        &&punchDot(velocity,headForward)/(v*f)>=cone
        &&punchDot(handRelativeToHead,velocity)>0.f;
}

inline PunchVec punchSub(PunchVec a,PunchVec b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
inline PunchVec punchUnit(PunchVec v){
    const auto n=punchLength(v);
    return punchFinite(v)&&std::isfinite(n)&&n>.0001f?PunchVec{v.x/n,v.y/n,v.z/n}:PunchVec{};
}
inline constexpr int punchTargetCount=13;
struct PunchTarget {float x,y;};
inline constexpr std::array<PunchTarget,punchTargetCount> punchTargets{{
    {0,0},{0,-.5f},{.5f,0},{0,.5f},{-.5f,0},{0,-1},{.7071f,-.7071f},{1,0},
    {.7071f,.7071f},{0,1},{-.7071f,.7071f},{-1,0},{-.7071f,-.7071f}
}};
struct PunchDirectionSample {PunchVec position{},direction{};};
struct PunchDirectionProfile {
    bool calibrated{};
    std::array<PunchDirectionSample,punchTargetCount> samples{};
};
inline bool punchSampleValid(const PunchDirectionSample& q){
    const float p=punchLength(q.position),d=punchLength(q.direction);
    return punchFinite(q.position)&&punchFinite(q.direction)&&p>.98f&&p<1.02f
        &&d>.98f&&d<1.02f&&q.position.z<0.f&&q.direction.z<0.f
        &&punchDot(q.position,q.direction)>0.f;
}
inline bool punchProfileValid(const PunchDirectionProfile& p){
    if(!p.calibrated)return true;
    for(const auto& q:p.samples)if(!punchSampleValid(q))return false;
    return true;
}
inline bool calibratedPunchDirection(const PunchDirectionProfile& p,PunchVec position,PunchVec velocity){
    const auto r=punchUnit(position),v=punchUnit(velocity);
    if(!p.calibrated||r.z>=0.f||v.z>=0.f||punchDot(r,v)<=0.f)return false;
    for(const auto& q:p.samples)if(punchDot(r,q.position)>=.8660254f&&punchDot(v,q.direction)>=.8660254f)return true;
    return false;
}
struct PunchCalibrationDraft {
    int sample{},radius{210};
    bool ready{},tracked{};
    PunchVec start{},previous{},peakPosition{};
    float peak{},path{};
    std::array<PunchDirectionProfile,2> profiles{};
    std::array<float,2*punchTargetCount> speeds{};
};
inline void punchCalibrationObserve(PunchCalibrationDraft& d,PunchVec pos,float speed,bool tracked){
    if(!tracked||!punchFinite(pos)||!std::isfinite(speed)){d.ready=false;d.tracked=false;return;}
    d.tracked=true;
    if(!d.ready)return;
    d.path+=punchLength(punchSub(pos,d.previous));d.previous=pos;
    if(speed>d.peak&&speed<20.f){d.peak=speed;d.peakPosition=pos;}
}
inline bool punchCalibrationConfirm(PunchCalibrationDraft& d,PunchVec pos){
    if(!d.tracked||d.sample>=2*punchTargetCount)return false;
    if(!d.ready){d.start=d.previous=d.peakPosition=pos;d.peak=d.path=0;d.ready=true;return true;}
    const auto delta=punchSub(pos,d.start);
    const PunchDirectionSample q{punchUnit(pos),punchUnit(delta)};
    if(punchLength(delta)<.035f||!punchSampleValid(q))return false;
    const int hand=d.sample/punchTargetCount,index=d.sample%punchTargetCount;
    d.profiles[hand].samples[index]=q;
    d.speeds[d.sample]=d.peak;d.ready=false;
    ++d.sample;
    if(d.sample%punchTargetCount==0)d.profiles[hand].calibrated=true;
    return true;
}
inline void punchCalibrationUndo(PunchCalibrationDraft& d){
    d.ready=false;
    if(d.sample<=0)return;
    --d.sample;const int hand=d.sample/punchTargetCount,index=d.sample%punchTargetCount;
    d.profiles[hand].calibrated=false;d.profiles[hand].samples[index]={};d.speeds[d.sample]=0;
}
inline float punchCalibrationSpeed(const PunchCalibrationDraft& d,float fallback){
    auto speeds=d.speeds;std::sort(speeds.begin(),speeds.end());
    const float q=speeds[speeds.size()/4];
    return q>.1f?std::clamp(q*.8f,.5f,5.f):fallback;
}
inline int punchCalibrationButton(float x,float y){
    if(y<649.f||y>=704.f||x<20.f||x>=940.f)return -1;
    return std::min(4,int((x-20.f)/184.f));
}
}
