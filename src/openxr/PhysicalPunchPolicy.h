#pragma once
#include <cmath>
namespace kharvox {
struct PhysicalPunchMotion {float speed{};bool valid{};};
// Total tracked 3-D velocity, independent of headset/controller heading.
inline PhysicalPunchMotion classifyPhysicalPunch(float x,float y,float z,float threshold){
    if(!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(z)||!std::isfinite(threshold)||threshold<=0.f)return {};
    const float speed=std::hypot(std::hypot(x,y),z);
    return std::isfinite(speed)?PhysicalPunchMotion{speed,true}:PhysicalPunchMotion{};
}
}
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
// Session-only tuning. Mode 0 legacy, 1 observe while legacy remains active,
 // 2 experimental gesture owns melee. Default always returns to legacy.
struct PunchGestureTuning {
    int mode{};
    float angle{75.f},distanceCm{3.f},straightness{75.f},axisRotation{75.f},historyMs{15.f},acceleration{0.f};
};
struct PunchTuneRange {const char* label;float PunchGestureTuning::* value;float lo,hi,step;};
inline constexpr PunchTuneRange punchTuneRanges[]{
    {"Aim tolerance (deg)",&PunchGestureTuning::angle,15.f,90.f,5.f},
    {"Minimum travel (cm)",&PunchGestureTuning::distanceCm,2.f,20.f,1.f},
    {"Path straightness (%)",&PunchGestureTuning::straightness,65.f,100.f,5.f},
    {"Wrist turn allowed (deg)",&PunchGestureTuning::axisRotation,10.f,90.f,5.f},
    {"Minimum motion (ms)",&PunchGestureTuning::historyMs,15.f,100.f,5.f},
    {"Minimum acceleration",&PunchGestureTuning::acceleration,0.f,30.f,2.f}
};
inline void adjustPunchTuning(PunchGestureTuning& c,int index,float fraction=-1.f){
    if(index==0){c.mode=(c.mode+1)%3;return;}
    if(index<1||index>6)return;
    const auto& range=punchTuneRanges[index-1];auto& v=c.*range.value;
    const float next=fraction>=0.f?range.lo+std::round(std::clamp(fraction,0.f,1.f)*(range.hi-range.lo)/range.step)*range.step:v+range.step;
    v=next>range.hi+.001f?range.lo:std::clamp(next,range.lo,range.hi);
}
struct PhysicalPunchGesture {
    bool sampled{},armed{},stroke{},consumed{},reported{};
    std::int64_t lastNs{},startNs{};
    PunchVec previous{},start{},initialAxis{};
    float path{},alignedTravel{},startSpeed{},previousSpeed{},peakSpeed{},minAxisDot{1.f};
};
struct PunchGestureResult {
    bool valid{},triggered{},reportRejected{};
    unsigned checks{}; // bit 0 speed, 1 travel, 2 duration, 3 straightness, 4 alignment, 5 wrist, 6 acceleration
    float durationMs{};
    float speed{},distance{},straightness{},alignment{},acceleration{},axisStability{};
};
// Head-relative translation removes common headset/hand displacement without
// rotating the measurement frame. AIM forward is a proxy for fist direction.
// No world-space direction or Gunslinger zone is excluded.
inline PunchGestureResult updatePhysicalPunch(PhysicalPunchGesture& g,
    std::int64_t ns,PunchVec handRelative,PunchVec aimAxis,float threshold,const PunchGestureTuning& tuning,bool tracked=true){
    PunchGestureResult out{};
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
    const float alignment=std::cos(tuning.angle*.01745329252f),axisLimit=std::cos(tuning.axisRotation*.01745329252f);
    out.durationMs=duration*1000.f;
    if(speed>=threshold)out.checks|=1u;
    if(out.distance>=tuning.distanceCm*.01f)out.checks|=2u;
    if(duration>=tuning.historyMs*.001f)out.checks|=4u;
    if(out.straightness>=tuning.straightness*.01f)out.checks|=8u;
    if(out.alignment>=alignment&&g.alignedTravel>=g.path*alignment)out.checks|=16u;
    if(g.minAxisDot>=axisLimit)out.checks|=32u;
    if(out.acceleration>=tuning.acceleration)out.checks|=64u;
    const bool enoughMotion=duration>=tuning.historyMs*.001f&&out.distance>=tuning.distanceCm*.01f;
    const bool geometry=out.straightness>=tuning.straightness*.01f&&out.alignment>=alignment
        &&g.alignedTravel>=g.path*alignment&&g.minAxisDot>=axisLimit;
    if(duration>.18f){
        out.reportRejected=!g.reported&&g.peakSpeed>=threshold;
        g.reported=true;g.consumed=true;g.armed=false;return out;
    }
    if(enoughMotion&&speed>=threshold&&geometry&&out.acceleration>=tuning.acceleration){
        out.triggered=true;g.consumed=true;g.armed=false;return out;
    }
    if(enoughMotion&&speed>=threshold&&!geometry&&!g.reported){out.reportRejected=true;g.reported=true;}
    return out;
}
}
