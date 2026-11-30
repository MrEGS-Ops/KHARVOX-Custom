#include "../src/openxr/PhysicalPunchPolicy.h"
#include <cassert>
#include <limits>
#include <initializer_list>
using namespace kharvox;
static bool thrust(PunchVec direction,PunchVec axis,float scale=1.f){
    PhysicalPunchGesture g{};bool hit=false;
    const float positions[]{0,0,.012f,.042f,.09f,.153f,.23f,.23f};
    for(int i=0;i<8;++i){
        const float d=positions[i]*scale;
        const auto r=updatePhysicalPunch(g,1000000000LL+i*20000000LL,
            {direction.x*d,direction.y*d,direction.z*d},axis,2.8f);
        hit=hit||r.triggered;
    }
    return hit;
}
int main(){
    for(PunchVec d: {PunchVec{0,0,-1},PunchVec{0,0,1},PunchVec{1,0,0},PunchVec{-1,0,0},
                    PunchVec{0,1,0},PunchVec{0,-1,0},punchUnit({1,1,-1})}){
        assert(thrust(d,d));assert(!thrust(d,{-d.x,-d.y,-d.z}));
    }
    assert(!thrust({1,0,0},{0,0,-1}));
    assert(!thrust({0,0,-1},{0,0,-1},.3f));
    PhysicalPunchGesture g{};bool hit=false;
    for(int i=0;i<14;++i){
        const float a=float(std::max(0,i-2))*.23f;
        const auto r=updatePhysicalPunch(g,1000000000LL+i*20000000LL,
            {.4f*(1-std::cos(a)),0,-.4f*std::sin(a)},{std::sin(a),0,-std::cos(a)},2.8f);
        hit=hit||r.triggered;
    }
    assert(!hit);
    g={};for(int i=0;i<10;++i)
        assert(!updatePhysicalPunch(g,1000000000LL+i*20000000LL,{.2f,-.3f,-.3f},{0,1,0},2.8f).triggered);
    assert(!updatePhysicalPunch(g,2000000000LL,{0,0,0},{0,0,-1},2.8f).triggered);
    assert(!updatePhysicalPunch(g,2020000000LL,{0,0,-.2f},{0,0,-1},2.8f).triggered);
    assert(!updatePhysicalPunch(g,2040000000LL,{0,0,0},{0,0,-1},2.8f,false).valid);
    assert(!updatePhysicalPunch(g,2060000000LL,{0,0,0},{std::numeric_limits<float>::quiet_NaN(),0,0},2.8f).valid);
}
