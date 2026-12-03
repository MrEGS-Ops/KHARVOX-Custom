#include "../src/camera/BodyPoseRebase.h"
#include "../src/openxr/TorsoResearchPolicy.h"
#include "../src/openxr/HeadshotResearchPolicy.h"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <iostream>
#include <limits>
int main(){
 using namespace kharvox::torsoResearch;
 Axis identity{1,0,0,0,1,0,0,0,1},turn{0,1,0,-1,0,0,0,0,1},bad{};
 assert(rotation(identity)&&rotation(turn)&&!rotation(bad));
 assert(std::abs(change(identity,turn)-90.f)<.01f);
 Evidence candidate{};candidate.count={10,10,10,10,10,0,0};candidate.peak={0,2,45,45,2,0,0};candidate.typed=true;
 assert(score(candidate)>0&&followup(candidate)==TranslationControl);
 candidate.peak[1]=30;assert(followup(candidate)==PitchControl);
 candidate.peak[2]=0;assert(followup(candidate)==RepeatBody);
 candidate.count[2]=0;candidate.count[5]=10;candidate.peak[5]=50;candidate.peak[1]=2;
 assert(score(candidate,RepeatBody)>0&&score(candidate,PitchControl)<0);
 assert(kharvox::headshotResearch::matches(10,10,1)&&!kharvox::headshotResearch::matches(10,11,1));
 assert(kharvox::headshotResearch::matches(10,11,6)&&!kharvox::headshotResearch::matches(10,12,6));
 assert(kharvox::headshotResearch::extraTrial(2,0x7f)&&!kharvox::headshotResearch::extraTrial(1,0x7f));
 int failures=0;auto near=[&](float a,float b){if(std::abs(a-b)>0.0005f)++failures;};
 // A body catches up, overshoots, then settles after a head turn. World
 // orientation and room-scale translation must stay unchanged at every step.
 for(float reference:{0.f,175.f,-178.f})for(float current:{0.f,3.f,1.f,-2.f,179.f,-179.f}){
    float yaw=25,f=3,l=-2;
    kharvox::rebaseHeadToBody(reference,current,yaw,f,l);
    near(std::remainder(current+yaw-reference-25,360.f),0);
    const float a=reference*0.01745329251994329577f,b=current*0.01745329251994329577f;
    near(std::cos(a)*3-std::sin(a)*-2,std::cos(b)*f-std::sin(b)*l);
    near(std::sin(a)*3+std::cos(a)*-2,std::sin(b)*f+std::cos(b)*l);
 }
 float yaw=15,f=3,l=4;near(kharvox::rebaseHeadToBody(0,std::numeric_limits<float>::quiet_NaN(),yaw,f,l),0);near(yaw,15);near(f,3);near(l,4);
 std::cout<<"body pose rebase failures="<<failures<<'\n';return failures?1:0;
}
