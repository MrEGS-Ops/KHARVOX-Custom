// Shared controls for the radial render and its pointer hit testing.
using RadialMod=kharvox::VrLiveMod;
enum class RadialControl { Button, Stepper, Toggle, Choice, Reset };
struct RadialSetting {
    const char* label;
    RadialMod mod;
    int action;
    RadialControl control=RadialControl::Button;
};
struct RadialGroup { const char* name; std::vector<RadialSetting> settings; };
const RadialGroup radialGroups[]{
    {"Weapon Grip",{
        {"Grip Calibrator",RadialMod::WeaponGrip,130},
        {"Auto release",RadialMod::WeaponGrip,160,RadialControl::Stepper}}},
    {"Movement",{
        {"Turn speed",RadialMod::TurnSpeed,130,RadialControl::Stepper},
        {"Reset turn",RadialMod::TurnSpeed,132,RadialControl::Reset},
        {"Physical Crouch",RadialMod::PhysicalCrouch,110,RadialControl::Toggle},
        {"Crouch Calibrator",RadialMod::PhysicalCrouch,130},
        {"Reset heights",RadialMod::PhysicalCrouch,132,RadialControl::Reset}}},
    {"HUD / Stats",{{"HUD Display",RadialMod::Stats,5,RadialControl::Toggle},{"Level Summary",RadialMod::Stats,4,RadialControl::Toggle},{"HUD Layout Editor",RadialMod::Stats,1},{"Start level run",RadialMod::Stats,3},{"Run history",RadialMod::Stats,2}}},
    {"PAINSAW",{}},
    {"Glory Kills",{
        {"Punch Calibrator",RadialMod::PhysicalGloryKills,150},
        {"Punch threshold",RadialMod::PhysicalGloryKills,130,RadialControl::Stepper},
        {"Punch hands",RadialMod::PhysicalGloryKills,132,RadialControl::Choice},
        {"Reset punch",RadialMod::PhysicalGloryKills,133,RadialControl::Reset},
        {"KILLTIME",RadialMod::Killtime,130,RadialControl::Stepper},
        {"Reset KILLTIME",RadialMod::Killtime,132,RadialControl::Reset}}},
    {"Gunslinger",{
        {"Holster Calibrator",RadialMod::Gunslinger,130},
        {"Reset zones",RadialMod::Gunslinger,132,RadialControl::Reset},
        {"Tutorial",RadialMod::Gunslinger,140,RadialControl::Toggle}}}
};
static_assert(sizeof(radialGroups)/sizeof(*radialGroups)==kharvox::radialCategoryCount);
int radialTarget(float x,float y){
    const int category=s.vrHandMenu.radialCategory;
    const int count=kharvox::radialHasFlyout(category)
        ?int(radialGroups[category].settings.size()):0;
    return kharvox::radialHit(x,y,category,count,s.vrHandMenu.radialGripReleaseOpen);
}
int radialInteractiveTarget(int hit){
    const auto& m=s.vrHandMenu;
    if(hit<kharvox::radialRowTarget)return hit;
    const int row=(hit-kharvox::radialRowTarget)/3;
    const int part=(hit-kharvox::radialRowTarget)%3;
    if(!kharvox::radialHasFlyout(m.radialCategory)
        ||row<0||row>=int(radialGroups[m.radialCategory].settings.size()))return -1;
    if(m.radialCategory==kharvox::radialWeaponGripIndex&&row==1&&!m.radialGripReleaseOpen)return -1;
    const auto control=radialGroups[m.radialCategory].settings[row].control;
    if(control==RadialControl::Stepper||m.radialResetRow==row)
        return part==1?-1:hit;
    return kharvox::radialRowTarget+row*3;
}
void openCalibrationWheel(){
    auto& m=s.vrHandMenu;
    if(m.weaponCalibrationStage)finishVrWeaponSequence();
    m.mode=kharvox::VrHandMenuMode::Menu;
    m.page=kharvox::VrMenuPage::WeaponGrip;
    m.radialGripReleaseOpen=false;
    KharvoxHudResetWeaponWheelPresentation();
    m.calibrationWheel=true;
    m.calibrationWheelLeft=s.weaponHandLeft;
    m.wheelAxisX=m.wheelAxisY=0.f;
    logVrCalibrationWheelYaw("open");
    m.waitingForEquip=false;
    m.resetWeaponPending=false;
    m.alternateProfile=false;
    m.supportPreviewHeld=false;
}
void radialInput(int hit,bool click,bool rightGrip){
    using namespace kharvox;
    auto& m=s.vrHandMenu;
    m.radialGripReleaseOpen=m.radialCategory==radialWeaponGripIndex
        &&radialGripReleaseHover(m.cursorX,m.cursorY,m.radialGripReleaseOpen);
    const bool center=hit==radialCenter;
    const bool openDev=m.radialDevUnlock.update(center,rightGrip,click);
    if(hit<100||hit>=100+radialCategoryCount)m.suppressedCategory=-1;
    const int description=hit>=100&&hit<100+radialCategoryCount&&radialHasFlyout(hit-100)?hit-100:
        (hit>=radialRowTarget&&m.radialPinned?m.radialCategory:-1);
    const auto now=GetTickCount64();
    if(description>=0){
        if(description!=m.radialDescription||m.radialDescriptionFadeOut){
            m.radialDescription=description;m.radialDescriptionSince=now;
        }
        m.radialDescriptionFadeOut=0;
    }else if(m.radialDescription>=0&&!m.radialDescriptionFadeOut){
        m.radialDescriptionFadeOut=now;
    }
    if(hit>=100&&hit<100+radialCategoryCount){
        const int i=hit-100;
        if(click&&i==radialPainsawIndex){
            m.selectedMod=RadialMod::Painsaw;
            m.message.clear();
            handleVrLiveMenuAction(110);
            // PAINSAW has no flyout: its ON/OFF label is the visual feedback.
            // Never attach its result to another category's pinned flyout.
            if(!m.message.empty())log("[PAINSAW] "+m.message);
            m.message.clear();
        }else if(click&&m.radialPinned&&m.radialCategory==i){
            m.radialPinned=false;
            m.radialCategory=-1;
            m.radialGripReleaseOpen=false;
            if(m.radialResetRow>=0)m.message.clear();
            m.radialResetRow=-1;
            m.suppressedCategory=i;
        }else if(i!=m.suppressedCategory&&radialHasFlyout(i)&&(click||!m.radialPinned)){
            if(m.radialCategory!=i){
                m.radialGripReleaseOpen=false;
                if(m.radialResetRow>=0)m.message.clear();
                m.radialResetRow=-1;
            }
            m.radialCategory=i;
            m.radialPinned=click;
        }
    }else if(click&&center){
        if(openDev){
            m.page=VrMenuPage::Dev;
            m.selectedRow=0;
            m.modScroll=0;
            m.navigation={};
            m.radialResetRow=-1;
        }else if(!rightGrip){
            m.mode=VrHandMenuMode::Closed;
        }
        m.consumeMenuTriggerUntilRelease=true;
    }else if(click&&hit>=radialRowTarget&&m.radialCategory>=0){
        const int row=(hit-radialRowTarget)/3;
        const int part=(hit-radialRowTarget)%3;
        if(!radialHasFlyout(m.radialCategory)||row<0||row>=int(radialGroups[m.radialCategory].settings.size()))return;
        const auto& setting=radialGroups[m.radialCategory].settings[row];
        m.consumeMenuTriggerUntilRelease=true;
        if(radialInteractiveTarget(hit)<0)return;
        if(setting.control==RadialControl::Reset){
            if(m.radialResetRow!=row){
                m.radialResetRow=row;
                m.radialPinned=true;
                m.message="Restore defaults?";
                return;
            }
            if(part!=0){
                if(part==2){m.radialResetRow=-1;m.message.clear();}
                return;
            }
        }
        m.radialResetRow=-1;
        m.message.clear();
        m.radialPinned=true;
        m.selectedMod=setting.mod;
        if(setting.mod==RadialMod::PhysicalGloryKills&&setting.action==150){
            m.punchCalibration={}; // fresh calibration starts at maximum ring size
            kharvox::randomizePunchTargets(m.punchCalibration,static_cast<std::uint32_t>(GetTickCount64()));
            m.mode=kharvox::VrHandMenuMode::PunchCalibration;
            m.message.clear();s.physicalPunchArmed={};s.physicalPunchPulseUntil=0;
            return;
        }
        if(setting.mod==RadialMod::Gunslinger&&setting.action==140){
            const auto before=s.gunslingerTutorial;
            kharvox::gunslingerTutorialToggle(s.gunslingerTutorial);
            if(!saveGunslingerTutorial()){
                s.gunslingerTutorial=before;m.message="Could not save tutorial setting.";
            }else{
                kharvox::queueMenuSaveCue(s.configSaveCues,true,true,GetTickCount64());
                m.message=s.gunslingerTutorial.enabled?"Tutorial ready. Close menu to begin.":"Tutorial OFF.";
            }
        }else if(setting.mod==RadialMod::PhysicalCrouch&&setting.action==130)openVrCombinedCrouch();
        else if(setting.mod==RadialMod::WeaponGrip){
            if(setting.action==130)openCalibrationWheel();
            else if(setting.action==160){
                const auto before=s.vrLiveSettings;
                s.vrLiveSettings.supportReleaseCm=kharvox::vrLiveStepSupportRelease(before.supportReleaseCm,part==2?1:-1);
                if(!saveVrLiveSettings()){s.vrLiveSettings=before;m.message="Could not save auto release distance.";}
                else kharvox::queueMenuSaveCue(s.configSaveCues,true,true,GetTickCount64());
            }
        }
        else if(setting.mod==RadialMod::Stats){
            if(setting.action==5){
                const auto before=s.vrLiveSettings;
                s.vrLiveSettings.statsHudEnabled=!before.statsHudEnabled;
                if(!saveVrLiveSettings())s.vrLiveSettings=before;
                else m.message=s.vrLiveSettings.statsHudEnabled?"HUD Display ON":"HUD Display OFF";
                return;
            }
            if(setting.action==4){const auto before=s.vrLiveSettings;s.vrLiveSettings.levelSummaryEnabled=!before.levelSummaryEnabled;
                if(!saveVrLiveSettings()){s.vrLiveSettings=before;m.message="Could not save Level Summary setting.";}
                else{m.message=s.vrLiveSettings.levelSummaryEnabled?"Level Summary ON":"Level Summary OFF";kharvox::queueMenuSaveCue(s.configSaveCues,true,true,GetTickCount64());}return;}
            if(setting.action==3){handleVrLevelRecordTrack(-1);return;}
            m.page=setting.action==1?VrMenuPage::Stats:VrMenuPage::Records;
            m.hudRunPending=false;m.hudRunGeneration=0;
            m.hudDraft=s.vrLiveSettings;
            m.hudDrag=m.hudSelection=-1;
            m.navigation={};
        }else{
            const int action=setting.action+(setting.control==RadialControl::Stepper&&part==2?1:0);
            handleVrLiveMenuAction(action);
        }
    }
}

// Disabled widgets grouped by kind. Coordinates are shared with hit testing.
int hudTrayX(int item){return item>=7?353:item==0||item==1||item==6?6:700;}
int hudTrayY(int item){
    const int row=item>=7?(item==11?0:item-6):item==0?0:item==1?1:item==6?2:item-2;
    return 457+row*37;
}
bool hudInTray(int x,int y,int item){return x>=hudTrayX(item)&&x<hudTrayX(item)+254&&y>=hudTrayY(item)&&y<hudTrayY(item)+35;}
int hudTarget(int x,int y){
    const auto& m=s.vrHandMenu;
    if(y>=660&&y<708&&x>=6&&x<210)return 104;
    if(y>=660&&y<708&&x>=220&&x<640)return 100+(x-220)/140;
    if(y>=660&&y<708&&x>=650&&x<950)return 103;
    for(int pass=0;pass<2;++pass)for(int i=kharvox::kVrStatsItemCount-1;i>=0;--i){
        const bool on=kharvox::vrStatsEnabled(m.hudDraft,i);
        const int p=kharvox::vrStatsCorner(m.hudDraft,i),w=m.hudCompactWidth;
        if(on!=(pass==0))continue;
        const int left=on?kharvox::statsCompactAnchoredX(kharvox::statsPanelX(p,960,kharvox::statsCompactReferenceWidth),w):hudTrayX(i);
        const int top=on?kharvox::statsPanelY(p,720,kharvox::statsCompactHeight):hudTrayY(i);
        if(x>=left&&x<left+(on?w:254)&&y>=top&&y<top+(on?kharvox::statsCompactHeight:35))return i;
    }
    return -1;
}
void hudInput(int x,int y,bool press,bool down){
    auto& m=s.vrHandMenu;
    const int hit=hudTarget(x,y);
    if(press&&hit>=100){
        if(hit==104){m.hudDraft.statsHudEnabled=!m.hudDraft.statsHudEnabled;return;}
        if(hit==103){m.hudDraft.killStreakIndicator=!m.hudDraft.killStreakIndicator;return;}
        if(hit==102){if(m.hudSelection>=0)kharvox::vrStatsSetEnabled(m.hudDraft,m.hudSelection,false);return;}
        if(hit==100){
            if(m.hudRunPending&&!kharvox::vrStatsHasLayout(m.hudDraft)){
                m.message="Place at least one death, kill or time counter before saving.";return;
            }
            if(!kharvox::vrLiveSave(kharvox::runtimePathA("vr_live_mods_saved.cfg"),m.hudDraft)){m.message="HUD save failed";return;}
            s.vrLiveSettings=m.hudDraft;
            kharvox::queueCalibrationSaveCue(s.configSaveCues,true,true,GetTickCount64());
            if(m.hudRunPending){
                const bool sameLevel=m.hudRunGeneration==KharvoxCameraLevelTransitionGeneration();
                m.hudRunPending=false;m.hudRunGeneration=0;
                if(sameLevel&&beginVrLevelRunCountdown())return;
                m.page=kharvox::VrMenuPage::Mods;
                m.message="HUD saved. Start the run again in a playable level.";
                m.consumeMenuTriggerUntilRelease=true;return;
            }
        }
        m.hudRunPending=false;m.hudRunGeneration=0;
        m.mode=kharvox::VrHandMenuMode::Closed;m.consumeMenuTriggerUntilRelease=true;return;
    }
    if(press&&hit>=0&&hit<kharvox::kVrStatsItemCount){
        const bool on=kharvox::vrStatsEnabled(m.hudDraft,hit);
        const int p=kharvox::vrStatsCorner(m.hudDraft,hit),w=m.hudCompactWidth;
        m.hudSelection=m.hudDrag=hit;
        m.hudOffsetX=std::min(w-1,x-(on?kharvox::statsCompactAnchoredX(kharvox::statsPanelX(p,960,kharvox::statsCompactReferenceWidth),w):hudTrayX(hit)));
        m.hudOffsetY=std::min(kharvox::statsCompactHeight-1,y-(on?kharvox::statsPanelY(p,720,kharvox::statsCompactHeight):hudTrayY(hit)));
    }
    if(m.hudDrag<0)return;
    const int item=m.hudDrag,w=m.hudCompactWidth;
    if(x>=0&&y>=0){
        m.hudX=std::clamp(x-m.hudOffsetX,0,960-w);
        m.hudY=std::clamp(y-m.hudOffsetY,0,660);
    }
    if(down)return;
    m.hudDrag=-1;
    if(x<0||y<0||x>=960||y>=720)return;
    if(hudInTray(x,y,item)){kharvox::vrStatsSetEnabled(m.hudDraft,item,false);return;}
    if(m.hudY+kharvox::statsCompactHeight>660)return;
    kharvox::vrStatsSetCorner(m.hudDraft,item,kharvox::statsPixelPosition(kharvox::statsCompactStoredX(m.hudX,w),m.hudY));
    kharvox::vrStatsSetEnabled(m.hudDraft,item,true);
}
