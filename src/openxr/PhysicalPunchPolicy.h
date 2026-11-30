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
