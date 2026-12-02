#pragma once
#include <cmath>
#include <array>
#include <algorithm>
#include <cstdint>
#include <random>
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
inline constexpr std::array<int,punchTargetCount> punchMirrorTargets{{0,1,4,3,2,5,12,11,10,9,8,7,6}};
struct PunchCalibrationDraft {
    int sample{},radius{punchRingMaxRadius},activeHand{-1};
    std::array<PunchTarget,punchTargetCount> targets{punchTargets};
    std::array<int,punchTargetCount> order{{0,1,2,3,4,5,6,7,8,9,10,11,12}};
    bool tracked{},awaitTriggerRelease{};
    PunchVec start{},furthest{},previous{};
    float peak{},maxTravel{},outwardPath{};
    unsigned retreatFrames{};
    std::uint64_t startedMs{},lastMs{};
    std::array<PunchDirectionSample,punchTargetCount> samples{};
    std::array<int,punchTargetCount> hands{};
    std::array<float,punchTargetCount> speeds{};
};
// Randomised mirrored sectors retain directional coverage and canonical sample slots.
inline void randomizePunchTargets(PunchCalibrationDraft& d,std::uint32_t seed){
    std::mt19937 rng(seed);
    std::uniform_real_distribution<float> jitter(-.10f,.10f);
    for(int i=0;i<punchTargetCount;++i){
        const int other=punchMirrorTargets[i];if(other<i)continue;
        auto t=punchTargets[i];t.x+=other==i?0.f:jitter(rng);t.y+=jitter(rng);
        const float radius=std::hypot(t.x,t.y);if(radius>.96f){t.x*=.96f/radius;t.y*=.96f/radius;}
        d.targets[i]=t;d.targets[other]={-t.x,t.y};
    }
    auto separated=[&]{for(int i=1;i<punchTargetCount;++i){const auto a=d.targets[d.order[i-1]],b=d.targets[d.order[i]];if(std::hypot(a.x-b.x,a.y-b.y)<.35f)return false;}return true;};
    for(int tries=0;tries<512;++tries){std::shuffle(d.order.begin(),d.order.end(),rng);if(separated())return;}
    // Preserve a non-repeating, well-spaced traversal if random retries fail.
    d.order={{0,5,9,6,10,7,11,8,12,2,4,1,3}};
}
// Require a deliberate arm stroke, not wrist flicks. Track displacement
// from the initial grip position, not merely controller velocity.
inline constexpr float punchMinTravel=.20f;
inline constexpr float punchMinOutwardSpeed=.65f;
inline constexpr float punchRetractionDistance=.035f;
inline constexpr float punchMinStraightness=.75f;
enum class PunchCaptureResult {Waiting,Accepted,TooShort,TooSlow,WrongDirection,TrackingLost,Timeout};
inline void punchCalibrationCancelStroke(PunchCalibrationDraft& d){
    d.activeHand=-1;d.start={};d.furthest={};d.previous={};
    d.peak=0.f;d.maxTravel=0.f;d.outwardPath=0.f;d.retreatFrames=0;
    d.startedMs=d.lastMs=0;
}
inline void punchCalibrationReleaseLatch(PunchCalibrationDraft& d,bool anyTrigger){
    if(!anyTrigger)d.awaitTriggerRelease=false;
}
inline bool punchCalibrationBegin(PunchCalibrationDraft& d,int hand,PunchVec pos,bool tracked,std::uint64_t now){
    if(!tracked||!punchFinite(pos)||d.activeHand>=0||d.awaitTriggerRelease||hand<0||hand>1||d.sample>=punchTargetCount)return false;
    punchCalibrationCancelStroke(d);
    d.activeHand=hand;d.start=d.furthest=d.previous=pos;d.startedMs=d.lastMs=now;return true;
}
inline PunchCaptureResult punchCalibrationFinish(PunchCalibrationDraft& d,PunchCaptureResult result){
    punchCalibrationCancelStroke(d);d.awaitTriggerRelease=true;return result;
}
inline PunchCaptureResult punchCalibrationObserve(PunchCalibrationDraft& d,PunchVec pos,bool tracked,std::uint64_t now){
    using R=PunchCaptureResult;
    if(d.activeHand<0)return R::Waiting;
    if(!tracked||!punchFinite(pos)||now<d.lastMs||now-d.lastMs>150)
        return punchCalibrationFinish(d,R::TrackingLost);
    if(now-d.startedMs>5000)return punchCalibrationFinish(d,R::Timeout);
    const auto delta=punchSub(pos,d.start);
    const float travel=punchLength(delta);
    const float segment=punchLength(punchSub(pos,d.previous));
    const auto dt=now-d.lastMs;
    if(!std::isfinite(travel)||!std::isfinite(segment)||(dt&&segment/float(dt)*1000.f>20.f))
        return punchCalibrationFinish(d,R::TrackingLost);
    const float priorTravel=punchLength(punchSub(d.previous,d.start));
    // Only outward motion contributes to the speed estimate. Use grip
    // translation, not aim-pose velocity (which wrist rotation can inflate).
    if(dt&&travel>priorTravel&&travel>d.maxTravel-.005f){
        const float speed=(travel-priorTravel)*1000.f/float(dt);
        d.peak=std::max(d.peak,speed);
    }
    if(travel>d.maxTravel){
        d.outwardPath+=segment;d.maxTravel=travel;d.furthest=pos;d.retreatFrames=0;
    }else if(d.maxTravel>.06f&&d.maxTravel-travel>=punchRetractionDistance&&travel<priorTravel-.001f){
        ++d.retreatFrames;
    }else if(travel>priorTravel+.002f){d.retreatFrames=0;}
    d.previous=pos;d.lastMs=now;
    // Two inward samples and a centimetre-scale retreat distinguish the
    // natural return stroke from tracking jitter at maximum extension.
    if(d.retreatFrames<2)return R::Waiting;
    const auto stroke=punchSub(d.furthest,d.start);
    const PunchDirectionSample q{punchUnit(d.furthest),punchUnit(stroke)};
    if(d.maxTravel<punchMinTravel)return punchCalibrationFinish(d,R::TooShort);
    if(d.peak<punchMinOutwardSpeed)return punchCalibrationFinish(d,R::TooSlow);
    if(!punchSampleValid(q)||d.maxTravel/std::max(d.outwardPath,d.maxTravel)<punchMinStraightness)
        return punchCalibrationFinish(d,R::WrongDirection);
    const int slot=d.order[d.sample];d.samples[slot]=q;d.hands[slot]=d.activeHand;d.speeds[d.sample]=d.peak;++d.sample;
    return punchCalibrationFinish(d,R::Accepted);
}
inline void punchCalibrationUndo(PunchCalibrationDraft& d){
    punchCalibrationCancelStroke(d);
    if(d.sample<=0)return;
    --d.sample;const int slot=d.order[d.sample];d.samples[slot]={};d.hands[slot]=0;d.speeds[d.sample]=0.f;
}
inline PunchDirectionSample mirrorPunchSample(PunchDirectionSample q){
    q.position.x=-q.position.x;q.direction.x=-q.direction.x;return q;
}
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
