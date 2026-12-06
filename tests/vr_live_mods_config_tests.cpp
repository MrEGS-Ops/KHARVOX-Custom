#include "../src/openxr/TorsoResearchPolicy.h"
#include "../src/openxr/HeadshotResearchPolicy.h"
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif
#include "../src/openxr/VrLiveModsConfig.h"
#include "../src/openxr/VrRadialGeometry.h"
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
    {using namespace kharvox;
    float yaw=0.f;assert(torsoResearch::hipReference(.40f,0.f,0.f,.65f,.65f,yaw)&&std::abs(yaw)<.01f);
    assert(!torsoResearch::hipReference(.05f,0.f,0.f,.65f,.65f,yaw));
    assert(torsoResearch::referenceAction(4,5.f,35.f,0.f,0.f));
    assert(torsoResearch::referenceAction(5,5.f,5.f,0.f,.8f));
    assert(torsoResearch::renderMotionLead(100.f,98.f,2.f,10));
    assert(!torsoResearch::renderMotionLead(100.f,0.f,100.f,10));
    assert(!torsoResearch::renderMotionLead(100.f,100.f,30.f,10));
    assert(!torsoResearch::referenceAction(4,35.f,35.f,0.f,0.f));
    assert(!torsoResearch::referenceAction(1,45.f,30.f,0.f,0.f));
    assert(torsoResearch::bodyLead({1.f,5.f,40.f,90.f,35.f,0.f,0.f},{10,10,10,10,10,10,0}));
    assert(!torsoResearch::bodyLead({1.f,67.f,95.f,177.f,5.f,0.f,0.f},{10,10,10,10,10,10,0}));
    assert(headshotResearch::expectedKills(3,true)==2&&headshotResearch::expectedKills(3)==1);
    assert(headshotResearch::focusedLead(4936)&&headshotResearch::focusedLead(4940)&&!headshotResearch::focusedLead(15528));}

    using namespace kharvox;
    VrSpatialZoneLock frame{};
    vrSpatialUpdate(frame,0,75);
    vrSpatialUpdate(frame,60,75);
    assert(frame.valid&&std::abs(frame.yaw)<.001f);
    vrSpatialUpdate(frame,100,75);
    assert(std::abs(frame.yaw-25)<.001f);
    vrSpatialUpdate(frame,25,75);
    assert(std::abs(frame.yaw-25)<.001f);
    for(int a=30;a<=1080;a+=5){
        vrSpatialUpdate(frame,vrSpatialWrap(float(a)),75);
        assert(std::abs(vrSpatialWrap(float(a)-frame.yaw))<=75.001f);
    }
    const VrLivePoint p{.3f,-.8f,.2f};
    const auto roundtrip=vrSpatialToLocal(frame,vrSpatialToTracking(frame,p));
    assert(std::abs(p.x-roundtrip.x)<.001f&&std::abs(p.z-roundtrip.z)<.001f);
    assert(vrLiveZoneInside(p,p,false));
    assert(!vrLiveZoneInside({p.x+.26f,p.y,p.z},p,false));
    VrLiveSettings s{};
    assert(vrLiveValidSettings(s));
    assert(s.supportReleaseCm==15);
    assert(vrLiveStepSupportRelease(0,-1)==0&&vrLiveStepSupportRelease(60,1)==60);
    assert(vrLiveStepSupportRelease(20,1)==25&&vrLiveStepSupportRelease(20,-1)==15);
    assert(s.enabledOverrides[2]==1&&s.enabledOverrides[5]==1);
    assert(vrLiveEffectiveEnabled(s,VrLiveMod::PhysicalCrouch,false));
    assert(vrLiveEffectiveEnabled(s,VrLiveMod::Painsaw,false));
    assert(s.gaussRequireTwoHandFire); // Default Gauss fire safety is ON.
    assert(s.gloryKillHz==40); // Fresh install and in-headset factory preset.
    assert(s.smoothTurnSpeedDegreesPerSec==0.f); // Inherit launcher until changed.
    assert(vrLiveModEditable(VrLiveMod::TurnSpeed));
    assert(!vrLiveModToggleable(VrLiveMod::TurnSpeed));
    assert(vrLiveStepTurnSpeed(0.f,230.f,1)==255.f);
    assert(vrLiveStepTurnSpeed(0.f,230.f,-1)==205.f);
    assert(vrLiveStepTurnSpeed(400.f,230.f,1)==400.f);
    assert(vrLiveStepTurnSpeed(150.f,230.f,-1)==150.f);
    // Exact owner-uploaded factory SHIFT offsets (not absolute hip points).
    constexpr auto hips=kVrLiveFactoryHipShifts;
    for(std::size_t side=0;side<2;++side){
        assert(std::abs(s.hipShift[side].x-hips[side].x)<.0000001f);
        assert(std::abs(s.hipShift[side].y-hips[side].y)<.0000001f);
        assert(std::abs(s.hipShift[side].z-hips[side].z)<.0000001f);
    }
    assert(std::abs(hips[0].x+.0183263f)<.0000001f);
    assert(std::abs(hips[0].y+.0672786f)<.0000001f);
    assert(std::abs(hips[0].z+.0730944f)<.0000001f);
    assert(std::abs(hips[1].x+.0060837f)<.0000001f);
    assert(std::abs(hips[1].y+.0204533f)<.0000001f);
    assert(std::abs(hips[1].z+.1613186f)<.0000001f);
    // All four calibrated zones share adjustable entry and fixed 64 cm sphere.
    for(auto target:{VrLiveCapture::HipRight,VrLiveCapture::HipLeft,
        VrLiveCapture::WheelRight,VrLiveCapture::WheelLeft}){
        const auto c=vrLiveZoneCenter(s,target);
        auto at=[&](VrLivePoint delta){return vrLiveShiftedPoint(c,delta);};
        for(auto delta:{VrLivePoint{.249f,0,0},VrLivePoint{0,.249f,0},
            VrLivePoint{0,0,.339f},VrLivePoint{0,0,-.029f}})
            assert(vrLiveZoneInside(at(delta),c,false));
        for(auto delta:{VrLivePoint{.251f,0,0},VrLivePoint{0,.251f,0},
            VrLivePoint{0,0,.341f},VrLivePoint{0,0,-.031f},VrLivePoint{.18f,.18f,0}})
            assert(!vrLiveZoneInside(at(delta),c,false));
        VrLiveZoneLatch zone{};
        assert(!vrLiveUpdateZone(zone,at({0,0,-.05f}),c));
        assert(vrLiveUpdateZone(zone,at({0,0,0}),c));
        assert(vrLiveUpdateZone(zone,at({0,0,-.319f}),c));
        assert(vrLiveUpdateZone(zone,at({0,0,.319f}),c));
        assert(vrLiveUpdateZone(zone,at({.319f,0,0}),c));
        assert(!vrLiveUpdateZone(zone,at({.321f,0,0}),c));
        assert(!zone.inside);
        assert(vrLiveUpdateZone(zone,at({0,0,.339f}),c));
        assert(std::abs(zone.entryOffset.z-.339f)<.00001f);
        assert(vrLiveUpdateZone(zone,at({0,0,.658f}),c));
        assert(vrLiveUpdateZone(zone,at({0,0,.10f}),c));
        assert(!vrLiveUpdateZone(zone,at({0,0,.018f}),c));
        assert(zone.waitForEntryClear); // exit sphere while still in cylinder
        assert(!vrLiveUpdateZone(zone,at({0,0,.018f}),c));
        assert(!vrLiveUpdateZone(zone,at({0,0,-.04f}),c));
        assert(vrLiveUpdateZone(zone,at({.31f,0,-.02f}),c,true,64));
        assert(vrLiveUpdateZone(zone,at({.31f,0,-.02f}),c,true,64)); // no transition flicker
        assert(vrLiveUpdateZone(zone,at({.31f,0,.10f}),c)); // remains near entry
        assert(std::abs(zone.entryOffset.x-.31f)<.00001f);
        assert(vrLiveUpdateZone(zone,at({.31f,.319f,-.02f}),c));
        assert(!vrLiveUpdateZone(zone,at({.31f,.321f,-.02f}),c)); // fixed 64 cm sphere
        assert(!vrLiveUpdateZone(zone,at({0,0,0}),c,false));
        assert(!zone.inside&&!zone.waitForEntryClear);
        assert(vrLiveUpdateZone(zone,at({0,0,0}),c));
        assert(!vrLiveUpdateZone(zone,at({0,.321f,0}),c)); // no vertical widening
    }
    assert(std::abs(vrLiveZoneRadius()-.25f)<.00001f);
    assert(std::abs(vrLiveZoneRadius(false,64)-.32f)<.00001f);
    assert(vrLiveDiscStep(50,1)==52&&vrLiveDiscStep(50,-1)==48);
    assert(vrLiveDiscStep(64,1)==64&&vrLiveDiscStep(30,-1)==30);
    assert(holsterDiscAction(discButtonX+2,discButtonY+2)==-1);
    assert(holsterDiscAction(discPlusX+2,discButtonY+2)==1);
    assert(holsterDiscAction(discButtonX+50,discButtonY+2)==0);
    VrLiveZoneLatch adjustable{};
    assert(!vrLiveUpdateZone(adjustable,{.28f,0,0},{},true,50));
    assert(vrLiveUpdateZone(adjustable,{.28f,0,0},{},true,60));
    // The active sphere stays centred at the full entry point (.28,0,0).
    // Changing the entry diameter must not move or resize the active sphere.
    assert(vrLiveUpdateZone(adjustable,{.28f,0,.319f},{},true,30));
    assert(!vrLiveUpdateZone(adjustable,{0,0,.319f},{},true,30));
    assert(adjustable.waitForEntryClear);
    assert(!vrLiveUpdateZone(adjustable,{0,0,.319f},{},true,30));
    assert(!vrLiveUpdateZone(adjustable,{0,0,-.04f},{},true,30));
    assert(vrLiveUpdateZone(adjustable,{0,0,.319f},{},true,30));
    // An off-centre vertical entry also freezes its full XYZ offset.
    VrLiveZoneLatch vertical{};
    assert(vrLiveUpdateZone(vertical,{.12f,.18f,.1f},{}));
    assert(std::abs(vertical.entryOffset.y-.18f)<.00001f);
    assert(vrLiveUpdateZone(vertical,{.12f,.499f,.1f},{}));
    assert(!vrLiveUpdateZone(vertical,{.12f,.501f,.1f},{}));
    assert(std::abs(vrLiveZoneRadius(true)-.32f)<.00001f);
    assert(std::abs(vrLiveZoneDepth()-.37f)<.00001f);
    assert(std::abs(vrLiveZoneAxialCenter()-.155f)<.00001f);
    assert(std::abs(vrLiveZoneForwardDepth()-.03f)<.00001f);
    assert(std::abs(vrLiveZoneRearDepth()-.34f)<.00001f);
    // Preview starts at the saved zone. A held Grip snaps to the tracked
    // controller centre (not a delta from old holster placement); release
    // keeps the last draft, and no saved shifts are changed until Save.
    VrLivePoint draft=vrLiveZoneCenter(s,VrLiveCapture::HipRight);
    const VrLivePoint saved=s.hipShift[0];
    assert(!vrLiveUpdateZoneDraft(draft,false,true,
        {.50f,-.70f,.20f},VrLiveCapture::HipRight));
    assert(vrLiveUpdateZoneDraft(draft,true,true,
        {.50f,-.70f,.20f},VrLiveCapture::HipRight));
    assert(draft.x==.50f&&draft.y==-.70f&&draft.z==.20f);
    assert(vrLiveUpdateZoneDraft(draft,true,true,
        {.60f,-.65f,.28f},VrLiveCapture::HipRight));
    assert(draft.x==.60f&&draft.y==-.65f&&draft.z==.28f);
    assert(!vrLiveUpdateZoneDraft(draft,false,true,
        {.10f,-.20f,.80f},VrLiveCapture::HipRight));
    assert(draft.x==.60f&&draft.y==-.65f&&draft.z==.28f);
    assert(s.hipShift[0].x==saved.x&&s.hipShift[0].y==saved.y);
    VrZonePreviewCue preview{};
    for(auto target:{VrLiveCapture::HipRight,VrLiveCapture::HipLeft,
        VrLiveCapture::WheelRight,VrLiveCapture::WheelLeft}){
        preview={};
        const VrLivePoint centre{.35f,-.70f,.25f};
        const VrLivePoint outside{2.f,2.f,2.f};
        assert(!vrLiveZonePreviewEnter(preview,target,centre,centre,true,true));
        assert(!vrLiveZonePreviewEnter(preview,target,centre,centre,false,true));
        assert(!vrLiveZonePreviewEnter(preview,target,centre,outside,false,true));
        assert(vrLiveZonePreviewEnter(preview,target,centre,centre,false,true));
        assert(!vrLiveZonePreviewEnter(preview,target,centre,centre,false,true));
        assert(!vrLiveZonePreviewEnter(preview,target,centre,centre,false,false));
        assert(!vrLiveZonePreviewEnter(preview,target,centre,centre,false,true));
        assert(!vrLiveZonePreviewEnter(preview,target,centre,outside,false,true));
        assert(vrLiveZonePreviewEnter(preview,target,centre,centre,false,true));
    }
    // Preview outside the allowed save area still snaps visually; an
    // attempted commit is separately rejected by vrLiveCapturePoint.
    assert(vrLiveUpdateZoneDraft(draft,true,true,
        {1.8f,.2f,.1f},VrLiveCapture::HipRight));
    assert(draft.x==1.8f);
    assert(!vrLiveCapturePoint(s,VrLiveCapture::HipRight,draft,0.f));
    assert(s.hipShift[0].x==saved.x);
    assert(vrLiveCapturePoint(s,VrLiveCapture::HipRight,
        {.40f,-.71f,.18f},0));
    assert(vrLiveHipInside({.40f,-.71f,.18f},false,s.hipShift[0]));
    assert(std::abs(s.hipShift[1].x-hips[1].x)<.00001f);
    assert(std::abs(s.hipShift[1].z-hips[1].z)<.00001f); // opposite side untouched
    assert(vrLiveCapturePoint(s,VrLiveCapture::WheelLeft,
        {.30f,.10f,.37f},0));
    assert(vrLiveWheelInside({.30f,.10f,.37f},false,s.wheelShift[1]));
    // Reset command restores BOTH owner hip presets and wheel zero, but
    // does not change the separately configured KILLTIME 40 Hz value.
    vrLiveResetGunslingerPositions(s);
    for(std::size_t side=0;side<2;++side){
        assert(std::abs(s.hipShift[side].x-hips[side].x)<.0000001f);
        assert(std::abs(s.hipShift[side].y-hips[side].y)<.0000001f);
        assert(std::abs(s.hipShift[side].z-hips[side].z)<.0000001f);
        assert(s.wheelShift[side].x==kVrLiveFactoryWheelShifts[side].x&&s.wheelShift[side].y==kVrLiveFactoryWheelShifts[side].y
            &&s.wheelShift[side].z==kVrLiveFactoryWheelShifts[side].z);
    }
    assert(s.gloryKillHz==40);
    assert(vrLiveCapturePoint(s,VrLiveCapture::CrouchStanding,{},.03f));
    assert(!vrLiveCapturePoint(s,VrLiveCapture::CrouchLowered,{},-.05f));
    assert(vrLiveCapturePoint(s,VrLiveCapture::CrouchLowered,{},-.53f));
    assert(std::abs(vrLiveCrouchEntry(s)+.25f)<.0001f);
    assert(std::abs(vrLiveCrouchExit(s)+.17f)<.0001f);
    assert(vrLiveEffectiveEnabled(s,VrLiveMod::Gunslinger,true));
    assert(vrLiveEffectiveEnabled(s,VrLiveMod::Gunslinger,false));
    assert(vrLiveEffectiveEnabled(s,VrLiveMod::WeaponGrip,false));
    assert(vrLiveEffectiveEnabled(s,VrLiveMod::Killtime,false));
    assert(!vrLiveModToggleable(VrLiveMod::Gunslinger));
    assert(!vrLiveModToggleable(VrLiveMod::WeaponGrip));
    assert(!vrLiveModToggleable(VrLiveMod::Killtime));
    assert(!vrLiveModToggleable(VrLiveMod::PhysicalGloryKills));
    assert(vrLiveModToggleable(VrLiveMod::PhysicalCrouch));
    assert(vrLiveModToggleable(VrLiveMod::Painsaw));
    assert(!vrLiveSetEnabled(s,VrLiveMod::Gunslinger,false));
    assert(!vrLiveSetEnabled(s,VrLiveMod::WeaponGrip,false));
    assert(!vrLiveSetEnabled(s,VrLiveMod::Killtime,false));
    assert(!vrLiveSetEnabled(s,VrLiveMod::PhysicalGloryKills,false));
    assert(!vrLiveSetEnabled(s,VrLiveMod::HandFocus,false));
    assert(s.enabledOverrides[1]==-1);
    s.gaussRequireTwoHandFire=false;
    s.gloryKillHz=90;s.punchSpeedMetersPerSec=3.4f;s.punchHands=1;
    s.smoothTurnSpeedDegreesPerSec=305.f;
    const std::string file="vr-live-mod-calibration-test.cfg";
    assert(vrLiveSave(file,s));
    VrLiveSettings read{};
    assert(vrLiveLoad(file,read));
    assert(std::abs(read.hipShift[0].x-s.hipShift[0].x)<.00001f);
    assert(std::abs(read.wheelShift[1].x-s.wheelShift[1].x)<.00001f);
    assert(read.gloryKillHz==90&&read.punchHands==1);
    assert(read.smoothTurnSpeedDegreesPerSec==305.f);
    assert(!read.gaussRequireTwoHandFire); // Saved toggle survives restart.
    assert(vrLiveEffectiveEnabled(read,VrLiveMod::Gunslinger,true));
    assert(vrLiveModEditable(VrLiveMod::WeaponGrip));
    assert(vrLiveModEditable(VrLiveMod::PhysicalCrouch));
    assert(!vrLiveModEditable(VrLiveMod::HandFocus));
    assert(vrLiveModEditable(VrLiveMod::Painsaw));
    assert(vrLiveSetEnabled(s,VrLiveMod::Painsaw,false));
    assert(!vrLiveEffectiveEnabled(s,VrLiveMod::Painsaw,true));
    assert(vrLiveSetEnabled(s,VrLiveMod::Painsaw,true));
    assert(vrLiveEffectiveEnabled(s,VrLiveMod::Painsaw,false));
    assert(s.enabledOverrides[5]==1);
    assert(vrLiveSetEnabled(s,VrLiveMod::Painsaw,false));
    auto nativeSpeed=vrLivePainsawModes(s,true,true);
    assert(!nativeSpeed.triggerThrottle&&!nativeSpeed.legacyMotion);
    nativeSpeed=vrLivePainsawModes(s,true,false);
    assert(!nativeSpeed.triggerThrottle&&!nativeSpeed.legacyMotion);
    nativeSpeed=vrLivePainsawModes(s,false,true);
    assert(!nativeSpeed.triggerThrottle&&!nativeSpeed.legacyMotion);
    assert(vrLiveSetEnabled(s,VrLiveMod::Painsaw,true));
    auto enabledModes=vrLivePainsawModes(s,false,true);
    assert(!enabledModes.triggerThrottle&&enabledModes.legacyMotion);
    enabledModes=vrLivePainsawModes(s,true,false);
    assert(enabledModes.triggerThrottle&&!enabledModes.legacyMotion);
    assert(vrLiveSetEnabled(s,VrLiveMod::PhysicalCrouch,false));
    assert(!vrLiveEffectiveEnabled(s,VrLiveMod::PhysicalCrouch,true));
    assert(vrLiveSetEnabled(s,VrLiveMod::PhysicalCrouch,true));
    assert(vrLiveEffectiveEnabled(s,VrLiveMod::PhysicalCrouch,false));
    // Users with a five-toggle schema-1 save retain their old flags and
    // inherit PAINSAW from desktop until explicitly changed in VR.
    {std::ofstream legacy(file,std::ios::trunc);
     legacy<<"schema 1\n"
           <<"enabled 1 0 1 -1 0\n"
           <<"hip_right 0 0 0\nhip_left 0 0 0\n"
           <<"wheel_right 0 0 0\nwheel_left 0 0 0\n"
           <<"standing 0 0\nlowered 0 -0.56\n"
           <<"killtime_hz 0\npunch_speed 2.8\npunch_hands 2\n";}
    VrLiveSettings old{};
    assert(vrLiveLoad(file,old));
    assert(old.enabledOverrides[0]==1);
    assert(old.enabledOverrides[1]==0);
    assert(old.enabledOverrides[2]==1);
    assert(old.enabledOverrides[3]==-1);
    assert(old.enabledOverrides[4]==0);
    assert(old.enabledOverrides[5]==-1);
    // Old profiles explicitly containing zero hip shifts retain zero:
    // loading a UserData save must never overwrite custom legacy values.
    assert(old.hipShift[0].x==0.f&&old.hipShift[0].y==0.f
        &&old.hipShift[0].z==0.f);
    assert(old.hipShift[1].x==0.f&&old.hipShift[1].y==0.f
        &&old.hipShift[1].z==0.f);
    assert(old.gloryKillHz==0);
    assert(old.smoothTurnSpeedDegreesPerSec==0.f);
    assert(old.gaussRequireTwoHandFire); // Legacy saves inherit safe default.
    // Previously saved OFF values for locked core mods cannot disable them.
    assert(vrLiveEffectiveEnabled(old,VrLiveMod::Gunslinger,false));
    assert(vrLiveEffectiveEnabled(old,VrLiveMod::WeaponGrip,false));
    assert(vrLiveEffectiveEnabled(old,VrLiveMod::Killtime,false));
    assert(!vrLiveSetEnabled(old,VrLiveMod::Gunslinger,false));
    // Physical GK remains desktop-controlled, not a live toggle.
    assert(vrLiveEffectiveEnabled(old,VrLiveMod::PhysicalGloryKills,true));
    assert(!vrLiveEffectiveEnabled(old,VrLiveMod::PhysicalGloryKills,false));
    // Native action pacing: LOWER Hz means faster, HIGHER Hz means slower.
    assert(vrLiveStepKilltimeHz(0,true)==50); // legacy unset uses 40 Hz
    assert(vrLiveStepKilltimeHz(0,false)==30);
    assert(vrLiveStepKilltimeHz(150,true)==160);
    assert(vrLiveStepKilltimeHz(150,false)==140);
    assert(vrLiveStepKilltimeHz(240,true)==240);
    assert(vrLiveStepKilltimeHz(30,false)==30);
    const VrLiveSettings defaults{};
    assert(defaults.gloryKillHz==40);
    assert(defaults.punchSpeedMetersPerSec==kVrLiveFactoryPunchSpeed);
    assert(std::abs(defaults.hipShift[0].x+.0183263f)<.0000001f);
    assert(std::abs(defaults.hipShift[1].z+.1613186f)<.0000001f);
    assert(defaults.wheelShift[0].x==kVrLiveFactoryWheelShifts[0].x
        &&defaults.wheelShift[1].z==kVrLiveFactoryWheelShifts[1].z);
    assert(defaults.punchProfiles[0].calibrated&&defaults.punchProfiles[1].calibrated);
    assert(punchProfileValid(defaults.punchProfiles[0])&&punchProfileValid(defaults.punchProfiles[1]));
    VrLiveSettings layout{};
    for(int category=0;category<radialCategoryCount;++category){
        const auto angle=radialAngle(category);
        assert(radialHit(float(480+135*std::cos(angle)),float(360+135*std::sin(angle)),-1,0)==100+category);
    }
    assert(radialHit(480,360,-1,0)==99);
    assert(radialHit(480,580,-1,0)==-1);
    const int panel=radialPanelX(4), row=radialRowY(4,1);
    assert(radialHit(float(panel+20),float(row+1),4,5)==radialRowTarget+3);
    assert(radialHit(float(panel+130),float(row+1),4,5)==radialRowTarget+4);
    assert(radialHit(float(panel+240),float(row+1),4,5)==radialRowTarget+5);
    assert(radialHit(float(panel+20),float(row+radialRowHeight),4,5)==-1);
    assert(weaponGuideAction(470,weaponGuideButtonTop-1,true)==-1);
    assert(weaponGuideAction(470,weaponGuideButtonTop,true)==0);
    assert(weaponGuideAction(630,weaponGuideButtonTop,true)==1);
    assert(weaponGuideAction(800,weaponGuideButtonTop,false)==-1);

    RadialDevUnlock unlock{};
    assert(!unlock.update(true,false,true));
    assert(!unlock.update(true,true,true));
    assert(!unlock.update(true,true,false));
    assert(unlock.clicks==1);
    assert(!unlock.update(false,true,true)&&unlock.clicks==0);
    assert(!unlock.update(true,true,true));
    assert(!unlock.update(true,false,false)&&unlock.clicks==0);
    for(int i=0;i<4;++i){
        assert(!unlock.update(true,true,true));
        assert(!unlock.update(true,true,false));
    }
    assert(unlock.update(true,true,true)&&unlock.unlocked);
    assert(unlock.update(true,false,true));
    const int pixel=statsPixelPosition(117,348);
    assert(statsPositionValid(pixel));
    assert(statsPanelX(pixel,960,226)==117&&statsPanelY(pixel,720,60)==348);
    assert(vrStatsSetCorner(layout,3,pixel)&&vrStatsSetEnabled(layout,3,true));
    assert(vrLiveSave(file,layout)&&vrLiveLoad(file,read));
    assert(vrStatsCorner(read,3)==pixel&&vrStatsEnabled(read,3));
    assert(vrStatsSetCorner(read,1,statsPixelPosition(118,349)));
    assert(vrStatsSetEnabled(read,1,true)&&vrStatsEnabled(read,3));
    assert(vrStatsSetCorner(read,1,pixel));
    assert(vrLiveSave(file,read)&&vrLiveLoad(file,layout));
    assert(vrStatsEnabled(layout,1)&&vrStatsEnabled(layout,3));
    assert(vrStatsCorner(layout,1)==pixel&&vrStatsCorner(layout,3)==pixel);
    VrLiveSettings recordPrefs{};
    recordPrefs.gunslingerDiscDiameterCm=54;
    assert(vrLiveSave(file,recordPrefs)&&vrLiveLoad(file,read)&&read.gunslingerDiscDiameterCm==54);
    recordPrefs.gunslingerDiscDiameterCm=65;assert(!vrLiveValidSettings(recordPrefs));recordPrefs.gunslingerDiscDiameterCm=50;
    assert(vrStatsCorner(recordPrefs,6)==statsPixelPosition(8,10));
    assert(vrStatsCorner(recordPrefs,7)==statsPixelPosition(367,10));
    assert(vrStatsCorner(recordPrefs,4)==statsPixelPosition(726,10));
    for(int i=0;i<kVrStatsItemCount;++i)for(int j=i+1;j<kVrStatsItemCount;++j)
        assert(!vrStatsPositionsOverlap(i,vrStatsCorner(recordPrefs,i),j,vrStatsCorner(recordPrefs,j)));
    assert(!vrStatsEnabled(recordPrefs,4)&&!vrStatsEnabled(recordPrefs,7));
    const auto customTime=statsPixelPosition(600,300);
    assert(vrStatsSetCorner(recordPrefs,4,customTime));
    assert(!recordPrefs.statsHudEnabled);
    assert(!vrStatsHasLayout(recordPrefs));
    std::remove(file.c_str());
    assert(!vrStatsHasSavedLayout(file));
    assert(vrLiveSave(file,recordPrefs));
    assert(!vrStatsHasSavedLayout(file)); // unrelated saved settings are insufficient
    recordPrefs.statsHudEnabled=true;
    assert(vrLiveSave(file,recordPrefs)&&!vrStatsHasSavedLayout(file));
    for(int item=0;item<kVrStatsItemCount;++item){
        VrLiveSettings chosen{};
        assert(vrStatsSetCorner(chosen,item,customTime));
        assert(vrStatsSetEnabled(chosen,item,true));
        assert(vrStatsHasLayout(chosen)&&!chosen.statsHudEnabled);
        assert(vrLiveSave(file,chosen)&&vrStatsHasSavedLayout(file));
        VrLiveSettings loaded{};
        assert(vrLiveLoad(file,loaded)&&!loaded.statsHudEnabled);
        assert(vrStatsCorner(loaded,item)==customTime);
        for(int j=0;j<kVrStatsItemCount;++j)assert(vrStatsEnabled(loaded,j)==(j==item));
    }
    std::remove(file.c_str());
    return 0;
}
