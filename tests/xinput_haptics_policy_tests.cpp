#include "../src/openxr/XInputHapticsPolicy.h"

#include <cmath>
#include <cstdint>

namespace {

bool near(float actual, float expected, float tolerance = 0.001f) {
    return std::fabs(actual - expected) <= tolerance;
}

} // namespace

int main() {
    using namespace kharvox;

    const auto zero = mapXInputRumble(0, 0);
    if (zero.active || !near(zero.amplitude, 0.0f))
        return 1;

    const auto lowOnly = mapXInputRumble(65535, 0);
    if (!lowOnly.active || !near(lowOnly.amplitude, 1.0f)
        || !near(lowOnly.frequencyHz, xinputHapticLowFrequencyHz))
        return 2;

    const auto highOnly = mapXInputRumble(0, 65535);
    if (!highOnly.active || !near(highOnly.amplitude, 1.0f)
        || !near(highOnly.frequencyHz, xinputHapticHighFrequencyHz))
        return 3;

    const auto bothEqual = mapXInputRumble(32768, 32768);
    if (!bothEqual.active
        || !near(bothEqual.frequencyHz,
            (xinputHapticLowFrequencyHz + xinputHapticHighFrequencyHz) * 0.5f))
        return 4;

    const auto different = mapXInputRumble(65535, 16384);
    if (!different.active
        || different.frequencyHz <= xinputHapticLowFrequencyHz
        || different.frequencyHz >= 100.0f
        || !near(different.amplitude, 1.0f))
        return 5;

    const std::uint16_t atDeadzone = static_cast<std::uint16_t>(
        xinputHapticMotorMaximum * xinputHapticDeadzone);
    if (mapXInputRumble(atDeadzone, atDeadzone).active)
        return 6;

    const auto maximum = mapXInputRumble(65535, 65535);
    if (!maximum.active || !near(maximum.amplitude, 1.0f)
        || maximum.frequencyHz < xinputHapticMinimumFrequencyHz
        || maximum.frequencyHz > xinputHapticMaximumFrequencyHz)
        return 7;

    const auto baseline = mapXInputRumble(32768, 32768);
    const auto tinyChange = mapXInputRumble(32800, 32768);
    if (materiallyDifferent(baseline, tinyChange))
        return 8;

    XInputHapticOutputState state{};
    if (selectXInputHapticCommand(state, baseline, 1000)
        != XInputHapticCommand::Apply)
        return 9;
    noteXInputHapticApplySucceeded(state, baseline, 1000);
    if (selectXInputHapticCommand(state, baseline, 1040)
        != XInputHapticCommand::None)
        return 10;
    if (selectXInputHapticCommand(state, baseline, 1075)
        != XInputHapticCommand::Apply)
        return 11;
    noteXInputHapticApplySucceeded(state, baseline, 1075);
    if (selectXInputHapticCommand(state, zero, 1080)
        != XInputHapticCommand::Stop)
        return 12;
    noteXInputHapticStopAttempted(state);
    if (selectXInputHapticCommand(state, zero, 1081)
        != XInputHapticCommand::None)
        return 13;

    noteXInputHapticApplyFailed(state, 2000);
    if (selectXInputHapticCommand(state, baseline, 2200)
            != XInputHapticCommand::None
        || selectXInputHapticCommand(state, baseline,
            2000 + xinputHapticErrorRetryMilliseconds)
            != XInputHapticCommand::Apply)
        return 14;

    resetXInputHapticOutputState(state);
    if (state.effectActive || state.retryAtMilliseconds != 0)
        return 15;

    const auto lowPeak = packXInputRumble(50000, 1000);
    const auto highPeak = packXInputRumble(2000, 60000);
    const auto mergedPeak = mergeXInputRumblePeaks(lowPeak, highPeak);
    if (xinputRumbleLowMotor(mergedPeak) != 50000
        || xinputRumbleHighMotor(mergedPeak) != 60000)
        return 16;

    XInputRumbleFrameAccumulator accumulator{};
    auto frameRumble = selectXInputRumbleForFrame(
        accumulator, 0, highPeak, 3000);
    if (frameRumble != highPeak)
        return 17;
    frameRumble = selectXInputRumbleForFrame(
        accumulator, 0, 0, 3020);
    if (frameRumble != highPeak)
        return 18;
    frameRumble = selectXInputRumbleForFrame(
        accumulator, 0, 0,
        3000 + xinputHapticTransientHoldMilliseconds);
    if (frameRumble != 0 || accumulator.heldTransient != 0)
        return 19;

    const auto continuous = packXInputRumble(32000, 0);
    frameRumble = selectXInputRumbleForFrame(
        accumulator, continuous, 0, 4000);
    if (frameRumble != continuous)
        return 20;
    resetXInputRumbleFrameAccumulator(accumulator);
    if (accumulator.heldTransient != 0
        || accumulator.holdUntilMilliseconds != 0)
        return 21;

    auto routed = routeXInputHapticSignal(highOnly, false, false, false);
    if (!routed[0].active || !routed[1].active)
        return 22;
    routed = routeXInputHapticSignal(highOnly, true, false, false);
    if (routed[0].active || !routed[1].active)
        return 23;
    routed = routeXInputHapticSignal(highOnly, true, true, false);
    if (!routed[0].active || routed[1].active)
        return 24;
    routed = routeXInputHapticSignal(highOnly, true, false, true);
    if (!routed[0].active || !routed[1].active)
        return 25;

    const auto fallback = selectNativeOrWeaponFireHapticSignal(zero, true);
    if (!fallback.active
        || !near(fallback.amplitude, weaponFireHapticFallbackAmplitude)
        || !near(fallback.frequencyHz, weaponFireHapticFallbackFrequencyHz))
        return 26;
    if (selectNativeOrWeaponFireHapticSignal(zero, false).active)
        return 27;
    const auto nativePreferred = selectNativeOrWeaponFireHapticSignal(lowOnly, true);
    if (!nativePreferred.active
        || !near(nativePreferred.amplitude, lowOnly.amplitude)
        || !near(nativePreferred.frequencyHz, lowOnly.frequencyHz))
        return 28;

    const auto nativeBhaptics = selectBhapticsRumbleState(
        highPeak, highOnly, nativePreferred);
    if (nativeBhaptics != highPeak)
        return 29;
    const auto fallbackBhaptics = selectBhapticsRumbleState(
        0, zero, fallback);
    if (xinputRumbleLowMotor(fallbackBhaptics) != 0
        || xinputRumbleHighMotor(fallbackBhaptics) == 0)
        return 30;
    if (selectBhapticsRumbleState(0, zero, zero) != 0)
        return 31;

    const auto nativeFanout = selectAdditiveHapticFanout(
        highPeak, highOnly, true);
    if (!nativeFanout.controllerSignal.active
        || !near(nativeFanout.controllerSignal.amplitude, highOnly.amplitude)
        || !near(nativeFanout.controllerSignal.frequencyHz, highOnly.frequencyHz)
        || nativeFanout.bhapticsRumble != highPeak)
        return 32;

    const auto fallbackFanout = selectAdditiveHapticFanout(0, zero, true);
    if (!fallbackFanout.controllerSignal.active
        || !near(fallbackFanout.controllerSignal.amplitude,
            weaponFireHapticFallbackAmplitude)
        || xinputRumbleLowMotor(fallbackFanout.bhapticsRumble) != 0
        || xinputRumbleHighMotor(fallbackFanout.bhapticsRumble) == 0)
        return 33;

    const auto inactiveFanout = selectAdditiveHapticFanout(0, zero, false);
    if (inactiveFanout.controllerSignal.active
        || inactiveFanout.bhapticsRumble != 0)
        return 34;

    // Regression: a wheel click immediately followed by native rumble ending
    // must remain an Apply, not the Stop issued by the former second writer.
    ControllerClickState click{};
    queueControllerClick(click, 100);
    XInputHapticOutputState clickOutput{};
    noteXInputHapticApplySucceeded(clickOutput, highOnly, 90);
    const auto clickOnly = mixControllerClick(zero, click, 100);
    if (!clickOnly.active || !near(clickOnly.amplitude, 0.5f)
        || selectXInputHapticCommand(clickOutput, clickOnly, 100) != XInputHapticCommand::Apply
        || controllerHapticDurationMilliseconds(zero, click, 100) != 25)
        return 35;
    noteXInputHapticApplySucceeded(clickOutput, clickOnly, 100, 25);
    if (selectXInputHapticCommand(clickOutput, mixControllerClick(zero, click, 124), 124)
        == XInputHapticCommand::Stop)
        return 36;
    if (selectXInputHapticCommand(clickOutput, mixControllerClick(zero, click, 125), 125)
        != XInputHapticCommand::Stop)
        return 37;
    const XInputHapticSignal strong{0.9f, 80.f, true};
    const auto preserved = mixControllerClick(strong, click, 110);
    if (!near(preserved.amplitude, strong.amplitude)
        || !near(preserved.frequencyHz, strong.frequencyHz)) return 38;
    const XInputHapticSignal weak{0.2f, 80.f, true};
    if (!near(mixControllerClick(weak, click, 110).amplitude, 0.5f)
        || !near(mixControllerClick(weak, click, 125).amplitude, weak.amplitude)) return 39;
    // One hand's click cannot reach the other controller or bHaptics fanout.
    const ControllerClickState otherHand{};
    if (mixControllerClick(zero, otherHand, 110).active
        || selectAdditiveHapticFanout(0, zero, false).bhapticsRumble != 0) return 40;
    click = {}; // loss of focus / cancelled wheel
    if (mixControllerClick(zero, click, 110).active) return 41;
    // An equal-strength game effect arriving after a short click must be
    // refreshed at 25ms, not treated as a still-running 100ms native pulse.
    if (selectXInputHapticCommand(clickOutput, clickOnly, 125)
        != XInputHapticCommand::Apply) return 42;
    const XInputHapticSignal normalWeak{0.3f, 220.f, true};
    const XInputHapticSignal normalStrong{0.95f, 220.f, true};
    const auto damageImpact = mergeDamageImpactHapticSignal(
        normalWeak, 0.7f, 115.f, true);
    if (!damageImpact.active || !near(damageImpact.amplitude, 0.7f)
        || !near(damageImpact.frequencyHz, 115.f)) return 43;
    const auto strongNative = mergeDamageImpactHapticSignal(
        normalStrong, 0.7f, 115.f, true);
    if (!near(strongNative.amplitude, 0.95f)
        || !near(strongNative.frequencyHz, 220.f)) return 44;
    const auto passive = mergeDamageImpactHapticSignal(
        zero, 0.7f, 115.f, false);
    if (passive.active) return 45;

    // Side-to-OpenXR mapping regression: side 0 RIGHT -> haptic index 1.
    if (hapticOutputForPhysicalSide(0)!=1
        || hapticOutputForPhysicalSide(1)!=0
        || hapticOutputForPhysicalSide(-1)!=-1) return 46;
    ControllerZoneCue zone{};
    queueControllerZoneCue(zone,1000,35,.32f,155.f);
    const auto zoneOn=mixControllerZoneCue(zero,zone,1000);
    if (!zoneOn.active||!near(zoneOn.amplitude,.32f)
        || controllerZoneCueDurationMilliseconds(zero,zone,1000,100)!=35)
        return 47;
    if (mixControllerZoneCue(zero,zone,1035).active) return 48;
    // Game and damage rumble must never be reduced by the new cue.
    if (!near(mixControllerZoneCue(normalStrong,zone,1010).amplitude,.95f))
        return 49;
    queueControllerZoneCue(zone,2000,70,.62f,195.f);
    if (!near(mixControllerZoneCue(weak,zone,2010).amplitude,.62f)
        || controllerZoneCueDurationMilliseconds(weak,zone,2010,100)!=60)
        return 50;
    // Quiet armed-grenade pulse cannot take over stronger wheel clicks.
    queueControllerZoneCue(zone,3000,50,.20f,100.f);
    if (!near(mixControllerZoneCue(clickOnly,zone,3010).amplitude,.5f))
        return 51;
    ControllerZoneCue entry{};
    queuePhysicalZoneEntryCue(entry,3900);
    const auto entrySignal=mixControllerZoneCue(zero,entry,3900);
    if(!entrySignal.active||!near(entrySignal.amplitude,.85f)
        ||!near(entrySignal.frequencyHz,175.f)
        ||controllerZoneCueDurationMilliseconds(zero,entry,3900,100)!=85
        ||mixControllerZoneCue(zero,entry,3985).active)return 56;
    queuePhysicalDoublePulse(zone,4000);
    for(auto offset:{0u,84u,135u,219u}) {
        const auto signal=mixControllerZoneCue(zero,zone,4000+offset);
        if(!signal.active||!near(signal.amplitude,entrySignal.amplitude)
            ||!near(signal.frequencyHz,entrySignal.frequencyHz))return 56;
    }
    for(auto offset:{85u,100u,134u,220u,295u})
        if(mixControllerZoneCue(zero,zone,4000+offset).active)return 57;
    if(controllerZoneCueDurationMilliseconds(zero,zone,4135,100)!=85)return 58;
    // Save confirmation is two zone-strength pulses on the confirming hand only.
    std::array<ControllerZoneCue,2> saveCues{};
    queueCalibrationSaveCue(saveCues,true,false,5000);
    if(mixControllerZoneCue(zero,saveCues[0],5000).active
        ||mixControllerZoneCue(zero,saveCues[1],5000).active)return 59;
    queueCalibrationSaveCue(saveCues,true,true,5000);
    for(auto offset:{0u,84u,135u,219u})
        if(mixControllerZoneCue(zero,saveCues[0],5000+offset).active
            ||!near(mixControllerZoneCue(zero,saveCues[1],5000+offset).amplitude,.85f)
            ||!near(mixControllerZoneCue(zero,saveCues[1],5000+offset).frequencyHz,175.f))return 60;
    for(auto offset:{85u,100u,134u,220u,295u})
        if(mixControllerZoneCue(zero,saveCues[1],5000+offset).active)return 60;
    queueCalibrationSaveCue(saveCues,false,true,5300);
    if(!mixControllerZoneCue(zero,saveCues[0],5300).active
        ||mixControllerZoneCue(zero,saveCues[1],5300).active)return 61;
    // Ordinary menu saves use a single short, light pulse.
    saveCues={};
    queueMenuSaveCue(saveCues,true,false,6000);
    if(mixControllerZoneCue(zero,saveCues[1],6000).active)return 62;
    queueMenuSaveCue(saveCues,true,true,6000);
    if(mixControllerZoneCue(zero,saveCues[0],6000).active
        ||!near(mixControllerZoneCue(zero,saveCues[1],6000).amplitude,.45f)
        ||controllerZoneCueDurationMilliseconds(zero,saveCues[1],6000,100)!=20
        ||!mixControllerZoneCue(zero,saveCues[1],6019).active)return 63;
    for(auto offset:{20u,35u,45u,85u,115u,230u,295u})
        if(mixControllerZoneCue(zero,saveCues[1],6000+offset).active)return 64;
    queueMenuSaveCue(saveCues,false,true,6400);
    if(!mixControllerZoneCue(zero,saveCues[0],6400).active
        ||mixControllerZoneCue(zero,saveCues[1],6400).active)return 65;
    // Both hands receive exactly one tick or one uninterrupted GO cue.
    std::array<ControllerZoneCue,2> runCues{};
    queueLevelRunCue(runCues,false,10000);
    for(const auto& cue:runCues){
        if(!near(mixControllerZoneCue(zero,cue,10000).amplitude,.35f)||controllerZoneCueDurationMilliseconds(zero,cue,10000,100)!=35||mixControllerZoneCue(zero,cue,10035).active)return 72;
    }
    queueLevelRunCue(runCues,true,11000);
    for(const auto& cue:runCues){
        if(!near(mixControllerZoneCue(zero,cue,11000).amplitude,1.f)||controllerZoneCueDurationMilliseconds(zero,cue,11000,100)!=350||!mixControllerZoneCue(zero,cue,11349).active||mixControllerZoneCue(zero,cue,11350).active)return 73;
    }
    MenuHoverCueState hover{};
    ControllerZoneCue hoverCue{};
    if(menuHoverCueEntered(hover,0,-1,7000)
        ||!menuHoverCueEntered(hover,0,100,7000)
        ||menuHoverCueEntered(hover,0,100,7050)
        ||!menuHoverCueEntered(hover,0,101,7051)
        ||menuHoverCueEntered(hover,0,102,7052)
        ||menuHoverCueEntered(hover,0,102,7100)
        ||menuHoverCueEntered(hover,0,-1,7101)
        ||!menuHoverCueEntered(hover,0,102,7102)
        ||!menuHoverCueEntered(hover,1,102,7150))return 66;
    queueMenuHoverCue(hoverCue,7200);
    if(!near(mixControllerZoneCue(zero,hoverCue,7200).amplitude,.18f)
        ||controllerZoneCueDurationMilliseconds(zero,hoverCue,7200,100)!=10
        ||!mixControllerZoneCue(zero,hoverCue,7209).active
        ||mixControllerZoneCue(zero,hoverCue,7210).active)return 67;
    // Weapon calibration buttons reuse the same pointer detent policy.
    hover={};
    if(!menuHoverCueEntered(hover,90001,0,8000)
        ||menuHoverCueEntered(hover,90001,0,8100)
        ||!menuHoverCueEntered(hover,90001,1,8150)
        ||!menuHoverCueEntered(hover,90001,2,8200)
        ||menuHoverCueEntered(hover,90001,-1,8250)
        ||!menuHoverCueEntered(hover,90001,2,8300)
        ||!menuHoverCueEntered(hover,90002,2,8350))return 71;
    // Button activation uses precisely the normal save tick, and cannot
    // interrupt a double confirmation even during its silent gap.
    saveCues={};
    queueMenuButtonCue(saveCues,true,false,7300);
    if(mixControllerZoneCue(zero,saveCues[1],7300).active)return 68;
    queueMenuButtonCue(saveCues,true,true,7300);
    if(!near(mixControllerZoneCue(zero,saveCues[1],7300).amplitude,.45f)
        ||controllerZoneCueDurationMilliseconds(zero,saveCues[1],7300,100)!=20)return 69;
    queueCalibrationSaveCue(saveCues,true,true,7300);
    queueMenuButtonCue(saveCues,true,true,7400);
    if(mixControllerZoneCue(zero,saveCues[1],7400).active
        ||!near(mixControllerZoneCue(zero,saveCues[1],7435).amplitude,.85f))return 70;
    // The radial guide overrides old high chainsaw rumble, so the
    // zone centre may genuinely be silent, on the weapon hand only.
    const XInputHapticSignal zoneCentre{};
    const XInputHapticSignal zoneEdge{.86f,125.f,true};
    if(mixChainsawZoneGuidance(normalStrong,zoneCentre,true,true).active)return 52;
    const auto nearEdge=mixChainsawZoneGuidance(normalStrong,zoneEdge,true,true);
    if(!nearEdge.active||!near(nearEdge.amplitude,.86f)
        ||!near(nearEdge.frequencyHz,125.f))return 53;
    if(!near(mixChainsawZoneGuidance(normalStrong,zoneEdge,true,false).amplitude,.95f)
        ||!near(mixChainsawZoneGuidance(normalStrong,zoneEdge,false,true).amplitude,.95f))return 54;
    const auto zoneDamage=mergeDamageImpactHapticSignal(zoneCentre,.9f,115.f,true);
    if(!zoneDamage.active||!near(zoneDamage.amplitude,.9f))return 55;
    return 0;
}
