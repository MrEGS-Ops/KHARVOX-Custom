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
}
