# RIPSHIFT: read-only Dev investigations

Baseline executable DOOMx64vk.exe, 101529088 bytes, SHA256 3d8b4393649f80bdae85c19ae2c985c45ec9ac54f74ab04a18816e30ead63c21.

## Kill counter

Static disassembly verified the following paths (RVAs, not absolute addresses):
- 0xB06E50 formatter: 0xB06F02 reads [r13+0x30] data; offsets 0x3C6C through 0x3D8C, 0x20 apart. Counter IDs 0x1E3..0x1EC are summed and emitted as totalKills at 0xB07001.
- Glory total: 0xB06F76 sums 0xACC, 0x26C, 0xAEC; string reference 0xB06F96.
- Dossier 0xBBB9C0 reads game global RVA 0x5B0F6D0, then [game+0x49FE30]; calls 0xC9F530, which selects a per-player metrics slot (0..11, stride 0xADA8). 0xC9F580 confirms data pointer at metrics+0x60+slot*stride.
- 0xC9FAD0 is kill-registration candidate; 0xC9FC82 calls 0xCAC420. 0xCAC837 references idPlayerMetrics::TrackWeaponKillStats. These are not hooked; ABI and attribution require additional validation.
- stat_enemies_killed 0x2238548; totalKills 0x220BC40; gloryKills 0x220BC28; headshotEnemyKills 0x220FBD8; killsbytype 0x2237710; totalareakills 0x22376F0.

The DEV Kill Counter guide checks multiple exact instruction signatures before reading candidate totals. It reads only with ReadProcessMemory, checks data pointer stability and bounds, logs changed slot totals and raw buckets, and never calls native functions or writes memory. All slots are labelled attribution UNVERIFIED. Zero data and multiple readable slots are not proof of local player attribution. Headshot, species, damage cause and chainsaw classification are manual test cases, not dedicated decoded live fields yet. NEXT records candidate data, not a pass. Reload/level changes retain the active manual step. No production counter or save writes.

## Body / weapon anchor

Guided manual checks for glance ranges, 70–85 degree dwell, >85 degree movement, return, body turns, artificial turns, crouch, holsters, recenter, both primary hands, temporary support grip and save/cancel. The diagnostic logs head yaw/pitch, accepted physical yaw, spatial zone yaw/validity/clearance and head position during gameplay. Physical torso and shoulder positions are not measured; current spatial policy is a rigid yaw estimate. No V8 timing algorithm or calibration default changes applied. Prior proposed V8 profile for later comparison: ±75 degree clearance, 15 degree bypass; 0–70 no following, 70–85 delay 2.5s at 5→35 deg/s, >85 delay 0.15s at 90→240 deg/s; neutral recovery ±10 degrees, 0.15s, 90 deg/s. This is a proposed profile, not installed behavior.

The executable also contains genuine native animation/third-person body leads: `playerTorso` RVA 0x2253020 (code references 0xC40596, 0xDE57C5), `pmec_TraceBodyAngles` 0x2294CE0, `pm_torsoTrackRate` 0x22A2A98, `pm_torsoYawClamp` 0x22A2AF0, `fx_leftshoulder` / `fx_rightshoulder` 0x22A76B8 / 0x22A76C8, `idAnimator_TorsoTracker` 0x2585E10, and `thirdPersonBody` 0x25FFCF8. These are static leads, not verified native joint transforms; the animated game torso would not necessarily match a physical user torso. The body diagnostic now logs all four existing zone centres in tracking space and samples live calibration stages/support-preview states even while the guide is paused.

## Grab

Only kick-first Dynamic Surface Offset remains selectable. Old persistent preference is ignored at load (file preserved); legacy melee and pistol activation routes disabled. Native Interaction Research remains separate; old helpers retained until verified safe to remove. No mesh or collision algorithm change.

## Validation

Headset testing required. Run guides individually; RECORD / NEXT records observations, SKIP indicates no test. Check logs for [KILL-COUNTER] and [BODY-ANCHOR]. Do not interpret readable memory as validated kill attribution.

## Headshot follow-up (December 2)
The existing DEV Kill Counter guide now runs four targeted trials: one body kill, one non-fatal head hit, and two individual fatal headshot kills. It snapshots only signature-gated local slot 0 data through the already observed kill bucket region (0x3da0 bytes), logs changed aligned 32-bit fields, and intersects zero-delta controls with +1 fatal trials. Candidate offsets are decimal and not a verified native headshot field; fields outside this range are not tested. No production counter or fake HUD value is introduced.

## December 2: native torso probe and laser calibration
DEV > Body / Weapon Anchor > Native Torso Probe starts the existing guided movement trials without switching the spatial comparison mode. While armed, the read-only probe logs exact code windows at the known playerTorso xrefs, static name strings, current native body-camera and player-physics pose, HMD yaw and cutscene/gameplay state every 250 ms, including during cinematics. The same evidence is collected in the automatic body investigator. A matching kill-path signature is required before reading the known candidate RVAs. These are code and context captures, NOT a decoded skeletal torso transform; no speculative pointer dereferences, native calls or hooks are added. Further disassembly of the code windows is required to identify animator and joint access paths.

DEV > Kick & Grab > Laser Calibrator Right / Left: release Grip for XYZ origin adjustment (left stick XY, right stick depth), hold selected hand Grip and move its stick for yaw/pitch about the origin, A resets draft, RT saves, B cancels. The independent profile file `grab_laser_calibration.cfg` is applied to both production ray and visual ray. Headset validation required.
