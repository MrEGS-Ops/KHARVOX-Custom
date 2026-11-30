#pragma once
#include <cmath>
#include <algorithm>
#include <array>
namespace kharvox {
struct PhysicalPunchMotion {float speed{};bool valid{};};
// Total tracked 3-D velocity, independent of headset/controller heading.
inline PhysicalPunchMotion classifyPhysicalPunch(float x,float y,float z,float threshold){
    if(!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(z)||!std::isfinite(threshold)||threshold<=0.f)return {};
    const float speed=std::hypot(std::hypot(x,y),z);
    return std::isfinite(speed)?PhysicalPunchMotion{speed,true}:PhysicalPunchMotion{};
}
// Prediction uses the exact wheel entry geometry, expanded only for punch
// suppression. Positions are expressed in the same mirrored local frame
// as Gunslinger (metres); the segment is 100 ms of tracked hand motion.
using PunchReachPoint=std::array<float,3>;
inline bool punchReachFinite(const PunchReachPoint& p) noexcept {
    return std::isfinite(p[0])&&std::isfinite(p[1])&&std::isfinite(p[2]);
}
inline float punchReachDistanceSquared(const PunchReachPoint& p) noexcept {
    return p[0]*p[0]+p[1]*p[1]+p[2]*p[2];
}
inline bool punchReachInside(const PunchReachPoint& p,bool sphere,float radius,const PunchReachPoint& half,float margin) noexcept {
    if(sphere)return punchReachDistanceSquared(p)<=(radius+margin)*(radius+margin);
    for(unsigned i=0;i<3;++i)if(std::abs(p[i])>half[i]+margin)return false;
    return true;
}
inline bool punchReachIntersects(const PunchReachPoint& p,const PunchReachPoint& end,bool sphere,float radius,const PunchReachPoint& half,float margin) noexcept {
    PunchReachPoint d{};float dot=0.f,length2=0.f;
    for(unsigned i=0;i<3;++i){d[i]=end[i]-p[i];dot+=p[i]*d[i];length2+=d[i]*d[i];}
    // A trajectory moving away from the zone is not a reach, even if
    // its starting point is within the protective margin.
    if(length2<.000001f||dot>=0.f)return false;
    if(sphere){
        const float u=std::clamp(-dot/length2,0.f,1.f);
        PunchReachPoint closest{};for(unsigned i=0;i<3;++i)closest[i]=p[i]+d[i]*u;
        return punchReachInside(closest,true,radius,half,margin);
    }
    float lo=0.f,hi=1.f;
    for(unsigned i=0;i<3;++i){
        const float extent=half[i]+margin;
        if(std::abs(d[i])<.000001f){if(std::abs(p[i])>extent)return false;continue;}
        float a=(-extent-p[i])/d[i],b=(extent-p[i])/d[i];
        if(a>b)std::swap(a,b);
        lo=std::max(lo,a);hi=std::min(hi,b);if(lo>hi)return false;
    }
    return true;
}
struct PunchReachGuard {bool latched{};};
inline bool updatePunchReachGuard(PunchReachGuard& state,bool enabled,bool tracked,
    bool nativeInside,bool sphere,float radius,const PunchReachPoint& half,
    const PunchReachPoint& p,const PunchReachPoint& predicted,float speed,float rearmSpeed) noexcept {
    if(!enabled){state={};return false;}
    // Never clear a protected draw on tracking loss or an invalid velocity.
    if(!tracked||!punchReachFinite(p)||!punchReachFinite(predicted)||!std::isfinite(speed))return state.latched;
    constexpr float margin=.10f;
    const bool inside=nativeInside||punchReachInside(p,sphere,radius,half,0.f);
    const bool near=punchReachInside(p,sphere,radius,half,margin);
    const bool incoming=punchReachIntersects(p,predicted,sphere,radius,half,margin);
    if(inside||incoming)state.latched=true;
    else if(state.latched&&!near&&speed<=rearmSpeed)state.latched=false;
    return state.latched;
}
}
