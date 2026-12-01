#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace kharvox {

constexpr float xinputHapticMotorMaximum = 65535.0f;
constexpr float xinputHapticDeadzone = 0.04f;
constexpr float xinputHapticMinimumAmplitude = 0.0f;
constexpr float xinputHapticMaximumAmplitude = 1.0f;
constexpr float xinputHapticLowFrequencyHz = 60.0f;
constexpr float xinputHapticHighFrequencyHz = 220.0f;
constexpr float xinputHapticMinimumFrequencyHz = 40.0f;
constexpr float xinputHapticMaximumFrequencyHz = 320.0f;
constexpr float xinputHapticAmplitudeChangeThreshold = 0.02f;
constexpr float xinputHapticFrequencyChangeThresholdHz = 4.0f;
constexpr std::uint64_t xinputHapticRefreshIntervalMilliseconds = 75;
constexpr std::uint64_t xinputHapticPulseDurationMilliseconds = 100;
constexpr std::uint64_t xinputHapticErrorRetryMilliseconds = 500;
constexpr std::uint64_t xinputHapticTransientHoldMilliseconds = 45;
constexpr std::uint64_t weaponFireHapticFallbackHoldMilliseconds = 60;
constexpr float weaponFireHapticFallbackAmplitude = 0.45f;
constexpr float weaponFireHapticFallbackFrequencyHz = 160.0f;

inline std::uint32_t packXInputRumble(
    std::uint16_t lowMotorSpeed, std::uint16_t highMotorSpeed) {
    return static_cast<std::uint32_t>(lowMotorSpeed)
        | (static_cast<std::uint32_t>(highMotorSpeed) << 16);
}

inline std::uint16_t xinputRumbleLowMotor(std::uint32_t packed) {
    return static_cast<std::uint16_t>(packed & 0xffffu);
}

inline std::uint16_t xinputRumbleHighMotor(std::uint32_t packed) {
    return static_cast<std::uint16_t>(packed >> 16);
}

inline std::uint32_t mergeXInputRumblePeaks(
    std::uint32_t left, std::uint32_t right) {
    return packXInputRumble(
        std::max(xinputRumbleLowMotor(left), xinputRumbleLowMotor(right)),
        std::max(xinputRumbleHighMotor(left), xinputRumbleHighMotor(right)));
}

struct XInputRumbleFrameAccumulator {
    std::uint32_t heldTransient{};
    std::uint64_t holdUntilMilliseconds{};
};

inline std::uint32_t selectXInputRumbleForFrame(
    XInputRumbleFrameAccumulator& accumulator,
    std::uint32_t current,
    std::uint32_t pendingPeak,
    std::uint64_t nowMilliseconds) {
    if (pendingPeak != 0) {
        accumulator.heldTransient = pendingPeak;
        accumulator.holdUntilMilliseconds = nowMilliseconds
            + xinputHapticTransientHoldMilliseconds;
    }
    if (accumulator.heldTransient != 0
        && nowMilliseconds >= accumulator.holdUntilMilliseconds) {
        accumulator = {};
    }
    return mergeXInputRumblePeaks(current, accumulator.heldTransient);
}

inline void resetXInputRumbleFrameAccumulator(
    XInputRumbleFrameAccumulator& accumulator) {
    accumulator = {};
}

struct XInputHapticSignal {
    float amplitude{};
    float frequencyHz{};
    bool active{};
};

// Preserve the existing DOOM/weapon pulse when it is stronger, but give
// damage a separate steady-frequency impact when the native effect is weak.
// No additional controller write: this is mixed by the normal OpenXR writer.
// The positional guide deliberately replaces chainsaw motor/cutting texture
// ONLY on the weapon hand of a confirmed native execution. Without priority,
// strong cutting rumble drowns out the near-silent centre of the circle.
// Caller still merges damage after this, so genuine impacts are preserved.
inline XInputHapticSignal mixChainsawZoneGuidance(
    const XInputHapticSignal& base,
    const XInputHapticSignal& guidance,
    bool guideActive,bool weaponHand) noexcept {
    return guideActive&&weaponHand?guidance:base;
}

// On confirmed X6 chainsaw kills, the right controller owns the rumble.
// Native XInput, weapon-click and damage mixing must not mask the pull accent.
// The caller decides whether the kill is active and the session is focused.
inline XInputHapticSignal prioritizeRightChainsawRevHaptic(
    const XInputHapticSignal& mixed,
    const XInputHapticSignal& chainsaw,
    bool confirmedX6RightHand) noexcept {
    return confirmedX6RightHand&&chainsaw.active?chainsaw:mixed;
}

inline XInputHapticSignal mergeDamageImpactHapticSignal(
    const XInputHapticSignal& existing,
    float damageAmplitude, float damageFrequencyHz, bool damageActive) {
    if (!damageActive || (existing.active && existing.amplitude >= damageAmplitude))
        return existing;
    return {damageAmplitude, damageFrequencyHz, true};
}

inline XInputHapticSignal selectNativeOrWeaponFireHapticSignal(
    const XInputHapticSignal& nativeSignal,
    bool weaponFireFallbackActive) {
    if (nativeSignal.active)
        return nativeSignal;
    if (!weaponFireFallbackActive)
        return {};
    return {
        weaponFireHapticFallbackAmplitude,
        weaponFireHapticFallbackFrequencyHz,
        true
    };
}

inline std::uint32_t selectBhapticsRumbleState(
    std::uint32_t nativeRumble,
    const XInputHapticSignal& nativeSignal,
    const XInputHapticSignal& combinedSignal) {
    if (nativeSignal.active)
        return nativeRumble;
    if (!combinedSignal.active)
        return 0;
    const auto fallbackMotor = static_cast<std::uint16_t>(std::lround(
        std::clamp(combinedSignal.amplitude, 0.0f, 1.0f)
            * xinputHapticMotorMaximum));
    // The explicit weapon fallback has no native low/high motor pair. Treat
    // it as upper-torso/high-frequency energy while retaining native pairs
    // unchanged for every signal DOOM actually sends through XInput.
    return packXInputRumble(0, fallbackMotor);
}

struct AdditiveHapticFanout {
    XInputHapticSignal controllerSignal{};
    std::uint32_t bhapticsRumble{};
};

inline AdditiveHapticFanout selectAdditiveHapticFanout(
    std::uint32_t nativeRumble,
    const XInputHapticSignal& nativeSignal,
    bool weaponFireFallbackActive) {
    const auto controllerSignal = selectNativeOrWeaponFireHapticSignal(
        nativeSignal, weaponFireFallbackActive);
    return {
        controllerSignal,
        selectBhapticsRumbleState(
            nativeRumble, nativeSignal, controllerSignal)
    };
}

inline std::array<XInputHapticSignal, 2> routeXInputHapticSignal(
    const XInputHapticSignal& combined,
    bool weaponRumble,
    bool leftHanded,
    bool twoHandLatched) {
    std::array<XInputHapticSignal, 2> desired{combined, combined};
    if (combined.active && weaponRumble && !twoHandLatched)
        desired[leftHanded ? 1 : 0] = {};
    return desired;
}

inline float filterXInputHapticMotor(std::uint16_t motorSpeed) {
    const float normalized = static_cast<float>(motorSpeed)
        / xinputHapticMotorMaximum;
    if (normalized <= xinputHapticDeadzone)
        return 0.0f;
    return std::clamp(
        (normalized - xinputHapticDeadzone) / (1.0f - xinputHapticDeadzone),
        0.0f, 1.0f);
}

inline XInputHapticSignal mapXInputRumble(
    std::uint16_t lowMotorSpeed, std::uint16_t highMotorSpeed) {
    const float low = filterXInputHapticMotor(lowMotorSpeed);
    const float high = filterXInputHapticMotor(highMotorSpeed);
    const float weight = low + high;
    if (weight <= 0.0f)
        return {};

    XInputHapticSignal signal{};
    signal.active = true;
    signal.amplitude = std::clamp(
        std::max(low, high), xinputHapticMinimumAmplitude,
        xinputHapticMaximumAmplitude);
    signal.frequencyHz = std::clamp(
        (low * xinputHapticLowFrequencyHz
            + high * xinputHapticHighFrequencyHz) / weight,
        xinputHapticMinimumFrequencyHz, xinputHapticMaximumFrequencyHz);
    return signal;
}

inline bool materiallyDifferent(
    const XInputHapticSignal& left, const XInputHapticSignal& right) {
    if (left.active != right.active)
        return true;
    if (!left.active)
        return false;
    return std::fabs(left.amplitude - right.amplitude)
            >= xinputHapticAmplitudeChangeThreshold
        || std::fabs(left.frequencyHz - right.frequencyHz)
            >= xinputHapticFrequencyChangeThresholdHz;
}

enum class XInputHapticCommand {
    None,
    Apply,
    Stop,
};

// UI clicks join the per-hand output after native/bHaptics fanout. They never
// create vest rumble or replace a stronger native controller effect.
struct ControllerClickState {
    std::uint64_t untilMilliseconds{};
};

inline void queueControllerClick(ControllerClickState& state, std::uint64_t now) {
    state.untilMilliseconds = now + 25;
}

inline XInputHapticSignal mixControllerClick(
    const XInputHapticSignal& native, const ControllerClickState& click,
    std::uint64_t now) {
    if (now >= click.untilMilliseconds) return native;
    if (native.active && native.amplitude >= 0.5f) return native;
    return {0.5f, 160.0f, true};
}

inline std::uint64_t controllerHapticDurationMilliseconds(
    const XInputHapticSignal& native, const ControllerClickState& click,
    std::uint64_t now) {
    if (!native.active && now < click.untilMilliseconds)
        return click.untilMilliseconds - now;
    return xinputHapticPulseDurationMilliseconds;
}

// Wheel zone convention is 0=right,1=left, unlike the OpenXR output
// array (0=left,1=right). Keep this mapping explicit and testable.
inline int hapticOutputForPhysicalSide(int side){
    return side==0?1:side==1?0:-1;
}
// Tactile cues remain local to the correct physical hand. They do not
// contribute to bHaptics, and cannot mask stronger weapon or damage rumble.
struct ControllerZoneCue {
    std::uint64_t untilMilliseconds{};
    float amplitude{};
    float frequencyHz{};
    std::uint64_t startedMilliseconds{};
    std::uint32_t pulseLengthMilliseconds{},pulsePeriodMilliseconds{};
};
inline void queueControllerZoneCue(ControllerZoneCue& cue,
    std::uint64_t now,std::uint32_t durationMilliseconds,
    float amplitude,float frequencyHz){
    cue.untilMilliseconds=now+durationMilliseconds;
    cue.amplitude=std::clamp(amplitude,0.0f,1.0f);
    cue.frequencyHz=frequencyHz;
    cue.startedMilliseconds=now;
    cue.pulseLengthMilliseconds=durationMilliseconds;
    cue.pulsePeriodMilliseconds=durationMilliseconds;
}
// Race start: simultaneous short ticks, followed by one long full-strength
// pulse on BOTH hands. Separate from menu/calibration/holster cues.
inline void queueLevelRunCue(std::array<ControllerZoneCue,2>& cues,bool go,std::uint64_t now){
    for(auto& cue:cues)queueControllerZoneCue(cue,now,go?350u:35u,go?1.f:.35f,go?110.f:175.f);
}
// Physical zone entry and confirmation share exactly the same pulse.
inline constexpr std::uint32_t physicalZonePulseMs=85;
inline constexpr std::uint32_t physicalConfirmationGapMs=50;
inline constexpr float physicalZoneAmplitude=.85f;
inline constexpr float physicalZoneFrequencyHz=175.f;
inline void queuePhysicalZoneEntryCue(ControllerZoneCue& cue,std::uint64_t now){
    queueControllerZoneCue(cue,now,physicalZonePulseMs,physicalZoneAmplitude,physicalZoneFrequencyHz);
}
inline void queuePhysicalDoublePulse(ControllerZoneCue& cue,std::uint64_t now){
    queuePhysicalZoneEntryCue(cue,now);
    cue.pulsePeriodMilliseconds=physicalZonePulseMs+physicalConfirmationGapMs;
    cue.untilMilliseconds=now+2*physicalZonePulseMs+physicalConfirmationGapMs;
}
// Physical calibration saves use the same double-pulse success pattern
// as holstering. Ordinary menu config changes use a light single pulse.
inline void queueCalibrationSaveCue(std::array<ControllerZoneCue,2>& cues,
    bool rightController,bool saved,std::uint64_t now){
    if(saved)queuePhysicalDoublePulse(cues[rightController?1:0],now);
}
inline void queueMenuSaveCue(std::array<ControllerZoneCue,2>& cues,
    bool rightController,bool saved,std::uint64_t now){
    if(!saved)return;
    auto& cue=cues[rightController?1:0];
    // A subsequent button click cannot truncate a physical confirmation.
    if(cue.pulsePeriodMilliseconds>cue.pulseLengthMilliseconds
        &&now>=cue.startedMilliseconds&&now<cue.untilMilliseconds)return;
    queueControllerZoneCue(cue,now,20,.45f,170.f);
}
inline void queueMenuButtonCue(std::array<ControllerZoneCue,2>& cues,
    bool rightController,bool activated,std::uint64_t now){
    queueMenuSaveCue(cues,rightController,activated,now);
}
// Tiny pointer detents never repeat on a stationary target. A short
// refractory interval suppresses chatter at neighbouring hit boundaries.
struct MenuHoverCueState {
    int context{-1},target{-1};
    std::uint64_t lastAt{};
    bool emitted{};
};
inline bool menuHoverCueEntered(MenuHoverCueState& state,int context,int target,
    std::uint64_t now) noexcept {
    if(context!=state.context){state.context=context;state.target=-1;}
    if(target==state.target)return false;
    state.target=target;
    if(target<0)return false;
    if(state.emitted&&now>=state.lastAt&&now-state.lastAt<45)return false;
    state.lastAt=now;state.emitted=true;return true;
}
inline void queueMenuHoverCue(ControllerZoneCue& cue,std::uint64_t now){
    queueControllerZoneCue(cue,now,10,.18f,170.f);
}
inline bool controllerZoneCuePulseActive(const ControllerZoneCue& cue,std::uint64_t now){
    return now>=cue.startedMilliseconds&&now<cue.untilMilliseconds
        &&cue.pulsePeriodMilliseconds>0
        &&((now-cue.startedMilliseconds)%cue.pulsePeriodMilliseconds)<cue.pulseLengthMilliseconds;
}
inline XInputHapticSignal mixControllerZoneCue(
    const XInputHapticSignal& base,
    const ControllerZoneCue& cue,std::uint64_t now){
    if(!controllerZoneCuePulseActive(cue,now)
       ||(base.active&&base.amplitude>=cue.amplitude))return base;
    return {cue.amplitude,cue.frequencyHz,true};
}
inline std::uint64_t controllerZoneCueDurationMilliseconds(
    const XInputHapticSignal& base,
    const ControllerZoneCue& cue,std::uint64_t now,
    std::uint64_t fallback){
    if(controllerZoneCuePulseActive(cue,now)
       &&(!base.active||base.amplitude<cue.amplitude)) {
        const auto elapsed=(now-cue.startedMilliseconds)%cue.pulsePeriodMilliseconds;
        return std::max<std::uint64_t>(1,cue.pulseLengthMilliseconds-elapsed);
    }
    return fallback;
}

struct XInputHapticOutputState {
    bool effectActive{};
    XInputHapticSignal lastApplied{};
    std::uint64_t refreshAtMilliseconds{};
    std::uint64_t retryAtMilliseconds{};
};

inline XInputHapticCommand selectXInputHapticCommand(
    const XInputHapticOutputState& state,
    const XInputHapticSignal& desired,
    std::uint64_t nowMilliseconds) {
    if (!desired.active)
        return state.effectActive
            ? XInputHapticCommand::Stop : XInputHapticCommand::None;
    if (nowMilliseconds < state.retryAtMilliseconds)
        return XInputHapticCommand::None;
    if (!state.effectActive
        || materiallyDifferent(state.lastApplied, desired)
        || nowMilliseconds >= state.refreshAtMilliseconds)
        return XInputHapticCommand::Apply;
    return XInputHapticCommand::None;
}

inline void noteXInputHapticApplySucceeded(
    XInputHapticOutputState& state,
    const XInputHapticSignal& applied,
    std::uint64_t nowMilliseconds,
    std::uint64_t durationMilliseconds = xinputHapticPulseDurationMilliseconds) {
    state.effectActive = true;
    state.lastApplied = applied;
    state.refreshAtMilliseconds = nowMilliseconds
        + std::min(xinputHapticRefreshIntervalMilliseconds, durationMilliseconds);
    state.retryAtMilliseconds = 0;
}

inline void noteXInputHapticApplyFailed(
    XInputHapticOutputState& state, std::uint64_t nowMilliseconds) {
    state.retryAtMilliseconds = nowMilliseconds
        + xinputHapticErrorRetryMilliseconds;
}

inline void noteXInputHapticStopAttempted(XInputHapticOutputState& state) {
    // The pulses are deliberately short. Even if xrStopHapticFeedback fails,
    // treating this as stopped prevents a zero-valued XInput state from
    // producing one stop call per frame.
    state = {};
}

inline void resetXInputHapticOutputState(XInputHapticOutputState& state) {
    state = {};
}

} // namespace kharvox
