// Offline, read-only guided testing. XR-thread state only. Native evidence
// crosses threads as counters and snapshots, never as engine pointers.
struct GuidedStep {const char* text;unsigned event;};
struct GuidedPlan {const char* title;std::array<GuidedStep,12> steps;unsigned count;};
unsigned headshotPlanCount=kharvox::headshotResearch::baseSteps;
unsigned propFollowupFlags{};
enum GuidedEvent:unsigned {GuideHold,GuideRelease,GuideCollect,GuideHorizontal,GuideVertical,GuideManual};
GuidedPlan guidedPlan(unsigned id){
    using S=GuidedStep;
    if(id==17&&s.vrHandMenu.allInvestigations)return {"HEADSHOT / TWO-LEAD VALIDATION",{{S{"Control: ONE body-only kill. Wait for RECORD, then select it.",GuideManual},
        S{"Nonfatal head-hit control: no kills. RECORD when done.",GuideManual},
        S{"ONE fatal headshot. Wait for metric updates, then RECORD.",GuideManual},
        S{"Mixed control: ONE body-only kill, pause two seconds, then ONE fatal headshot. RECORD.",GuideManual},
        S{"Idle: no firing or kills for three seconds, then RECORD.",GuideManual}}},kharvox::headshotResearch::focusedSteps};
    if(id==17)return {"HEADSHOT COUNTER / VALIDATION",{{S{"Kill ONE demon using body hits only, then RECORD.",GuideManual},
        S{"Hit ONE living demon in the head without killing it, then RECORD.",GuideManual},
        S{"Record ONE fatal in-game headshot, with no other kills.",GuideManual},
        S{"Repeat on a different demon; ONE fatal headshot, then RECORD.",GuideManual},
        S{"Idle control: do not fire or kill anything for three seconds, then RECORD.",GuideManual},
        S{"Repeat the body-only kill control, exactly ONE kill, then RECORD.",GuideManual},
        S{"Record ONE more fatal headshot using a different enemy or weapon.",GuideManual},
        S{"FOLLOW-UP: remaining candidates are ambiguous; repeat ONE fatal headshot.",GuideManual}}},headshotPlanCount};
    if(id==18&&nativeTorsoAdaptive()){
        if(nativeTorsoFocused())return {"TORSO / RENDER ANCHOR",{{S{"Hold both controllers against hips. Face forward and stand still until capture.",GuideManual},
            S{"Hands stay at hips. HEAD ONLY: turn head left/right, hips still; return and RECORD.",GuideManual},
            S{"Hands stay at hips. WHOLE BODY: turn feet, hips and head together; return and RECORD.",GuideManual},
            S{"Hands at hips. STICK ONLY: turn in game without turning your head or hips; RECORD.",GuideManual},
            S{"Hands at hips. BODY ONLY: turn hips and feet a little while looking straight ahead; return and RECORD.",GuideManual},
            S{"Hands at hips. MOVE ONLY: walk forward using the left stick, stop and RECORD. Do not turn.",GuideManual}}},kharvox::torsoResearch::focusedSteps};
        const char* follow=nativeTorso.followup==kharvox::torsoResearch::PitchControl?
            "FOLLOW-UP: shoulders still; look up and down, return, then RECORD.":
            nativeTorso.followup==kharvox::torsoResearch::TranslationControl?
            "FOLLOW-UP: face forward, walk a little and return using the stick, then RECORD.":
            "FOLLOW-UP: turn your whole body left and right again, then RECORD.";
        return {"NATIVE TORSO / ADAPTIVE",{{S{"Stand still facing forward for two seconds.",GuideManual},
            S{"HEAD ONLY: look left/right about 45 degrees, shoulders still. Return and RECORD.",GuideManual},
            S{"WHOLE BODY: turn shoulders, feet and head together; return and RECORD.",GuideManual},
            S{"STICK ONLY: turn left/right without moving your head; return and RECORD.",GuideManual},
            S{"CROUCH ONLY: lower and stand facing forward. RECORD.",GuideManual},
            S{follow,GuideManual},S{"If a story animation is available, watch it, then RECORD; otherwise SKIP.",GuideManual}}},7};
    }
    if(id==18&&s.vrHandMenu.anchorFreePlay)return {"ANCHOR FREE PLAY",{{S{"Fight normally. Mark an issue if a draw feels wrong; finish when ready.",GuideManual}}},1};
    if(id==18)return {"BODY / WEAPON ANCHOR",{{S{"Stand normally, feet and shoulders facing forward. Look straight ahead until the double buzz.",GuideManual},S{"HEAD ONLY: keep feet, hips and shoulders still. Follow left 25 deg, centre, right 25 deg, centre cues.",GuideManual},S{"HEAD ONLY: shoulders and feet still. Follow the 45 deg cues.",GuideManual},S{"HEAD ONLY: shoulders and feet still. Follow the 60 deg cues.",GuideManual},S{"HEAD ONLY: turn left 77 deg, hold 3 seconds, then centre. Do not rotate your body.",GuideManual},S{"HEAD ONLY: turn right near 88 deg only if comfortable, then return. SKIP if uncomfortable.",GuideManual},S{"WHOLE BODY: turn feet, hips, shoulders and head together 60 deg left; return together.",GuideManual},S{"STICK ONLY: keep head, shoulders and feet still. Turn using right thumbstick, then RECORD.",GuideManual},S{"CROUCH ONLY: face forward, lower your body, then stand again.",GuideManual},S{"Fight normally. Draw and holster both sides and use the wheel; then RECORD.",GuideManual}}},10};
    if(id==6)return {"MOVABLE PROP / COLLISION",{{S{"Aim at a stationary non-explosive prop. Hold Grip until data is captured; RECORD.",GuideCollect},
        S{"Release Grip. Kick the SAME prop, then immediately aim and hold Grip while it is moving; RECORD.",GuideCollect},
        S{"Aim and hold Grip at a DIFFERENT movable prop model; RECORD.",GuideCollect},
        S{(propFollowupFlags&8u)?"FOLLOW-UP: return to the last prop; view it from a new angle to check pose mismatch.":(propFollowupFlags&16u)?"FOLLOW-UP: aim at the last prop from another side to compare collision/render extents.":"FOLLOW-UP: observe the last prop after it settles; hold Grip and RECORD.",GuideCollect}}},4};
    if(id==8)return {"MOVABLE PROP / HELD PHYSICS",{{S{"Kick a non-explosive prop, immediately grab with your free hand; hold it steady and RECORD.",GuideHold},
        S{"Hold the same prop in front. Walk forward/back with the stick, then RECORD.",GuideCollect},
        S{"Hold the same prop beside you. Strafe left/right with the stick, then RECORD.",GuideCollect},
        S{"Release Grip and observe the prop settle under native gravity; RECORD.",GuideRelease}}},4};
    const unsigned group=(id-5)%6;
    const char* titles[]{"MESH / SURFACE RAY","COLLISION / STATIC WORLD","ACTIVATION / CALLBACK","HELD OBJECT / MOVEMENT","PLAYER MOVEMENT","NATIVE LEDGE CHECKS"};
    const char* actions[]{"Aim support hand at a prop; hold Grip","Aim at a nearby non-explosive prop with your free hand; hold Grip until data is recorded","Aim weapon hand at stationary prop; melee normally","Kick a non-explosive prop; grab and walk with it","Walk, strafe and jump; try a solid wall","Perform a normal native jump and mantle"};
    if(group==3)return {titles[group],{{S{"Kick a non-explosive prop; grab it with support Grip",GuideHold},S{"Keep Grip held. Walk forward/back with prop in front, beside and above you",GuideCollect}}},2};
    if(group==4)return {titles[group],{{S{"Walk or strafe on level ground",GuideHorizontal},S{"Jump and land; observe vertical movement",GuideVertical}}},2};
    return {titles[group],{{S{actions[group],GuideCollect}}},1};
}
struct GuidedRun {
    unsigned id{99},step{},finished{},activeMask{},queued{},capturedSteps{},skippedSteps{};
    unsigned evidenceBase{},releaseBase{},horizontalBase{},verticalBase{};
    unsigned propFirstHandle{},propLastHandle{},propSerialBase{},heldSerialBase{};
    unsigned long long propLastMovementAt{};
    std::array<char,160> propFirstModel{};
    KharvoxPropResearchSample propObserved{};
    unsigned completedGroups{},partialGroups{},skippedGroups{};
    unsigned long long generation{},stepStart{},lastTick{},elapsed{},completeAt{},lastSample{};
    bool observed{};
    std::string previous,detail;
    bool baselineReady{},sampleValid{},generationChanged{},bodyReferenceValid{};
    unsigned stableMs{},bodyPhase{},hipBase{},wheelBase{};
    unsigned long long sampleAt{},bodyEventAt{},angleHoldAt{};
    bool angleInside{};
    float bodyNeutral{},bodyHead{},bodyZone{},bodyTarget{},bodyStartHeight{},bodyLastZone{},bodyPeak{},bodySpeed{},bodyMaxSpeed{},bodyError{},bodyMaxError{},bodyMaxDisplacement{},bodyDelayMs{-1.f};
    std::array<std::int64_t,1> killBase{},killLast{};
    unsigned long long headshotStableSince{},headshotBaselineAt{};
    static constexpr unsigned headshotWords=0x3da0/4;
    std::array<std::int32_t,headshotWords> headshotBase{},headshotLatest{};
    std::array<bool,headshotWords> headshotCandidates{},headshotEventCandidates{};
    std::array<std::int32_t,headshotWords> headshotBeforeEvent{};
    unsigned long long headshotEventAt{};bool headshotEventCaptured{};
    std::uintptr_t headshotIdentity{};
    unsigned headshotRecordedMask{};
    std::array<bool,2> anchorGripPrevious{};
};
GuidedRun guidedRun{};
// Central outstanding-research registry. Add future guided modules here;
// retire a module only after its evidence has been reviewed. IDs match
// guidedPlan and the native research routing contract.
struct GuidedResearchEntry {unsigned id;bool outstanding;};
constexpr GuidedResearchEntry guidedResearchRegistry[]={
    // Dec 2 owner session: all steps in groups 5-10 and 14 recorded
    // evidence on the first pass. A second pass skipped these same groups.
    // Retire from the automatic queue, not the manual diagnostic tools;
    // evidence capture does not imply native behavior has been validated.
    {5,false},{6,true},{7,false},{8,true},{9,false},{10,false},
    {14,false},{17,true},{18,true}
};
constexpr unsigned guidedOutstandingMask(){
    unsigned mask=0;for(const auto& entry:guidedResearchRegistry)
        if(entry.outstanding)mask|=1u<<entry.id;
    return mask;
}
constexpr unsigned allInvestigationMask=guidedOutstandingMask();
constexpr int guideX=94,guideY=12,guideW=772,guideH=228;
constexpr int guideButtonY=182,guideButtonH=38,guideButtonStep=187,guideButtonW=181;
int guidedHover=-1;
float guidedCursorX=-1.f,guidedCursorY=-1.f;
bool guidedTriggerPreviously{},guidedTriggerOwned{};
kharvox::hands::HandPose menuAimRay{};
float menuAimRayMetres{};
bool guidedCalibrationVisible(){
    const auto& m=s.vrHandMenu;
    return s.objectGripCalibrating||m.mode==kharvox::VrHandMenuMode::Calibrating;
}
bool guidedOverlayVisible(){
#if KHARVOX_EXPERIMENTAL_WORLD_GRAB
    return (s.vrHandMenu.allInvestigations||s.vrHandMenu.manualResearchGroup||s.vrHandMenu.researchQueueRunning)&&guidedRun.id>=5&&guidedRun.id<19
        &&(!guidedRun.completeAt||GetTickCount64()-guidedRun.completeAt<4000);
#else
    return false;
#endif
}
// Restore the pre-test spatial configuration, including unsaved offsets.
void guidedRestoreAnchor(){
    auto& m=s.vrHandMenu;if(!m.anchorComparisonActive)return;
    m.spatialZoneLock=m.anchorPriorSpatial;m.spatialOffsetsInitialized=m.anchorPriorOffsetsInitialized;
    m.spatialOffsets=m.anchorPriorOffsets;m.spatialFrame=m.anchorPriorFrame;
    m.spatialCompensationLimit=m.anchorPriorLimit;m.anchorComparisonActive=false;
    s.headZoneEntered={};s.hipZoneEntered={};kharvox::resetQuickHipGestures(s.quickHolsters);s.handZoneCues={};
}
void guidedSetAnchorMode(){
    auto& m=s.vrHandMenu;
    if(!m.anchorComparisonActive){
        m.anchorPriorSpatial=m.spatialZoneLock;m.anchorPriorOffsetsInitialized=m.spatialOffsetsInitialized;
        m.anchorPriorOffsets=m.spatialOffsets;m.anchorPriorFrame=m.spatialFrame;
        m.anchorPriorLimit=m.spatialCompensationLimit;m.anchorComparisonActive=true;
    }
    m.spatialZoneLock=m.anchorResearchMode!=0;m.spatialOffsets=s.vrLiveSettings;m.spatialOffsetsInitialized=true;
    m.spatialCompensationLimit=75.f;m.spatialFrame={};
    s.headZoneEntered={};s.hipZoneEntered={};kharvox::resetQuickHipGestures(s.quickHolsters);s.handZoneCues={};
    log("[GUIDED-TEST] [BODY-MODE] "+std::to_string(m.anchorResearchMode));
}
// Restore pre-test spatial settings and turn off all transient collectors.
void guidedStopAll(){
    auto& m=s.vrHandMenu;
    guidedRestoreAnchor();
    m.allInvestigations=false;m.manualResearchGroup=0;m.anchorFreePlay=false;
    m.nativeResearchMask=0;m.nativeResearchTestMask=0;
    m.activeResearchMask=0;m.activeResearchTestMask=0;
    m.researchQueueRunning=false;m.activationInvestigator=false;
    nativeTorso={};
    m.guidedTestingEnabled=false;m.guidedCommand=0;guidedRun={};
}
void guidedStartAll(){
    guidedStopAll();
    auto& m=s.vrHandMenu;
    m.allInvestigations=true;m.guidedTestingEnabled=true;
    log("[GUIDED-TEST] MASTER START outstanding investigations");
}
#if KHARVOX_EXPERIMENTAL_WORLD_GRAB
unsigned guidedEnabledMask(){
    const auto& m=s.vrHandMenu;
    if(m.allInvestigations)return allInvestigationMask;
    if(m.manualResearchGroup==17||m.manualResearchGroup==18)return 1u<<m.manualResearchGroup;
    return (m.nativeResearchMask<<5)|((m.nativeResearchTestMask&8u)<<11);
}
void guidedBeginStep(const KharvoxGuidedEvidence& e,unsigned long long now){
    auto& g=guidedRun;
    g.headshotIdentity=0;g.headshotEventCaptured=false;g.headshotEventAt=0;
    if(g.id==18&&nativeTorsoAdaptive())nativeTorsoBegin(g.step);
    if((g.id==6||g.id==8)&&g.step==0){g.propFirstHandle=g.propLastHandle=0;g.propLastMovementAt=0;g.propFirstModel={};propFollowupFlags=0;}
    g.propSerialBase=e.prop.serial;g.heldSerialBase=e.heldProp.serial;g.propObserved={};
    if(g.id==17&&g.step==0){
        // Dec 3: no full-action counter candidate survived the controls.
        // Compare event-bracketed changes and full-action changes separately.
        g.headshotCandidates.fill(true);g.headshotEventCandidates.fill(true);
        if(s.vrHandMenu.allInvestigations)for(unsigned i=0;i<g.headshotWords;++i){
            g.headshotCandidates[i]=g.headshotEventCandidates[i]=kharvox::headshotResearch::focusedLead(i*4);
        }
        headshotPlanCount=kharvox::headshotResearch::baseSteps;g.headshotRecordedMask=0;
        log("[GUIDED-TEST] [HEADSHOT] EVENT WINDOW v2; previous full-action intersection=0; prior leads rejected, no counter validated");
    }
    g.observed=false;g.lastSample=0;g.baselineReady=false;g.sampleValid=false;g.generationChanged=false;g.stableMs=0;g.headshotStableSince=g.headshotBaselineAt=0;g.bodyReferenceValid=false;g.bodyPhase=0;g.bodyEventAt=0;g.angleHoldAt=0;g.angleInside=false;g.sampleAt=0;g.bodyPeak=g.bodyMaxSpeed=g.bodyMaxError=g.bodyMaxDisplacement=0;g.bodyDelayMs=-1.f;g.detail.clear();g.hipBase=s.vrHandMenu.anchorHipEvents;g.wheelBase=s.vrHandMenu.anchorWheelEvents;g.stepStart=now;g.elapsed=0;g.lastTick=now;g.releaseBase=e.releaseCount;g.horizontalBase=e.horizontalMotion;g.verticalBase=e.verticalMotion;
    if(g.id>=5&&g.id<17){const unsigned group=(g.id-5)%6;g.evidenceBase=e.collect[group];}
}
void guidedRecordHeadshotTrial(){
    auto& g=guidedRun;
    if(!g.sampleValid||!g.baselineReady||g.generationChanged)return;
    g.headshotRecordedMask|=1u<<g.step;
    std::string changed,remaining,eventRemaining,eventChanges;
    unsigned count=0,eventCount=0,eventChangedCount=0;
    for(unsigned i=0;i<g.headshotWords;++i){
        const auto before=g.headshotBase[i],after=g.headshotLatest[i];
        const auto delta=std::int64_t(after)-before;
        if(delta&&before>=0&&after>=0&&before<=100000000&&after<=100000000)
            changed+=" "+std::to_string(i*4)+":"+std::to_string(before)+">"+std::to_string(after);
        const bool match=kharvox::headshotResearch::matches(before,after,g.step);
        g.headshotCandidates[i]=g.headshotCandidates[i]&&match;
        if(g.headshotCandidates[i]){if(count<64)remaining+=" "+std::to_string(i*4);++count;}
        const auto eventBefore=g.headshotEventCaptured?g.headshotBeforeEvent[i]:before;
        const bool eventMatch=kharvox::headshotResearch::eventWindowMatches(before,eventBefore,after,g.step,g.headshotEventCaptured);
        g.headshotEventCandidates[i]=g.headshotEventCandidates[i]&&eventMatch
            &&(!s.vrHandMenu.allInvestigations||g.step!=3||match); // mixed sequence also requires total +1
        if(g.headshotEventCandidates[i]){if(eventCount<64)eventRemaining+=" "+std::to_string(i*4);++eventCount;}
        if(eventBefore!=after&&eventBefore>=0&&after>=0&&eventBefore<=100000000&&after<=100000000){
            if(eventChangedCount<128)eventChanges+=" "+std::to_string(i*4)+":"+std::to_string(eventBefore)+">"+std::to_string(after);
            ++eventChangedCount;
        }
    }
    log("[GUIDED-TEST] [HEADSHOT] step="+std::to_string(g.step+1)+" changed_offsets_decimal="+changed);
    log("[GUIDED-TEST] [HEADSHOT] candidate_offsets_decimal="+remaining+" count="+std::to_string(count)+" recorded_mask="+std::to_string(g.headshotRecordedMask)
        +" prior_15528="+std::to_string(g.headshotCandidates[15528/4])+" prior_15532="+std::to_string(g.headshotCandidates[15532/4])+" NOT_VALIDATED");
    log("[GUIDED-TEST] [HEADSHOT] event_window_changes="+eventChanges+" total="+std::to_string(eventChangedCount));
    for(unsigned off:kharvox::headshotResearch::confirmedLeads){const auto i=off/4;
        log("[GUIDED-TEST] [HEADSHOT] targeted_lead="+std::to_string(off)+" step="+std::to_string(g.step+1)
            +" baseline="+std::to_string(g.headshotBase[i])+" before_last_kill="+std::to_string(g.headshotEventCaptured?g.headshotBeforeEvent[i]:g.headshotBase[i])
            +" settled="+std::to_string(g.headshotLatest[i])+" candidate="+std::to_string(g.headshotEventCandidates[i])+" NOT_VALIDATED");
    }
    log("[GUIDED-TEST] [HEADSHOT] event_candidate_offsets="+eventRemaining+" count="+std::to_string(eventCount)
        +" recorded_mask="+std::to_string(g.headshotRecordedMask)+" NOT_VALIDATED");
    if(g.step==6&&kharvox::headshotResearch::extraTrial(eventCount,g.headshotRecordedMask))headshotPlanCount=kharvox::headshotResearch::maxSteps;
    if(g.step==6&&!eventCount)log("[GUIDED-TEST] [HEADSHOT] no surviving event candidates; stop repeating this scan");
}
void guidedAdvance(bool captured,const KharvoxGuidedEvidence& e,unsigned long long now){
    auto& g=guidedRun;if(g.id>=19)return;
    auto plan=guidedPlan(g.id);if(g.step>=plan.count)return;
    const char* status=g.id>=17?(captured?"ACTION_EVIDENCE_RECORDED_NOT_VALIDATED":"SKIPPED_OR_NO_DATA"):(captured?"DATA_RECORDED":"SKIPPED_NO_DATA");
    if(captured&&g.id==17){guidedRecordHeadshotTrial();plan=guidedPlan(g.id);}
    if(captured&&(g.id==6||g.id==8)){
        const auto& p=g.propObserved;
        if(g.step==0){g.propFirstHandle=p.handle;g.propFirstModel=p.modelKey;}
        if(p.handle)g.propLastHandle=p.handle;
        if(g.id==8&&(g.step==1||g.step==2))g.propLastMovementAt=p.at;
        if(g.id==6)propFollowupFlags=p.flags; // the follow-up refers to the last recorded collider
        log("[GUIDED-TEST] [PROP] step="+std::to_string(g.step+1)+" group="+std::to_string(g.id)
            +" handle="+std::to_string(p.handle)+" flags="+std::to_string(p.flags)+" model="+p.modelKey.data()
            +" pose_error="+std::to_string(p.poseError)+" extent_delta="+std::to_string(p.boundsDifference)+" diagnostic_only=1");
    }
    if(g.id==18&&nativeTorsoAdaptive()){
        if(captured)nativeTorso.selectedMask|=1u<<g.step;
        else for(auto& kv:nativeTorso.candidates)if(g.step<7){kv.second.evidence.count[g.step]=0;kv.second.evidence.peak[g.step]=0;}
        nativeTorsoRank(!nativeTorsoFocused()&&g.step==4);if(g.step+1==plan.count)nativeTorso.stage=99;
    }
    if(captured)++g.capturedSteps;else ++g.skippedSteps;
    g.previous=status;
    log("[GUIDED-TEST] group="+std::to_string(g.id)+" step="+std::to_string(g.step+1)
        +" outcome="+status+" action="+plan.steps[g.step].text+" elapsed_ms="+std::to_string(g.elapsed)+" data_retained=1");
    ++g.step;
    // No movement/release trial can be valid without the first acquired prop.
    // Explicit SKIP on initial acquisition ends this group as no data;
    // RETRY still repeats the first step without discarding other groups.
    if(g.id==8&&g.step==1&&!captured){
        while(g.step<plan.count){
            log("[GUIDED-TEST] group=8 step="+std::to_string(g.step+1)
                +" outcome=SKIPPED_NO_DATA reason=INITIAL_ACQUISITION_MISSING");
            ++g.skippedSteps;++g.step;
        }
    }
    if(g.step>=plan.count){
        g.finished|=1u<<g.id;g.completeAt=now;
        if(g.id==18)guidedRestoreAnchor();
        if(!g.capturedSteps)++g.skippedGroups;else if(g.skippedSteps)++g.partialGroups;else ++g.completedGroups;
        log("[GUIDED-TEST] end group="+std::to_string(g.id)+" captured_steps="+std::to_string(g.capturedSteps)
            +" skipped_steps="+std::to_string(g.skippedSteps)+" diagnostic_only=1");
        if(s.vrHandMenu.allInvestigations&&!(allInvestigationMask&~g.finished)){
            g.previous="All tests finished: "+std::to_string(g.completedGroups)+" captured / "+std::to_string(g.partialGroups)+" partial / "+std::to_string(g.skippedGroups)+" no data";
            log("[GUIDED-TEST] MASTER COMPLETE "+g.previous+"; diagnostic evidence only");
        }else if(g.id>=5&&g.id<17&&!(g.queued&~g.finished)){
            g.previous="Queue complete: "+std::to_string(g.completedGroups)+" captured / "+std::to_string(g.partialGroups)+" partial / "+std::to_string(g.skippedGroups)+" no data";
            log("[GUIDED-TEST] "+g.previous);
        }
    }else guidedBeginStep(e,now);
}
void guidedApplyResearchSelection(bool gameplay){
    auto& m=s.vrHandMenu;const auto& g=guidedRun;
    m.activeResearchMask=0;m.activeResearchTestMask=0;
    m.researchQueueRunning=gameplay&&(m.allInvestigations?(g.id>=5&&g.id<17&&!g.completeAt):((g.queued&~g.finished&0x1ffe0u)!=0||(g.id>=5&&g.id<17)));
    if(gameplay&&m.mode==kharvox::VrHandMenuMode::Closed&&!g.completeAt&&g.id>=5&&g.id<17){
        const unsigned bit=1u<<((g.id-5)%6);
        if(g.id<11)m.activeResearchMask=m.allInvestigations?bit:(m.nativeResearchMask&bit);
        else m.activeResearchTestMask=m.allInvestigations?bit:(m.nativeResearchTestMask&bit);
    }
    m.activationInvestigator=((m.activeResearchMask|m.activeResearchTestMask)&4u)!=0;
}
bool guidedResponseVisible(){
    return guidedOverlayVisible()&&!guidedRun.completeAt&&s.vrHandMenu.mode==kharvox::VrHandMenuMode::Closed&&!s.objectGripCalibrating;
}
// Read-only diagnostic: no native calls, patches, retained engine pointers or entity scans.
// The exact instruction bytes are from DOOMx64vk.exe SHA256
// 3d8b4393649f80bdae85c19ae2c985c45ec9ac54f74ab04a18816e30ead63c21.
bool guidedKillSample(bool first){
    auto& g=guidedRun;
    const auto base=reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    if(!nativeKillSignatureVerified()){g.sampleValid=false;g.previous="Executable signature mismatch; SKIP";return false;}
    std::uintptr_t identity{},game{},metrics{},again{},verifyIdentity{};std::uint64_t total{},verifyTotal{};
    std::array<std::int32_t,GuidedRun::headshotWords> sample{};
    if(!readNativeKillTotal(identity,total)||!guidedReadNative(identity,sample)
        ||!guidedReadNative(base+0x5b0f6d0,game)||!game
        ||!guidedReadNative(game+0x49fe30,metrics)||!metrics
        ||!guidedReadNative(metrics+0x60,again)||again!=identity
        ||!readNativeKillTotal(verifyIdentity,verifyTotal)||verifyIdentity!=identity||verifyTotal!=total){
        g.sampleValid=false;g.previous="Local metrics unavailable; wait or RETRY";return false;
    }
    if(g.generationChanged||(g.headshotIdentity&&g.headshotIdentity!=identity)){
        g.sampleValid=false;g.generationChanged=true;g.previous="Metrics identity changed; RECORD to restart trial";return false;
    }
    const auto now=GetTickCount64();
    const bool focused=s.vrHandMenu.allInvestigations;
    const int targetKills=kharvox::headshotResearch::expectedKills(g.step,focused);
    const bool priorStable=!first&&g.killLast[0]==std::int64_t(total)
        &&(!focused||(sample[4936/4]==g.headshotLatest[4936/4]&&sample[4940/4]==g.headshotLatest[4940/4]));
    if(g.baselineReady&&!g.headshotEventCaptured&&targetKills>0
        &&g.killLast[0]==g.killBase[0]+targetKills-1&&std::int64_t(total)==g.killBase[0]+targetKills){
        g.headshotBeforeEvent=g.headshotLatest;g.headshotEventCaptured=true;g.headshotEventAt=now;
        log("[GUIDED-TEST] [HEADSHOT] native kill transition bracketed; waiting for metric updates");
    }
    g.sampleValid=true;g.headshotIdentity=identity;g.headshotLatest=sample;
    if(first)log("[GUIDED-TEST] [HEADSHOT] verified slot=0 range=0..15772 step="+std::to_string(g.step+1));
    if(!g.baselineReady){
        if(!priorStable||!g.headshotStableSince)g.headshotStableSince=now;
        g.killLast[0]=std::int64_t(total);
        if(now-g.headshotStableSince>=1000){g.headshotBase=sample;g.killBase[0]=std::int64_t(total);g.baselineReady=true;g.headshotBaselineAt=now;}
        g.previous=g.baselineReady?"READY - perform action then RECORD":"BASELINE - do not shoot yet";
        return false;
    }
    g.killLast[0]=std::int64_t(total);
    const auto delta=std::int64_t(total)-g.killBase[0];
    const int expected=targetKills;
    const bool correct=delta==expected;
    g.detail="Kills +"+std::to_string(delta)+" | Expected "+std::to_string(expected);
    if(g.step==4&&now-g.headshotBaselineAt<3000){g.previous="Idle control: keep waiting";return false;}
    if(correct&&expected>0&&!kharvox::headshotResearch::eventSettled(g.headshotEventCaptured,g.headshotEventAt,now)){
        g.previous=g.headshotEventCaptured?"Waiting for post-event metrics":"Kill transition missed; RETRY";return false;
    }
    g.previous=correct?"RECORD when action is complete":delta>expected?"Too many kills; RETRY":"Waiting for action";
    return correct&&(expected!=0||g.step==4);
}
bool guidedBodySample(bool rightGripDown,bool leftGripDown){
    const auto& m=s.vrHandMenu;
    auto& g=guidedRun;
    if(!s.head.valid||!s.trackingHeadPositionValid){g.previous="Tracking unavailable";g.sampleAt=0;return false;}
    const auto now=GetTickCount64();
    const auto rawForward=rotateVector(s.views[0].pose.orientation,{0.f,0.f,-1.f});
    if(rawForward.x*rawForward.x+rawForward.z*rawForward.z<=.04f){g.sampleAt=0;return false;}
    const auto heading=[](XrVector3f f){return std::atan2(-f.x,-f.z)*57.2957795131f;};
    const auto bodyEstimate=multiply(s.headZero,multiply(yawQuaternion(s.controllerFrameYaw.acceptedForPose(s.acceptedPhysicalYaw)),conjugate(yawQuaternion(s.controllerFrameYaw.turnForPose(artificialTurnVisualYaw())))));
    g.bodyHead=heading(rawForward);g.bodyTarget=heading(rotateVector(bodyEstimate,{0.f,0.f,-1.f}));
    g.bodyZone=m.spatialZoneLock&&m.spatialFrame.valid?m.spatialFrame.yaw:g.bodyTarget;
    const float dt=g.sampleAt&&now>g.sampleAt?std::min(.1f,float(now-g.sampleAt)*.001f):0.f;
    const float stepDelta=dt>0.f?kharvox::vrSpatialWrap(g.bodyZone-g.bodyLastZone):0.f;
    g.bodySpeed=dt>0.f?stepDelta/dt:0.f;g.bodyLastZone=g.bodyZone;g.sampleAt=now;
    g.bodyError=kharvox::vrSpatialWrap(g.bodyTarget-g.bodyZone);
    if(!g.bodyReferenceValid){g.bodyReferenceValid=true;g.bodyNeutral=g.bodyHead;g.bodyStartHeight=s.trackingHeadPosition.y;g.bodyLastZone=g.bodyZone;g.bodySpeed=0.f;}
    const float relative=kharvox::vrSpatialWrap(g.bodyHead-g.bodyNeutral),magnitude=std::abs(relative);
    if(!g.baselineReady){
        if(magnitude>5.f){g.bodyNeutral=g.bodyHead;g.stableMs=0;}
        else if(dt>0.f)g.stableMs+=unsigned(dt*1000.f);
        g.baselineReady=g.stableMs>=1000u;
        g.previous=g.baselineReady?"READY - perform movement":"PREPARE: face straight ahead and hold still";
        if(g.baselineReady)for(auto& cue:s.configSaveCues)kharvox::queuePhysicalDoublePulse(cue,now);
        return false;
    }
    g.bodyPeak=std::max(g.bodyPeak,magnitude);
    g.bodyMaxSpeed=std::max(g.bodyMaxSpeed,std::abs(g.bodySpeed));
    g.bodyMaxError=std::max(g.bodyMaxError,std::abs(g.bodyError));
    g.bodyMaxDisplacement=std::max(g.bodyMaxDisplacement,std::abs(s.trackingHeadPosition.y-g.bodyStartHeight));
    if(magnitude>=12.f&&!g.bodyEventAt)g.bodyEventAt=now;
    if(g.bodyEventAt&&g.bodyDelayMs<0.f&&std::abs(stepDelta)>.25f)g.bodyDelayMs=float(now-g.bodyEventAt);
    bool actionEvidence=false;
    if(m.anchorFreePlay){actionEvidence=g.elapsed>=3000&&(g.bodyPeak>=15.f||m.anchorHipEvents!=g.hipBase||m.anchorWheelEvents!=g.wheelBase);g.previous="FREE PLAY - fight, draw and holster normally";}
    else if(g.step==0){actionEvidence=true;g.previous="Baseline ready; record and continue";}
    else if(g.step>=1&&g.step<=6){
        const bool bilateral=g.step<=3;
        const float limit=g.step==1?25.f:g.step==2?45.f:g.step==3||g.step==6?60.f:g.step==4?77.f:88.f;
        const unsigned finish=bilateral?4u:2u;
        if(g.bodyPhase>=finish){actionEvidence=true;g.previous="Movement sequence recorded";}
        else{
            const float target=(g.bodyPhase%2)?0.f:(g.bodyPhase==2||g.step==5?-limit:limit);
            const bool inside=std::abs(kharvox::vrSpatialWrap(relative-target))<=3.f;
            const unsigned hold=g.step==4&&g.bodyPhase==0?3000u:350u;
            if(inside&&!g.angleInside){g.angleHoldAt=now;for(auto& cue:s.configSaveCues)kharvox::queuePhysicalZoneEntryCue(cue,now);}
            if(!inside)g.angleHoldAt=0;
            g.angleInside=inside;
            const auto held=inside&&g.angleHoldAt?now-g.angleHoldAt:0;
            const char* direction=target==0.f?"RETURN TO CENTRE":target>0.f?"TURN LEFT":"TURN RIGHT";
            g.previous=std::string(g.step==6?"WHOLE BODY: ":"HEAD ONLY: ")+direction;
            g.detail="Target "+std::to_string(int(target))+" | Actual "+std::to_string(int(relative))+" deg";
            if(inside)g.detail+=" | HOLD "+std::to_string(hold-std::min<unsigned long long>(hold,held))+" ms";
            if(inside&&held>=hold){
                log("[GUIDED-TEST] [BODY-TARGET] mode="+std::to_string(m.anchorResearchMode)+" step="+std::to_string(g.step+1)+" target="+std::to_string(target)+" actual="+std::to_string(relative)+" hold_ms="+std::to_string(held));
                for(auto& cue:s.configSaveCues)kharvox::queuePhysicalDoublePulse(cue,now);
                ++g.bodyPhase;g.angleInside=false;g.angleHoldAt=0;actionEvidence=g.bodyPhase>=finish;
            }
        }
    }else if(g.step==7){g.previous="STICK ONLY - turn with thumbstick; RECORD after returning";actionEvidence=false;}
    else if(g.step==8){actionEvidence=g.bodyMaxDisplacement>=.20f&&std::abs(s.trackingHeadPosition.y-g.bodyStartHeight)<.08f;g.previous=actionEvidence?"Crouch and return recorded":"CROUCH ONLY - lower then stand";}
    else {actionEvidence=m.anchorHipEvents!=g.hipBase&&m.anchorWheelEvents!=g.wheelBase;g.previous="Hip events "+std::to_string(m.anchorHipEvents-g.hipBase)+"  Wheel entries "+std::to_string(m.anchorWheelEvents-g.wheelBase);}
    // Nearby grip events are intent candidates, never automatically labelled failures.
    using ZoneCapture=kharvox::VrLiveCapture;
    const auto& zoneCfg=gunslingerPositionSettings();
    for(int side=0;side<2;++side){
        const bool down=side==0?rightGripDown:leftGripDown;
        if(down!=g.anchorGripPrevious[side]){
            g.anchorGripPrevious[side]=down;
            const auto& hand=side==0?s.rightGripController:s.leftGripController;
            if(hand.valid&&hand.positionTracked){
                const auto p=gunslingerHandPoint(hand,side==0);
                const auto distance=[&](ZoneCapture target){
                    const auto c=kharvox::vrLiveZoneCenter(zoneCfg,target);
                    const float dx=p.x-c.x,dy=p.y-c.y,dz=p.z-c.z;
                    return std::sqrt(dx*dx+dy*dy+dz*dz);
                };
                const float hip=distance(side==0?ZoneCapture::HipRight:ZoneCapture::HipLeft);
                const float wheel=distance(side==0?ZoneCapture::WheelRight:ZoneCapture::WheelLeft);
                if(std::min(hip,wheel)<.5f)
                    log("[GUIDED-TEST] [BODY-GRIP-CANDIDATE] side="+std::to_string(side)+" pressed="+std::to_string(down)+" hip_m="+std::to_string(hip)+" wheel_m="+std::to_string(wheel)+" hip_inside="+std::to_string(s.hipZoneEntered[side])+" wheel_inside="+std::to_string(s.headZoneEntered[side])+" intent_unverified=1");
            }
        }
    }
    if(g.lastSample&&now-g.lastSample<50)return actionEvidence;
    g.lastSample=now;
    log("[GUIDED-TEST] [BODY-ANCHOR] step="+std::to_string(guidedRun.step+1)+
        " head_yaw="+std::to_string(s.head.yaw)+" accepted_physical_yaw="+std::to_string(s.acceptedPhysicalYaw)+
        " head_pitch="+std::to_string(s.head.pitch)+" zone_yaw="+std::to_string(m.spatialFrame.yaw)+
        " zone_valid="+std::to_string(m.spatialFrame.valid)+" zone_lock="+std::to_string(m.spatialZoneLock)+
        " clearance="+std::to_string(m.spatialCompensationLimit)+" head_x="+std::to_string(s.trackingHeadPosition.x)+
        " head_y="+std::to_string(s.trackingHeadPosition.y)+" head_z="+std::to_string(s.trackingHeadPosition.z)+
        " torso=ESTIMATED_NOT_TRACKED");
    // Log the same tracking-space zone centres used by Gunslinger, not
    // a separate shoulder geometry approximation.
    using C=kharvox::VrLiveCapture;
    const auto& cfg=gunslingerPositionSettings();
    const auto head=positionRelativeToBodyTrackingOrigin(s.trackingHeadPosition);
    const auto yawAccepted=yawQuaternion(s.controllerFrameYaw.acceptedForPose(s.acceptedPhysicalYaw));
    const auto yawPendingInv=conjugate(yawQuaternion(s.controllerFrameYaw.turnForPose(artificialTurnVisualYaw())));
    const auto bodyRotation=multiply(yawAccepted,yawPendingInv);
    const auto point=[](XrVector3f p){return std::to_string(p.x)+","+std::to_string(p.y)+","+std::to_string(p.z);};
    std::string line="[GUIDED-TEST] [BODY-ZONES] step="+std::to_string(guidedRun.step+1);
    for(const auto target:{C::HipRight,C::HipLeft,C::WheelRight,C::WheelLeft}){
        const bool right=target==C::HipRight||target==C::WheelRight;
        const auto center=kharvox::vrLiveZoneCenter(cfg,target);
        const XrVector3f bodyCenter{head.x+(right?center.x:-center.x),head.y+center.y,head.z+center.z};
        const auto trackingCenter=addVector(s.bodyFollowPosition,rotateVector(bodyRotation,bodyCenter));
        auto world=addVector(s.headZeroPosition,rotateVector(s.headZero,trackingCenter));
        if(m.spatialZoneLock&&m.spatialFrame.valid){
            const auto p=kharvox::vrSpatialToTracking(m.spatialFrame,{right?center.x:-center.x,center.y,center.z});
            world=addVector(s.trackingHeadPosition,{p.x,p.y,p.z});
        }
        const char* label=target==C::HipRight?" hip_r=":target==C::HipLeft?" hip_l=":target==C::WheelRight?" wheel_r=":" wheel_l=";
        line+=std::string(label)+point(world);
    }
    if(s.headZeroValid&&s.headZeroPositionValid&&(!m.spatialZoneLock||m.spatialFrame.valid))log(line);
    log("[GUIDED-TEST] [BODY-MOTION] speed_deg_s="+std::to_string(g.bodySpeed)+" error_deg="+std::to_string(g.bodyError)+" peak_speed="+std::to_string(g.bodyMaxSpeed)+" peak_error="+std::to_string(g.bodyMaxError)+" motion_to_zone_ms="+std::to_string(g.bodyDelayMs)+" phase="+std::to_string(g.bodyPhase));
    return actionEvidence;
}
void guidedTick(bool gameplay,bool held,const KharvoxObjectGripFeedback& feedback,unsigned long long generation,bool rightGripDown,bool leftGripDown){
    auto& g=guidedRun;auto& m=s.vrHandMenu;
    const auto now=GetTickCount64();
    if(!m.allInvestigations&&!m.manualResearchGroup&&!(m.nativeResearchMask|m.nativeResearchTestMask)){
        if(g.id!=99||g.activeMask||g.queued||g.finished)g={};
        g.generation=generation;m.guidedCommand=0;return;
    }
    const auto evidence=KharvoxCameraGuidedEvidence();
    if(g.generation!=generation){
        if(m.allInvestigations){
            g.generation=generation;
            if(g.id==17){g.generationChanged=true;g.lastSample=0;g.sampleAt=0;}
            else if(g.id<19&&!g.completeAt){
                if(g.id==6||g.id==8||g.id==18){g.step=0;g.capturedSteps=g.skippedSteps=0;}
                guidedBeginStep(evidence,now);g.previous="Level changed; repeat identity-dependent evidence";
            }
            log("[GUIDED-TEST] master generation changed; queue progress retained");
        }else if(g.id>=17&&g.id<19&&m.manualResearchGroup==g.id){
            g.generation=generation;
            if(g.id==18&&nativeTorsoAdaptive()&&!g.completeAt){g.step=0;g.capturedSteps=g.skippedSteps=0;guidedBeginStep(evidence,now);}
            else{g.generationChanged=true;g.lastSample=0;g.sampleAt=0;}
            log("[GUIDED-TEST] manual generation changed; identity recheck required");
        }else{g={};g.generation=generation;}
    }
    const unsigned mask=guidedEnabledMask();
    const unsigned added=mask&~g.activeMask;
    if((mask&~31u)&&!(g.activeMask&~31u)){g.completedGroups=g.partialGroups=g.skippedGroups=0;}
    g.finished&=mask;g.queued=(g.queued|added)&mask;g.activeMask=mask;
    if(g.id<19&&!(mask&(1u<<g.id))){log("[GUIDED-TEST] cancelled group="+std::to_string(g.id)+" completed_steps="+std::to_string(g.step)+" remaining=UNASSESSED data_retained=1");g.id=99;g.completeAt=0;}
    const bool playable=gameplay&&m.mode==kharvox::VrHandMenuMode::Closed&&!s.objectGripCalibrating;
    const auto dt=playable&&g.lastTick&&now>=g.lastTick?std::min(250ULL,now-g.lastTick):0ULL;
    g.lastTick=now;
    if(!playable){g.sampleAt=0;g.angleHoldAt=0;g.angleInside=false;if(!g.baselineReady)g.headshotStableSince=0;return;}
    if(g.id>=19||(g.completeAt&&now-g.completeAt>=4000)){
        if(m.allInvestigations&&g.completeAt&&!(allInvestigationMask&~g.finished)){guidedStopAll();return;}
        g.id=99;g.completeAt=0;
        unsigned pending=g.queued&~g.finished;
        if(pending){
            unsigned next=0;
            const unsigned research=pending&~31u;if(research)pending=research;
            if(m.allInvestigations){for(unsigned id:{6u,8u,18u,17u})if(pending&(1u<<id)){next=id;break;}}
            if(!next)while(next<19&&!(pending&(1u<<next)))++next;
            g.id=next;g.queued&=~(1u<<next);g.step=0;g.capturedSteps=0;g.skippedSteps=0;g.previous.clear();
            if(m.allInvestigations){
                m.manualResearchGroup=next>=17?next:0;
                if(next==18){m.anchorFreePlay=false;guidedRestoreAnchor();}
            }
            guidedBeginStep(evidence,now);
            log("[GUIDED-TEST] begin group="+std::to_string(next)+" mode="+(next>=17?"manual_observation":next>=11?"test":next>=5?"collect":"regression"));
        }
    }
    const unsigned command=m.guidedCommand;m.guidedCommand=0;
    if(g.id>=19)return;
    const auto plan=guidedPlan(g.id);
    if(g.completeAt)return;
    if(command==1){guidedBeginStep(evidence,now);g.previous="Retry: repeat current action";return;}
    const auto event=plan.steps[g.step].event;
    if(g.id==5){
        const char* meshStates[]{"Waiting for Grip", "Grip received; searching", "No nearby ray candidate", "Executable signature mismatch", "Model or surface list unavailable", "Model found; layout not validated", "Candidate mesh decoded"};
        g.previous=meshStates[std::min(evidence.meshStage,6u)];
        // Full object ID, byte count and descriptors stay in the log.
    }
    g.elapsed+=dt;
    bool observed=false;
    if(g.id==6){
        const auto& p=evidence.prop;
        const bool fresh=p.serial!=g.propSerialBase&&p.generation==generation&&p.at>=g.stepStart&&(p.flags&1u);
        const bool knownModels=g.propFirstModel[0]&&p.modelKey[0];
        const bool distinct=g.propFirstHandle&&p.handle&&p.handle!=g.propFirstHandle
            &&(!knownModels||p.modelKey!=g.propFirstModel);
        // A verified physical hold supplies evidence of recent acquisition;
        // the collider sample must still come from the same fresh handle.
        const bool sameHeld=held&&feedback.nativeMotionVerified&&feedback.handle==p.handle;
        const bool moved=(p.movedAt>=g.stepStart&&(p.flags&4u))||sameHeld;
        const bool action=g.step==0?!(p.flags&4u)&&!sameHeld:g.step==1?g.propFirstHandle&&p.handle==g.propFirstHandle&&moved:
            g.step==2?distinct:(g.propLastHandle&&p.handle==g.propLastHandle);
        observed=fresh&&p.handle&&action;
        if(observed){
            g.propObserved=p;
            if(g.step==1&&sameHeld&&!(p.flags&4u))g.propObserved.flags|=128u; // verified hold, not native motion
            if(g.step==2&&!knownModels)g.propObserved.flags|=256u; // distinct handle, model unverified
        }
        g.detail="Collider samples "+std::to_string(p.serial-g.propSerialBase);
        g.previous=(observed||g.observed)?"Collider sample captured; select NEXT":
            g.step>0&&!g.propFirstHandle?"No first prop sample; SKIP and retry group":
            fresh&&g.step==1&&p.handle!=g.propFirstHandle?"Different prop; return to the first prop":
            fresh&&g.step==2&&!distinct?"Select a different prop":
            "Aim and hold Grip at the requested prop";
    }else if(g.id==8){
        const auto& p=evidence.heldProp;
        if(g.step==0&&held&&feedback.handle&&feedback.nativeMotionVerified){
            observed=true;g.propObserved.handle=feedback.handle;g.propObserved.modelKey=feedback.modelKey;
        }else if(g.step==1||g.step==2){
            observed=held&&p.serial!=g.heldSerialBase&&p.generation==generation&&p.at>=g.stepStart
                &&g.propFirstHandle&&p.handle==g.propFirstHandle
                &&std::abs(g.step==1?p.moveY:p.moveX)>.15f;
            if(observed)g.propObserved=p;
        }else if(g.step==3){
            // A release while reaching for NEXT at the end of the strafe
            // trial is still useful if it followed the captured movement.
            const bool afterMovement=g.propLastMovementAt&&p.at>=g.propLastMovementAt;
            const bool freshRelease=(p.serial!=g.heldSerialBase&&p.at>=g.stepStart)||afterMovement;
            observed=!held&&freshRelease&&p.generation==generation&&(p.flags&64u)&&g.propFirstHandle&&p.handle==g.propFirstHandle;
            if(observed)g.propObserved=p;
        }
        g.previous=(observed||g.observed)?"Motion or release captured; select NEXT":
            g.step==0?"Kick & Grab active; kick prop and hold free-hand Grip":
            !g.propFirstHandle?"No initial grab recorded; SKIP and retry group":
            g.step==3&&!held?"Regrab the SAME prop, then release Grip; wait for capture":
            "Waiting for native held-object evidence";
    }else if(event==GuideManual){if(g.id==18&&nativeTorsoAdaptive()){
        const auto& n=nativeTorso;g.baselineReady=n.samples>=10;
        const bool enough=n.samples>=10;
        const bool movement=g.step==0||(g.step==1||g.step==2?n.peakYaw>=25.f:g.step==3?n.stickPeak>=.5f:g.step==4?(nativeTorsoFocused()?n.movePeak>=.5f:n.peakHeight>=.15f):g.step==5?(n.followup==kharvox::torsoResearch::PitchControl?n.peakPitch>=20.f:n.followup==kharvox::torsoResearch::TranslationControl?n.movePeak>=.5f:n.peakYaw>=25.f):n.cinematicSamples>=5);
        observed=nativeTorsoFocused()?n.captureReady:enough&&movement;
        g.previous=observed?"Motion sampled; RECORD when complete":n.samples==0?"Awaiting validated native player / tracking; SKIP if unavailable":"Collecting native transform candidates";
        if(nativeTorsoFocused()){
            g.previous=observed?"Reference captured; RECORD":!n.hipValid?"Place both controllers against hips":"Complete motion, return to start; RETRY if needed";
            g.detail="Head "+std::to_string(int(n.peakYaw))+" deg | Hips "+std::to_string(int(n.hipPeak))+" deg | Render leads "+std::to_string(n.renderLeads.size());
        }else g.detail="Samples "+std::to_string(n.samples)+" | Candidates "+std::to_string(n.candidates.size());
    }else if(g.id==18)observed=guidedBodySample(rightGripDown,leftGripDown);else if(!g.lastSample||now-g.lastSample>=kharvox::headshotResearch::samplePeriodMs||command==3){const bool first=!g.lastSample;g.lastSample=now;observed=guidedKillSample(first);}}
    else if(event==GuideHold)observed=held&&feedback.nativeMotionVerified;
    else if(event==GuideRelease)observed=evidence.releaseCount!=g.releaseBase;
    else if(event==GuideHorizontal)observed=evidence.horizontalMotion!=g.horizontalBase;
    else if(event==GuideVertical)observed=evidence.verticalMotion!=g.verticalBase;
    else if(event==GuideCollect){
        const unsigned group=(g.id-5)%6;
        observed=evidence.collect[group]!=g.evidenceBase;
    }
    // A capture is sticky until the user advances. Native observers keep
    // running, including after a miss or an unsuccessful action.
    if(event==GuideCollect&&g.id>=5&&g.id<17&&g.id!=6&&g.id!=8&&evidence.collect[(g.id-5)%6]!=g.evidenceBase)observed=true;
    if(observed&&!g.observed){
        g.observed=true;
        log("[GUIDED-TEST] evidence captured group="+std::to_string(g.id)+" step="+std::to_string(g.step+1));
    }
    if(g.id>=17||g.id==6||g.id==8){/* status set by actual investigator */}
    else if(g.observed){
        if(g.id==5)g.previous="Data captured | "+g.previous;
        else g.previous="Data captured; repeat or select NEXT";
    }else if(g.id!=5)g.previous="Recording; NEXT or SKIP whenever ready";
    if(command==5){
        log("[GUIDED-TEST] user_end group="+std::to_string(g.id)+" step="+std::to_string(g.step+1)
            +" current_data="+std::to_string(g.observed)+" data_retained=1");
        if(m.allInvestigations){guidedStopAll();return;}
        if(g.id>=17){if(g.id==18)guidedRestoreAnchor();m.manualResearchGroup=0;g.finished|=g.activeMask;g.queued=0;g.id=99;g.completeAt=0;return;}
        m.nativeResearchMask=0;m.nativeResearchTestMask=0;
        m.activeResearchMask=0;m.activeResearchTestMask=0;m.researchQueueRunning=false;
        m.activationInvestigator=false;
        g.finished|=g.activeMask;g.queued=0;g.id=99;g.completeAt=0;return;
    }
    if(g.id==18&&m.anchorFreePlay&&command==3){
        log("[GUIDED-TEST] [BODY-USER-ISSUE] mode="+std::to_string(m.anchorResearchMode)+" elapsed_ms="+std::to_string(g.elapsed)+" head="+std::to_string(g.bodyHead)+" zone="+std::to_string(g.bodyZone)+" error="+std::to_string(g.bodyError));return;
    }
    if(g.id==18&&m.anchorFreePlay&&command==2){guidedAdvance(g.observed,evidence,now);return;}
    const bool controlManual=(g.id==17&&g.step==1&&g.baselineReady&&g.sampleValid&&!g.generationChanged&&g.killBase[0]==g.killLast[0])||(g.id==18&&!nativeTorsoAdaptive()&&g.step==7&&g.baselineReady);
    if(m.allInvestigations&&g.observed&&command==0&&g.id<17&&g.id!=6&&g.id!=8){
        guidedAdvance(true,evidence,now);kharvox::queuePhysicalDoublePulse(s.configSaveCues[1],now);return;
    }
    if(g.id==18&&!m.anchorFreePlay&&(!nativeTorsoAdaptive()||g.step==0)&&g.step<=6&&g.observed&&command==0){guidedAdvance(true,evidence,now);return;}
    if(g.id==17&&command==3&&(!g.sampleValid||!g.baselineReady||g.generationChanged||g.killLast[0]-g.killBase[0]!=kharvox::headshotResearch::expectedKills(g.step,m.allInvestigations)||(g.step==4&&now-g.headshotBaselineAt<3000)
        ||(kharvox::headshotResearch::expectedKills(g.step,m.allInvestigations)>0&&!kharvox::headshotResearch::eventSettled(g.headshotEventCaptured,g.headshotEventAt,now)))){
        const auto delta=g.killLast[0]-g.killBase[0];
        if(g.generationChanged||(g.baselineReady&&(delta<0||delta>kharvox::headshotResearch::expectedKills(g.step,m.allInvestigations)))){
            guidedBeginStep(evidence,now);g.previous="Invalid trial. New baseline; repeat this step.";
        }else g.previous="Wait for baseline and expected action before RECORD";
        log("[GUIDED-TEST] [HEADSHOT] invalid trial; retry or wait");return;
    }
    if(g.id>=17&&command==3&&!g.observed&&!controlManual){log("[GUIDED-TEST] no action evidence; record refused");return;}
    if(controlManual&&command==3)log("[GUIDED-TEST] control action manually confirmed; intent not independently verified");
    if((g.id==6||g.id==8)&&command==3&&!g.observed){
        log("[GUIDED-TEST] PROP_RECORD_REFUSED group="+std::to_string(g.id)+" step="+std::to_string(g.step+1)
            +" first="+std::to_string(g.propFirstHandle)+" target="+std::to_string(evidence.prop.handle)
            +" flags="+std::to_string(evidence.prop.flags)+" held="+std::to_string(held)
            +" feedback_handle="+std::to_string(feedback.handle)+" held_sample="+std::to_string(evidence.heldProp.handle)
            +" held_flags="+std::to_string(evidence.heldProp.flags));
        return;
    }
    if(command==2||command==3)guidedAdvance((g.id>=17||g.id==6||g.id==8)?(command==3&&(g.observed||controlManual)):g.observed,evidence,now);

}
#else
bool guidedResponseVisible(){return false;}
#endif
