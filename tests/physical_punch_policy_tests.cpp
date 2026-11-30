#include "../src/openxr/PhysicalPunchPolicy.h"
#include <cassert>
#include <limits>
#include <initializer_list>
int main(){
    using kharvox::classifyPhysicalPunch;
    kharvox::PunchGestureTuning cfg{};assert(cfg.mode==0);
    kharvox::adjustPunchTuning(cfg,0);assert(cfg.mode==1);
    kharvox::adjustPunchTuning(cfg,0);assert(cfg.mode==2);
    kharvox::adjustPunchTuning(cfg,0);assert(cfg.mode==0);
    kharvox::adjustPunchTuning(cfg,1,1.f);assert(cfg.angle==90.f);
    kharvox::adjustPunchTuning(cfg,1,0.f);assert(cfg.angle==15.f);
    constexpr float t=2.f;
    for(float sign:{-1.f,1.f}){
        assert(classifyPhysicalPunch(sign*2.3f,0,0,t).speed>=t);
        assert(classifyPhysicalPunch(0,sign*2.3f,0,t).speed>=t);
        assert(classifyPhysicalPunch(0,0,sign*2.3f,t).speed>=t);
    }
    assert(classifyPhysicalPunch(.1f,.1f,.1f,t).speed<t);
    assert(!classifyPhysicalPunch(std::numeric_limits<float>::quiet_NaN(),0,0,t).valid);
}
