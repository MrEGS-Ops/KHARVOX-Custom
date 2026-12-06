#pragma once
#include <algorithm>
#include <array>
#include <cmath>
namespace kharvox::torsoResearch {
using Axis=std::array<float,9>;
// December 3 captured evidence, not a validated torso or joint.
inline constexpr std::array<unsigned,4> retainedInlineOffsets{20488u,20512u,77532u,20524u};
inline constexpr bool retainedInline(unsigned offset,unsigned stride) noexcept {
    if(stride!=3)return false;
    for(unsigned lead:retainedInlineOffsets)if(offset==lead)return true;
    return false;
}
struct CameraComparison {
    float totalError{},peakCandidate{},peakCamera{};
    unsigned samples{};
    void add(float candidate,float camera) noexcept {
        if(!std::isfinite(candidate)||!std::isfinite(camera))return;
        totalError+=std::abs(candidate-camera);
        peakCandidate=std::max(peakCandidate,candidate);
        peakCamera=std::max(peakCamera,camera);++samples;
    }
    float meanError() const noexcept {return samples?totalError/float(samples):0.f;}
};
inline constexpr unsigned focusedSteps=6;
// Deliberately placed controllers provide a temporary physical reference,
// not continuous shoulder tracking. All inputs are tracking-space metres.
inline bool hipReference(float dx,float dy,float dz,float leftDrop,float rightDrop,float& yaw) noexcept {
    const float span=std::sqrt(dx*dx+dz*dz);
    if(!std::isfinite(span)||!std::isfinite(dy)||!std::isfinite(leftDrop)||!std::isfinite(rightDrop)
        ||span<.20f||span>.85f||std::abs(dy)>.20f
        ||leftDrop<.30f||leftDrop>1.1f||rightDrop<.30f||rightDrop>1.1f)return false;
    yaw=std::atan2(-dz,dx)*57.2957795f;return std::isfinite(yaw);
}
inline bool referenceAction(unsigned stage,float head,float hips,float turn,float move) noexcept {
    if(stage==3)return turn>=.5f&&head<=15.f&&hips<=15.f;
    if(stage==5)return move>=.5f&&turn<=.2f&&head<=15.f&&hips<=15.f;
    if(turn>.2f||move>.2f)return false;
    switch(stage){
    case 0:return head<=8.f&&hips<=8.f;
    case 1:return head>=25.f&&hips<=15.f;
    case 2:return head>=25.f&&hips>=25.f;
    case 4:return head<=15.f&&hips>=25.f;
    default:return false;
    }
}
inline bool bodyLead(const std::array<float,7>& peak,const std::array<unsigned,7>& count) noexcept {
    for(unsigned i=0;i<focusedSteps;++i)if(count[i]<10)return false;
    return peak[0]<=10.f&&peak[1]<=15.f&&peak[2]>=20.f&&peak[4]>=20.f&&peak[5]<=15.f;
}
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
inline float distance(const std::array<float,3>& a,const std::array<float,3>& b) noexcept {
    float d2=0.f;for(unsigned j=0;j<3;++j){const float d=a[j]-b[j];d2+=d*d;}return std::sqrt(d2);
}
inline bool renderMotionLead(float playerMotion,float renderMotion,float meanError,unsigned paired) noexcept {
    return paired>=10&&std::isfinite(playerMotion)&&std::isfinite(renderMotion)&&std::isfinite(meanError)
        &&playerMotion>=12.f&&renderMotion>=12.f&&meanError<=std::max(4.f,playerMotion*.20f);
}
enum Followup:unsigned {RepeatBody,PitchControl,TranslationControl};
struct Evidence {
    std::array<float,7> peak{};
    std::array<unsigned,7> count{};
    bool typed{};
};
inline float score(const Evidence& e,Followup follow=RepeatBody) noexcept {
    const bool repeat=follow==RepeatBody&&e.count[5]>=3;
    const float body=repeat?std::max(e.peak[2],e.peak[5]):e.peak[2];
    if(e.count[1]<3||(!repeat&&e.count[2]<3)||e.count[3]<3||(body<10.f&&e.peak[3]<10.f))return -1.f;
    float result=std::min(body,90.f)+.5f*std::min(e.peak[3],90.f)
        -1.5f*e.peak[1]+(e.typed?15.f:0.f)-.5f*e.peak[0];
    if(e.count[5]>=3){
        if(repeat&&e.count[2]>=3)result-=.5f*std::abs(e.peak[5]-e.peak[2]);
        else if(follow!=RepeatBody)result-=.5f*e.peak[5]; // pitch/translation isolation
    }
    return result;
}
inline Followup followup(const Evidence& e) noexcept {
    if(e.count[2]<3||e.peak[2]<12.f)return RepeatBody;
    if(e.peak[1]>10.f)return PitchControl;
    return TranslationControl;
}
}
