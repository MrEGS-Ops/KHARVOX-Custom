#pragma once

#include "../weapon/WeaponHook.h"

#include <cstddef>
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

namespace kharvox::hands {

// The actual fist mesh is transformed by the renderer's wrist calibration
// before estimating its knuckle face. OpenXR GRIP -Z is the nominal forward
// axis; the centres of the front and rear slices give the glove centreline.
// This is a geometric approximation, not an authored anatomical landmark.
struct FistGrabRay {
    std::array<float,3> origin{0.f,0.f,-.06f};
    std::array<float,3> direction{0.f,0.f,-1.f};
    bool meshAligned{};
};
inline FistGrabRay fistGrabRayFromMesh(const std::vector<std::array<float,3>>& gripVertices){
    FistGrabRay ray{};
    if(gripVertices.empty())return ray;
    float zMin=1e6f,zMax=-1e6f;
    for(const auto& v:gripVertices){
        if(!std::isfinite(v[0])||!std::isfinite(v[1])||!std::isfinite(v[2]))return ray;
        zMin=std::min(zMin,v[2]);zMax=std::max(zMax,v[2]);
    }
    const float depth=zMax-zMin;
    if(depth<.02f||depth>.5f)return ray;
    struct Slice {
        float lo[2]{1e6f,1e6f},hi[2]{-1e6f,-1e6f};unsigned count{};
        void add(const std::array<float,3>& v){
            for(int j=0;j<2;++j){lo[j]=std::min(lo[j],v[j]);hi[j]=std::max(hi[j],v[j]);}
            ++count;
        }
        float centre(int j)const{return (lo[j]+hi[j])*.5f;}
    } front,rear;
    for(const auto& v:gripVertices){
        if(v[2]<=zMin+depth*.25f)front.add(v);
        if(v[2]>=zMax-depth*.25f)rear.add(v);
    }
    if(!front.count||!rear.count)return ray;
    const float x=front.centre(0),y=front.centre(1);
    const float dx=x-rear.centre(0),dy=y-rear.centre(1),dz=-depth*.75f;
    const float length=std::sqrt(dx*dx+dy*dy+dz*dz);
    if(std::abs(x)>.4f||std::abs(y)>.4f||std::abs(zMin)>.4f)return ray;
    ray.origin={x,y,zMin-.002f};
    // A wildly transverse centreline may be a thumb or an unexpected asset.
    // Retain the natural grip-forward direction in that case.
    if(length>0.f&&-dz/length>=.7071f)ray.direction={dx/length,dy/length,dz/length};
    ray.meshAligned=true;return ray;
}

enum class CalibrationMode { None, Rotation, Position };

// High-bit edge tracking, not GetAsyncKeyState's shared/consumable low bit.
// A held Num + toggles only once even when polled for both rendered eyes.
inline CalibrationMode updateHandCalibrationMode(CalibrationMode mode,
    bool plusDown, bool& previousPlusDown) {
    const bool pressed = plusDown && !previousPlusDown;
    previousPlusDown = plusDown;
    if (!pressed || mode == CalibrationMode::None) return mode;
    return mode == CalibrationMode::Rotation
        ? CalibrationMode::Position : CalibrationMode::Rotation;
}

struct HandCalibrationProfileSelection {
    bool weaponSpecific{};
    std::size_t handIndex{}; // 0=physical left, 1=physical right
    std::size_t weaponIndex{};
};

inline bool handCalibrationWeaponValid(KharvoxWeaponKind weapon) {
    const auto value = static_cast<int>(weapon);
    return value > static_cast<int>(KharvoxWeaponKind::Unknown) &&
           value < static_cast<int>(KharvoxWeaponKind::Count);
}

inline HandCalibrationProfileSelection selectHandCalibrationProfile(
    bool physicalLeft, bool leftHanded, KharvoxWeaponKind weapon,
    bool gunHoldingPose) {
    return {gunHoldingPose && physicalLeft == leftHanded &&
                handCalibrationWeaponValid(weapon),
            physicalLeft ? 0u : 1u,
            handCalibrationWeaponValid(weapon)
                ? static_cast<std::size_t>(weapon)
                : 0u};
}

} // namespace kharvox::hands
