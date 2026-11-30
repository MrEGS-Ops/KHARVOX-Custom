#pragma once
#include <cmath>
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
}
