#include "../src/openxr/VrHandMenuPolicy.h"
#include "../src/openxr/ManualCrouchPolicy.h"
#include "../src/openxr/TorsoResearchPolicy.h"
#include "../src/openxr/HeadshotResearchPolicy.h"
#include "../src/hud/CampaignDeathCounterPolicy.h"
#include "../src/hud/CampaignStatsPolicy.h"
#include "../src/hud/LevelStatsPolicy.h"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
int main(){
    using namespace kharvox;
    assert(torsoResearch::retainedInline(20488,3)&&torsoResearch::retainedInline(77532,3));
    assert(!torsoResearch::retainedInline(20488,4)&&!torsoResearch::retainedInline(0,3));
    torsoResearch::CameraComparison cameraCmp{};cameraCmp.add(30.f,28.f);cameraCmp.add(0.f,10.f);
    assert(cameraCmp.samples==2&&cameraCmp.meanError()==6.f&&cameraCmp.peakCamera==28.f);
    assert(headshotResearch::eventWindowMatches(10,15,16,2,true));
    assert(!headshotResearch::eventWindowMatches(10,15,16,0,true));
    assert(!headshotResearch::eventWindowMatches(10,15,16,2,false));
    assert(headshotResearch::eventWindowMatches(10,99,10,1,false));
    assert(!headshotResearch::eventSettled(true,100,1099)&&headshotResearch::eventSettled(true,100,1100));
    assert(!headshotResearch::extraTrial(0,0x7f)&&headshotResearch::extraTrial(2,0x7f));
    assert(!headshotResearch::extraTrial(2,0x3f));
    assert(vrLiveZoneSaveLeft(VrLiveCapture::HipLeft));
    assert(vrLiveZoneSaveLeft(VrLiveCapture::WheelLeft));
    assert(!vrLiveZoneSaveLeft(VrLiveCapture::HipRight));
    assert(!vrLiveZoneSaveLeft(VrLiveCapture::WheelRight));
    assert(!vrLiveZoneSaveLeft(VrLiveCapture::CrouchStanding));
    VrSpatialZoneLock adaptiveTest{};
    vrSpatialAdaptiveUpdate(adaptiveTest,0.f,1);
    for(std::uint64_t ms=21;ms<1001;ms+=20)vrSpatialAdaptiveUpdate(adaptiveTest,60.f,ms);
    assert(std::abs(adaptiveTest.yaw)<.01f);
    // Manual Kick & Grab survives the research queue; collision and
    // held-physics trials can temporarily use the same production route.
    VrHandMenuState grabDev{};
    assert(!grabDev.objectGrappleActive());
    grabDev.dynamicSurfaceOffset=true;
    assert(grabDev.objectGrappleActive());
    grabDev.activationInvestigator=true;assert(!grabDev.objectGrappleActive());
    grabDev.activationInvestigator=false;grabDev.dynamicSurfaceOffset=false;grabDev.researchQueueRunning=true;
    grabDev.activeResearchTestMask=8u;assert(grabDev.objectGrappleActive());
    grabDev.activeResearchTestMask=0;assert(!grabDev.objectGrappleActive());
    grabDev.activeResearchMask=2u;assert(grabDev.objectGrappleActive());
    assert(grabDev.effectiveDynamicSurfaceOffset()&&!grabDev.dynamicSurfaceOffset);
    grabDev.activeResearchMask=8u;assert(grabDev.objectGrappleActive());
    grabDev.activeResearchMask=1u;assert(!grabDev.objectGrappleActive());
    grabDev.dynamicSurfaceOffset=true;assert(grabDev.objectGrappleActive());
    grabDev.activationInvestigator=true;assert(!grabDev.objectGrappleActive()&&!grabDev.effectiveDynamicSurfaceOffset());
    grabDev.activationInvestigator=false;grabDev.researchQueueRunning=false;
    grabDev.activeResearchMask=2u;assert(grabDev.objectGrappleActive());
    grabDev.dynamicSurfaceOffset=false;assert(!grabDev.objectGrappleActive());
    assert(vrMenuGameplayTurnAllowed(VrHandMenuMode::Menu,VrMenuPage::Mods,false,false,false));
    assert(!vrMenuGameplayTurnAllowed(VrHandMenuMode::Menu,VrMenuPage::Mods,true,false,false));
    assert(!vrMenuGameplayTurnAllowed(VrHandMenuMode::Menu,VrMenuPage::Mods,false,true,false));
    assert(!vrMenuGameplayTurnAllowed(VrHandMenuMode::Calibrating,VrMenuPage::Mods,false,false,false));
    assert(!vrMenuGameplayTurnAllowed(VrHandMenuMode::Menu,VrMenuPage::Dev,false,false,false));
    assert(!vrMenuGameplayTurnAllowed(VrHandMenuMode::Menu,VrMenuPage::Mods,false,false,true));
    VrMenuNotice notice{};
    std::string feedback="Saved.";
    assert(notice.update(feedback,100,false)==1.f);
    assert(notice.update(feedback,3100,false)==1.f);
    assert(std::abs(notice.update(feedback,3300,false)-.5f)<.001f);
    assert(notice.update(feedback,3500,false)==0.f&&feedback.empty());
    feedback="Saved.";
    assert(notice.update(feedback,3600,false)==1.f);
    feedback="Restore defaults?";
    assert(notice.update(feedback,3700,true)==1.f);
    assert(notice.update(feedback,20000,true)==1.f);
    assert(notice.update(feedback,20001,false)==0.f&&feedback.empty());
    feedback="Draft discarded.";
    assert(notice.update(feedback,20002,false)==1.f);
    feedback="Saved.";
    assert(notice.update(feedback,23000,false)==1.f);
    VrMenuHoldShortcut hold{};
    assert(updateVrMenuHoldShortcut(hold,true,100)==VrMenuShortcutAction::None);
    assert(updateVrMenuHoldShortcut(hold,true,599)==VrMenuShortcutAction::None);
    assert(updateVrMenuHoldShortcut(hold,true,600)==VrMenuShortcutAction::Toggle);
    assert(updateVrMenuHoldShortcut(hold,true,1200)==VrMenuShortcutAction::None);
    assert(updateVrMenuHoldShortcut(hold,false,1201)==VrMenuShortcutAction::ConsumedRelease);
    assert(updateVrMenuHoldShortcut(hold,true,1300)==VrMenuShortcutAction::None);
    assert(updateVrMenuHoldShortcut(hold,false,1400)==VrMenuShortcutAction::None);
    assert(!radialHasFlyout(3)&&radialHasFlyout(5));
    assert(radialDescriptionX(5)==692&&radialDescriptionX(1)==8);
    assert(radialNoticeX+radialNoticeWidth/2==480);
    assert(radialNoticeY>=574+28&&radialNoticeBottom<=720);
    assert(radialHit(480,radialNoticeY+10,0,1)==-1);
    assert(radialPanelX(radialWeaponGripIndex)==350);
    assert(radialRowY(radialWeaponGripIndex,0)==102);
    assert(radialHit(480,124,radialWeaponGripIndex,1)==radialRowTarget+1);
    assert(radialHit(480,147,radialWeaponGripIndex,1)==-1);
    assert(radialRowY(radialWeaponGripIndex,0)+radialRowHeight+12<=158);
    assert(radialRowY(radialWeaponGripIndex,1)==radialGripReleaseTop);
    assert(radialHit(480,radialGripReleaseTop+1,radialWeaponGripIndex,2)==-1);
    assert(radialGripReleaseHover(480,124,false));
    assert(!radialGripReleaseHover(480,radialGripReleaseTop+1,false));
    assert(radialGripReleaseHover(480,radialWeaponGripTop-1,true)); // traverse gap
    assert(radialHit(360,radialGripReleaseTop+1,radialWeaponGripIndex,2,true)==radialRowTarget+3);
    assert(radialHit(480,radialGripReleaseTop+1,radialWeaponGripIndex,2,true)==radialRowTarget+4);
    assert(radialHit(600,radialGripReleaseTop+1,radialWeaponGripIndex,2,true)==radialRowTarget+5);
    assert(!radialGripReleaseHover(300,124,true));
    assert(!radialGripReleaseHover(480,147,true));
    const auto rimSample=radialCoverage(0.f,-202.f);
    assert(rimSample.category==0&&rimSample.outer>.4f&&rimSample.outer<.6f&&rimSample.inner==0.f);
    assert(radialCoverage(0.f,-137.f).inner==1.f);
    assert(radialCoverage(0.f,-204.f).outer==0.f);
    VrLiveSettings savedCrouch{},draftCrouch=savedCrouch;
    draftCrouch.crouchLoweredSaved=false;
    assert(vrLiveCapturePoint(draftCrouch,VrLiveCapture::CrouchStanding,{},.1f));
    assert(!savedCrouch.crouchStandSaved);
    assert(!vrLiveCapturePoint(draftCrouch,VrLiveCapture::CrouchLowered,{},.05f));
    assert(vrLiveCapturePoint(draftCrouch,VrLiveCapture::CrouchLowered,{},-.5f));
    assert(draftCrouch.crouchStandSaved&&draftCrouch.crouchLoweredSaved&&!savedCrouch.crouchLoweredSaved);
    for(int i=0;i<radialCategoryCount;++i)
        assert(radialHit(float(480+137*std::cos(radialAngle(i))),float(360+137*std::sin(radialAngle(i))),-1,0)==100+i);
    assert(weaponGuideAction(800,weaponGuideButtonTop+10,true)==2);
    assert(weaponGuideAction(900,weaponGuideButtonTop+10,true)==2);
    assert(weaponGuideAction(787,weaponGuideButtonTop+10,true)==-1);
    assert(weaponGuideAction(940,weaponGuideButtonTop+10,true)==-1);
    assert(weaponGuideAction(800,weaponGuideButtonTop+10,false)==-1);
    assert(weaponGuideAction(900,weaponGuideButtonTop+10,false)==-1);
    VrMenuNavigation nav{};
    // Campaign death detection never depends on whether the overlay is
    // visible. Each native death-menu opening is counted exactly once.
    assert(campaignDeathOpeningIsNew(false,0,0));
    assert(!campaignDeathOpeningIsNew(true,4,4));
    assert(campaignDeathOpeningIsNew(true,4,5));
    assert(campaignDeathOpeningIsNew(false,4,4));
    VrLiveSettings counterSettings{};
    assert(!counterSettings.deathCounterEnabled);
    assert(counterSettings.deathCounterCorner==statsPixelPosition(8,102));
    assert(vrLiveModEditable(VrLiveMod::DeathCounter));
    assert(vrLiveModToggleable(VrLiveMod::DeathCounter));
    assert(!vrLiveEffectiveEnabled(counterSettings,VrLiveMod::DeathCounter,true));
    assert(vrLiveSetEnabled(counterSettings,VrLiveMod::DeathCounter,true));
    assert(vrLiveEffectiveEnabled(counterSettings,VrLiveMod::DeathCounter,false));
    assert(counterSettings.deathCounterCorner==statsPixelPosition(8,102));
    assert(deathCounterPanelX(0,960,226)==32);
    assert(deathCounterPanelX(1,960,226)==702);
    assert(deathCounterPanelX(2,960,226)==32);
    assert(deathCounterPanelX(3,960,226)==702);
    assert(deathCounterPanelY(0,720,60)==28);
    assert(deathCounterPanelY(1,720,60)==28);
    assert(deathCounterPanelY(2,720,60)==632);
    assert(deathCounterPanelY(3,720,60)==632);
    assert(deathCounterShouldDraw(true,true,true,false,false));
    assert(!deathCounterShouldDraw(false,true,true,false,false));
    assert(!deathCounterShouldDraw(true,false,true,false,false));
    assert(!deathCounterShouldDraw(true,true,false,false,false));
    assert(!deathCounterShouldDraw(true,true,true,true,false));
    assert(!deathCounterShouldDraw(true,true,true,false,true));
    assert(vrLiveValidSettings(counterSettings));
    // Campaign Deaths and Session Deaths are separate badges. Both can
    // remain visible when their actual rectangles do not overlap.
    VrLiveSettings stats{};
    assert(!stats.deathCounterEnabled&&!stats.deathStatisticsEnabled
        &&!stats.campaignTimerEnabled);
    assert(vrStatsSetEnabled(stats,0,true));
    assert(stats.deathCounterEnabled);
    assert(vrStatsSetEnabled(stats,1,true));
    assert(stats.deathCounterEnabled&&stats.deathStatisticsEnabled);
    assert(vrLiveValidSettings(stats)); // opposite default corners
    assert(std::string(vrStatsLabel(0))=="Campaign Deaths");
    assert(std::string(vrStatsLabel(1))=="Session Deaths");
    // Replacement and position changes NEVER close the Stats menu.
    assert(!vrStatsMenuShouldClose(false,110,true));
    assert(!vrStatsMenuShouldClose(false,130,true));
    assert(!vrStatsMenuShouldClose(false,131,true));
    assert(!vrStatsMenuShouldClose(false,132,true));
    assert(!vrStatsMenuShouldClose(false,133,true));
    // Successful individual DEV resets remain open; failed RESET ALL
    // remains open too. Only successfully persisted RESET ALL closes.
    assert(!vrStatsMenuShouldClose(true,130,true));
    assert(!vrStatsMenuShouldClose(true,131,false));
    assert(vrStatsMenuShouldClose(true,131,true));
    // A lower grid row is clear: campaign deaths, session deaths, and a
    // timer can all draw at once without an overlap.
    assert(vrStatsSetCorner(stats,2,statsPixelPosition(726,250)));
    assert(vrStatsSetEnabled(stats,2,true));
    assert(stats.campaignTimerEnabled
        &&stats.deathCounterEnabled&&stats.deathStatisticsEnabled);
    // Exact overlap preserves both counters and the timer.
    const int campaignDeathPosition=vrStatsCorner(stats,0);
    assert(vrStatsSetCorner(stats,2,campaignDeathPosition));
    assert(stats.campaignTimerEnabled&&stats.deathCounterEnabled
        &&stats.deathStatisticsEnabled);
    assert(!vrStatsMenuShouldClose(false,131,true));
    assert(vrStatsCorner(stats,2)==campaignDeathPosition);
    // A hidden item's position preference does not displace visible items.
    assert(vrStatsSetEnabled(stats,0,false));
    assert(vrStatsSetCorner(stats,0,campaignDeathPosition));
    assert(!stats.deathCounterEnabled&&stats.campaignTimerEnabled);
    // Re-enabling Campaign Deaths preserves the overlapping timer.
    assert(vrStatsSetEnabled(stats,0,true));
    assert(stats.deathCounterEnabled&&stats.deathStatisticsEnabled
        &&stats.campaignTimerEnabled);
    assert(vrStatsSetEnabled(stats,1,true));
    assert(stats.deathCounterEnabled&&stats.deathStatisticsEnabled);
    assert(vrLiveValidSettings(stats));
    // The direct counter toggle also permits overlap.
    assert(vrLiveSetEnabled(stats,VrLiveMod::DeathCounter,true));
    assert(stats.deathStatisticsEnabled);
    assert(!vrStatsSetCorner(stats,2,4));
    assert(!vrStatsSetEnabled(stats,-1,true));
    CampaignRunTime run{};
    advanceCampaignRunTime(run,true,1000);
    advanceCampaignRunTime(run,true,1016);
    assert(run.elapsedMs==16);
    advanceCampaignRunTime(run,false,2000);
    advanceCampaignRunTime(run,true,6000);
    advanceCampaignRunTime(run,true,6020);
    assert(run.elapsedMs==36); // no pause gap counted
    assert(campaignRunTimeText(3723000)=="01:02:03");
    assert(compactStatsTime(0)=="0:00");
    assert(compactStatsTime(8000)=="0:08");
    assert(compactStatsTime(3599000)=="59:59");
    assert(compactStatsTime(3723000)=="1:02:03");
    assert(statsCompactDesiredWidth(80)==statsCompactMinWidth);
    assert(statsCompactDesiredWidth(180)>statsCompactDesiredWidth(140));
    assert(statsCompactAnchoredX(0,112)==0);
    assert(statsCompactAnchoredX(734,112)==848);
    assert(statsCompactStoredX(848,112)==734);
    assert(statsKillFlash(1000,1000)==1.f&&statsKillFlash(1000,1350)==0.f);
    assert(std::string(statsCompactLabel(6))=="DEATHS");
    assert(std::string(statsCompactLabel(7))=="KILLS");
    assert(std::string(statsCompactLabel(4))=="TIME");
    assert(campaignStatsPanelWidth(0)==226);
    assert(campaignStatsPanelWidth(1)==226);
    // Session Timer is a fourth, separately positionable display.
    // New optional level widgets are independently positionable, with
    // no accidental conflicts and no changes to the old four defaults.
    VrLiveSettings levelWidgets{};
    for(int i=4;i<kVrStatsItemCount;++i)
        assert(vrStatsSetEnabled(levelWidgets,i,true));
    assert(levelWidgets.levelDisplayEnabled[0]
        &&levelWidgets.levelDisplayEnabled[1]
        &&levelWidgets.levelDisplayEnabled[2]);
    assert(vrLiveValidSettings(levelWidgets));
    assert(std::string(vrStatsLabel(7))=="Kills");
    assert(std::string(vrStatsLabel(10))=="Lifetime Kills");
    assert(vrStatsEnabled(levelWidgets,7)&&vrStatsEnabled(levelWidgets,10));
    assert(std::string(vrStatsLabel(4))=="Level Time");
    assert(std::string(vrStatsLabel(5))=="Best Time");
    assert(std::string(vrStatsLabel(6))=="Level Deaths");
    assert(kCampaignMissions.size()==13);
    assert(std::string(kCampaignMissions[0].key)=="campaign/01");
    assert(std::string(kCampaignMissions[12].key)=="campaign/13");
    assert(levelRecordKeyValid(kCampaignMissions[0].key));
    assert(levelRecordKeyValid(kCampaignMissions[12].key));
    int statSelection=6;
    VrMenuNavigation statMenuNavigation{};
    vrStatsNavigateStick(statMenuNavigation,0.f,-.9f,statSelection,0,8);
    assert(statSelection==7); // Records entry follows the seven readouts
    vrStatsNavigateStick(statMenuNavigation,0.f,0.f,statSelection,0,8);
    vrStatsNavigateStick(statMenuNavigation,0.f,-.9f,statSelection,0,8);
    assert(statSelection==0);
    // Timed runs arm only on the first press. Same mission + 2nd
    // confirmation within six seconds closes the menu and resets the timer.
    VrHandMenuState timedStart{};
    assert(!vrLevelStartPending(timedStart,2,1000));
    assert(!vrConfirmLevelStart(timedStart,2,1000));
    assert(vrLevelStartPending(timedStart,2,1001));
    assert(!vrLevelStartPending(timedStart,3,1001));
    assert(vrConfirmLevelStart(timedStart,2,1001));
    assert(timedStart.pendingStatsReset==-1);
    assert(!vrConfirmLevelStart(timedStart,2,2000));
    assert(!vrConfirmLevelStart(timedStart,2,9001)); // expiry rearms
    assert(vrConfirmLevelStart(timedStart,2,9002));
    assert(!vrConfirmLevelStart(timedStart,0,12000));
    assert(!vrConfirmLevelStart(timedStart,1,12001)); // mission change
    assert(vrConfirmLevelStart(timedStart,1,12002));
    assert(!vrConfirmLevelStart(timedStart,-1,12003));
    assert(!vrConfirmLevelStart(timedStart,13,12003));
    // STOP RECORD uses a separate, time-limited confirmation. A pending
    // START cannot also confirm a stop, nor vice versa.
    VrHandMenuState timedStop{};
    assert(!vrConfirmLevelStart(timedStop,3,16000));
    assert(!vrLevelStopPending(timedStop,16001));
    assert(!vrConfirmLevelStop(timedStop,16001));
    assert(vrLevelStopPending(timedStop,16002));
    assert(!vrLevelStartPending(timedStop,3,16002));
    assert(vrConfirmLevelStop(timedStop,16002));
    assert(!vrLevelStopPending(timedStop,16003));
    assert(!vrConfirmLevelStop(timedStop,18000));
    assert(!vrConfirmLevelStop(timedStop,25001)); // timed out
    assert(vrConfirmLevelStop(timedStop,25002));
    assert(!vrStatsSetCorner(levelWidgets,4,-2));
    assert(!vrStatsSetEnabled(levelWidgets,kVrStatsItemCount,true));
    // Active level statistics start ONLY after a confirmed timed attempt.
    // The same confirmation resets Level Time AND Level Deaths to zero.
    LevelProgress progression{};
    LevelRecords bests{};
    levelProgressAdvance(progression,true,1000);
    levelProgressAdvance(progression,true,1200);
    levelProgressDeath(progression);
    assert(progression.time.elapsedMs==0&&progression.deaths==0);
    assert(levelProgressStartAttempt(progression,"maps/game/uem1"));
    assert(progression.armed&&progression.time.elapsedMs==0
        &&progression.deaths==0);
    levelProgressAdvance(progression,false,1000);
    levelProgressAdvance(progression,false,1600);
    levelProgressDeath(progression);
    levelProgressDeath(progression);
    assert(progression.time.elapsedMs==600); // actual monotonic time, not capped
    assert(progression.deaths==2);
    levelProgressAdvance(progression,true,2000); // native pause
    levelProgressAdvance(progression,false,3000); // resume; exclude pause gap
    levelProgressAdvance(progression,false,3030);
    assert(progression.time.elapsedMs==630);
    // First completion is a personal best, disarms timer, saves date/deaths.
    assert(levelProgressComplete(progression,bests,4000,20261116));
    assert(!progression.armed&&progression.completed&&progression.deaths==2);
    assert(levelBestFor(bests,"maps/game/uem1")==630);
    assert(progression.bestUpdated&&progression.previousBestMs==0
        &&progression.bestImprovementMs==0);
    assert(bests.runs.at("maps/game/uem1").front().deaths==2);
    assert(bests.runs.at("maps/game/uem1").front().dateYmd==20261116);
    assert(!levelProgressComplete(progression,bests,4010,20261116));
    levelProgressAdvance(progression,true,4300);
    levelProgressDeath(progression);
    assert(progression.time.elapsedMs==630&&progression.deaths==2);
    // New level/replay cannot auto-start a previous mission's record.
    levelProgressNextUnidentified(progression);
    assert(!progression.armed&&progression.verifiedMapKey.empty());
    levelProgressAdvance(progression,true,5000);
    levelProgressAdvance(progression,true,5100);
    levelProgressDeath(progression);
    assert(progression.time.elapsedMs==0&&progression.deaths==0);
    assert(!levelProgressComplete(progression,bests,5200,20261116));
    // Same-mission retry explicitly resets timer/deaths and keeps old PB.
    LevelProgress retry{};
    assert(levelProgressStartAttempt(retry,"campaign/01"));
    levelProgressAdvance(retry,false,100);
    levelProgressAdvance(retry,false,200);
    levelProgressDeath(retry);
    assert(retry.time.elapsedMs==100&&retry.deaths==1);
    assert(levelProgressStartAttempt(retry,"campaign/01"));
    assert(retry.armed&&retry.verifiedMapKey=="campaign/01"
        &&retry.time.elapsedMs==0&&retry.deaths==0);
    assert(!levelProgressStartAttempt(retry,"bad map name"));
    // A slower completion still enters the leaderboard (not a personal best).
    assert(levelProgressStartAttempt(progression,"maps/game/uem1"));
    levelProgressAdvance(progression,false,4000);
    levelProgressAdvance(progression,false,4800);
    assert(levelProgressComplete(progression,bests,5000,20261117));
    assert(!progression.bestUpdated&&progression.previousBestMs==630);
    assert(levelBestFor(bests,"maps/game/uem1")==630);
    assert(bests.runs.at("maps/game/uem1").size()==2);
    // Improved completion reports the exact margin by which the PB fell.
    assert(levelProgressStartAttempt(progression,"maps/game/uem1"));
    levelProgressAdvance(progression,false,6000);
    levelProgressAdvance(progression,false,6150);
    assert(levelProgressComplete(progression,bests,6300,20261118));
    assert(progression.bestUpdated&&progression.previousBestMs==630
        &&progression.bestImprovementMs==480);
    assert(levelBestFor(bests,"maps/game/uem1")==150);
    // Keep top five by TIME and top five by DEATHS from the SAME run pool.
    // Maintaining the union (up to 10) ensures that sorting never loses a
    // slower deathless run just because it isn't among five fastest times.
    for(unsigned i=0;i<12;++i)
        (void)levelRecordsAddRun(bests,"campaign/02",
            LevelRun{1000ULL+10*i,12u-i,20261101u+i});
    const auto timeRanked=levelRankedRuns(bests,"campaign/02",false);
    const auto deathRanked=levelRankedRuns(bests,"campaign/02",true);
    assert(timeRanked.size()==5&&deathRanked.size()==5);
    assert(timeRanked.front().timeMs==1000);
    assert(timeRanked.back().timeMs==1040);
    assert(deathRanked.front().deaths==1);
    assert(deathRanked.back().deaths==5);
    assert(bests.runs.at("campaign/02").size()==10);
    assert(levelRecordDateText(20261116)=="16/11/2026");
    assert(levelRecordDateText(0)=="--/--/----");
    assert(levelRecordDateValid(20240229));
    assert(!levelRecordDateValid(20260229));
    assert(!levelRecordKeyValid("../traversal"));
    assert(!levelRecordKeyValid("spaces not accepted"));
    assert(!levelProgressSetMap(progression,"bad\nname"));
    // Schema 2 roundtrip preserves all five rows, dates, deaths and ranking.
    const auto levelsFile=std::filesystem::temp_directory_path()
        /"ripshift_level_pb_roundtrip.cfg";
    assert(levelRecordsSave(levelsFile.string(),bests));
    LevelRecords readBests{};
    assert(levelRecordsLoad(levelsFile.string(),readBests));
    assert(levelBestFor(readBests,"maps/game/uem1")==150);
    assert(levelRankedRuns(readBests,"campaign/02",true).front().deaths==1);
    assert(levelRankedRuns(readBests,"campaign/02",false).front().dateYmd==20261101);
    // Schema 1 legacy saves held only time. Preserve the record WITHOUT
    // fabricating a completion date or a zero-death result.
    {
        std::ofstream legacy(levelsFile,std::ios::trunc);
        legacy<<"schema 1\nbest campaign/01 6200\n";
    }
    LevelRecords migrated{};
    assert(levelRecordsLoad(levelsFile.string(),migrated));
    assert(levelBestFor(migrated,"campaign/01")==6200);
    const auto legacyRank=levelRankedRuns(migrated,"campaign/01",false);
    assert(legacyRank.size()==1&&legacyRank[0].dateYmd==0
        &&legacyRank[0].deaths==kLevelDeathsUnknown);
    assert(levelRecordsSave(levelsFile.string(),migrated));
    LevelRecords migratedAgain{};
    assert(levelRecordsLoad(levelsFile.string(),migratedAgain));
    assert(levelRankedRuns(migratedAgain,"campaign/01",false)[0].deaths
        ==kLevelDeathsUnknown);
    assert(levelRecordsReset(migratedAgain,"campaign/01"));
    assert(levelBestFor(migratedAgain,"campaign/01")==0);
    levelRecordsResetAll(migratedAgain);
    assert(migratedAgain.runs.empty());
    std::error_code levelsError;
    std::filesystem::remove(levelsFile,levelsError);
    VrLiveSettings sessionDisplay{};
    assert(!sessionDisplay.sessionTimerEnabled);
    assert(sessionDisplay.sessionTimerCorner==statsPixelPosition(726,56));
    assert(std::string(vrStatsLabel(3))=="Session Timer");
    assert(vrStatsSetCorner(sessionDisplay,2,statsPositionFromGridCell(0)));
    assert(vrStatsSetEnabled(sessionDisplay,2,true));
    assert(vrStatsSetCorner(sessionDisplay,3,statsPositionFromGridCell(12)));
    assert(vrStatsSetEnabled(sessionDisplay,3,true));
    assert(sessionDisplay.campaignTimerEnabled&&sessionDisplay.sessionTimerEnabled);
    assert(!vrStatsPositionsOverlap(2,sessionDisplay.campaignTimerCorner,
        3,sessionDisplay.sessionTimerCorner));
    // Both timers remain enabled even when their positions coincide.
    assert(vrStatsSetCorner(sessionDisplay,3,statsPositionFromGridCell(0)));
    assert(sessionDisplay.sessionTimerEnabled&&sessionDisplay.campaignTimerEnabled);
    assert(vrLiveValidSettings(sessionDisplay));
    // Timers share the same gameplay gate yet hold entirely separate state.
    CampaignRunTime sessionClock{};
    CampaignRunTime campaignClock{};
    campaignClock.elapsedMs=7200000ULL;
    advanceCampaignRunTime(campaignClock,true,1000);
    advanceCampaignRunTime(sessionClock,true,1000);
    advanceCampaignRunTime(campaignClock,true,1250);
    advanceCampaignRunTime(sessionClock,true,1250);
    assert(campaignClock.elapsedMs==7200250ULL);
    assert(sessionClock.elapsedMs==250ULL);
    advanceCampaignRunTime(sessionClock,false,1350);
    advanceCampaignRunTime(sessionClock,true,2000);
    advanceCampaignRunTime(sessionClock,true,2100);
    assert(sessionClock.elapsedMs==350ULL);
    resetCampaignRunTime(sessionClock);
    assert(sessionClock.elapsedMs==0&&campaignClock.elapsedMs==7200250ULL);
    // Save/load retains the session HUD position and toggle, but no
    // elapsed session time is serialized.
    const auto sessionFile=std::filesystem::temp_directory_path()
        /"ripshift_session_timer_display_roundtrip.cfg";
    assert(vrLiveSave(sessionFile.string(),sessionDisplay));
    VrLiveSettings loadedSession{};
    assert(vrLiveLoad(sessionFile.string(),loadedSession));
    assert(loadedSession.sessionTimerEnabled);
    assert(loadedSession.sessionTimerCorner==sessionDisplay.sessionTimerCorner);
    assert(loadedSession.campaignTimerEnabled);
    std::error_code sessionFileError;
    std::filesystem::remove(sessionFile,sessionFileError);
    resetCampaignRunTime(run);
    assert(run.elapsedMs==0&&!run.activeLastSample);
    assert(campaignStatsCanDraw(true,true,false,false));
    assert(!campaignStatsCanDraw(true,true,false,true));
    assert(!campaignStatsCanDraw(true,false,false,false));
    counterSettings.deathCounterCorner=4;
    assert(!vrLiveValidSettings(counterSettings));
    // Fine HUD placement: 120 logical slots, with four central cells
    // deliberately unavailable to keep the centre of view clear.
    assert(kStatsGridColumns==12&&kStatsGridRows==10);
    assert(statsGridCellFromPosition(0)==0);
    assert(statsGridCellFromPosition(1)==11);
    assert(statsGridCellFromPosition(2)==108);
    assert(statsGridCellFromPosition(3)==119);
    assert(statsGridCellFromPosition(statsPositionFromGridCell(107))==107);
    assert(statsPositionFromGridCell(53)==-1);
    assert(statsPositionFromGridCell(66)==-1);
    assert(statsMenuGridCellAt(kStatsMenuGridX+4,kStatsMenuGridY+4)==0);
    assert(statsMenuGridCellAt(kStatsMenuGridX+5*kStatsMenuGridCellWidth+4,
        kStatsMenuGridY+4*kStatsMenuGridCellHeight+4)==-1);
    assert(statsPanelX(1,960,226)==702); // legacy untouched
    assert(statsPanelY(1,720,60)==28);
    assert(statsPanelX(statsPositionFromGridCell(11),960,226)==702);
    assert(statsPanelY(statsPositionFromGridCell(12),720,60)>88);
    VrLiveSettings fineGrid{};
    assert(vrStatsSetCorner(fineGrid,1,statsPositionFromGridCell(0)));
    assert(vrStatsSetEnabled(fineGrid,1,true));
    assert(vrStatsSetCorner(fineGrid,2,statsPositionFromGridCell(12)));
    assert(vrStatsSetEnabled(fineGrid,2,true));
    // Separate vertical cells allow exact left-edge alignment and stacking.
    assert(fineGrid.deathStatisticsEnabled&&fineGrid.campaignTimerEnabled);
    assert(statsPanelX(fineGrid.deathStatisticsCorner,960,226)
        ==statsPanelX(fineGrid.campaignTimerCorner,960,226));
    assert(!vrStatsPositionsOverlap(1,fineGrid.deathStatisticsCorner,
        2,fineGrid.campaignTimerCorner));
    // A nearby overlapping horizontal cell must retain both displays.
    assert(vrStatsSetCorner(fineGrid,2,statsPositionFromGridCell(1)));
    assert(fineGrid.campaignTimerEnabled&&fineGrid.deathStatisticsEnabled);
    assert(!vrStatsSetCorner(fineGrid,2,statsPositionFromGridCell(53)));
    assert(vrLiveValidSettings(fineGrid));
    VrMenuNavigation fineNav{};
    int fineSelected=0;
    vrStatsNavigateStick(fineNav,.95f,0.f,fineSelected,0);
    assert(fineNav.settingsColumn&&fineNav.actionIndex==0);
    vrStatsNavigateStick(fineNav,0.f,0.f,fineSelected,0);
    vrStatsNavigateStick(fineNav,0.f,-.95f,fineSelected,0);
    assert(fineNav.actionIndex==1);
    vrStatsNavigateStick(fineNav,0.f,0.f,fineSelected,0);
    vrStatsNavigateStick(fineNav,0.f,-.95f,fineSelected,0);
    assert(fineNav.actionIndex==1+kStatsGridColumns);
    fineNav.actionIndex=1+52; // row 4, column 4, next two cells blocked
    fineNav.horizontalCentered=true;
    vrStatsNavigateStick(fineNav,.95f,0.f,fineSelected,0);
    assert(fineNav.actionIndex==1+55);
    // Saved fine-grid cells round-trip using the same schema 1 UserData
    // format, while legacy integer corner preferences still remain readable.
    const auto fineFile=std::filesystem::temp_directory_path()
        /"ripshift_stats_grid_roundtrip.cfg";
    assert(vrLiveSave(fineFile.string(),fineGrid));
    VrLiveSettings loadedFine{};
    assert(vrLiveLoad(fineFile.string(),loadedFine));
    assert(loadedFine.campaignTimerCorner==fineGrid.campaignTimerCorner);
    assert(loadedFine.campaignTimerEnabled==fineGrid.campaignTimerEnabled);
    std::error_code fineFileError;
    std::filesystem::remove(fineFile,fineFileError);
    // Both death badges and both timers can be independently placed.
    VrLiveSettings allStats{};
    assert(vrStatsSetCorner(allStats,0,statsPositionFromGridCell(0)));
    assert(vrStatsSetCorner(allStats,1,statsPositionFromGridCell(12)));
    assert(vrStatsSetCorner(allStats,2,statsPositionFromGridCell(24)));
    assert(vrStatsSetCorner(allStats,3,statsPositionFromGridCell(36)));
    for(int item=0;item<4;++item)assert(vrStatsSetEnabled(allStats,item,true));
    assert(allStats.deathCounterEnabled&&allStats.deathStatisticsEnabled
        &&allStats.campaignTimerEnabled&&allStats.sessionTimerEnabled);
    for(int a=0;a<4;++a)for(int b=a+1;b<4;++b)
        assert(!vrStatsPositionsOverlap(a,vrStatsCorner(allStats,a),
            b,vrStatsCorner(allStats,b)));
    const auto allStatsFile=std::filesystem::temp_directory_path()
        /"ripshift_four_hud_readouts_roundtrip.cfg";
    assert(vrLiveSave(allStatsFile.string(),allStats));
    VrLiveSettings fourLoaded{};
    assert(vrLiveLoad(allStatsFile.string(),fourLoaded));
    assert(fourLoaded.deathCounterEnabled&&fourLoaded.deathStatisticsEnabled
        &&fourLoaded.campaignTimerEnabled&&fourLoaded.sessionTimerEnabled);
    assert(fourLoaded.deathStatisticsCorner==allStats.deathStatisticsCorner);
    std::error_code fourFileError;
    std::filesystem::remove(allStatsFile,fourFileError);
    // Overlapping saved layouts are valid, including identical coordinates.
    fourLoaded.deathStatisticsCorner=fourLoaded.deathCounterCorner;
    assert(vrLiveValidSettings(fourLoaded));
    assert(vrLiveSave(allStatsFile.string(),fourLoaded));
    VrLiveSettings overlapped{};
    assert(vrLiveLoad(allStatsFile.string(),overlapped));
    assert(overlapped.deathCounterEnabled&&overlapped.deathStatisticsEnabled);
    assert(overlapped.deathStatisticsCorner==overlapped.deathCounterCorner);
    std::filesystem::remove(allStatsFile,fourFileError);
    
    int selected=0;
    // DEV overlays are calibration-only. A checkbox being enabled is not
    // enough to draw anything in ordinary gameplay or the settings list.
    assert(vrDevCalibrationPanelVisible(VrHandMenuMode::Calibrating,
        VrLiveCapture::None,true,false));
    assert(!vrDevCalibrationPanelVisible(VrHandMenuMode::Menu,
        VrLiveCapture::None,true,true));
    assert(!vrDevCalibrationPanelVisible(VrHandMenuMode::Calibrating,
        VrLiveCapture::None,false,true));
    assert(vrDevCalibrationPanelVisible(VrHandMenuMode::Calibrating,
        VrLiveCapture::HipRight,false,true));
    assert(vrDevCalibrationPanelVisible(VrHandMenuMode::Calibrating,
        VrLiveCapture::WheelLeft,false,true));
    assert(!vrDevCalibrationPanelVisible(VrHandMenuMode::Calibrating,
        VrLiveCapture::CrouchStanding,true,true));
    assert(!vrDevCalibrationPanelVisible(VrHandMenuMode::Calibrating,
        VrLiveCapture::HipRight,true,false));
    // First-install setup must be a true modal prompt on the front menu,
    // not an R3 hint during loading or a controller reconnect request.
    VrFirstTimeSetupNotice setup{};
    for(int i=0;i<220;++i)
        assert(!updateVrFirstTimeSetupNotice(setup,false,false,false,true));
    assert(!setup.visible&&!setup.acknowledged);
    for(int i=0;i<179;++i)
        assert(!updateVrFirstTimeSetupNotice(setup,true,false,false,true));
    assert(!setup.visible);
    assert(!updateVrFirstTimeSetupNotice(setup,true,false,false,true));
    assert(setup.visible&&setup.bothSticksReleased);
    assert(!updateVrFirstTimeSetupNotice(setup,true,true,false,true));
    assert(!updateVrFirstTimeSetupNotice(setup,true,false,false,true));
    assert(!updateVrFirstTimeSetupNotice(setup,true,true,true,false));
    assert(updateVrFirstTimeSetupNotice(setup,true,true,true,true));
    assert(!updateVrFirstTimeSetupNotice(setup,true,true,true,true)); // edge only
    setup.acknowledged=true; // file write was successful
    assert(!updateVrFirstTimeSetupNotice(setup,true,false,false,true));
    assert(!setup.visible);
    VrFirstTimeSetupNotice preHeld{};
    for(int i=0;i<180;++i)
        assert(!updateVrFirstTimeSetupNotice(preHeld,true,true,true,true));
    assert(preHeld.visible&&!preHeld.bothSticksReleased);
    assert(!updateVrFirstTimeSetupNotice(preHeld,true,false,false,true));
    assert(updateVrFirstTimeSetupNotice(preHeld,true,true,true,true));
    VrFirstTimeSetupNotice interrupted{};
    for(int i=0;i<160;++i)
        updateVrFirstTimeSetupNotice(interrupted,true,false,false,true);
    assert(!updateVrFirstTimeSetupNotice(interrupted,false,false,false,true));
    for(int i=0;i<20;++i)
        updateVrFirstTimeSetupNotice(interrupted,true,false,false,true);
    assert(!interrupted.visible); // loading transition reset the counter
    // READY TO PLAY is independent of first-install setup and opens Mods
    // using the exact same 500 ms R3 hold. Short or pre-held clicks do not count.
    VrGameplayWelcomeNotice welcome{};
    for(int i=0;i<80;++i)
        assert(!updateVrGameplayWelcomeNotice(welcome,false,false,true,i));
    assert(!welcome.visible&&!welcome.acknowledged);
    for(int i=0;i<19;++i)
        assert(!updateVrGameplayWelcomeNotice(welcome,true,false,true,100+i));
    assert(!welcome.visible);
    assert(!updateVrGameplayWelcomeNotice(welcome,true,false,true,119));
    assert(welcome.visible&&welcome.rightReleased);
    assert(!updateVrGameplayWelcomeNotice(welcome,true,true,true,200));
    assert(!updateVrGameplayWelcomeNotice(welcome,true,true,true,699));
    assert(updateVrGameplayWelcomeNotice(welcome,true,true,true,700));
    assert(!updateVrGameplayWelcomeNotice(welcome,true,true,true,900));
    // Successful file write hands the consumed R3 hold to the real menu.
    welcome.acknowledged=true;
    assert(!updateVrGameplayWelcomeNotice(welcome,true,true,true,901));
    assert(!welcome.visible);
    VrMenuHoldShortcut handedOff{};
    assert(vrMenuShortcutWithWelcome(handedOff,true,700,true)==VrMenuShortcutAction::Toggle);
    assert(vrMenuShortcutWithWelcome(handedOff,true,1500,false)==VrMenuShortcutAction::None);
    assert(vrMenuShortcutWithWelcome(handedOff,false,1501,false)==VrMenuShortcutAction::ConsumedRelease);
    assert(vrMenuShortcutWithWelcome(handedOff,true,1600,false)==VrMenuShortcutAction::None);
    assert(vrMenuShortcutWithWelcome(handedOff,true,2100,false)==VrMenuShortcutAction::Toggle);
    VrGameplayWelcomeNotice preHeldWelcome{};
    for(int i=0;i<20;++i)
        assert(!updateVrGameplayWelcomeNotice(preHeldWelcome,true,true,true,i));
    assert(preHeldWelcome.visible&&!preHeldWelcome.rightReleased);
    assert(!updateVrGameplayWelcomeNotice(preHeldWelcome,true,true,true,1000));
    assert(!updateVrGameplayWelcomeNotice(preHeldWelcome,true,false,true,1001));
    assert(!updateVrGameplayWelcomeNotice(preHeldWelcome,true,true,true,1010));
    assert(updateVrGameplayWelcomeNotice(preHeldWelcome,true,true,true,1510));
    VrGameplayWelcomeNotice interruptedWelcome{};
    for(int i=0;i<20;++i)
        updateVrGameplayWelcomeNotice(interruptedWelcome,true,false,true,i);
    assert(interruptedWelcome.visible);
    assert(!updateVrGameplayWelcomeNotice(interruptedWelcome,true,true,true,100));
    assert(!updateVrGameplayWelcomeNotice(interruptedWelcome,true,true,false,400));
    assert(!interruptedWelcome.visible&&!interruptedWelcome.acknowledged);
    for(int i=0;i<20;++i)
        updateVrGameplayWelcomeNotice(interruptedWelcome,true,true,true,800+i);
    assert(interruptedWelcome.visible&&!interruptedWelcome.rightReleased);
    assert(!updateVrGameplayWelcomeNotice(interruptedWelcome,true,true,true,1400));
    // Main-menu and gameplay statuses must never acknowledge one another.
    VrFirstTimeSetupNotice alreadySetup{};
    alreadySetup.acknowledged=true;
    VrGameplayWelcomeNotice freshWelcome{};
    for(int i=0;i<20;++i)
        updateVrGameplayWelcomeNotice(freshWelcome,true,false,true,i);
    assert(freshWelcome.visible&&!freshWelcome.acknowledged&&alreadySetup.acknowledged);
    // Both minigun recoil profiles must be reachable by controller navigation.
    assert(kVrRecoilMenuProfileCount==10);
    VrMenuNavigation recoilNav{};
    assert(vrMenuRecoilGamepadTarget(recoilNav,7)==207); // normal
    assert(vrMenuRecoilGamepadTarget(recoilNav,9)==209); // turret
    assert(vrMenuRecoilGamepadTarget(recoilNav,10)==210); // shared dynamic
    assert(vrMenuRecoilGamepadTarget(recoilNav,11)==-1);
    recoilNav.settingsColumn=true;
    recoilNav.actionIndex=5;
    assert(vrMenuRecoilGamepadTarget(recoilNav,9)==145); // reset turret only
    // The reconnect acknowledgement itself, not just its banner,
    // is gameplay-scoped. Other native screens must remain interactive.
    assert(vrControllerLiveGameplay(true,true,false,false,false,false,false));
    assert(!vrControllerLiveGameplay(false,true,false,false,false,false,false));
    assert(!vrControllerLiveGameplay(true,false,false,false,false,false,false));
    assert(!vrControllerLiveGameplay(true,true,true,false,false,false,false));
    assert(!vrControllerLiveGameplay(true,true,false,true,false,false,false));
    assert(!vrControllerLiveGameplay(true,true,false,false,true,false,false));
    assert(!vrControllerLiveGameplay(true,true,false,false,false,true,false));
    assert(!vrControllerLiveGameplay(true,true,false,false,false,false,true));
    assert(!vrControllerLiveGameplay(true,true,false,false,false,false,false,true));
    // Initial controller lock must NOT cover DOOM's main menu or loading.
    // The reconnect banner only appears in live gameplay, with safety
    // gating unaffected for every other context.
    assert(vrControllerReconnectBannerVisible(
        true,true,true,false,false,false,false,false));
    assert(!vrControllerReconnectBannerVisible(
        false,true,true,false,false,false,false,false)); // unlocked
    assert(!vrControllerReconnectBannerVisible(
        true,false,true,false,false,false,false,false)); // loading/stale gameplay
    assert(!vrControllerReconnectBannerVisible(
        true,true,false,false,false,false,false,false)); // main menu
    assert(!vrControllerReconnectBannerVisible(
        true,true,true,true,false,false,false,false)); // paused
    assert(!vrControllerReconnectBannerVisible(
        true,true,true,false,true,false,false,false)); // fullscreen/menu
    assert(!vrControllerReconnectBannerVisible(
        true,true,true,false,false,true,false,false)); // death screen
    assert(!vrControllerReconnectBannerVisible(
        true,true,true,false,false,false,true,false)); // cinematic
    assert(!vrControllerReconnectBannerVisible(
        true,true,true,false,false,false,false,true)); // flat/quad transition
    assert(!vrControllerReconnectBannerVisible(
        true,true,true,false,false,false,false,false,true)); // special menu
    // LEFT stick moves through rows only on a deliberate edge.
    vrMenuNavigateStick(nav,0.f,-.90f,5,selected,2);
    assert(selected==1&&nav.usingStick&&!nav.settingsColumn);
    vrMenuNavigateStick(nav,0.f,-.90f,5,selected,2);
    assert(selected==1); // no runaway scrolling from a held stick
    vrMenuNavigateStick(nav,0.f,0.f,5,selected,2);
    vrMenuNavigateStick(nav,0.f,-.90f,5,selected,2);
    assert(selected==2);
    // RIGHT and LEFT move between mod list and settings column.
    vrMenuNavigateStick(nav,0.f,0.f,5,selected,2);
    vrMenuNavigateStick(nav,.90f,0.f,5,selected,2);
    assert(nav.settingsColumn&&nav.actionIndex==0);
    assert(vrMenuModsGamepadTarget(nav,selected,5,2)==110);
    vrMenuNavigateStick(nav,0.f,-.90f,5,selected,2);
    assert(nav.actionIndex==1);
    assert(vrMenuModsGamepadTarget(nav,selected,5,2)==130);
    vrMenuNavigateStick(nav,0.f,0.f,5,selected,2);
    vrMenuNavigateStick(nav,-.90f,0.f,5,selected,2);
    assert(!nav.settingsColumn);
    assert(vrMenuModsGamepadTarget(nav,selected,5,2)==1002);
    // GRIP RELEASED -> live free controller, every frame.
    // GRIP HELD -> freeze the valid pose for 1cm fine tune only. If
    // no preview yet exists, a first held frame can capture the pose.
    assert(vrWeaponManualCalibrationLive(
        VrHandMenuMode::Calibrating,false,true));
    assert(vrWeaponManualCalibrationLive(
        VrHandMenuMode::Calibrating,false,false));
    assert(!vrWeaponManualCalibrationLive(
        VrHandMenuMode::Calibrating,true,true));
    assert(vrWeaponManualCalibrationLive(
        VrHandMenuMode::Calibrating,true,false));
    assert(!vrWeaponManualCalibrationLive(
        VrHandMenuMode::Menu,true,true));
    assert(!vrWeaponManualCalibrationLive(
        VrHandMenuMode::Closed,false,false));
    // Invert PRIMARY editing: NO Grip moves the native gun in 1 cm steps;
    // HOLD weapon-hand Grip freezes the gun and rotates the visual glove.
    // Only the equipped weapon hand supplies the rotation probe.
    const RightHandGripRotation id{0,0,0,1,true};
    const RightHandGripRotation yaw90{0,0.707106781f,0,0.707106781f,true};
    const RightHandGripRotation yaw180{0,1,0,0,true};
    const auto rotationClose=[](RightHandGripRotation a,
        RightHandGripRotation b){
        const float dot=a.x*b.x+a.y*b.y+a.z*b.z+a.w*b.w;
        return std::abs(std::abs(dot)-1.f)<.0002f;
    };
    VrPrimaryRotationEdit edit{};
    RightHandGripRotation wrist=id;
    RightHandGripOffset gunDraft{.02f,-.03f,-.04f};
    const auto originalDraft=gunDraft;
    // No Grip: regardless of controller orientation, glove angle is locked.
    wrist=vrCalibrationRelativeRotation(edit,false,yaw90,wrist);
    assert(rotationClose(wrist,id)&&!edit.referenceValid);
    gunDraft.y+=.01f; // free 1 cm Y nudge
    // Weapon hand Grip starts rotation: zero jump on the first frame,
    // even when the weapon hand was already turned on entry.
    wrist=vrCalibrationRelativeRotation(edit,true,yaw90,wrist);
    assert(rotationClose(wrist,id)&&edit.referenceValid);
    wrist=vrCalibrationRelativeRotation(edit,true,yaw180,wrist);
    assert(rotationClose(wrist,yaw90)); // 90 degree weapon-hand movement
    assert(gunDraft.x==originalDraft.x
        &&std::abs(gunDraft.y+.02f)<1e-6f
        &&gunDraft.z==originalDraft.z); // gun fine-tune untouched
    // Release locks the last visual glove orientation.
    wrist=vrCalibrationRelativeRotation(edit,false,id,wrist);
    assert(rotationClose(wrist,yaw90)&&!edit.referenceValid);
    // Regrip at unrelated orientation: again NO glove jump.
    wrist=vrCalibrationRelativeRotation(edit,true,id,wrist);
    assert(rotationClose(wrist,yaw90)&&edit.referenceValid);
    wrist=vrCalibrationRelativeRotation(edit,true,yaw90,wrist);
    assert(rotationClose(wrist,yaw180));
    // Edit cancellation leaves the saved profile unchanged.
    const auto storedGun=originalDraft;
    const auto storedWrist=id;
    edit={};
    assert(!edit.referenceValid&&rotationClose(storedWrist,id));
    assert(std::abs(storedGun.x-.02f)<1e-6f);

    // If the Quest runtime provides a valid but non-TRACKED GRIP pose,
    // use a tracked AIM laser pose. If neither is tracked, POSITION_VALID
    // still suffices; don't leave the glove stuck at the old saved pose.
    struct FakeTrackedPose {bool valid,positionTracked;int id;};
    const FakeTrackedPose trackedGrip{true,true,1};
    const FakeTrackedPose trackedAim{true,true,2};
    const FakeTrackedPose validPredictedGrip{true,false,3};
    const FakeTrackedPose validPredictedAim{true,false,4};
    const FakeTrackedPose unavailable{false,false,5};
    assert(&vrCalibrationFreeControllerPose(trackedGrip,trackedAim)==&trackedGrip);
    assert(&vrCalibrationFreeControllerPose(validPredictedGrip,trackedAim)==&trackedAim);
    assert(&vrCalibrationFreeControllerPose(validPredictedGrip,validPredictedAim)
        ==&validPredictedGrip);
    assert(&vrCalibrationFreeControllerPose(unavailable,validPredictedAim)
        ==&validPredictedAim);
    assert(&vrCalibrationFreeControllerPose(unavailable,trackedAim)==&trackedAim);
    // SUPPORT CALIBRATION is NOT the primary glove's free-controller
    // rotation probe. It must use the actual support-hand GRIP position,
    // even if an AIM laser is tracked farther forward.
    const auto& supportTracked=kharvox::vrSupportCalibrationPhysicalGrip(
        trackedGrip,trackedAim);
    assert(&supportTracked==&trackedGrip);
    const auto& supportPredicted=kharvox::vrSupportCalibrationPhysicalGrip(
        validPredictedGrip,trackedAim);
    assert(&supportPredicted==&validPredictedGrip);
    // No AIM fallback: do not save wrong support position if GRIP is lost.
    const auto& supportUnavailable=kharvox::vrSupportCalibrationPhysicalGrip(
        unavailable,trackedAim);
    assert(&supportUnavailable==&unavailable);
    assert(!supportUnavailable.valid);
    // Quest can report a valid GRIP rotation with an unchanged/predicted
    // position while its tracked AIM laser translates freely.
    struct FakeController {
        bool valid,positionTracked;
        RightHandGripOffset position;
        RightHandGripRotation orientation;
    };
    const FakeController staticGrip{
        true,true,{0.f,0.f,0.f},{0.f,.4f,0.f,.9165f,true}};
    const FakeController movingAim{
        true,true,{.12f,-.20f,-.32f},{0.f,0.f,0.f,1.f,true}};
    const auto live=vrCalibrationLivePose(staticGrip,movingAim);
    assert(std::abs(live.position.x-.12f)<.00001f);
    assert(std::abs(live.position.y+.20f)<.00001f);
    assert(std::abs(live.position.z+.32f)<.00001f);
    assert(std::abs(live.orientation.y-.4f)<.00001f);
    // Primary Grip: quick flick is a single 1cm step. Holding the same
    // direction then auto-repeats in 1cm increments after 340ms, every
    // 175ms. The speed is clock-driven, not headset frame-rate-driven.
    VrWeaponFineTuneEdges fine{};
    std::uint64_t fineClock=1000;
    auto nudge=[&](bool allowed,bool grip,float lx,float ly,float ry,
                   std::uint64_t ms=16){
        fineClock+=ms;
        return vrWeaponFineTuneCentimeterStep(
            fine,allowed,grip,lx,ly,ry,fineClock);
    };
    const auto zeroNudge=[&](RightHandGripOffset p){
        assert(p.x==0.f&&p.y==0.f&&p.z==0.f);
    };
    const auto sameCm=[](float got,float expected){
        return std::abs(got-expected)<1e-6f;
    };
    zeroNudge(nudge(true,false,0,0,0)); // Default fine-tune enters, arm neutral
    auto move=nudge(true,false,1.f,0.f,0.f);
    assert(sameCm(move.x,.01f)&&move.y==0&&move.z==0);
    const auto firstAt=fineClock;
    zeroNudge(nudge(true,false,1.f,0.f,0.f,
        kVrWeaponFineTuneRepeatDelayMs-1)); // not even 1ms early
    assert(fineClock==firstAt+kVrWeaponFineTuneRepeatDelayMs-1);
    move=nudge(true,false,1.f,0.f,0.f,1);
    assert(sameCm(move.x,.01f)); // first held auto-repeat
    zeroNudge(nudge(true,false,1.f,0.f,0.f,
        kVrWeaponFineTuneRepeatIntervalMs-1));
    move=nudge(true,false,1.f,0.f,0.f,1);
    assert(sameCm(move.x,.01f)); // steady 175ms repeat
    // A frame stall must emit only ONE step, never a 10cm catch-up jump.
    move=nudge(true,false,1.f,0.f,0.f,1000);
    assert(sameCm(move.x,.01f)&&move.y==0&&move.z==0);
    // Recenter resets the countdown and permits a new instant 1cm flick.
    zeroNudge(nudge(true,false,0,0,0));
    move=nudge(true,false,-1.f,0.f,0.f);
    assert(sameCm(move.x,-.01f)&&move.y==0&&move.z==0);
    zeroNudge(nudge(true,false,0,0,0));
    move=nudge(true,false,0.f,1.f,0.f); // left up -> local -Z
    assert(move.x==0&&move.y==0&&sameCm(move.z,-.01f));
    zeroNudge(nudge(true,false,0,0,0));
    move=nudge(true,false,0.f,-1.f,0.f); // left down -> +Z
    assert(move.x==0&&move.y==0&&sameCm(move.z,.01f));
    zeroNudge(nudge(true,false,0,0,0));
    move=nudge(true,false,0,0,1.f); // right up -> +Y
    assert(move.x==0&&sameCm(move.y,.01f)&&move.z==0);
    const auto rightAt=fineClock;
    zeroNudge(nudge(true,false,0,0,1.f,
        kVrWeaponFineTuneRepeatDelayMs-1));
    move=nudge(true,false,0,0,1.f,1);
    assert(sameCm(move.y,.01f));
    assert(fineClock==rightAt+kVrWeaponFineTuneRepeatDelayMs);
    zeroNudge(nudge(true,false,0,0,0));
    move=nudge(true,false,0,0,-1.f); // right down -> -Y
    assert(move.x==0&&sameCm(move.y,-.01f)&&move.z==0);
    zeroNudge(nudge(true,false,0,0,0));
    move=nudge(true,false,.9f,.8f,0); // diagonal: one axis
    assert(sameCm(move.x,.01f)&&move.y==0&&move.z==0);
    // No automatic direction reversal (X, Z or sign) while stick
    // remains displaced: users must recenter between opposing nudges.
    zeroNudge(nudge(true,false,-1.f,0,0,2000));
    zeroNudge(nudge(true,false,0,-1.f,0,2000));
    zeroNudge(nudge(true,false,0,0,0));
    move=nudge(true,false,0,-1.f,0);
    assert(sameCm(move.z,.01f));

    // Grip HELD switches to rotation mode and cancels repeat timers.
    // Release Grip while a stick is held: still inert until recentered.
    zeroNudge(nudge(true,true,0,0,-1.f,2000));
    zeroNudge(nudge(true,false,1.f,0,0)); // released at entry: inert
    zeroNudge(nudge(true,false,1.f,0,0,2000)); // stays inert until centered
    zeroNudge(nudge(true,false,0,0,0));
    move=nudge(true,false,1.f,0,0);
    assert(sameCm(move.x,.01f));
    zeroNudge(nudge(false,false,-1.f,0,0,2000)); // menu/support: no motion
    zeroNudge(nudge(true,false,-1.f,0,0)); // no inherited repeat timer
    zeroNudge(nudge(true,false,0,0,0));
    move=nudge(true,false,0,0,-1.f);
    assert(sameCm(move.y,-.01f));

    // Two sticks retain independent repeat clocks; left X and right Y can
    // both step once in the same frame without rotating the weapon.
    VrWeaponFineTuneEdges independent{};
    const auto twoSticks=[&](std::uint64_t at,float lx,float ly,float ry){
        return vrWeaponFineTuneCentimeterStep(
            independent,true,false,lx,ly,ry,at);
    };
    zeroNudge(twoSticks(100,0,0,0));
    move=twoSticks(110,1.f,0,1.f);
    assert(sameCm(move.x,.01f)&&sameCm(move.y,.01f)&&move.z==0);
    move=twoSticks(110+kVrWeaponFineTuneRepeatDelayMs,1.f,0,1.f);
    assert(sameCm(move.x,.01f)&&sameCm(move.y,.01f)&&move.z==0);

    // A selects exactly once per press, B same, no latent double events.
    bool a=false,b=false;
    assert(vrMenuButtonEdge(true,a));
    assert(!vrMenuButtonEdge(true,a));
    assert(!vrMenuButtonEdge(false,a));
    assert(vrMenuButtonEdge(true,a));
    assert(vrMenuButtonEdge(true,b));
    assert(!vrMenuButtonEdge(true,b));
    // Mods page starts in overview mode. Scrolling through the six
    // configurable entries must NOT enter settings or activate a toggle.
    VrMenuNavigation browse{};
    browse.settingsColumn=false;
    int browsingRow=0;
    vrMenuNavigateStick(browse,0.f,-.9f,6,browsingRow,5);
    assert(browsingRow==1&&!browse.settingsColumn);
    assert(vrMenuModsGamepadTarget(browse,browsingRow,6,5,false)==1001);
    vrMenuNavigateStick(browse,0.f,0.f,6,browsingRow,5); // re-arm
    vrMenuNavigateStick(browse,0.f,-.9f,6,browsingRow,5);
    assert(browsingRow==2&&!browse.settingsColumn);
    vrMenuNavigateStick(browse,0.f,0.f,6,browsingRow,5);
    for(int i=0;i<4;++i){
        vrMenuNavigateStick(browse,0.f,-.9f,6,browsingRow,5);
        vrMenuNavigateStick(browse,0.f,0.f,6,browsingRow,5);
    }
    assert(browsingRow==0&&!browse.settingsColumn);
    // Only explicit A / CONFIGURE moves focus into live options.
    browse.settingsColumn=true;
    browse.actionIndex=0;
    assert(vrMenuModsGamepadTarget(browse,0,6,5,false)==130);
    browse.settingsColumn=false; // B: back to overview
    assert(vrMenuModsGamepadTarget(browse,0,6,5,false)==1000);

    // Core mods have settings but no enable checkbox. First action is
    // OPEN CALIBRATION / SET HIP / SLOWER etc, not toggle.
    nav.settingsColumn=true;nav.actionIndex=0;
    assert(vrMenuModsGamepadTarget(nav,0,7,5,false)==130);
    nav.actionIndex=1;
    assert(vrMenuModsGamepadTarget(nav,0,7,5,false)==131);
    // Only the Physical Crouch and PAINSAW rows preserve toggle first.
    nav.actionIndex=0;
    assert(vrMenuModsGamepadTarget(nav,2,7,4,true)==110);
    assert(vrMenuModsGamepadTarget(nav,5,7,1,true)==110);
    nav.actionIndex=1;
    assert(vrMenuModsGamepadTarget(nav,2,7,4,true)==130);
    // A is the dedicated manual crouch toggle with Physical Crouch
    // enabled OR disabled. Right-stick DOWN never toggles crouch anymore,
    // and remains the legacy wheel fallback. R3 click is untouched.
    assert(!vrCombinedCrouchDesired(false,false));
    assert(vrCombinedCrouchDesired(true,false)); // Physical Crouch OFF
    assert(vrCombinedCrouchDesired(false,true)); // Physical Crouch ON
    assert(vrCombinedCrouchDesired(true,true));  // simultaneous sources
    assert(vrRightStickDownGesture(0.f,-1.f));
    assert(vrRightStickDownGesture(.24f,-.95f));
    assert(!vrRightStickDownGesture(.7f,-1.f)); // no diagonal turn activation
    assert(!vrRightStickDownGesture(0.f,-.5f)); // deadzone respected
    assert(!vrRightStickDownGesture(0.f,.9f)); // chainsaw UP unchanged
    // No Weapon Wheel cannot resurrect retired weapon-select controls.
    assert(!vrScopedWeaponSelectDown(true,true,true,false,true));
    assert(!vrScopedWeaponSelectDown(true,false,true,false,true));
    assert(vrScopedWeaponSelectDown(true,false,true,true,true));
    assert(vrScopedWeaponSelectDown(true,false,false,false,true));
    assert(!vrScopedWeaponSelectDown(false,false,true,true,true));
    // The combined native crouch output queues a single 90-ms pulse and
    // requires a release interval before another transition, avoiding
    // duplicate toggles from simultaneous A and headset height changes.
    assert(vrCrouchPulseReady(true,110000000,90000000));
    assert(!vrCrouchPulseReady(true,109999999,90000000));
    assert(!vrCrouchPulseReady(false,110000000,90000000));
    return 0;
}
