#include "../src/openxr/PhysicalPunchPolicy.h"
#include <cassert>
#include <limits>
int main(){
    using namespace kharvox;
    constexpr float t=2.f;
    assert(classifyPhysicalPunch(0,0,-2.3f,t).speed>=t);
    assert(classifyPhysicalPunch(.1f,.1f,.1f,t).speed<t);
    assert(!classifyPhysicalPunch(std::numeric_limits<float>::quiet_NaN(),0,0,t).valid);
    const PunchVec forward{0,0,-1};
    assert(physicalPunchInsideHeadCone({0,-.30f,-.4f},forward,{0,0,-3}));
    // Inclusive boundary, either side, vertical and diagonal.
    for(float sign=-1.f;sign<=1.f;sign+=2.f){
        assert(physicalPunchInsideHeadCone({sign*.4f,-.30f,-.4f},forward,{sign*2,0,-2}));
        assert(physicalPunchInsideHeadCone({0,-.30f+sign*.4f,-.4f},forward,{0,sign*2,-2}));
    }
    assert(physicalPunchInsideHeadCone({.2f,-.1f,-.4f},forward,{1,1,-2}));
    assert(!physicalPunchInsideHeadCone({.41f,-.30f,-.4f},forward,{0,0,-3}));
    assert(!physicalPunchInsideHeadCone({0,-.30f,-.4f},forward,{3,0,0}));
    assert(!physicalPunchInsideHeadCone({0,-.30f,-.4f},forward,{0,0,3}));
    assert(!physicalPunchInsideHeadCone({0,-.7f,0},forward,{0,-3,0}));
    assert(!physicalPunchInsideHeadCone({0,0,.3f},forward,{0,0,3}));
    // HMD yaw and pitch redirect the cone, independent of wrist orientation.
    assert(physicalPunchInsideHeadCone({.4f,-.30f,0},{1,0,0},{3,0,0}));
    assert(physicalPunchInsideHeadCone({0,.1f,0},{0,1,0},{0,3,0}));
    assert(physicalPunchInsideHeadCone({0,-.7f,0},{0,-1,0},{0,-3,0}));
    assert(!physicalPunchInsideHeadCone({0,-.30f,-.4f},{1,0,0},{0,0,-3}));
    assert(!physicalPunchInsideHeadCone({0,-.30f,-.4f},{0,0,0},{0,0,-3}));
    using R=PunchCaptureResult;
    PunchCalibrationDraft draft{};
    assert(draft.radius==punchRingMaxRadius);
    assert(punchCalibrationBegin(draft,0,{0,0,-.1f},true,100));
    assert(!punchCalibrationBegin(draft,1,{0,0,-.1f},true,100));
    assert(punchCalibrationObserve(draft,{0,0,-.25f},true,true,150)==R::Waiting);
    assert(punchCalibrationObserve(draft,{0,0,-.4f},true,true,200)==R::Waiting);
    assert(punchCalibrationObserve(draft,{0,0,-.36f},true,true,210)==R::Waiting);
    assert(punchCalibrationObserve(draft,{0,0,-.33f},true,true,220)==R::Accepted);
    assert(draft.sample==1&&draft.activeHand==-1&&draft.awaitTriggerRelease);
    assert(std::abs(draft.speeds[0]-3.f)<.001f);
    assert(draft.samples[0].position.z<-.99f);
    assert(!punchCalibrationBegin(draft,0,{0,0,-.1f},true,230));
    punchCalibrationReleaseLatch(draft,true);assert(draft.awaitTriggerRelease);
    punchCalibrationReleaseLatch(draft,false);punchCalibrationUndo(draft);assert(draft.sample==0);
    // Wrist flick: fast but not enough actual hand travel.
    assert(punchCalibrationBegin(draft,1,{0,0,-.1f},true,300));
    assert(punchCalibrationObserve(draft,{0,0,-.20f},true,true,320)==R::Waiting);
    assert(punchCalibrationObserve(draft,{0,0,-.16f},true,true,330)==R::Waiting);
    assert(punchCalibrationObserve(draft,{0,0,-.13f},true,true,340)==R::TooShort);
    assert(draft.sample==0);punchCalibrationReleaseLatch(draft,false);
    // Releasing early and tracking loss must never save a sample.
    assert(punchCalibrationBegin(draft,1,{0,0,-.1f},true,400));
    assert(punchCalibrationObserve(draft,{0,0,-.4f},true,false,500)==R::ReleasedEarly);
    punchCalibrationReleaseLatch(draft,false);
    assert(punchCalibrationBegin(draft,1,{0,0,-.1f},true,600));
    assert(punchCalibrationObserve(draft,{0,0,-.4f},false,true,650)==R::TrackingLost);
    assert(draft.sample==0);punchCalibrationReleaseLatch(draft,false);
    for(int i=0;i<punchTargetCount;++i){
        const auto t=punchTargets[i];const auto now=1000u+unsigned(i)*500u;
        assert(punchCalibrationBegin(draft,0,{0,0,-.1f},true,now));
        assert(punchCalibrationObserve(draft,{t.x*.1f,-t.y*.1f,-.25f},true,true,now+50)==R::Waiting);
        assert(punchCalibrationObserve(draft,{t.x*.2f,-t.y*.2f,-.4f},true,true,now+100)==R::Waiting);
        assert(punchCalibrationObserve(draft,{t.x*.16f,-t.y*.16f,-.34f},true,true,now+120)==R::Waiting);
        assert(punchCalibrationObserve(draft,{t.x*.12f,-t.y*.12f,-.28f},true,true,now+140)==R::Accepted);
        punchCalibrationReleaseLatch(draft,false);
    }
    const auto mirrored=punchCalibrationProfiles(draft);
    assert(mirrored[0].calibrated&&mirrored[1].calibrated);
    assert(punchProfileValid(mirrored[0])&&punchProfileValid(mirrored[1]));
    assert(punchCalibrationSpeed(draft,2.8f)>=2.4f-.001f&&punchCalibrationSpeed(draft,2.8f)<3.f);
    assert(punchCalibrationButton(20,650)==0&&punchCalibrationButton(900,690)==4);
    PunchDirectionProfile profile{};profile.calibrated=true;
    for(auto& q:profile.samples)q={{0,0,-1},{0,0,-1}};
    assert(punchProfileValid(profile));
    assert(calibratedPunchDirection(profile,{0,0,-1},{0,0,-3}));
    assert(!calibratedPunchDirection(profile,{0,0,-1},{0,0,3}));
}
