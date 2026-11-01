#ifndef GAME_GIMMICKNATIVES_H
#define GAME_GIMMICKNATIVES_H

#include <dolphin/types.h>
#include "game/KeroVM.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"

struct EmitterTemplate;

void OpGetStrokePlayGrade(KeroFiber *dest, s32 *stack);
void OpGetStrokePlayThrowKind(KeroFiber *dest, s32 *stack);
void OpSetStrokePlayThrowKind(KeroFiber *unused, s32 *stack);
void OpGetStrokePlaySelected(KeroFiber *dest, s32 *stack);
void OpStartChampionOrStrokePlayPreset(KeroFiber *record, s32 *stack);
void OpStartNewGameSetup(KeroFiber *dest, s32 *stack);
void OpStartNewGameSetupWithSeed(KeroFiber *dest, s32 *stack);
void OpInitDirtClod(KeroFiber *dest, s32 *stack);
void OpCheckMusicEnabled(KeroFiber *dest, s32 *stack);

void RequestBottleCapTransition(KeroFiber *record, s32 *stack);

void OpStartFollowLimitTimer(KeroFiber *dest, s32 *stack);
void OpApplyActorInitValue35(KeroFiber *unused, s32 *stack);
void OpSetFollowAnimationWaiting(KeroFiber *unused, s32 *stack);
void OpSpawnPositionedEmitter(KeroFiber *dest, s32 *stack);

void RequestVsSetupTransition(KeroFiber *record, s32 *stack);

void OpRequestScorecardTransition(KeroFiber *record, s32 *stack);

void RequestScorecardTransition(KeroFiber *record, s32 *stack);

/* Event ops on SaveSlotData.frogGrowth. */
void OpGrowFrogs(KeroFiber *record, s32 *stack);

void OpSetFrogGrowth3(KeroFiber *record, s32 *stack);
void OpSetFrogGrowth1(KeroFiber *record, s32 *stack);

void OpGivePlayerItem(KeroFiber *record, s32 *stack);
void OpAddItemToInventory(KeroFiber *record, s32 *stack);
void OpGetLastUsedItem(KeroFiber *dest, s32 *stack);

void OpSetPlayerPendingItem(KeroFiber *owner, s32 *stack);

void OpPreloadMusicTrack(KeroFiber *unused, s32 *stack);
void OpSetMusicStreamVolumeRamp(KeroFiber *dest, s32 *stack);

void OpStopMusicStream(KeroFiber *record, s32 *stack);

void OpPlayStreamTrack(KeroFiber *record, s32 *stack);

void RequestGashaponTransition(KeroFiber *record, s32 *stack);

void OpGetTimingPressError(KeroFiber *dest, s32 *stack);
void OpStopTimingCountdown(KeroFiber *unused, s32 *stack);
void OpSetTimingCountdownStep(KeroFiber *dest, s32 *stack);
void OpStartTimingCountdown(KeroFiber *unused, s32 *stack);
void OpApplyCustomizationEntry(KeroFiber *dest, s32 *stack);

void RequestSoundTestTransition(KeroFiber *record, s32 *stack);

void OpCompleteStickWiggle(KeroFiber *unused, s32 *stack);
void OpSetStickWiggleStage(KeroFiber *dest, s32 *stack);
void OpGetStickWiggleStage(KeroFiber *dest, s32 *stack);
void OpStopStickWiggle(KeroFiber *unused, s32 *stack);
void OpGetStickWiggleAmount(KeroFiber *dest, s32 *stack);
void OpStartStickWiggle(KeroFiber *dest, s32 *stack);

void RequestShopTransition(KeroFiber *record, s32 *stack);

void RequestPicwickTransition(KeroFiber *record, s32 *stack);

void OpSetScenePositionFromRotatedOffset(KeroFiber *record, s32 *stack);
void OpSpawnActorExtended1(KeroFiber *record, s32 *stack);
void OpSoundParams4(KeroFiber *dest, s32 *stack);
void OpSpawnActorWithColor1(KeroFiber *dest, s32 *stack);
void OpSoundParams3(KeroFiber *dest, s32 *stack);
void OpSpawnPositionedSfxActor(KeroFiber *record, s32 *stack);
void OpSpawnPositionedSfxEmitterActor(KeroFiber *dest, s32 *stack);
void OpSpawnSfxActor(KeroFiber *record, s32 *stack);
void OpSpawnSfxEmitterActor(KeroFiber *dest, s32 *stack);
void OpPlaySfxAtActorOffsetA(KeroFiber *record, s32 *stack);
void OpPlaySfxAtActorOffsetB(KeroFiber *record, s32 *stack);
void OpPlaySfxAtActorA(KeroFiber *record, s32 *stack);
void OpPlaySfxAtActorB(KeroFiber *record, s32 *stack);
void OpSetSfxChorus(KeroFiber *dest, s32 *stack);
void OpSetSfxReverb(KeroFiber *dest, s32 *stack);
void OpSetSfxModulation(KeroFiber *dest, s32 *stack);
void OpSetSfxPitchBend(KeroFiber *dest, s32 *stack);
void OpSetSfxSurroundPanning(KeroFiber *dest, s32 *stack);
void OpSetSfxPanning(KeroFiber *dest, s32 *stack);
void OpSetSfxVolume(KeroFiber *dest, s32 *stack);
void OpSwappedToInvokeSoundFnWithCriticalSection(KeroFiber *dest, s32 *stack);
void OpPlaySfxPanned(KeroFiber *dest, s32 *stack);
void OpStartSfx(KeroFiber *dest, s32 *stack);
void OpPlayUISound(KeroFiber *unused, s32 *stack);
void OpKeyOffSfxVoice(KeroFiber *unused, s32 *stack);
void OpRemoveSoundListener(KeroFiber *record, s32 *stack);
void OpAttachMatrixSpinAnimation(KeroFiber *dest, s32 *stack);
void OpHitSnake(KeroFiber *dest, s32 *stack);
void OpSetFrogTeleporterTextures(KeroFiber *dest, s32 *stack);
void OpSetFrogTeleporterLaunchSpread(KeroFiber *dest, s32 *stack);
void OpHitFrogTeleporter(KeroFiber *dest, s32 *stack);
void OpSetFrogTeleporterOrbitRadius(KeroFiber *record, s32 *stack);
void OpSetFrogTeleporterLaunch(KeroFiber *dest, s32 *stack);
void OpResumeFrogTeleporter(KeroFiber *unused, s32 *stack);
void OpPauseFrogTeleporter(KeroFiber *unused, s32 *stack);
void OpInitFrogTeleporter(KeroFiber *dest, s32 *stack);
void OpReleaseActorTree(KeroFiber *dest, s32 *stack);
void OpSetNumberPopupMode(KeroFiber *dest, s32 *stack);
void OpSpawnNumberPopup(KeroFiber *dest, s32 *stack);
void OpSpawnShapeEffect(KeroFiber *dest, s32 *stack);
void OpSetSnakeLaunch(KeroFiber *dest, s32 *stack);
void OpResumeSnake(KeroFiber *unused, s32 *stack);
void OpPauseSnake(KeroFiber *unused, s32 *stack);
void OpInitSnake(KeroFiber *dest, s32 *stack);

void OpEmpty374(KeroFiber *record, s32 *stack);
void OpEmpty373(KeroFiber *record, s32 *stack);
void OpEmpty368(KeroFiber *record, s32 *stack);

void OpResumeMammothEvent(KeroFiber *unused, s32 *stack);
void OpPauseMammothEvent(KeroFiber *unused, s32 *stack);
void OpSpawnActorCopy(KeroFiber *dest, s32 *stack);
void OpSpawnCloudLightning(KeroFiber *dest, s32 *stack);
void OpSpawnScaledActorCopy(KeroFiber *dest, s32 *stack);
void OpResumeCloud(KeroFiber *unused, s32 *stack);
void OpPauseCloud(KeroFiber *unused, s32 *stack);
void OpInitCloud(KeroFiber *dest, s32 *stack);
void OpSetSmushySpread(KeroFiber *dest, s32 *stack);
void OpSetProjectileVelocity(KeroFiber *dest, s32 *stack);
void OpSpawnSmushyEmitter(KeroFiber *dest, s32 *stack);
void OpResumeSmushy(KeroFiber *unused, s32 *stack);
void OpPauseSmushy(KeroFiber *unused, s32 *stack);
void OpInitSmushy(KeroFiber *dest, s32 *stack);

void OpCopyActorShapeIndex(KeroFiber *unused, s32 *stack);

void OpSpawnMeshParticleBurstActor(KeroFiber *dest, s32 *stack);
void OpSetParticleRotateHook(KeroFiber *dest, s32 *stack);
void OpSetBlizzardMonsterLaunchSpread(KeroFiber *dest, s32 *stack);

void OpAddBlizzardMonsterLaunch(KeroFiber *unused, s32 *stack);

void OpResumeBlizzardMonster(KeroFiber *unused, s32 *stack);
void OpPauseBlizzardMonster(KeroFiber *unused, s32 *stack);
void OpInitBlizzardMonster(KeroFiber *dest, s32 *stack);
void OpSetSlimyBounceSpeed(KeroFiber *record, s32 *stack);

void OpSetSlimyLaunchParams(KeroFiber *unused, s32 *stack);

void OpIsSlimyInSecondPose(KeroFiber *dest, s32 *stack);
void OpAnimateSlimyToSecondPose(KeroFiber *unused, s32 *stack);
void OpAnimateSlimyToFirstPose(KeroFiber *unused, s32 *stack);
void OpResumeSlimy(KeroFiber *unused, s32 *stack);
void OpPauseSlimy(KeroFiber *unused, s32 *stack);
void OpInitSlimy(KeroFiber *dest, s32 *stack);
void OpCountActorChainLength(KeroFiber *dest, s32 *stack);
void OpSetTinyTeeLaunchSpread(KeroFiber *dest, s32 *stack);

void OpAimTinyTeeLaunch(KeroFiber *unused, s32 *stack);

void OpResumeTinyTee(KeroFiber *unused, s32 *stack);
void OpPauseTinyTee(KeroFiber *unused, s32 *stack);
void OpInitTinyTee(KeroFiber *record, s32 *stack);
void OpSetTaskKind(KeroFiber *dest, s32 *stack);
void OpReleasePoolNodeFromScene(KeroFiber *unused, s32 *stack);
void OpAllocAnimationFrames(KeroFiber *dest, s32 *stack);
void OpSetAnimationFramesRepeats(KeroFiber *dest, s32 *stack);
void OpAppendAnimationFrame(KeroFiber *record, s32 *stack);
void OpReleaseActorPoolNode(KeroFiber *unused, s32 *stack);
void OpAllocChildActorWithShapeRecordBuffer(KeroFiber *dest, s32 *stack);
void SetResultToCurrentLanguage(KeroFiber *dest, s32 *stack);
void OpSettleYOnGround(KeroFiber *dest, s32 *stack);
void OpSetScriptCamera(KeroFiber *dest, s32 *stack);
void OpInitEventBonusBubble(KeroFiber *record, s32 *stack);
void OpSetSquareTargetBubble(KeroFiber *dest, s32 *stack);
void OpIsInLocalBox(KeroFiber *record, s32 *stack);
void OpIsInLocalRadius(KeroFiber *record, s32 *stack);
void OpInitSquareTarget(KeroFiber *dest, s32 *stack);
void OpStartWaterSplash(KeroFiber *record, s32 *stack);
void OpAppendWaterSplashFrame(KeroFiber *dest, s32 *stack);
void OpInitWaterSplash(KeroFiber *dest, s32 *stack);
void OpRestoreSceneLightColor(KeroFiber *dest, s32 *stack);
void OpStartSceneLightFade(KeroFiber *record, s32 *stack);
void OpProjectActorDecal(KeroFiber *dest, s32 *stack);
void OpAllocTaskWithRateBlockAndSpawnTemplate(KeroFiber *record, s32 *stack);
void OpSetTaskCone(KeroFiber *dest, s32 *stack);
void OpSpawnAnimatedQuadParticleTask(KeroFiber *record, s32 *stack);
void OpSetTaskDrawFlags(KeroFiber *dest, s32 *stack);
void OpSpawnQuadParticleTask(KeroFiber *record, s32 *stack);
void OpAllocTaskAndApplySpawnTemplate(KeroFiber *record, s32 *stack);
void OpPlaceActorAtOffset(KeroFiber *record, s32 *stack);
void OpAppendElevatorWaypoint(KeroFiber *record, s32 *stack);
void OpInitElevator(KeroFiber *dest, s32 *stack);
void OpGetSceneViewEyeComponent(KeroFiber *record, s32 *stack);
void OpSetLaunchPadRange(KeroFiber *record, s32 *stack);
void OpAddLaunchPadBubble(KeroFiber *dest, s32 *stack);
void OpInitLaunchPad(KeroFiber *record, s32 *stack);
void OpStartCloseOrbitCamera(KeroFiber *dest, s32 *stack);
void OpGetLevelEffectActor(KeroFiber *dest, s32 *stack);
void OpHandOverSceneView(KeroFiber *dest, s32 *stack);
void OpStartSceneView(KeroFiber *dest, s32 *stack);
void OpGetSnakeTarget(KeroFiber *dest, s32 *stack);
void OpSetSceneViewLookAt(KeroFiber *record, s32 *stack);
void OpGetActorVecBXAsInt(KeroFiber *dest, s32 *stack);
void OpStartSceneViewDuel(KeroFiber *record, s32 *stack);
void OpStartCameraBlendBetweenEyes(KeroFiber *record, s32 *stack);
void OpApplyAxisAngleRotationToTaskSlots(KeroFiber *record, s32 *stack);
void OpInstallParticleSizeEase(KeroFiber *dest, s32 *stack);
void OpSetTaskParticleSpin(KeroFiber *record, s32 *stack);
void OpTryPickUpItem(KeroFiber *dest, s32 *stack);
void OpInitSwitch(KeroFiber *dest, s32 *stack);
void OpResetSwitchList(KeroFiber *record, s32 *stack);
void OpClearBubblePosts(KeroFiber *record, s32 *stack);
void OpInitBubblePost(KeroFiber *unused, s32 *stack);
void OpGetActivePlayer(KeroFiber *dest, s32 *stack);
void OpSetViewDuelOrbit(KeroFiber *unused, s32 *stack);
void OpStartSceneViewShake(KeroFiber *record, s32 *stack);
void OpStartCraneArm(KeroFiber *unused, s32 *stack);
void OpResetCraneArm(KeroFiber *unused, s32 *stack);
void OpInitCraneArm(KeroFiber *unused, s32 *stack);
void OpGetMysterySpaceRadius(KeroFiber *dest, s32 *stack);
void OpSetActorPosFromExtraData(KeroFiber *dest, s32 *stack);
void OpSetMysterySpaceBobMode(KeroFiber *dest, s32 *stack);
void OpGetMysterySpaceKind(KeroFiber *dest, s32 *stack);
void OpSetMysterySpacePrize(KeroFiber *dest, s32 *stack);
void OpInitMysterySpace(KeroFiber *dest, s32 *stack);
void OpSpawnGimmickModels(KeroFiber *record, s32 *stack);
void OpRollWeightedTable(KeroFiber *dest, s32 *stack);
void OpEmpty348(KeroFiber *record, s32 *stack);
void OpAddWeightedRollOutcome(KeroFiber *dest, s32 *stack);
void OpClearWeightedRollTables(KeroFiber *record, s32 *stack);
void OpLinkAlphaFollower(KeroFiber *dest, s32 *stack);
void OpInitExplosion(KeroFiber *record, s32 *stack);
void OpClassifySlotHeight(KeroFiber *dest, s32 *stack);
void OpGetMeteorCraterMeteor(KeroFiber *dest, s32 *stack);
void OpSetMeteorCraterLaunch(KeroFiber *dest, s32 *stack);
void OpInitMeteorCrater(KeroFiber *record, s32 *stack);
void OpAppendPairedTimedEvent1(KeroFiber *record, s32 *stack);
void OpAddBlackHoleIdleFramePair(KeroFiber *record, s32 *stack);
void OpResetTimedEventLog(KeroFiber *record, s32 *stack);
void OpSetBlackHoleLaunchSpeed(KeroFiber *record, s32 *stack);
void OpInitBlackHolePair(KeroFiber *record, s32 *stack);
void OpReleaseUfoPlayer(KeroFiber *owner, s32 *stack);
void OpSetUfoFrontEffect(KeroFiber *dest, s32 *stack);
void OpSetUfoLaunch(KeroFiber *dest, s32 *stack);
void OpInitUfo(KeroFiber *record, s32 *stack);
void OpSetTargetTable(KeroFiber *dest, s32 *stack);
void OpSetCurrentBonusBubblePoints(KeroFiber *record, s32 *stack);
void OpSetCurrentBonusBubble(KeroFiber *record, s32 *stack);
void OpResetTargetZoneSets(KeroFiber *record, s32 *stack);
void OpAddTargetBox(KeroFiber *dest, s32 *stack);
void OpAddTargetRingRadius(KeroFiber *record, s32 *stack);
void OpInitTarget(KeroFiber *dest, s32 *stack);
void OpSetCornerShotBase(KeroFiber *dest, s32 *stack);
void OpSetCornerShotCorner(KeroFiber *dest, s32 *stack);
void OpSetCornerShotSpread(KeroFiber *dest, s32 *stack);
void OpSetCornerShotField4(KeroFiber *dest, s32 *stack);
void OpSetBonusBubblePoints(KeroFiber *dest, s32 *stack);
void OpSetBonusBubbleOneShot(KeroFiber *dest, s32 *stack);
void OpResetBonusBubble(KeroFiber *owner, s32 *stack);
void OpResetBonusBubbleMode(KeroFiber *owner, s32 *stack);
void OpAddFrozoBonusBubble(KeroFiber *dest, s32 *stack);
void OpSpawnFrozo(KeroFiber *record, s32 *stack);
void OpSetBubbleTowerParams(KeroFiber *record, s32 *stack);
void OpInitBubbleTower(KeroFiber *record, s32 *stack);
void OpAppendTimedEventLogEntry(KeroFiber *dest, s32 *stack);
void OpSetBubbleGhostPointTier(KeroFiber *dest, s32 *stack);
void OpTriggerBubbleGhostEffect(KeroFiber *owner, s32 *stack);
void OpSetBubbleGhostLaunch(KeroFiber *record, s32 *stack);
void OpSetBubbleGhostTimes(KeroFiber *dest, s32 *stack);
void OpInitBubbleGhost(KeroFiber *record, s32 *stack);
void OpAppendTimedEventLog3(KeroFiber *dest, s32 *stack);
void OpAppendTimedEventLog2(KeroFiber *dest, s32 *stack);
void OpAppendTimedEventLog1(KeroFiber *dest, s32 *stack);
void OpAppendTimedEventLog0(KeroFiber *dest, s32 *stack);
void OpResetTimedEventLogSet(KeroFiber *record, s32 *stack);
void OpSetClodField25(KeroFiber *dest, s32 *stack);
void OpSetClodLinkedActor(KeroFiber *dest, s32 *stack);
void OpInitClod(KeroFiber *dest, s32 *stack);
void OpAppendTimedEventPhaseLogEntry(KeroFiber *dest, s32 *stack);
void OpSetChompLaunch(KeroFiber *dest, s32 *stack);
void OpInitChomp(KeroFiber *record, s32 *stack);
void OpAppendTimedEventPhase2(KeroFiber *dest, s32 *stack);
void OpAppendTimedEventPhase1(KeroFiber *dest, s32 *stack);
void OpAppendTimedEventPhase0(KeroFiber *dest, s32 *stack);
void OpAppendTimedEventPhase3(KeroFiber *dest, s32 *stack);
void OpResetTimedEventPhaseLogs(KeroFiber *record, s32 *stack);
void OpInitBomb(KeroFiber *record, s32 *stack);
void OpStartElectricBall(KeroFiber *dest, s32 *stack);
void OpInitElectricBall(KeroFiber *dest, s32 *stack);
void OpEmpty471(KeroFiber *record, s32 *stack);
void OpSpawnTaskWithResolvedOffset(KeroFiber *dest, s32 *stack);
void InitTaskFromSpawnTemplate(void *task, struct EmitterTemplate *tmpl);
void OpFindNthChildOfType(KeroFiber *dest, s32 *stack);

/* The `n`th (from 0) child of `parent` whose type is `type`, or NULL. */
Actor *FindNthChildOfType(Actor *parent, s32 type, s32 wantedIndex);

void OpInitSpiderweb(KeroFiber *record, s32 *stack);
void OpInitSpinSwitchConfig(KeroFiber *record, s32 *stack);
void OpInitSpinSwitch(KeroFiber *record, s32 *stack);
void OpInitSpinSwitch2(KeroFiber *record, s32 *stack);
void OpAddSalamanderBonusBubble(KeroFiber *dest, s32 *stack);
void OpSlotGroundPosition(KeroFiber *dest, s32 *stack);
void OpSpawnSalamanderController(KeroFiber *dest, s32 *stack);
void OpAddFlyingWhaleCollider(KeroFiber *dest, s32 *stack);
void OpSetFlyingWhaleRing(KeroFiber *dest, s32 *stack);
void OpAppendSecondTimedPoint(KeroFiber *record, s32 *stack);
void OpAppendTimedPoint(KeroFiber *record, s32 *stack);
void OpInitFlyingWhale(KeroFiber *record, s32 *stack);
void OpAddDinoBirdBonusBubble(KeroFiber *dest, s32 *stack);
void OpAddDinoBirdLastSegmentChoice(KeroFiber *dest, s32 *stack);
void OpAppendDinoBirdSecondPathPoint(KeroFiber *record, s32 *stack);
void OpAppendDinoBirdPathPoint(KeroFiber *record, s32 *stack);
void OpInitDinoBird(KeroFiber *record, s32 *stack);
void OpAppendMotionTrailHistoryEntries(KeroFiber *record, s32 *stack);
void OpAppendMotionTrailActor(KeroFiber *dest, s32 *stack);
void OpSetTrailBufferPairKindsAndMode(KeroFiber *record, s32 *stack);
void OpAppendTrailBufferEntry(KeroFiber *record, s32 *stack);
void OpResetTrailBufferAndComputeScale(KeroFiber *record, s32 *stack);
void OpInitFrogLauncher(KeroFiber *record, s32 *stack);
void OpInitLilyPad(KeroFiber *dest, s32 *stack);
void OpIsSpiderwebPicked(KeroFiber *dest, s32 *stack);

void OpPlaceActorsAtRandomCandidates(KeroFiber *owner, s32 *stack);
void OpPushCandidateActor(KeroFiber *owner, s32 *stack);

void OpLoadPickedActors(KeroFiber *dest, s32 *stack);
void OpInitTrampoline(KeroFiber *record, s32 *stack);
void OpGetFlyKind(KeroFiber *dest, s32 *stack);
void OpInitFly(KeroFiber *record, s32 *stack);
void OpSetYawSpinRate(KeroFiber *record, s32 *stack);

#endif
