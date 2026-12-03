#pragma once
#include <algorithm>
#include <array>
#include <cmath>
namespace kharvox::torsoResearch {
using Axis=std::array<float,9>;
inline bool rotation(const Axis& a) noexcept {
    for(float v:a)if(!std::isfinite(v)||std::abs(v)>1.05f)return false;
    for(unsigned i=0;i<3;++i)for(unsigned j=i;j<3;++j){
        float d=0;for(unsigned k=0;k<3;++k)d+=a[i*3+k]*a[j*3+k];
        if(std::abs(d-(i==j?1.f:0.f))>.08f)return false;
    }
    const float det=a[0]*(a[4]*a[8]-a[5]*a[7])-a[1]*(a[3]*a[8]-a[5]*a[6])+a[2]*(a[3]*a[7]-a[4]*a[6]);
    return det>.90f&&det<1.10f;
}
inline float change(const Axis& a,const Axis& b) noexcept {
    float dot=0;for(unsigned i=0;i<9;++i)dot+=a[i]*b[i];
    return std::acos(std::clamp((dot-1.f)*.5f,-1.f,1.f))*57.2957795f;
}
enum Followup:unsigned {RepeatBody,PitchControl,TranslationControl};
struct Evidence {
    std::array<float,7> peak{};
    std::array<unsigned,7> count{};
    bool typed{};
};
inline float score(const Evidence& e) noexcept {
    if(e.count[1]<3||e.count[2]<3||e.count[3]<3||(e.peak[2]<10.f&&e.peak[3]<10.f))return -1.f;
    return std::min(e.peak[2],90.f)+.5f*std::min(e.peak[3],90.f)
        -1.5f*e.peak[1]+(e.typed?15.f:0.f)-.5f*e.peak[0];
}
inline Followup followup(const Evidence& e) noexcept {
    if(e.count[2]<3||e.peak[2]<12.f)return RepeatBody;
    if(e.peak[1]>10.f)return PitchControl;
    return TranslationControl;
}
}
