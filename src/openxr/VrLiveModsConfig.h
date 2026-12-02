#pragma once
#include "../hud/CampaignDeathCounterPolicy.h"
#include "../hud/CampaignStatsPolicy.h"
#include "PhysicalPunchPolicy.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

// All values are scoped to the current OpenXR session and forwarded to
// gameplay on the NEXT frame; changes are never loaded by restarting DOOM.
// Only this file contains owner-edited, separately persisted overrides.
// No shipped calibration/default cfg file is mutated.
namespace kharvox {
struct VrLivePoint { float x{},y{},z{}; };
// Owner-calibrated right/left Gunslinger hip zone SHIFT values captured
// in-headset on 2026-12-02; shifts, not absolute controller positions.
// Keep existing UserData overrides as-is; these apply on fresh installs
// and when Gunslinger's in-game Reset is explicitly selected.
inline constexpr std::array<VrLivePoint,2> kVrLiveFactoryHipShifts{{
{-0.0183263f,-0.0672786f,-0.0730944f},
    {-0.0060837f,-0.0204533f,-0.1613186f}
}};
inline constexpr std::array<VrLivePoint,2> kVrLiveFactoryWheelShifts{{
    {0.1847760f,-0.1285917f,-0.2430545f},
    {0.1304891f,-0.0941269f,-0.2756978f}
}};
inline constexpr float kVrLiveFactoryPunchSpeed=4.3146534f;
inline constexpr std::array<PunchDirectionProfile,2> kVrLiveFactoryPunchProfiles=[] {
    std::array<PunchDirectionProfile,2> p{};
    p[0].calibrated=true;
    p[0].samples[0]={{0.0489810f,0.4034891f,-0.9136724f},{-0.0625409f,0.5192033f,-0.8523594f}};
    p[0].samples[1]={{0.0517070f,0.5520941f,-0.8321769f},{-0.0611073f,0.6491615f,-0.7581922f}};
    p[0].samples[2]={{0.1985694f,0.4180488f,-0.8864566f},{0.1095219f,0.4702791f,-0.8756955f}};
    p[0].samples[3]={{-0.0174516f,0.2259796f,-0.9739757f},{-0.1433050f,0.2371137f,-0.9608542f}};
    p[0].samples[4]={{-0.1906091f,0.4683283f,-0.8627496f},{-0.3669768f,0.5918300f,-0.7176805f}};
    p[0].samples[5]={{0.0132373f,0.6527873f,-0.7574255f},{-0.1077024f,0.6994860f,-0.7064840f}};
    p[0].samples[6]={{0.2740555f,0.6062186f,-0.7465873f},{0.1517719f,0.7430810f,-0.6517637f}};
    p[0].samples[7]={{0.4322316f,0.3538020f,-0.8294577f},{0.3231690f,0.4164442f,-0.8497859f}};
    p[0].samples[8]={{0.2980897f,0.1235218f,-0.9465120f},{0.1348256f,0.1087111f,-0.9848878f}};
    p[0].samples[9]={{-0.0730489f,0.0274648f,-0.9969501f},{-0.2375237f,-0.0624580f,-0.9693717f}};
    p[0].samples[10]={{-0.3590211f,0.1706464f,-0.9175966f},{-0.5272133f,0.1325697f,-0.8393279f}};
    p[0].samples[11]={{-0.3499060f,0.4683305f,-0.8113152f},{-0.5251626f,0.4818945f,-0.7014142f}};
    p[0].samples[12]={{-0.1959640f,0.6424288f,-0.7408666f},{-0.3336385f,0.7222474f,-0.6058416f}};
    p[1].calibrated=true;
    p[1].samples[0]={{-0.0489810f,0.4034891f,-0.9136724f},{0.0625409f,0.5192033f,-0.8523594f}};
    p[1].samples[1]={{-0.0517070f,0.5520941f,-0.8321769f},{0.0611073f,0.6491615f,-0.7581922f}};
    p[1].samples[2]={{0.1906091f,0.4683283f,-0.8627496f},{0.3669768f,0.5918300f,-0.7176805f}};
    p[1].samples[3]={{0.0174516f,0.2259796f,-0.9739757f},{0.1433050f,0.2371137f,-0.9608542f}};
    p[1].samples[4]={{-0.1985694f,0.4180488f,-0.8864566f},{-0.1095219f,0.4702791f,-0.8756955f}};
    p[1].samples[5]={{-0.0132373f,0.6527873f,-0.7574255f},{0.1077024f,0.6994860f,-0.7064840f}};
    p[1].samples[6]={{0.1959640f,0.6424288f,-0.7408666f},{0.3336385f,0.7222474f,-0.6058416f}};
    p[1].samples[7]={{0.3499060f,0.4683305f,-0.8113152f},{0.5251626f,0.4818945f,-0.7014142f}};
    p[1].samples[8]={{0.3590211f,0.1706464f,-0.9175966f},{0.5272133f,0.1325697f,-0.8393279f}};
    p[1].samples[9]={{0.0730489f,0.0274648f,-0.9969501f},{0.2375237f,-0.0624580f,-0.9693717f}};
    p[1].samples[10]={{-0.2980897f,0.1235218f,-0.9465120f},{-0.1348256f,0.1087111f,-0.9848878f}};
    p[1].samples[11]={{-0.4322316f,0.3538020f,-0.8294577f},{-0.3231690f,0.4164442f,-0.8497859f}};
    p[1].samples[12]={{-0.2740555f,0.6062186f,-0.7465873f},{-0.1517719f,0.7430810f,-0.6517637f}};
    return p;
}();
enum class VrLiveMod : int {
    WeaponGrip, Gunslinger, PhysicalCrouch, Killtime,
    PhysicalGloryKills, HandFocus, Painsaw,
    HandsJump, BoxingGuard, Other, WeaponRecoil, TurnSpeed, DeathCounter, Stats
};
// "Has live settings" is NOT the same as "can be enabled/disabled".
// The three core mods stay available; only Physical Crouch and PAINSAW
// have ON/OFF checkboxes. Physical Glory Kills retains its desktop state
// but may still expose punch thresholds/hand controls in this menu.
inline constexpr bool vrLiveModEditable(VrLiveMod id) noexcept {
    return id==VrLiveMod::WeaponGrip||id==VrLiveMod::Gunslinger
        ||id==VrLiveMod::PhysicalCrouch||id==VrLiveMod::Killtime
        ||id==VrLiveMod::PhysicalGloryKills||id==VrLiveMod::Painsaw
        ||id==VrLiveMod::WeaponRecoil||id==VrLiveMod::TurnSpeed
        ||id==VrLiveMod::DeathCounter;
}
inline constexpr bool vrLiveModToggleable(VrLiveMod id) noexcept {
    return id==VrLiveMod::PhysicalCrouch||id==VrLiveMod::Painsaw
        ||id==VrLiveMod::DeathCounter;
}
inline constexpr bool vrLiveModAlwaysEnabled(VrLiveMod id) noexcept {
    return id==VrLiveMod::WeaponGrip||id==VrLiveMod::Gunslinger
        ||id==VrLiveMod::Killtime||id==VrLiveMod::TurnSpeed;
}
inline const char* vrLiveModLabel(VrLiveMod id) noexcept {
    switch(id){
        case VrLiveMod::WeaponGrip:return "Weapon Grip Calibration";
        case VrLiveMod::Gunslinger:return "Gunslinger";
        case VrLiveMod::PhysicalCrouch:return "Physical Crouch";
        case VrLiveMod::Killtime:return "KILLTIME";
        case VrLiveMod::PhysicalGloryKills:return "Physical Glory Kills";
        case VrLiveMod::HandFocus:return "Hand Focus";
        case VrLiveMod::Painsaw:return "PAINSAW";
        case VrLiveMod::WeaponRecoil:return "Weapon Stability";
case VrLiveMod::TurnSpeed:return "Smooth Turn Speed";
        case VrLiveMod::HandsJump:return "Hands Jump";
        case VrLiveMod::BoxingGuard:return "Boxing Guard";
        case VrLiveMod::DeathCounter:return "Campaign Deaths";
        case VrLiveMod::Stats:return "Stats";
        default:return "Other active mod";
    }
}
enum class VrLiveCapture : int {
    None,HipRight,HipLeft,WheelRight,WheelLeft,CrouchStanding,CrouchLowered
};
inline constexpr int vrLiveToggleIndex(VrLiveMod mod) {
    switch(mod){
        case VrLiveMod::WeaponGrip:return 0;
        case VrLiveMod::Gunslinger:return 1;
        case VrLiveMod::PhysicalCrouch:return 2;
        case VrLiveMod::Killtime:return 3;
        case VrLiveMod::PhysicalGloryKills:return 4;
        case VrLiveMod::Painsaw:return 5;
        default:return -1;
    }
}
struct VrLiveSettings {
    // -1 follows desktop startup status (and preserves existing defaults);
    // 0/1 is an explicit live menu override saved across sessions.
    // Slot 5 appended for PAINSAW; old five-slot saves still load.
    std::array<int,6> enabledOverrides{{-1,-1,1,-1,-1,1}}; // crouch + PAINSAW ON on fresh installs
    // Offset from the existing tracking-relative zones. On a fresh
    // installation inherit the owner's measured right/left hip centres;
    // an already-saved UserData file (including old zero shifts) wins.
    std::array<VrLivePoint,2> hipShift{kVrLiveFactoryHipShifts};
    std::array<VrLivePoint,2> wheelShift{kVrLiveFactoryWheelShifts};
    int gunslingerDiscDiameterCm{50}; // shared entry diameter; active sphere stays 64 cm
    float crouchStandDelta{0.f};
    float crouchLoweredDelta{-0.56f};
    bool crouchStandSaved{},crouchLoweredSaved{};
    int supportReleaseCm{20}; // outward extra distance, 0 = disabled
    bool gaussRequireTwoHandFire{true}; // Gauss trigger needs BOTH physical Grips and an acquired support point
    int gloryKillHz{40}; // KILLTIME factory default; 0 in legacy saves still inherits launcher Hz
    float smoothTurnSpeedDegreesPerSec{0.f}; // 0 inherits the desktop launcher speed
float punchSpeedMetersPerSec{kVrLiveFactoryPunchSpeed};
    std::array<PunchDirectionProfile,2> punchProfiles{kVrLiveFactoryPunchProfiles};
    int punchRingRadius{punchRingMaxRadius};
    int punchHands{2}; // 0 right, 1 left, 2 both
    bool deathCounterEnabled{}; // optional: never clutter the headset by default
    int deathCounterCorner{statsPixelPosition(8,102)}; // deaths: upper left
    bool deathStatisticsEnabled{};
    int deathStatisticsCorner{statsPixelPosition(8,56)};
    bool campaignTimerEnabled{};
    int campaignTimerCorner{statsPixelPosition(726,102)}; // times: upper right; saved values take priority
    bool sessionTimerEnabled{}; // session elapsed is NOT persisted, only this display preference
    int sessionTimerCorner{statsPixelPosition(726,56)};
    // Level readouts remain opt-in; records are stored separately.
    std::array<bool,3> levelDisplayEnabled{{false,false,false}};
    std::array<int,3> levelDisplayPosition{{statsPixelPosition(726,10),statsPixelPosition(726,148),statsPixelPosition(8,10)}};
    std::array<bool,5> killDisplayEnabled{{false,false,false,false,false}};
    std::array<int,5> killDisplayPosition{{statsPixelPosition(367,10),statsPixelPosition(367,56),statsPixelPosition(367,102),statsPixelPosition(367,148),statsPixelPosition(367,194)}};
    bool killStreakIndicator{true};
    bool levelSummaryEnabled{true};
    bool statsHudEnabled{false}; // no HUD display until explicitly chosen
};
// Native Sync Action pacing is inverse to the displayed speed: lower Hz
// gives a faster kill, higher Hz a slower one (30 = fast, 240 = slow).
// Legacy unset (0) starts at the new 40-Hz factory default.
inline int vrLiveStepKilltimeHz(int currentHz,bool slower) noexcept {
    const int current=currentHz==0?40:currentHz;
    return std::clamp(current+(slower?10:-10),30,240);
}
// Smooth turning is an OpenXR setting and changes immediately in VR.
// Zero means inherit the desktop launch value. Native snap angle is unaffected.
inline float vrLiveStepTurnSpeed(float saved,float desktop,int direction) noexcept {
    const float current=saved>0.f?saved:std::clamp(desktop,150.f,400.f);
    return std::clamp(current+(direction>0?25.f:-25.f),150.f,400.f);
}
inline constexpr VrLivePoint vrLiveHipDefaultCenter() { return {.315f,-.76f,.225f}; }
inline constexpr VrLivePoint vrLiveWheelDefaultCenter() { return {.20f,.09f,.3075f}; }
inline bool vrLiveValidPoint(VrLivePoint p) {
    return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z)
        &&p.x>=-.45f&&p.x<=.8f&&p.y>=-1.6f&&p.y<=.7f
        &&p.z>=-.9f&&p.z<=1.2f;
}
inline bool vrLiveValidShift(VrLivePoint p) {
    return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z)
        &&std::abs(p.x)<=.7f&&std::abs(p.y)<=.9f&&std::abs(p.z)<=1.f;
}
// Campaign and Session Deaths are independent counters and HUD displays.
// HUD positions are independent; overlap is permitted.
// Old 0..3 positions load unchanged; fine placement uses a 12 x 10 grid.
// Hidden counters continue collecting deaths unconditionally.
inline bool vrStatsEnabled(const VrLiveSettings& s,int item) noexcept {
    if(item==0)return s.deathCounterEnabled;
    if(item==1)return s.deathStatisticsEnabled;
    if(item==2)return s.campaignTimerEnabled;
    if(item==3)return s.sessionTimerEnabled;
    return item>=4&&item<7?s.levelDisplayEnabled[item-4]:item>=7&&item<12?s.killDisplayEnabled[item-7]:false;
}
inline int vrStatsCorner(const VrLiveSettings& s,int item) noexcept {
    if(item==0)return s.deathCounterCorner;
    if(item==1)return s.deathStatisticsCorner;
    if(item==2)return s.campaignTimerCorner;
    if(item==3)return s.sessionTimerCorner;
    return item>=4&&item<7?s.levelDisplayPosition[item-4]:item>=7&&item<12?s.killDisplayPosition[item-7]:-1;
}
inline constexpr const char* vrStatsLabel(int item) noexcept {
    switch(item){
        case 0:return "Campaign Deaths";
        case 1:return "Session Deaths";
        case 2:return "Campaign Run Timer";
        case 3:return "Session Timer";
        case 4:return "Level Time";
        case 5:return "Best Time";
        case 6:return "Level Deaths";
        case 7:return "Kills";
        case 8:return "Session Kills";
        case 9:return "Campaign Kills";
        case 10:return "Lifetime Kills";
        case 11:return "Best Kills";
        default:return "Unknown Stat";
    }
}
// Use the actual HUD panel rectangles, not only a cell ID, to prevent
// closely-spaced positions from accidentally drawing over each other.
inline constexpr int kVrStatsItemCount=12;
inline constexpr bool vrStatsPositionsOverlap(int first,int firstPosition,
    int second,int secondPosition) noexcept {
    if(first<0||first>=kVrStatsItemCount
        ||second<0||second>=kVrStatsItemCount
        ||!statsPositionValid(firstPosition)
        ||!statsPositionValid(secondPosition))return false;
    // Reserve the maximum compact text footprint, so expanding counters do
    // not collide with another saved counter as numbers grow.
    constexpr int w=statsCompactMaxWidth,h=statsCompactHeight;
    const int x1=statsCompactAnchoredX(statsPanelX(firstPosition,960,statsCompactReferenceWidth),w);
    const int x2=statsCompactAnchoredX(statsPanelX(secondPosition,960,statsCompactReferenceWidth),w);
    const int y1=statsPanelY(firstPosition,720,h),y2=statsPanelY(secondPosition,720,h);
    return x1<x2+w&&x2<x1+w&&y1<y2+h&&y2<y1+h;
}
inline bool vrStatsSetEnabled(VrLiveSettings& s,int item,bool on) noexcept {
    if(item<0||item>=kVrStatsItemCount)return false;
    if(item==0)s.deathCounterEnabled=on;
    else if(item==1)s.deathStatisticsEnabled=on;
    else if(item==2)s.campaignTimerEnabled=on;
    else if(item==3)s.sessionTimerEnabled=on;
    else if(item<7)s.levelDisplayEnabled[item-4]=on;
    else s.killDisplayEnabled[item-7]=on;
    return true;
}
// Global HUD visibility is independent of the saved counter selection.
inline bool vrStatsHasLayout(const VrLiveSettings& s) noexcept {
    for(int i=0;i<kVrStatsItemCount;++i)if(vrStatsEnabled(s,i))return true;
    return false;
}
// Ordinary display changes never close the Mod Menu. Only a successful
// confirmed DEV Reset All does; failed writes and per-item resets stay open.
inline constexpr bool vrStatsMenuShouldClose(bool dev,int action,
    bool persistedSuccessfully) noexcept {
    return dev&&action==131&&persistedSuccessfully;
}
inline bool vrStatsSetCorner(VrLiveSettings& s,int item,int corner) noexcept {
    if(item<0||item>=kVrStatsItemCount||!statsPositionValid(corner))return false;
    if(item==0)s.deathCounterCorner=corner;
    else if(item==1)s.deathStatisticsCorner=corner;
    else if(item==2)s.campaignTimerCorner=corner;
    else if(item==3)s.sessionTimerCorner=corner;
    else if(item<7)s.levelDisplayPosition[item-4]=corner;
    else s.killDisplayPosition[item-7]=corner;
    return true;
}
inline bool vrLiveEffectiveEnabled(const VrLiveSettings& s,
    VrLiveMod mod,bool desktopStartupEnabled) {
    if(mod==VrLiveMod::DeathCounter)return s.deathCounterEnabled;
    // Ignore legacy OFF entries for core features. Keep the old six-field
    // save format readable instead of silently rewriting UserData.
    if(vrLiveModAlwaysEnabled(mod))return true;
    if(!vrLiveModToggleable(mod))return desktopStartupEnabled;
    const int index=vrLiveToggleIndex(mod);
    return index<0 ? desktopStartupEnabled
       :s.enabledOverrides[static_cast<size_t>(index)]<0
        ?desktopStartupEnabled
        :s.enabledOverrides[static_cast<size_t>(index)]==1;
}
inline bool vrLiveSetEnabled(VrLiveSettings& s,VrLiveMod mod,bool on) {
    if(mod==VrLiveMod::DeathCounter)return vrStatsSetEnabled(s,0,on);
    if(!vrLiveModToggleable(mod))return false;
    const int index=vrLiveToggleIndex(mod);
    if(index<0)return false;
    s.enabledOverrides[static_cast<size_t>(index)]=on?1:0;
    return true;
}
struct VrPainsawModes {
    bool triggerThrottle{},legacyMotion{};
};
// OFF must return to native chainsaw timing: neither the new trigger-based
// PAINSAW nor the older motion-only modifier may remain active. Respect
// explicit live OFF even when the desktop setup has either/both enabled.
inline VrPainsawModes vrLivePainsawModes(
    const VrLiveSettings& settings,bool desktopTrigger,bool desktopMotion) {
    const bool enabled=vrLiveEffectiveEnabled(settings,VrLiveMod::Painsaw,
        desktopTrigger||desktopMotion);
    return {enabled&&(desktopTrigger||!desktopMotion),
            enabled&&desktopMotion};
}
// Restore ONLY Gunslinger hip/wheel placement, not KILLTIME, crouch,
// enabled overrides, weapon grip positions or any other saved settings.
inline void vrLiveResetGunslingerPositions(VrLiveSettings& s) noexcept {
    s.hipShift=kVrLiveFactoryHipShifts;
    s.wheelShift=kVrLiveFactoryWheelShifts;
    s.gunslingerDiscDiameterCm=50;
}
inline int vrLiveStepSupportRelease(int cm,int direction) noexcept {
    return std::clamp(cm+(direction<0?-5:5),0,60);
}
inline bool vrLiveValidSettings(const VrLiveSettings& s) {
    if(s.supportReleaseCm<0||s.supportReleaseCm>60||s.supportReleaseCm%5)return false;
    if(s.gunslingerDiscDiameterCm<30||s.gunslingerDiscDiameterCm>64)return false;
    for(int value:s.enabledOverrides)if(value < -1||value > 1)return false;
    if(!statsPositionValid(s.deathCounterCorner))return false;
    if(!statsPositionValid(s.deathStatisticsCorner))return false;
    if(!statsPositionValid(s.campaignTimerCorner))return false;
    if(!statsPositionValid(s.sessionTimerCorner))return false;
    for(const int position:s.levelDisplayPosition)
        if(!statsPositionValid(position))return false;
    for(const int position:s.killDisplayPosition)if(!statsPositionValid(position))return false;
    for(const auto& p:s.hipShift)if(!vrLiveValidShift(p))return false;
    for(const auto& p:s.wheelShift)if(!vrLiveValidShift(p))return false;
    return std::isfinite(s.crouchStandDelta)
        &&std::isfinite(s.crouchLoweredDelta)
        &&s.crouchStandDelta>=-1.5f&&s.crouchStandDelta<=1.5f
        &&s.crouchLoweredDelta>=-1.5f&&s.crouchLoweredDelta<=1.5f
        &&(!s.crouchStandSaved||!s.crouchLoweredSaved
            ||s.crouchStandDelta-s.crouchLoweredDelta>=.18f)
        &&(s.gloryKillHz==0||(s.gloryKillHz>=30&&s.gloryKillHz<=240))
        &&std::isfinite(s.punchSpeedMetersPerSec)
        &&s.punchSpeedMetersPerSec>=.5f&&s.punchSpeedMetersPerSec<=5.f
        &&punchProfileValid(s.punchProfiles[0])&&punchProfileValid(s.punchProfiles[1])
        &&s.punchRingRadius>=punchRingMinRadius&&s.punchRingRadius<=punchRingMaxRadius
        &&s.punchHands>=0&&s.punchHands<=2
        &&std::isfinite(s.smoothTurnSpeedDegreesPerSec)
        &&(s.smoothTurnSpeedDegreesPerSec==0.f
            ||(s.smoothTurnSpeedDegreesPerSec>=150.f&&s.smoothTurnSpeedDegreesPerSec<=400.f));
}
inline VrLivePoint vrLiveShiftedPoint(VrLivePoint p,VrLivePoint shift) {
    return {p.x+shift.x,p.y+shift.y,p.z+shift.z};
}
// Entry is the existing body-local upright cylinder. Once occupied, its
// retention volume is a fixed 64 cm sphere, independent of entry size.
// OpenXR local +Z is rearward. The saved anchor stays unchanged.
inline constexpr int vrLiveDiscStep(int cm,int direction) noexcept {
    return std::clamp(cm+2*direction,30,64);
}
inline constexpr float vrLiveZoneRadius(bool expanded=false,int diameterCm=50) noexcept {
    return expanded?.32f:float(std::clamp(diameterCm,30,64))*.005f;
}
inline constexpr float vrLiveZoneForwardDepth() noexcept { return .03f; }
inline constexpr float vrLiveZoneRearDepth() noexcept { return .34f; }
inline constexpr float vrLiveZoneDepth() noexcept {
    return vrLiveZoneForwardDepth()+vrLiveZoneRearDepth();
}
inline constexpr float vrLiveZoneAxialCenter() noexcept {
    return (vrLiveZoneRearDepth()-vrLiveZoneForwardDepth())*.5f;
}
inline bool vrLiveZoneInside(VrLivePoint p,VrLivePoint c,bool expanded,
                             float axialOffset=0.f,int diameterCm=50) noexcept {
    const float x=p.x-c.x,y=p.y-c.y,z=p.z-c.z,r=vrLiveZoneRadius(expanded,diameterCm);
    if(expanded){
        const float dz=z-axialOffset;
        return x*x+y*y+dz*dz<=r*r;
    }
    return x*x+y*y<=r*r&&z>=-vrLiveZoneForwardDepth()&&z<=vrLiveZoneRearDepth();
}
struct VrLiveZoneLatch {
    bool inside{},waitForEntryClear{};
    VrLivePoint entryOffset{};
};
inline bool vrLiveUpdateZone(VrLiveZoneLatch& state,VrLivePoint p,VrLivePoint c,
                            bool tracked=true,int diameterCm=50) noexcept {
    if(!tracked||!std::isfinite(p.x)||!std::isfinite(p.y)||!std::isfinite(p.z)
        ||!std::isfinite(c.x)||!std::isfinite(c.y)||!std::isfinite(c.z)){
        state={};return false;
    }
    const bool entry=vrLiveZoneInside(p,c,false,0.f,diameterCm);
    if(state.inside){
        if(vrLiveZoneInside(p,vrLiveShiftedPoint(c,state.entryOffset),true))return true;
        state={};
        // Sphere and cylinder are not nested. Do not reopen immediately if
        // the exit point is still inside the entry cylinder.
        state.waitForEntryClear=entry;
        return false;
    }
    if(state.waitForEntryClear){
        if(!entry)state={};
        return false;
    }
    if(!entry)return false;
    // Freeze the full hand entry offset in zone-local coordinates.
    // It follows the anchor, never the moving hand, until exit.
    state.inside=true;
    state.entryOffset={p.x-c.x,p.y-c.y,p.z-c.z};
    return true;
}
inline bool vrLiveHipInside(VrLivePoint p,bool expanded,VrLivePoint shift){
    return vrLiveZoneInside(p,vrLiveShiftedPoint(vrLiveHipDefaultCenter(),shift),expanded);
}
inline bool vrLiveWheelInside(VrLivePoint p,bool expanded,VrLivePoint shift){
    return vrLiveZoneInside(p,vrLiveShiftedPoint(vrLiveWheelDefaultCenter(),shift),expanded);
}
// Gunslinger calibration previews use the same head-relative zone coordinates
// as live detection. During a Grip drag only the temporary draft changes.
inline constexpr bool vrLiveZoneSaveLeft(VrLiveCapture target) noexcept {
    return target==VrLiveCapture::HipLeft||target==VrLiveCapture::WheelLeft;
}
inline constexpr bool vrLiveIsGunslingerCapture(VrLiveCapture target) noexcept {
    return target==VrLiveCapture::HipRight||target==VrLiveCapture::HipLeft
        ||target==VrLiveCapture::WheelRight||target==VrLiveCapture::WheelLeft;
}
inline VrLivePoint vrLiveZoneCenter(const VrLiveSettings& s,VrLiveCapture target) noexcept {
    if(!vrLiveIsGunslingerCapture(target))return {};
    const bool hip=target==VrLiveCapture::HipRight||target==VrLiveCapture::HipLeft;
    const int side=(target==VrLiveCapture::HipLeft||target==VrLiveCapture::WheelLeft)?1:0;
    return vrLiveShiftedPoint(hip?vrLiveHipDefaultCenter():vrLiveWheelDefaultCenter(),
        hip?s.hipShift[side]:s.wheelShift[side]);
}
// Experimental rigid Gunslinger frame. Raw physical yaw only: joystick
// turns and native camera/body catch-up never enter this state.
struct VrSpatialZoneLock {
    bool valid{};
    float yaw{},sine{},cosine{1.f};
    float adaptiveDwell{},adaptiveSpeed{},adaptiveNeutral{};
    unsigned adaptiveRange{};
    std::uint64_t adaptiveLastMs{};
};
inline float vrSpatialWrap(float a) noexcept {
    return std::remainder(a,360.f);
}
inline void vrSpatialUpdate(VrSpatialZoneLock& frame,float headYaw,float limit) noexcept {
    if(!std::isfinite(headYaw))return;
    limit=std::clamp(limit,30.f,90.f);
    if(!frame.valid){frame.valid=true;frame.yaw=vrSpatialWrap(headYaw);}
    const float residual=vrSpatialWrap(headYaw-frame.yaw);
    frame.yaw=vrSpatialWrap(frame.yaw+residual-std::clamp(residual,-limit,limit));
    const float radians=frame.yaw*.01745329251994329577f;
    frame.sine=std::sin(radians);frame.cosine=std::cos(radians);
}
// Provisional V8 comparison only. Do not change the rigid policy.
inline void vrSpatialAdaptiveUpdate(VrSpatialZoneLock& f,float head,std::uint64_t now) noexcept {
    if(!std::isfinite(head))return;
    if(!f.valid){f={};f.valid=true;f.yaw=f.adaptiveNeutral=vrSpatialWrap(head);f.adaptiveLastMs=now;}
    const float dt=now>=f.adaptiveLastMs?std::min(.05f,float(now-f.adaptiveLastMs)*.001f):0.f;
    f.adaptiveLastMs=now;
    const float delta=vrSpatialWrap(head-f.yaw),magnitude=std::abs(delta);
    const bool returning=std::abs(vrSpatialWrap(head-f.adaptiveNeutral))<=10.f&&std::abs(vrSpatialWrap(f.adaptiveNeutral-f.yaw))>1.f;
    const unsigned range=returning?3u:magnitude>85.f?2u:magnitude>70.f?1u:0u;
    if(range!=f.adaptiveRange){f.adaptiveRange=range;f.adaptiveDwell=0.f;f.adaptiveSpeed=0.f;}
    f.adaptiveDwell+=dt;
    const bool bypass=magnitude>=90.f;
    const float delay=range==1?2.5f:.15f;
    const float target=returning?vrSpatialWrap(f.adaptiveNeutral-f.yaw):delta-std::clamp(delta,-75.f,75.f);
    if(range&&(bypass||f.adaptiveDwell>=delay)){
        const float initial=range==1?5.f:90.f,maximum=range==1?35.f:range==2?240.f:90.f;
        f.adaptiveSpeed=std::min(maximum,std::max(initial,f.adaptiveSpeed)+maximum*dt);
        f.yaw=vrSpatialWrap(f.yaw+std::clamp(target,-f.adaptiveSpeed*dt,f.adaptiveSpeed*dt));
    }else f.adaptiveSpeed=0.f;
    const float radians=f.yaw*.01745329251994329577f;
    f.sine=std::sin(radians);f.cosine=std::cos(radians);
}
inline VrLivePoint vrSpatialToLocal(const VrSpatialZoneLock& f,VrLivePoint p) noexcept {
    return {f.cosine*p.x-f.sine*p.z,p.y,f.sine*p.x+f.cosine*p.z};
}
inline VrLivePoint vrSpatialToTracking(const VrSpatialZoneLock& f,VrLivePoint p) noexcept {
    return {f.cosine*p.x+f.sine*p.z,p.y,-f.sine*p.x+f.cosine*p.z};
}
inline bool vrLiveUpdateZoneDraft(VrLivePoint& draft,bool gripHeld,bool tracked,
                                  VrLivePoint controllerRelative,VrLiveCapture target) noexcept {
    // On the FIRST valid tracked Grip frame, the preview immediately
    // SNAPS to the tracked controller grip centre (zero carried offset).
    // While held it follows each new controller pose. On release the
    // caller leaves this last draft untouched. Save validation is separate;
    // an out-of-range preview is allowed visually but cannot be committed.
    if(!vrLiveIsGunslingerCapture(target)||!gripHeld||!tracked
        ||!std::isfinite(controllerRelative.x)
        ||!std::isfinite(controllerRelative.y)
        ||!std::isfinite(controllerRelative.z))return false;
    draft=controllerRelative;
    return true;
}
// Freeze preview entry state on Grip release; no cue until a genuine
// outside-to-inside crossing. Reuse gameplay bounds/hysteresis exactly.
struct VrZonePreviewCue { bool sampled{},inside{}; VrLiveZoneLatch zone{}; };
inline bool vrLiveZonePreviewEnter(VrZonePreviewCue& state,VrLiveCapture target,
    VrLivePoint draft,VrLivePoint hand,bool gripHeld,bool tracked,int diameterCm=50) noexcept {
    if(!tracked||gripHeld||!vrLiveIsGunslingerCapture(target)
        ||!std::isfinite(hand.x)||!std::isfinite(hand.y)||!std::isfinite(hand.z)
        ||!std::isfinite(draft.x)||!std::isfinite(draft.y)||!std::isfinite(draft.z)){
        state={};return false;
    }
    const bool inside=vrLiveUpdateZone(state.zone,hand,draft,true,diameterCm);
    const bool entry=state.sampled&&!state.inside&&inside;
    state.sampled=true;state.inside=inside;
    return entry;
}
inline bool vrLiveCapturePoint(VrLiveSettings& s,VrLiveCapture target,
                               VrLivePoint handRelative,float headDelta){
    if(target==VrLiveCapture::CrouchStanding){
        if(!std::isfinite(headDelta)||headDelta < -1.5f ||headDelta>1.5f
           ||(s.crouchLoweredSaved
                &&headDelta-s.crouchLoweredDelta<.18f))return false;
        s.crouchStandDelta=headDelta;s.crouchStandSaved=true;return true;
    }
    if(target==VrLiveCapture::CrouchLowered){
        if(!std::isfinite(headDelta)||headDelta < -1.5f ||headDelta>1.5f
           ||headDelta>s.crouchStandDelta-.18f)return false;
        s.crouchLoweredDelta=headDelta;s.crouchLoweredSaved=true;return true;
    }
    if(!vrLiveValidPoint(handRelative))return false;
    const bool hip=target==VrLiveCapture::HipRight||target==VrLiveCapture::HipLeft;
    const bool wheel=target==VrLiveCapture::WheelRight||target==VrLiveCapture::WheelLeft;
    if(!hip&&!wheel)return false;
    const int side=(target==VrLiveCapture::HipLeft
        ||target==VrLiveCapture::WheelLeft)?1:0;
    const auto center=hip?vrLiveHipDefaultCenter():vrLiveWheelDefaultCenter();
    const VrLivePoint shift{handRelative.x-center.x,
        handRelative.y-center.y,handRelative.z-center.z};
    if(!vrLiveValidShift(shift))return false;
    (hip?s.hipShift:s.wheelShift)[side]=shift;
    return true;
}
inline float vrLiveCrouchEntry(const VrLiveSettings& s){
    if(!s.crouchLoweredSaved)return -.28f; // preserve native default
    return .5f*(s.crouchStandDelta+s.crouchLoweredDelta);
}
inline float vrLiveCrouchExit(const VrLiveSettings& s){
    if(!s.crouchLoweredSaved)return -.20f;
    return vrLiveCrouchEntry(s)+.08f;
}
inline bool vrLiveLoad(const std::string& path,VrLiveSettings& out){
    namespace fs=std::filesystem;
    std::error_code ec;
    if(!fs::exists(path,ec)||ec)return !ec;
    if(fs::file_size(path,ec)>8192u||ec)return false;
    std::ifstream f(path);
    if(!f)return false;
    VrLiveSettings next{};
    std::string name,line;
    int schema=0;
    while(std::getline(f,line)){
        if(line.empty()||line[0]=='#')continue;
        std::istringstream row(line);
        if(!(row>>name))continue;
        if(name=="schema"){if(!(row>>schema)||schema!=1)return false;}
        else if(name=="hip_right"||name=="hip_left"||name=="wheel_right"||name=="wheel_left"){
            VrLivePoint p{};std::string trailing;
            if(!(row>>p.x>>p.y>>p.z)||(row>>trailing))return false;
            const int side=name.find("left")!=std::string::npos?1:0;
            (name.find("hip_")==0?next.hipShift:next.wheelShift)[side]=p;
        }else if(name=="standing"||name=="lowered"){
            float value{};int valid{};std::string trailing;
            if(!(row>>valid>>value)||(row>>trailing)||(valid!=0&&valid!=1))return false;
            (name=="standing"?next.crouchStandSaved:next.crouchLoweredSaved)=valid!=0;
            (name=="standing"?next.crouchStandDelta:next.crouchLoweredDelta)=value;
        }else if(name=="enabled"){
            // Backward compatible: existing UserData files have 5 toggles;
            // PAINSAW is appended as a sixth and defaults to desktop state.
            int value{};size_t count=0;
            while(row>>value){
                if(count>=next.enabledOverrides.size())return false;
                next.enabledOverrides[count++]=value;
            }
            if(!row.eof()||(count!=5&&count!=6))return false;
            if(count==5)next.enabledOverrides[5]=-1; // preserve legacy desktop PAINSAW selection
        }else if(name=="gunslinger_disc_cm"){
            std::string extra;if(!(row>>next.gunslingerDiscDiameterCm)||(row>>extra))return false;
        }else if(name=="support_release_cm"){
            std::string extra;if(!(row>>next.supportReleaseCm)||(row>>extra))return false;
        }else if(name=="gauss_two_hand_fire"){
            int required{};std::string extra;
            if(!(row>>required)||(required!=0&&required!=1)||(row>>extra))return false;
            next.gaussRequireTwoHandFire=required!=0;
        }else if(name=="killtime_hz"){if(!(row>>next.gloryKillHz))return false;}
        else if(name=="punch_speed"){if(!(row>>next.punchSpeedMetersPerSec))return false;}
        else if(name=="punch_ring"){if(!(row>>next.punchRingRadius))return false;}
        else if(name=="punch_profile"){
            int hand{},index{};PunchDirectionSample q{};std::string extra;
            if(!(row>>hand>>index>>q.position.x>>q.position.y>>q.position.z>>q.direction.x>>q.direction.y>>q.direction.z)
                ||(row>>extra)||hand<0||hand>1||index<0||index>=punchTargetCount||!punchSampleValid(q))return false;
            next.punchProfiles[hand].samples[index]=q;
            next.punchProfiles[hand].calibrated=true;
        }
        else if(name=="punch_hands"){if(!(row>>next.punchHands))return false;}
        else if(name=="smooth_turn_speed"){if(!(row>>next.smoothTurnSpeedDegreesPerSec))return false;}
        else if(name=="death_counter_enabled"){
            int enabled{};std::string extra;
            if(!(row>>enabled)||(enabled!=0&&enabled!=1)||(row>>extra))return false;
            next.deathCounterEnabled=enabled!=0;
        }else if(name=="death_counter_corner"){
            std::string extra;
            if(!(row>>next.deathCounterCorner)||(row>>extra))return false;
        }else if(name=="death_statistics_enabled"||name=="campaign_timer_enabled"
            ||name=="session_timer_enabled"){
            int enabled{};std::string extra;
            if(!(row>>enabled)||(enabled!=0&&enabled!=1)||(row>>extra))return false;
            (name=="death_statistics_enabled"?next.deathStatisticsEnabled
                :name=="campaign_timer_enabled"?next.campaignTimerEnabled
                :next.sessionTimerEnabled)=enabled!=0;
        }else if(name=="death_statistics_corner"||name=="campaign_timer_corner"
            ||name=="session_timer_corner"){
            int corner{};std::string extra;
            if(!(row>>corner)||(row>>extra))return false;
            (name=="death_statistics_corner"?next.deathStatisticsCorner
                :name=="campaign_timer_corner"?next.campaignTimerCorner
                :next.sessionTimerCorner)=corner;
        }else if(name=="level_time_enabled"||name=="level_best_enabled"
            ||name=="level_deaths_enabled"){
            int value{};std::string extra;
            if(!(row>>value)||(value!=0&&value!=1)||(row>>extra))return false;
            next.levelDisplayEnabled[name=="level_time_enabled"?0:
                name=="level_best_enabled"?1:2]=value!=0;
        }else if(name=="level_time_position"||name=="level_best_position"
            ||name=="level_deaths_position"){
            int value{};std::string extra;
            if(!(row>>value)||(row>>extra))return false;
            next.levelDisplayPosition[name=="level_time_position"?0:
                name=="level_best_position"?1:2]=value;
        }else if(name=="kill_display"){
            int index{},on{},position{};std::string extra;
            if(!(row>>index>>on>>position)||index<0||index>=5||(on!=0&&on!=1)||(row>>extra))return false;
            next.killDisplayEnabled[index]=on!=0;next.killDisplayPosition[index]=position;
        }else if(name=="stats_hud_enabled"){
            int on{};std::string extra;
            if(!(row>>on)||(on!=0&&on!=1)||(row>>extra))return false;
            next.statsHudEnabled=on!=0;
        }else if(name=="level_summary"){
            int on{};std::string extra;
            if(!(row>>on)||(on!=0&&on!=1)||(row>>extra))return false;
            next.levelSummaryEnabled=on!=0;
        }else if(name=="kill_streak"){
            int on{};std::string extra;
            if(!(row>>on)||(on!=0&&on!=1)||(row>>extra))return false;
            next.killStreakIndicator=on!=0;
        }else return false;
    }
    if(f.bad()||schema!=1)return false;
    if(!vrLiveValidSettings(next))return false;
    out=next;
    return true;
}
// Loading a missing settings file is intentionally successful elsewhere.
// A ranked run, however, needs a real persisted, nonempty HUD layout.
inline bool vrStatsHasSavedLayout(const std::string& path){
    std::error_code ec;
    if(!std::filesystem::is_regular_file(path,ec)||ec)return false;
    VrLiveSettings saved{};
    return vrLiveLoad(path,saved)&&vrStatsHasLayout(saved);
}
inline bool vrLiveSave(const std::string& path,const VrLiveSettings& s){
    if(!vrLiveValidSettings(s))return false;
    namespace fs=std::filesystem;
    const fs::path dest(path),tmp(path+".tmp");
    std::error_code ec;
    if(!dest.parent_path().empty()){
        fs::create_directories(dest.parent_path(),ec);
        if(ec)return false;
    }
    std::ofstream out(tmp,std::ios::trunc);
    if(!out)return false;
    out<<std::fixed<<std::setprecision(7)<<"schema 1\n";
    out<<"enabled";
    for(int value:s.enabledOverrides)out<<' '<<value;
    out<<'\n';
    auto point=[&](const char* name,VrLivePoint p){
        out<<name<<' '<<p.x<<' '<<p.y<<' '<<p.z<<'\n';
    };
    point("hip_right",s.hipShift[0]);point("hip_left",s.hipShift[1]);
    point("wheel_right",s.wheelShift[0]);point("wheel_left",s.wheelShift[1]);
    out<<"gauss_two_hand_fire "<<(s.gaussRequireTwoHandFire?1:0)<<'\n';
    out<<"standing "<<s.crouchStandSaved<<' '<<s.crouchStandDelta<<'\n'
       <<"lowered "<<s.crouchLoweredSaved<<' '<<s.crouchLoweredDelta<<'\n'
       <<"killtime_hz "<<s.gloryKillHz<<'\n'
       <<"punch_speed "<<s.punchSpeedMetersPerSec<<'\n'
       <<"punch_hands "<<s.punchHands<<'\n'
       <<"smooth_turn_speed "<<s.smoothTurnSpeedDegreesPerSec<<'\n'
       <<"death_counter_enabled "<<(s.deathCounterEnabled?1:0)<<'\n'
       <<"death_counter_corner "<<s.deathCounterCorner<<'\n'
       <<"death_statistics_enabled "<<(s.deathStatisticsEnabled?1:0)<<'\n'
       <<"death_statistics_corner "<<s.deathStatisticsCorner<<'\n'
       <<"campaign_timer_enabled "<<(s.campaignTimerEnabled?1:0)<<'\n'
       <<"campaign_timer_corner "<<s.campaignTimerCorner<<'\n'
       <<"session_timer_enabled "<<(s.sessionTimerEnabled?1:0)<<'\n'
       <<"session_timer_corner "<<s.sessionTimerCorner<<'\n'
       <<"level_time_enabled "<<(s.levelDisplayEnabled[0]?1:0)<<'\n'
       <<"level_time_position "<<s.levelDisplayPosition[0]<<'\n'
       <<"level_best_enabled "<<(s.levelDisplayEnabled[1]?1:0)<<'\n'
       <<"level_best_position "<<s.levelDisplayPosition[1]<<'\n'
       <<"level_deaths_enabled "<<(s.levelDisplayEnabled[2]?1:0)<<'\n'
       <<"level_deaths_position "<<s.levelDisplayPosition[2]<<'\n';
    for(int i=0;i<5;++i)out<<"kill_display "<<i<<' '<<(s.killDisplayEnabled[i]?1:0)<<' '<<s.killDisplayPosition[i]<<'\n';
    out<<"gunslinger_disc_cm "<<s.gunslingerDiscDiameterCm<<'\n';
    out<<"support_release_cm "<<s.supportReleaseCm<<'\n';
    out<<"punch_ring "<<s.punchRingRadius<<'\n';
    for(int hand=0;hand<2;++hand)if(s.punchProfiles[hand].calibrated)
        for(int i=0;i<punchTargetCount;++i){
            const auto& q=s.punchProfiles[hand].samples[i];
            out<<"punch_profile "<<hand<<' '<<i<<' '<<q.position.x<<' '<<q.position.y<<' '<<q.position.z<<' '<<q.direction.x<<' '<<q.direction.y<<' '<<q.direction.z<<'\n';
        }
    out<<"kill_streak "<<(s.killStreakIndicator?1:0)<<'\n';
    out<<"stats_hud_enabled "<<(s.statsHudEnabled?1:0)<<'\n';
    out<<"level_summary "<<(s.levelSummaryEnabled?1:0)<<'\n';
    out.flush();
    if(!out){out.close();fs::remove(tmp,ec);return false;}
    out.close();
#ifdef _WIN32
    if(!MoveFileExW(tmp.wstring().c_str(),dest.wstring().c_str(),
        MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){
        fs::remove(tmp,ec);return false;
    }
#else
    fs::rename(tmp,dest,ec);
    if(ec){fs::remove(tmp);return false;}
#endif
    return true;
}
} // namespace kharvox
