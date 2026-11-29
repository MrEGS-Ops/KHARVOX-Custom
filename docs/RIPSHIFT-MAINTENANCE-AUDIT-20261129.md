# RIPSHIFT maintenance audit — 2026-11-29

Baseline: experimental #179, native #177, native compile preflight #164 all successful at bd4e1bd21175c6f242e5246c2242c47cc82eaa20. Rollback: `rollback/RIPSHIFT-pre-maintenance-179`. Successful compilation is not headset validation.

## Confirmed removals
- OpenXR: unreferenced private pauseHandName helper. Checked OpenXR translation unit and its local implementation includes.
- HUD: unreferenced private getAnchorPose and roleIndex helpers; unused HUD identity writer (reader and identity matching remain).
- HUD: disconnected legacy per-role keyboard calibration loader, writer, hotkey poller and exclusively owned defaults/state/path helper. No active caller in the HUD translation unit; active profile/flat/offhand calibration and existing user files are retained.
- No game settings, native signatures, tracking transforms, public API, packaged files, or build workflows intentionally changed.

## Preserve / review with owner before further removal
- Spatial lock and original Gunslinger geometry/coordinate paths: retain as experiment and fallback pending headset/body tracking investigation.
- Menu policy helpers still covered by tests (developer tap, gamepad targets, editable/toggle policies): confirm desired compatibility before retiring.
- Chainsaw retired-mode enum/mapping and old diagnostic policies: trace saved config, test coverage and experimental consumers before deleting.
- Object discovery, melee activation, grapple variants, guided testing and six native research groups: still connected to runtime; determine which investigations have sufficient evidence before removing. Preserve mesh/contact, activation and release research until resolved.
- Camera hook installer candidates (ledge trace axis, shader arena, Vulkan backend and backend owner guards): no obvious caller in initial scan; retain because low-level hook safety and nested includes require further dependency review.
- Legacy HUD identity reader, portable settings and compatibility readers: still referenced; retain.
- Native upstream rendering, launcher compatibility, build pipelines, package files, shader assets and other diagnostics: not fully audited; no deletion authorized by this initial pass.

## Verification
Initial inventory: 842 tree entries. This is a scoped source audit, not a full compiler/static-analysis or headset audit. Run same-branch builds and regression tests. Do not start body-tracking changes in this commit.

## Pass 2
- Removed obsolete seven-heading-tap DEV unlock state and test; current radial grip/trigger unlock retained.
- Removed uncalled legacy DEV toggle classifier and weapon-grip menu target mapper, with only their isolated assertions. Retain current calibration and DEV navigation coverage.
- Renamed preflight display title to RIPSHIFT Compile Preflight; unchanged filename, triggers, commands and artifacts.
- Launcher currently forces three old story experiments OFF in ApplyCurrentAvailability, but native environment readers and shared story/camera services remain live. Do not remove shared services without tracing their callers.
- Launcher sets chainsaw experimental mode 9, while native code still accepts old modes and defaults to GripPull without the launcher. Keep PAINSAW/trigger rev and native fallback until the obsolete mode branches can be separated and tested.
- Current guided research suite still has active evidence collection. No uploaded evidence was inspected during this pass, so no assertion that particular investigations are complete and no research deletion.
- Retained four low-level hook candidates pending full nested dependency/callback review.

## Pass 3 — retire activation routes
- Removed XR per-frame state, input classification and calls for Story Cinematic Skip, Story Free Walk and Uninterrupted Story. Native helper implementations and shared configuration fields remain for dependency review; native environment loading no longer enables these three flags. Launcher strips their legacy environment variables and no longer adds the retired narrative debug CVar. Existing JSON properties remain for compatibility. Story Camera Focus and normal camera/action logic unchanged.
- PAINSAW's native mode is now explicitly TriggerRevPulses (mode 9), matching the previous launcher selection. Old mode environment overrides are ignored and stripped by launcher. Old mode policy code, shared haptic/timing paths and test fixtures remain pending a focused reduction; this is activation retirement, not full deletion. Direct launch without the old mode variable now uses mode 9 if the feature is active.
- No changes to research or anchor behaviour; no body tracking. Validate native and packaged builds plus headset regression before further reduction.
