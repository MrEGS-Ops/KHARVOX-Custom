#include "../src/openxr/PhysicalPunchPolicy.h"
#include <cassert>
#include <limits>
#include <initializer_list>
int main(){
    using kharvox::classifyPhysicalPunch;
    constexpr float t=2.f;
    for(float sign:{-1.f,1.f}){
        assert(classifyPhysicalPunch(sign*2.3f,0,0,t).speed>=t);
        assert(classifyPhysicalPunch(0,sign*2.3f,0,t).speed>=t);
        assert(classifyPhysicalPunch(0,0,sign*2.3f,t).speed>=t);
    }
    assert(classifyPhysicalPunch(.1f,.1f,.1f,t).speed<t);
    assert(!classifyPhysicalPunch(std::numeric_limits<float>::quiet_NaN(),0,0,t).valid);
    using namespace kharvox;
    const PunchReachPoint half{.24f,.27f,.2925f};
    for(bool sphere:{false,true}){
        PunchReachGuard right{},left{};
        const auto sample=[&](PunchReachGuard& g,PunchReachPoint p,PunchReachPoint end,float speed,bool enabled=true,bool tracked=true,bool nativeInside=false){
            return updatePunchReachGuard(g,enabled,tracked,nativeInside,sphere,.25f,half,p,end,speed,.9f);
        };
        // Free upward/downward/backward strikes well clear of the wheel.
        assert(!sample(right,{0,-.8f,-.8f},{0,-.5f,-.8f},3));
        assert(!sample(right,{0,-.8f,-.8f},{0,-1.1f,-.8f},3));
        assert(!sample(right,{.8f,0,0},{1.1f,0,0},3));
        // Direct approach enters the protective margin before native entry.
        assert(sample(right,{0,0,-.65f},{0,0,-.30f},3.5f));
        assert(!sample(left,{0,-.8f,-.8f},{0,-.5f,-.8f},3));
        // Enter, draw out, and do not rearm until away and slow.
        assert(sample(right,{0,0,0},{0,0,.05f},.5f));
        assert(sample(right,{0,0,-.7f},{0,0,-1.f},3));
        assert(sample(right,{0,0,-.7f},{0,0,-.7f},0,true,false));
        assert(!sample(right,{0,0,-.7f},{0,0,-.7f},0));
        // A nearby outward or tangent strike should not become a reach.
        assert(!sample(right,{0,0,-.32f},{0,0,-.65f},3.3f));
        assert(!sample(right,{0,0,-.32f},{.3f,0,-.32f},3));
        assert(sample(right,{0,0,-.32f},{0,0,-.1f},2.2f));
        assert(!sample(right,{0,0,-.32f},{0,0,-.1f},2.2f,false));
        // Native exit hysteresis still counts as occupied.
        assert(sample(right,{0,0,-.6f},{0,0,-.8f},2,true,true,true));
    }
}
