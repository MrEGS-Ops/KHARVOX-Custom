// Offline, read-only guided testing. XR-thread state only. Native evidence
// crosses threads as counters and snapshots, never as engine pointers.
struct GuidedStep {const char* text;unsigned event;};
struct GuidedPlan {const char* title;std::array<GuidedStep,12> steps;unsigned count;};
enum GuidedEvent:unsigned {GuideScan,GuideMotion,GuideGrip,GuideHold,GuideRelease,GuideCollect,GuideMelee,GuideHorizontal,GuideVertical,GuideManual};
GuidedPlan guidedPlan(unsigned id){
    using S=GuidedStep;
    if(id==17)return {"KILL COUNTER / REMAINING CHECKS",{{S{"Allow infighting or environmental death with NO player damage. Record even if count stays unchanged.",GuideManual},S{"Leave a living enemy behind; cross a despawn boundary WITHOUT reloading or killing.",GuideManual},S{"Die or reload a checkpoint. Do not kill until stable gameplay returns.",GuideManual},S{"Kill one previously killed demon after reload; verify the delta.",GuideManual},S{"Restart the mission or enter the next mission without another kill; record the reset.",GuideManual}}},5};
    if(id==18&&s.vrHandMenu.anchorFreePlay)return {"ANCHOR FREE PLAY",{{S{"Fight normally. Mark an issue if a draw feels wrong; finish when ready.",GuideManual}}},1};
    if(id==18)return {"BODY / WEAPON ANCHOR",{{S{"Stand normally, feet and shoulders facing forward. Look straight ahead until the double buzz.",GuideManual},S{"HEAD ONLY: keep feet, hips and shoulders still. Follow left 25 deg, centre, right 25 deg, centre cues.",GuideManual},S{"HEAD ONLY: shoulders and feet still. Follow the 45 deg cues.",GuideManual},S{"HEAD ONLY: shoulders and feet still. Follow the 60 deg cues.",GuideManual},S{"HEAD ONLY: turn left 77 deg, hold 3 seconds, then centre. Do not rotate your body.",GuideManual},S{"HEAD ONLY: turn right near 88 deg only if comfortable, then return. SKIP if uncomfortable.",GuideManual},S{"WHOLE BODY: turn feet, hips, shoulders and head together 60 deg left; return together.",GuideManual},S{"STICK ONLY: keep head, shoulders and feet still. Turn using right thumbstick, then RECORD.",GuideManual},S{"CROUCH ONLY: face forward, lower your body, then stand again.",GuideManual},S{"Fight normally. Draw and holster both sides and use the wheel; then RECORD.",GuideManual}}},10};
    if(id<5){
        const char* titles[]{"OBJECT DISCOVERY","GRAPPLE GRAB","ORIGINAL MELEE","PISTOL GRAPPLE","DYNAMIC SURFACE OFFSET"};
        if(id==2||id==3)return {titles[id],{{S{"Aim at a stationary non-explosive prop; hold Grip",GuideGrip},S{"Keep Grip held until the object attaches",GuideHold},S{"Release Grip normally",GuideRelease}}},3};
        return {titles[id],{{S{"Look around until nearby objects are discovered",GuideScan},S{"Kick a nearby non-explosive prop",GuideMotion},S{"Aim and hold Grip until the object attaches",GuideHold},S{"Release Grip normally",GuideRelease}}},4};
    }
    const unsigned group=(id-5)%6;
    const char* titles[]{"MESH / SURFACE RAY","COLLISION / STATIC WORLD","ACTIVATION / CALLBACK","HELD OBJECT / MOVEMENT","PLAYER MOVEMENT","NATIVE LEDGE CHECKS"};
    const char* actions[]{"Aim support hand at a prop; hold Grip","Aim support hand at a prop face; hold Grip","Aim weapon hand at stationary prop; melee normally","Kick a non-explosive prop; grab and walk with it","Walk, strafe and jump; try a solid wall","Perform a normal native jump and mantle"};
    if(group==3)return {titles[group],{{S{"Kick a non-explosive prop; grab it with support Grip",GuideHold},S{"Keep Grip held. Walk forward/back with prop in front, beside and above you",GuideCollect}}},2};
    if(group==4)return {titles[group],{{S{"Walk or strafe on level ground",GuideHorizontal},S{"Jump and land; observe vertical movement",GuideVertical}}},2};
    return {titles[group],{{S{actions[group],GuideCollect}}},1};
}
struct GuidedRun {
    unsigned id{99},step{},finished{},activeMask{},queued{},capturedSteps{},skippedSteps{};
    unsigned evidenceBase{},releaseBase{},horizontalBase{},verticalBase{};
    unsigned completedGroups{},partialGroups{},skippedGroups{};
    unsigned long long generation{},stepStart{},lastTick{},elapsed{},completeAt{},lastSample{};
    bool priorGrip{},priorMelee{},held{},observed{};
    std::string previous,detail;
    bool baselineReady{},sampleValid{},generationChanged{},killChanged{},killDecrease{},bodyReferenceValid{};
    unsigned stableMs{},bodyPhase{},calibrationBase{},hipBase{},wheelBase{};
    unsigned long long sampleAt{},bodyEventAt{},angleHoldAt{};
    bool angleInside{};
    float bodyNeutral{},bodyHead{},bodyZone{},bodyTarget{},bodyStartHeight{},bodyLastZone{},bodyPeak{},bodySpeed{},bodyMaxSpeed{},bodyError{},bodyMaxError{},bodyMaxDisplacement{},bodyDelayMs{-1.f};
    std::array<std::int64_t,12> killBase{},killGloryBase{},killLast{},killGloryLast{};
    std::array<std::uintptr_t,12> killData{};
    std::array<bool,12> killValid{};
    std::array<bool,2> anchorGripPrevious{};
};
GuidedRun guidedRun{};
// Central outstanding-research registry. Add future guided modules here;
// retire a module only after its evidence has been reviewed. IDs match
// guidedPlan and the native research routing contract.
struct GuidedResearchEntry {unsigned id;bool outstanding;};
constexpr GuidedResearchEntry guidedResearchRegistry[]={
    {5,true},{6,true},{7,true},{8,true},{9,true},{10,true},
    {14,true},{17,true},{18,true}
};
constexpr unsigned guidedOutstandingMask(){
    unsigned mask=0;for(const auto& entry:guidedResearchRegistry)
        if(entry.outstanding)mask|=1u<<entry.id;
    return mask;
}
constexpr unsigned allInvestigationMask=guidedOutstandingMask();
constexpr int guideX=94,guideY=12,guideW=772,guideH=228;
constexpr int guideButtonY=182,guideButtonH=38,guideButtonStep=250,guideButtonW=244;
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
    return (s.vrHandMenu.allInvestigations||s.vrHandMenu.guidedTestingEnabled||s.vrHandMenu.researchQueueRunning)&&guidedRun.id<19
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
    m.researchQueueRunning=false;m.activationInvestigator=false;m.releaseInvestigator=false;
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
    unsigned mask=(m.nativeResearchMask<<5)|((m.nativeResearchTestMask&8u)<<11);
    if(mask)return mask;
    if(m.guidedTestingEnabled&&!m.activationInvestigator){
        if(m.dynamicSurfaceOffset)mask|=1u<<4;
        else if(m.objectDiscovery.enabled)mask|=1u;
    }
    return mask;
}
void guidedBeginStep(const KharvoxGuidedEvidence& e,unsigned long long now){
    auto& g=guidedRun;
    g.observed=false;g.lastSample=0;g.baselineReady=false;g.sampleValid=false;g.generationChanged=false;g.killChanged=false;g.killDecrease=false;g.stableMs=0;g.killValid={};g.killData={};g.bodyReferenceValid=false;g.bodyPhase=0;g.bodyEventAt=0;g.angleHoldAt=0;g.angleInside=false;g.sampleAt=0;g.bodyPeak=g.bodyMaxSpeed=g.bodyMaxError=g.bodyMaxDisplacement=0;g.bodyDelayMs=-1.f;g.detail.clear();g.calibrationBase=s.vrHandMenu.anchorCalibrationEvents;g.hipBase=s.vrHandMenu.anchorHipEvents;g.wheelBase=s.vrHandMenu.anchorWheelEvents;g.stepStart=now;g.elapsed=0;g.lastTick=now;g.releaseBase=e.releaseCount;g.horizontalBase=e.horizontalMotion;g.verticalBase=e.verticalMotion;
    if(g.id>=5&&g.id<17){const unsigned group=(g.id-5)%6;g.evidenceBase=e.collect[group];}
}
void guidedAdvance(bool captured,const KharvoxGuidedEvidence& e,unsigned long long now){
    auto& g=guidedRun;if(g.id>=19)return;
    const auto plan=guidedPlan(g.id);if(g.step>=plan.count)return;
    const char* status=g.id>=17?(captured?"ACTION_EVIDENCE_RECORDED_NOT_VALIDATED":"SKIPPED_OR_NO_DATA"):(captured?"DATA_RECORDED":"SKIPPED_NO_DATA");
    if(captured)++g.capturedSteps;else ++g.skippedSteps;
    g.previous=status;
    log("[GUIDED-TEST] group="+std::to_string(g.id)+" step="+std::to_string(g.step+1)
        +" outcome="+status+" action="+plan.steps[g.step].text+" elapsed_ms="+std::to_string(g.elapsed)+" data_retained=1");
    ++g.step;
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
    m.releaseInvestigator=false; // natural release confirmed; bit 8 now collects anchor movement
}
bool guidedResponseVisible(){
    return guidedOverlayVisible()&&!guidedRun.completeAt&&s.vrHandMenu.mode==kharvox::VrHandMenuMode::Closed&&!s.objectGripCalibrating;
}
// Read-only diagnostic: no native calls, patches, retained engine pointers or entity scans.
// The exact instruction bytes are from DOOMx64vk.exe SHA256
// 3d8b4393649f80bdae85c19ae2c985c45ec9ac54f74ab04a18816e30ead63c21.
bool guidedKillSample(bool first){
    const auto base=reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const bool verified=nativeKillSignatureVerified();
    if(first)log(std::string("[GUIDED-TEST] [KILL-COUNTER] signature=")+(verified?"MATCH":"MISMATCH")+" attribution=UNVERIFIED");
    if(!verified){guidedRun.previous="Executable signature mismatch; SKIP";return false;}
    std::uintptr_t game{},metrics{};
    if(!guidedReadNative(base+0x5b0f6d0,game)||!game||!guidedReadNative(game+0x49fe30,metrics)||!metrics){guidedRun.sampleValid=false;guidedRun.previous="Native metrics unavailable; wait or SKIP";return false;}
    static std::array<std::string,12> previous{};
    auto& g=guidedRun;bool any=false,changed=false;std::int64_t positive=0,gloryPositive=0;unsigned changedSlots=0;
    for(unsigned slot=0;slot<12;++slot){
        const auto address=metrics+0x60+std::uintptr_t(slot)*0xada8;
        std::uintptr_t data{},again{};
        std::array<std::int32_t,80> buckets{};
        std::int32_t g1{},g2{},g3{};
        if(!guidedReadNative(address,data)||!data||!guidedReadNative(data+0x3c6c,buckets)||
           !guidedReadNative(data+0xacc,g1)||!guidedReadNative(data+0x26c,g2)||!guidedReadNative(data+0xaec,g3)||
           !guidedReadNative(address,again)||again!=data){previous[slot].clear();g.killValid[slot]=false;continue;}
        auto plausible=[](std::int32_t v){return v>=0&&v<=100000000;};
        bool valid=plausible(g1)&&plausible(g2)&&plausible(g3);
        std::int64_t total=0;std::string list;
        for(unsigned i=0;i<10;++i){const auto v=buckets[i*8];valid=valid&&plausible(v);total+=v;if(i)list+=",";list+=std::to_string(v);}
        if(!valid){previous[slot].clear();g.killValid[slot]=false;continue;}
        any=true;
        const std::int64_t glory=std::int64_t(g1)+g2+g3;
        if(!g.killValid[slot]||g.killData[slot]!=data){g.killValid[slot]=true;g.killData[slot]=data;g.killBase[slot]=g.killLast[slot]=total;g.killGloryBase[slot]=g.killGloryLast[slot]=glory;changed=true;}
        if(total!=g.killLast[slot]||glory!=g.killGloryLast[slot])changed=true;
        if(total!=g.killBase[slot]||glory!=g.killGloryBase[slot])++changedSlots;
        if(total<g.killBase[slot]||glory<g.killGloryBase[slot])g.killDecrease=true;
        positive=std::max(positive,total-g.killBase[slot]);gloryPositive=std::max(gloryPositive,glory-g.killGloryBase[slot]);
        g.killLast[slot]=total;g.killGloryLast[slot]=glory;
        const auto values="slot="+std::to_string(slot)+" total_candidate="+std::to_string(total)+" glory_candidate="+std::to_string(std::int64_t(g1)+g2+g3)+" buckets="+list;
        if(first||previous[slot]!=values)log("[GUIDED-TEST] [KILL-COUNTER] "+values+" attribution=UNVERIFIED step="+std::to_string(guidedRun.step+1));
        previous[slot]=values;
    }
    if(first&&!any)log("[GUIDED-TEST] [KILL-COUNTER] no readable candidate slots");
    if(!any){g.sampleValid=false;g.stableMs=0;g.previous="No readable candidate slots";return false;}
    g.sampleValid=true;
    if(!g.baselineReady){
        g.stableMs=changed?0u:std::min(2000u,g.stableMs+250u);
        g.killBase=g.killLast;g.killGloryBase=g.killGloryLast;g.killDecrease=false;
        if(g.stableMs>=2000u){g.baselineReady=true;g.stableMs=0;}
        g.previous=g.baselineReady?"READY - perform the action":"BASELINE - wait without killing";
        return false;
    }
    g.killChanged=g.killChanged||changed;
    g.stableMs=changed?0u:std::min(10000u,g.stableMs+250u);
    g.detail="Kills +"+std::to_string(positive)+"  Glory +"+std::to_string(gloryPositive)+"  Slots "+std::to_string(changedSlots);
    if(g.step<=1){g.previous="CONTROL - perform action then RECORD; no kill expected";return false;}
    if(g.step==2||g.step==4){g.previous=(g.generationChanged||g.killDecrease)?"Reload/rollback seen; wait for stable gameplay":"Waiting for reset / transition";return (g.generationChanged||g.killDecrease)&&g.stableMs>=1000u;}
    g.previous=positive>0?"Candidate delta observed; verify ONE re-kill":"READY - waiting for one kill";
    return positive>0;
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
void guidedTick(bool gameplay,bool grip,bool melee,bool held,const KharvoxObjectGripFeedback& feedback,unsigned long long generation,bool rightGripDown,bool leftGripDown){
    auto& g=guidedRun;auto& m=s.vrHandMenu;
    const auto now=GetTickCount64();
    const auto evidence=KharvoxCameraGuidedEvidence();
    if(g.generation!=generation){
        if(m.allInvestigations){
            g.generation=generation;
            if(g.id==17){g.generationChanged=true;g.lastSample=0;g.sampleAt=0;}
            else if(g.id<19&&!g.completeAt){guidedBeginStep(evidence,now);g.previous="Level changed; repeat current step";}
            log("[GUIDED-TEST] master generation changed; queue progress retained");
        }else if(g.id>=17&&g.id<19&&m.manualResearchGroup==g.id){log("[GUIDED-TEST] manual generation changed; preserve step");g.generation=generation;g.generationChanged=true;g.lastSample=0;g.sampleAt=0;}else{g={};g.generation=generation;}
    }
    if(!m.allInvestigations&&!m.guidedTestingEnabled&&!m.manualResearchGroup&&!(m.nativeResearchMask|m.nativeResearchTestMask)){g={};g.generation=generation;m.guidedCommand=0;return;}
    const unsigned mask=guidedEnabledMask();
    const unsigned added=mask&~g.activeMask;
    if((mask&~31u)&&!(g.activeMask&~31u)){g.completedGroups=g.partialGroups=g.skippedGroups=0;}
    g.finished&=mask;g.queued=(g.queued|added)&mask;g.activeMask=mask;
    if(g.id<19&&!(mask&(1u<<g.id))){log("[GUIDED-TEST] cancelled group="+std::to_string(g.id)+" completed_steps="+std::to_string(g.step)+" remaining=UNASSESSED data_retained=1");g.id=99;g.completeAt=0;}
    const bool playable=gameplay&&m.mode==kharvox::VrHandMenuMode::Closed&&!s.objectGripCalibrating;
    const auto dt=playable&&g.lastTick&&now>=g.lastTick?std::min(250ULL,now-g.lastTick):0ULL;
    g.lastTick=now;
    if(!playable){g.sampleAt=0;g.angleHoldAt=0;g.angleInside=false;return;}
    if(g.id>=19||(g.completeAt&&now-g.completeAt>=4000)){
        if(m.allInvestigations&&g.completeAt&&!(allInvestigationMask&~g.finished)){guidedStopAll();return;}
        g.id=99;g.completeAt=0;
        unsigned pending=g.queued&~g.finished;
        if(pending){
            unsigned next=0;
            const unsigned research=pending&~31u;if(research)pending=research;
            while(next<19&&!(pending&(1u<<next)))++next;
            g.id=next;g.queued&=~(1u<<next);g.step=0;g.capturedSteps=0;g.skippedSteps=0;g.previous.clear();
            if(m.allInvestigations){
                m.manualResearchGroup=next>=17?next:0;
                if(next==18){m.anchorFreePlay=false;guidedSetAnchorMode();}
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
    if(event==GuideManual){if(g.id==18)observed=guidedBodySample(rightGripDown,leftGripDown);else if(!g.lastSample||now-g.lastSample>=250){const bool first=!g.lastSample;g.lastSample=now;observed=guidedKillSample(first);}}
    else if(event==GuideGrip)observed=grip;
    else if(event==GuideHold)observed=held&&feedback.nativeMotionVerified;
    else if(event==GuideRelease)observed=evidence.releaseCount!=g.releaseBase;
    else if(event==GuideMelee)observed=melee&&!g.priorMelee;
    else if(event==GuideHorizontal)observed=evidence.horizontalMotion!=g.horizontalBase;
    else if(event==GuideVertical)observed=evidence.verticalMotion!=g.verticalBase;
    else if(event==GuideCollect){
        const unsigned group=(g.id-5)%6;
        observed=evidence.collect[group]!=g.evidenceBase;
    }else if((event==GuideScan||event==GuideMotion)&&(!g.lastSample||now-g.lastSample>=100)){
        g.lastSample=now;KharvoxObjectDiscoverySnapshot snapshot{};
        if(KharvoxCameraReadObjectDiscovery(snapshot)&&snapshot.generation==generation)
            for(unsigned j=0;j<snapshot.count&&j<snapshot.candidates.size();++j){
                const auto& item=snapshot.candidates[j];
                if(item.observedAtMs>g.stepStart&&now>=item.observedAtMs&&now-item.observedAtMs<500
                    &&(event==GuideScan||item.nativeMovedAtMs>g.stepStart)){observed=true;break;}
            }
    }
    g.priorGrip=grip;g.priorMelee=melee;g.held=held;
    // A capture is sticky until the user advances. Native observers keep
    // running, including after a miss or an unsuccessful action.
    if(event==GuideCollect&&g.id>=5&&g.id<17&&evidence.collect[(g.id-5)%6]!=g.evidenceBase)observed=true;
    if(observed&&!g.observed){
        g.observed=true;
        log("[GUIDED-TEST] evidence captured group="+std::to_string(g.id)+" step="+std::to_string(g.step+1));
    }
    if(g.id>=17){/* status set by actual investigator */}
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
        m.activationInvestigator=false;m.releaseInvestigator=false;
        g.finished|=g.activeMask;g.queued=0;g.id=99;g.completeAt=0;return;
    }
    if(g.id==18&&m.anchorFreePlay&&command==3){
        log("[GUIDED-TEST] [BODY-USER-ISSUE] mode="+std::to_string(m.anchorResearchMode)+" elapsed_ms="+std::to_string(g.elapsed)+" head="+std::to_string(g.bodyHead)+" zone="+std::to_string(g.bodyZone)+" error="+std::to_string(g.bodyError));return;
    }
    if(g.id==18&&m.anchorFreePlay&&command==2){guidedAdvance(g.observed,evidence,now);return;}
    const bool controlManual=(g.id==17&&g.step<=1&&g.baselineReady&&g.sampleValid)||(g.id==18&&g.step==7&&g.baselineReady);
    if(m.allInvestigations&&g.observed&&command==0&&g.id<17){
        guidedAdvance(true,evidence,now);kharvox::queuePhysicalDoublePulse(s.configSaveCues[1],now);return;
    }
    if(g.id==18&&!m.anchorFreePlay&&g.step<=6&&g.observed&&command==0){guidedAdvance(true,evidence,now);return;}
    if(g.id>=17&&command==3&&!g.observed&&!controlManual){log("[GUIDED-TEST] no action evidence; record refused");return;}
    if(controlManual&&command==3)log("[GUIDED-TEST] control action manually confirmed; candidate change="+std::to_string(g.killChanged));
    if(command==2||command==3)guidedAdvance(g.id>=17?(command==3&&(g.observed||controlManual)):g.observed,evidence,now);

}
#else
bool guidedResponseVisible(){return false;}
#endif
