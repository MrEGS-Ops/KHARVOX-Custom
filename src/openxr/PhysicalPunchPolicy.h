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
inline constexpr int punchRingMinRadius=100,punchRingMaxRadius=250;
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
// One target sequence, either physical hand. Trigger owns the entire stroke.
struct PunchCalibrationDraft {
    int sample{},radius{punchRingMaxRadius},activeHand{-1};
    bool tracked{};
    PunchVec start{};
    float peak{};
    std::array<PunchDirectionSample,punchTargetCount> samples{};
    std::array<int,punchTargetCount> hands{};
    std::array<float,punchTargetCount> speeds{};
};
inline void punchCalibrationCancelStroke(PunchCalibrationDraft& d){
    d.activeHand=-1;d.start={};d.peak=0.f;
}
inline bool punchCalibrationBegin(PunchCalibrationDraft& d,int hand,PunchVec pos,bool tracked){
    if(!tracked||!punchFinite(pos)||d.activeHand>=0||hand<0||hand>1||d.sample>=punchTargetCount)return false;
    d.activeHand=hand;d.start=pos;d.peak=0.f;return true;
}
inline bool punchCalibrationObserve(PunchCalibrationDraft& d,float speed,bool tracked){
    if(d.activeHand<0)return false;
    if(!tracked||!std::isfinite(speed)){punchCalibrationCancelStroke(d);return false;}
    if(speed>d.peak&&speed<20.f)d.peak=speed;
    return true;
}
inline bool punchCalibrationRelease(PunchCalibrationDraft& d,int hand,PunchVec pos,bool tracked){
    if(hand!=d.activeHand||hand<0)return false;
    const auto delta=punchSub(pos,d.start);
    const PunchDirectionSample q{punchUnit(pos),punchUnit(delta)};
    const float peak=d.peak;
    punchCalibrationCancelStroke(d);
    if(!tracked||d.sample>=punchTargetCount||!punchFinite(pos)||punchLength(delta)<.035f||!punchSampleValid(q))return false;
    d.samples[d.sample]=q;d.hands[d.sample]=hand;d.speeds[d.sample]=peak;++d.sample;return true;
}
inline void punchCalibrationUndo(PunchCalibrationDraft& d){
    punchCalibrationCancelStroke(d);
    if(d.sample<=0)return;
    --d.sample;d.samples[d.sample]={};d.hands[d.sample]=0;d.speeds[d.sample]=0.f;
}
inline PunchDirectionSample mirrorPunchSample(PunchDirectionSample q){
    q.position.x=-q.position.x;q.direction.x=-q.direction.x;return q;
}
inline constexpr std::array<int,punchTargetCount> punchMirrorTargets{{0,1,4,3,2,5,12,11,10,9,8,7,6}};
inline std::array<PunchDirectionProfile,2> punchCalibrationProfiles(const PunchCalibrationDraft& d){
    std::array<PunchDirectionProfile,2> profiles{};
    if(d.sample!=punchTargetCount)return profiles;
    for(int hand=0;hand<2;++hand){
        for(int i=0;i<punchTargetCount;++i){
            const int opposite=punchMirrorTargets[i];
            profiles[hand].samples[i]=d.hands[i]==hand?d.samples[i]:
                d.hands[opposite]!=hand?mirrorPunchSample(d.samples[opposite]):d.samples[i];
        }
        profiles[hand].calibrated=true;
        if(!punchProfileValid(profiles[hand]))return {};
    }
    return profiles;
}
inline float punchCalibrationSpeed(const PunchCalibrationDraft& d,float fallback){
    std::array<float,punchTargetCount> speeds{};
    int n=0;
    for(int i=0;i<d.sample&&i<punchTargetCount;++i)
        if(std::isfinite(d.speeds[i])&&d.speeds[i]>.1f)speeds[n++]=d.speeds[i];
    if(n==0)return fallback;
    std::sort(speeds.begin(),speeds.begin()+n);
    return std::clamp(speeds[(n-1)/4]*.8f,.5f,5.f);
}
inline int punchCalibrationButton(float x,float y){
    if(y<649.f||y>=704.f||x<20.f||x>=940.f)return -1;
    return std::min(4,int((x-20.f)/184.f));
}
}
