#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace kharvox {
struct PunchVec {float x{},y{},z{};};
inline PunchVec punchSub(PunchVec a,PunchVec b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
inline float punchDot(PunchVec a,PunchVec b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float punchLength(PunchVec p){return std::hypot(std::hypot(p.x,p.y),p.z);}
inline bool punchFinite(PunchVec p){return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);}
inline PunchVec punchUnit(PunchVec p){const float n=punchLength(p);return n>.00001f?PunchVec{p.x/n,p.y/n,p.z/n}:PunchVec{};}
struct PhysicalPunchGesture {
    bool sampled{},armed{},stroke{},consumed{},reported{};
    std::int64_t lastNs{},startNs{};
    PunchVec previous{},start{},initialAxis{};
    float path{},alignedTravel{},startSpeed{},previousSpeed{},peakSpeed{},minAxisDot{1.f};
};
struct PhysicalPunchMotion {
    bool valid{},triggered{},reportRejected{};
    float speed{},distance{},straightness{},alignment{},acceleration{},axisStability{};
};
// Head-relative translation removes common headset/hand displacement without
// rotating the measurement frame. AIM forward is a proxy for fist direction.
// No world-space direction or Gunslinger zone is excluded.
inline PhysicalPunchMotion updatePhysicalPunch(PhysicalPunchGesture& g,
    std::int64_t ns,PunchVec handRelative,PunchVec aimAxis,float threshold,bool tracked=true){
    PhysicalPunchMotion out{};
    const float axisLen=punchLength(aimAxis);
    if(!tracked||!punchFinite(handRelative)||!punchFinite(aimAxis)||!std::isfinite(axisLen)
        ||axisLen<.5f||!std::isfinite(threshold)||threshold<=0.f){g={};return out;}
    aimAxis=punchUnit(aimAxis);out.valid=true;
    if(!g.sampled||ns<g.lastNs||ns-g.lastNs>100000000LL){
        g={};g.sampled=true;g.lastNs=ns;g.previous=handRelative;return out;
    }
    if(ns==g.lastNs)return out;
    const auto prevNs=g.lastNs;
    const float dt=float(ns-prevNs)*1e-9f;
    const auto previous=g.previous,delta=punchSub(handRelative,previous);
    const float travel=punchLength(delta);
    g.previous=handRelative;g.lastNs=ns;
    const float speed=travel/dt;
    if(!std::isfinite(speed)||speed>20.f){g={};out.valid=false;return out;}
    out.speed=speed;
    if(speed<=threshold*.45f){
        g.armed=true;g.stroke=false;g.consumed=false;g.reported=false;
        g.previousSpeed=speed;return out;
    }
    if(!g.armed||g.consumed){g.previousSpeed=speed;return out;}
    if(!g.stroke){
        g.stroke=true;g.startNs=prevNs;g.start=previous;g.initialAxis=aimAxis;
        g.path=0.f;g.alignedTravel=0.f;g.startSpeed=g.previousSpeed;g.peakSpeed=0.f;g.minAxisDot=1.f;
    }
    g.previousSpeed=speed;g.path+=travel;g.alignedTravel+=punchDot(delta,aimAxis);
    g.peakSpeed=std::max(g.peakSpeed,speed);
    g.minAxisDot=std::min(g.minAxisDot,punchDot(g.initialAxis,aimAxis));
    const float duration=float(ns-g.startNs)*1e-9f;
    const auto displacement=punchSub(handRelative,g.start);
    out.distance=punchLength(displacement);
    out.straightness=g.path>.00001f?out.distance/g.path:0.f;
    out.alignment=out.distance>.00001f?punchDot(punchUnit(displacement),aimAxis):0.f;
    out.acceleration=(speed-g.startSpeed)/std::max(duration,.001f);out.axisStability=g.minAxisDot;
    constexpr float cos30=.8660254f,cos20=.9396926f;
    const bool enoughMotion=duration>=.055f&&out.distance>=.10f;
    const bool geometry=out.straightness>=.97f&&out.alignment>=cos30
        &&g.alignedTravel>=g.path*cos30&&g.minAxisDot>=cos20;
    if(duration>.18f){
        out.reportRejected=!g.reported&&g.peakSpeed>=threshold;
        g.reported=true;g.consumed=true;g.armed=false;return out;
    }
    if(enoughMotion&&speed>=threshold&&geometry&&out.acceleration>=8.f){
        out.triggered=true;g.consumed=true;g.armed=false;return out;
    }
    if(enoughMotion&&speed>=threshold&&!geometry&&!g.reported){out.reportRejected=true;g.reported=true;}
    return out;
}
}
