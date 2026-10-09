#ifndef GAME_GIMMICKNATIVES_H
#define GAME_GIMMICKNATIVES_H

#include <dolphin/types.h>
#include "game/KeroVM.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"

void OpGetStrokePlayGrade(KeroFiber *dest, void *stackRaw);
void OpGetStrokePlayThrowKind(KeroFiber *dest, void *stack);
void OpSetStrokePlayThrowKind(KeroFiber *unused, void *ctx);
void OpUnlockByte0x156(KeroFiber *dest, void *stack);
void OpStartChampionOrStrokePlayPreset(KeroFiber *record, void *stack);
void OpStartNewGameSetup(KeroFiber *dest, void *stack);
void OpStartNewGameSetupWithSeed(KeroFiber *dest, void *stack);
void OpInitDirtClod(KeroFiber *dest, void *stackRaw);
void OpCheckMusicEnabled(KeroFiber *dest, void *stack);

void RequestBottleCapTransition(KeroFiber *record, void *stack);

void OpInitActorSubStateType3(KeroFiber *dest, void *stackRaw);
void OpApplyActorInitValue35(KeroFiber *unused, void *ctx);
void OpSetActorExtraDataByteFlag0x10(KeroFiber *unused, void *ctx);
void OpSpawnPositionedEmitter(KeroFiber *dest, void *stackRaw);

void RequestVsSetupTransition(KeroFiber *record, void *stack);

void OpRequestScorecardTransition(KeroFiber *record, void *stack);

void RequestScorecardTransition(KeroFiber *record, void *stack);

/* Event ops on SaveSlotData.frogGrowth. */
void OpGrowFrogs(KeroFiber *record, void *stack);

void OpSetFrogGrowth3(KeroFiber *record, void *stack);
void OpSetFrogGrowth1(KeroFiber *record, void *stack);

void OpGivePlayerItem(KeroFiber *record, void *stack);
void OpAddItemToInventory(KeroFiber *record, void *stack);
void OpGetLastThrownItem(KeroFiber *dest, void *stackRaw);

void OpSetPlayerPendingItem(KeroFiber *owner, void *stack);

void OpPreloadMusicTrack(KeroFiber *unused, void *ctx);
void OpSetMusicStreamVolumeRamp(KeroFiber *dest, void *stackRaw);

void AlsoForwardToSetDebugFlagByte0x4(KeroFiber *record, void *stack);

void OpPlayStreamTrack(KeroFiber *record, void *stack);

void RequestGashaponTransition(KeroFiber *record, void *stack);

void OpGetTimingPressError(KeroFiber *dest, void *stackRaw);
void OpStopTimingCountdown(KeroFiber *unused, void *ctx);
void OpSetTimingCountdownStep(KeroFiber *dest, void *stackRaw);
void OpStartTimingCountdown(KeroFiber *unused, void *ctx);
void OpApplyCustomizationEntry(KeroFiber *dest, void *stackRaw);

void RequestSoundTestTransition(KeroFiber *record, void *stack);

void OpResetConfigThreshold(KeroFiber *unused, void *ctx);
void OpSetConfigStateWord(KeroFiber *dest, void *stackRaw);
void OpGetConfigStateWord(KeroFiber *dest, void *stackRaw);
void OpResetConfigStateByte(KeroFiber *unused, void *ctx);
void OpGetConfigStateWord0x4(KeroFiber *dest, void *stackRaw);
void OpResetConfigState(KeroFiber *dest, void *stackRaw);

void RequestShopTransition(KeroFiber *record, void *stack);

void RequestPicwickTransition(KeroFiber *record, void *stack);

void OpSetScenePositionFromRotatedOffset(KeroFiber *record, void *stack);
void OpSpawnActorExtended1(KeroFiber *record, void *stack);
void OpSoundParams4(KeroFiber *dest, void *stackRaw);
void OpSpawnActorWithColor1(KeroFiber *dest, void *stackRaw);
void OpSoundParams3(KeroFiber *dest, void *stackRaw);
void OpSpawnPositionedSfxActor(KeroFiber *record, void *stack);
void OpSpawnPositionedSfxEmitterActor(KeroFiber *dest, void *stackRaw);
void OpSpawnSfxActor(KeroFiber *record, void *stack);
void OpSpawnSfxEmitterActor(KeroFiber *dest, void *stackRaw);
void OpPlaySfxAtActorOffsetA(KeroFiber *record, void *stack);
void OpPlaySfxAtActorOffsetB(KeroFiber *record, void *stack);
void OpPlaySfxAtActorA(KeroFiber *record, void *stack);
void OpPlaySfxAtActorB(KeroFiber *record, void *stack);
void OpSetSfxChorus(KeroFiber *dest, void *stackRaw);
void OpSetSfxReverb(KeroFiber *dest, void *stackRaw);
void OpSetSfxModulation(KeroFiber *dest, void *stackRaw);
void OpSetSfxPitchBend(KeroFiber *dest, void *stackRaw);
void OpSetSfxSurroundPanning(KeroFiber *dest, void *stackRaw);
void OpSetSfxPanning(KeroFiber *dest, void *stackRaw);
void OpSetSfxVolume(KeroFiber *dest, void *stackRaw);
void OpSwappedToInvokeSoundFnWithCriticalSection(KeroFiber *dest, void *stackRaw);
void OpPlaySfxPanned(KeroFiber *dest, void *stackRaw);
void OpStartSfx(KeroFiber *dest, void *stackRaw);
void OpPlayUISound(KeroFiber *unused, void *ctx);
void OpKeyOffSfxVoice(KeroFiber *unused, void *ctx);
void OpRemoveSoundListener(KeroFiber *record, void *stack);
void OpAttachType8ControllerActor(KeroFiber *dest, void *stackRaw);
void OpHitSnake(KeroFiber *dest, void *stackRaw);
void OpSetFrogTeleporterTextures(KeroFiber *dest, void *stackRaw);
void OpSetFrogTeleporterLaunchSpread(KeroFiber *dest, void *stackRaw);
void OpHitFrogTeleporter(KeroFiber *dest, void *stackRaw);
void OpSetFrogTeleporterOrbitRadius(KeroFiber *record, void *stack);
void OpSetFrogTeleporterLaunch(KeroFiber *dest, void *stackRaw);
void OpDecrementActorCounterByte0x1E_2(KeroFiber *unused, void *ctx);
void OpIncrementActorCounterByte0x1E_2(KeroFiber *unused, void *ctx);
void OpInitFrogTeleporter(KeroFiber *dest, void *stackRaw);
void OpReleaseActorTree(KeroFiber *dest, void *stackRaw);
void OpSetNumberPopupMode(KeroFiber *dest, void *stackRaw);
void OpSpawnNumberPopup(KeroFiber *dest, void *stackRaw);
void OpSpawnActorCode0F(KeroFiber *dest, void *stackRaw);
void OpSetSnakeLaunch(KeroFiber *dest, void *stackRaw);
void OpDecrementActorCounterByte0x1D_3(KeroFiber *unused, void *ctx);
void OpIncrementActorCounterByte0x1D_3(KeroFiber *unused, void *ctx);
void OpInitSnake(KeroFiber *dest, void *stackRaw);

void OpEmpty374(KeroFiber *record, void *stack);
void OpEmpty373(KeroFiber *record, void *stack);
void OpEmpty368(KeroFiber *record, void *stack);

void OpDecrementActorCounterByte0x1D_4(KeroFiber *unused, void *ctx);
void OpIncrementActorCounterByte0x1D_4(KeroFiber *unused, void *ctx);
void OpSpawnActorCopy(KeroFiber *dest, void *stackRaw);
void OpSpawnActorCode0FWithTextures(KeroFiber *dest, void *stackRaw);
void OpSpawnScaledActorCopy(KeroFiber *dest, void *stackRaw);
void OpDecrementActorCounterByte0x1E_1(KeroFiber *unused, void *ctx);
void OpIncrementActorCounterByte0x1E_1(KeroFiber *unused, void *ctx);
void OpInitCloud(KeroFiber *dest, void *stackRaw);
void OpSetActorSubStateAnglesAt0x44(KeroFiber *dest, void *stackRaw);
void OpSetProjectileVelocity(KeroFiber *dest, void *stackRaw);
void OpSpawnSmushyEmitter(KeroFiber *dest, void *stackRaw);
void OpDecrementActorCounterByte0x1D_2(KeroFiber *unused, void *ctx);
void OpIncrementActorCounterByte0x1D_2(KeroFiber *unused, void *ctx);
void OpInitSmushy(KeroFiber *dest, void *stackRaw);

void OpCopyActorSubStateField0x14(KeroFiber *unused, void *endRaw);

void OpSpawnMeshParticleBurstActor(KeroFiber *dest, void *stackRaw);
void OpSetParticleRotateHook(KeroFiber *dest, void *stackRaw);
void OpSetActorSubStateAnglesAt0x80(KeroFiber *dest, void *stackRaw);

void OpAddBlizzardMonsterLaunch(KeroFiber *unused, void *endRaw);

void OpDecrementActorCounterByte0x1D_5(KeroFiber *unused, void *ctx);
void OpIncrementActorCounterByte0x1D_5(KeroFiber *unused, void *ctx);
void OpInitBlizzardMonster(KeroFiber *dest, void *stackRaw);
void OpSetSlimyBounceSpeed(KeroFiber *record, void *stack);

void OpSetSlimyLaunchParams(KeroFiber *unused, void *ctx);

void OpIsSlimyInSecondPose(KeroFiber *dest, void *stackRaw);
void OpAnimateSlimyToSecondPose(KeroFiber *unused, void *ctx);
void OpAnimateSlimyToFirstPose(KeroFiber *unused, void *ctx);
void OpDecrementActorCounterByte0x1D_1(KeroFiber *unused, void *ctx);
void OpIncrementActorCounterByte0x1D_1(KeroFiber *unused, void *ctx);
void OpInitSlimy(KeroFiber *dest, void *stackRaw);
void OpCountActorChainLength(KeroFiber *dest, void *stackRaw);
void OpSetTinyTeeLaunchSpread(KeroFiber *dest, void *stackRaw);

void OpAimTinyTeeLaunch(KeroFiber *unused, void *endRaw);

void OpDecrementActorCounterByte0x32(KeroFiber *unused, void *ctx);
void OpIncrementActorCounterByte0x32(KeroFiber *unused, void *ctx);
void OpInitTinyTee(KeroFiber *record, void *stack);
void OpSetTaskField0C(KeroFiber *dest, void *stackRaw);
void OpReleasePoolNodeFromScene(KeroFiber *unused, void *ctx);
void OpAllocActorType8Kind12(KeroFiber *dest, void *stackRaw);
void OpSetActorExtraDataShortField0x28(KeroFiber *dest, void *stackRaw);
void OpAppendMotionFrame(KeroFiber *record, void *stack);
void OpReleaseActorPoolNode(KeroFiber *unused, void *ctx);
void OpAllocChildActorWithShapeRecordBuffer(KeroFiber *dest, void *stackRaw);
void SetResultToCurrentLanguage(KeroFiber *dest, void *stack);
void OpSettleYOnGround(KeroFiber *dest, void *stackRaw);
void OpSetScriptCamera(KeroFiber *dest, void *stackRaw);
void OpInitEventBonusBubble(KeroFiber *record, void *stack);
void OpSetSquareTargetBubble(KeroFiber *dest, void *stackRaw);
void OpIsInLocalBox(KeroFiber *record, void *stack);
void OpIsInLocalRadius(KeroFiber *record, void *stack);
void OpInitSquareTarget(KeroFiber *dest, void *stackRaw);
void OpStartWaterSplash(KeroFiber *record, void *stack);
void OpAppendWaterSplashFrame(KeroFiber *dest, void *stackRaw);
void OpInitWaterSplash(KeroFiber *dest, void *stackRaw);
void OpRestoreSceneLightColor(KeroFiber *dest, void *stackRaw);
void OpStartSceneLightFade(KeroFiber *record, void *stack);
void OpProjectActorDecal(KeroFiber *dest, void *stackRaw);
void OpAllocTaskWithRateBlockAndSpawnTemplate(KeroFiber *record, void *stack);
void OpSetTaskCone(KeroFiber *dest, void *stackRaw);
void OpAllocTaskAndApplyExtendedSpawnFields1(KeroFiber *record, void *stack);
void OpSetTaskDrawFlags(KeroFiber *dest, void *stackRaw);
void OpSpawnQuadParticleTask(KeroFiber *record, void *stack);
void OpAllocTaskAndApplySpawnTemplate(KeroFiber *record, void *stack);
void OpPlaceActorAtOffset(KeroFiber *record, void *stack);
void OpAppendElevatorWaypoint(KeroFiber *record, void *stack);
void OpInitElevator(KeroFiber *dest, void *stackRaw);
void OpGetSceneElementField0x70Component(KeroFiber *record, void *stack);
void OpSetLaunchPadRange(KeroFiber *record, void *stack);
void OpAddLaunchPadPart(KeroFiber *dest, void *stackRaw);
void OpInitLaunchPad(KeroFiber *record, void *stack);
void OpStartCloseOrbitCamera(KeroFiber *dest, void *stackRaw);
void OpGetLevelEffectActor(KeroFiber *dest, void *stackRaw);
void OpHandOverSceneView(KeroFiber *dest, void *stackRaw);
void OpStartSceneView(KeroFiber *dest, void *stackRaw);
void OpGetActorExtraDataIntField0x24(KeroFiber *dest, void *stackRaw);
void OpSetSceneViewLookAt(KeroFiber *record, void *stack);
void OpExtraDataFloatField0x2C(KeroFiber *dest, void *stackRaw);
void OpStartSceneViewDuel(KeroFiber *record, void *stack);
void OpStartCameraBlendBetweenEyes(KeroFiber *record, void *stack);
void OpApplyAxisAngleRotationToTaskSlots(KeroFiber *record, void *stack);
void OpInstallEasedValueInterpolator(KeroFiber *dest, void *stackRaw);
void OpSetTaskParticleSpin(KeroFiber *record, void *stack);
void OpTryPickUpItem(KeroFiber *dest, void *stackRaw);
void OpInitSwitch(KeroFiber *dest, void *stackRaw);
void OpResetSwitchList(KeroFiber *record, void *stack);
void OpClearBubblePosts(KeroFiber *record, void *stack);
void OpInitBubblePost(KeroFiber *unused, void *ctx);
void OpGetActivePlayer(KeroFiber *dest, void *stack);
void OpSetViewDuelOrbit(KeroFiber *unused, void *endRaw);
void OpStartSceneViewShake(KeroFiber *record, void *stack);
void OpStartCraneArm(KeroFiber *unused, void *ctx);
void OpResetCraneArm(KeroFiber *unused, void *ctx);
void OpInitCraneArm(KeroFiber *unused, void *ctx);
void OpGetMysterySpaceRadius(KeroFiber *dest, void *stackRaw);
void OpSetActorPosFromExtraData(KeroFiber *dest, void *stackRaw);
void OpSetMysterySpaceBobMode(KeroFiber *dest, void *stackRaw);
void OpGetMysterySpaceKind(KeroFiber *dest, void *stackRaw);
void OpSetMysterySpacePrize(KeroFiber *dest, void *stackRaw);
void OpInitMysterySpace(KeroFiber *dest, void *stackRaw);
void OpSpawnGimmickModels(KeroFiber *record, void *stack);
void OpRollWeightedTable(KeroFiber *dest, void *stackRaw);
void OpEmpty348(KeroFiber *record, void *stack);
void OpAddWeightedRollOutcome(KeroFiber *dest, void *stackRaw);
void OpClearWeightedRollTables(KeroFiber *record, void *stack);
void OpLinkAlphaFollower(KeroFiber *dest, void *stackRaw);
void OpInitExplosion(KeroFiber *record, void *stack);
void OpClassifySlotHeight(KeroFiber *dest, void *stackRaw);
void OpGetMeteorCraterMeteor(KeroFiber *dest, void *stackRaw);
void OpSetMeteorCraterLaunch(KeroFiber *dest, void *stackRaw);
void OpInitMeteorCrater(KeroFiber *record, void *stack);
void OpAppendPairedTimedEvent1(KeroFiber *record, void *stack);
void OpAddBlackHoleIdleFramePair(KeroFiber *record, void *stack);
void ForwardVoidCallToResetTimedEventLog(KeroFiber *record, void *stack);
void OpSetBlackHoleLaunchSpeed(KeroFiber *record, void *stack);
void OpInitBlackHolePair(KeroFiber *record, void *stack);
void OpReleaseUfoPlayer(KeroFiber *owner, void *stack);
void OpSetUfoFrontEffect(KeroFiber *dest, void *stackRaw);
void OpSetUfoLaunch(KeroFiber *dest, void *stackRaw);
void OpInitUfo(KeroFiber *record, void *stack);
void OpSetTargetTable(KeroFiber *dest, void *stackRaw);
void OpSetCurrentBonusBubblePoints(KeroFiber *record, void *stack);
void OpLookupToSetCurrentActorContext(KeroFiber *record, void *stack);
void ForwardVoidCallToResetSpawnParamRecordCluster(KeroFiber *record, void *stack);
void OpAddTargetBox(KeroFiber *dest, void *stackRaw);
void OpAddTargetRingRadius(KeroFiber *record, void *stack);
void OpInitTarget(KeroFiber *dest, void *stackRaw);
void OpSetCornerShotBase(KeroFiber *dest, void *stackRaw);
void OpSetCornerShotCorner(KeroFiber *dest, void *stackRaw);
void OpSetCornerShotSpread(KeroFiber *dest, void *stackRaw);
void OpSetCornerShotField4(KeroFiber *dest, void *stackRaw);
void OpSetBonusBubblePoints(KeroFiber *dest, void *stackRaw);
void OpSetBonusBubbleOneShot(KeroFiber *dest, void *stackRaw);
void OpResetBonusBubble(KeroFiber *owner, void *stack);
void OpSetExtraDataFlagBits0x1F(KeroFiber *owner, void *stack);
void OpAddFrozoBonusBubble(KeroFiber *dest, void *stackRaw);
void OpSpawnFrozo(KeroFiber *record, void *stack);
void OpSetBubbleTowerParams(KeroFiber *record, void *stack);
void OpInitBubbleTower(KeroFiber *record, void *stack);
void OpAppendTimedEventLogEntry(KeroFiber *dest, void *stackRaw);
void OpSetBubbleGhostPointTier(KeroFiber *dest, void *stackRaw);
void OpTriggerBubbleGhostEffect(KeroFiber *owner, void *stack);
void OpSetBubbleGhostLaunch(KeroFiber *record, void *stack);
void OpSetBubbleGhostTimes(KeroFiber *dest, void *stackRaw);
void OpInitBubbleGhost(KeroFiber *record, void *stack);
void OpAppendTimedEventLog3(KeroFiber *dest, void *stackRaw);
void OpAppendTimedEventLog2(KeroFiber *dest, void *stackRaw);
void OpAppendTimedEventLog1(KeroFiber *dest, void *stackRaw);
void OpAppendTimedEventLog0(KeroFiber *dest, void *stackRaw);
void OpResetTimedEventLogSet(KeroFiber *record, void *stack);
void OpSetActorExtraDataByteField0x25(KeroFiber *dest, void *stackRaw);
void OpSetClodLinkedActor(KeroFiber *dest, void *stackRaw);
void OpInitClod(KeroFiber *dest, void *stackRaw);
void OpAppendTimedEventPhaseLogEntry(KeroFiber *dest, void *stackRaw);
void OpSetChompLaunch(KeroFiber *dest, void *stackRaw);
void OpInitChomp(KeroFiber *record, void *stack);
void OpAppendTimedEventPhase2(KeroFiber *dest, void *stackRaw);
void OpAppendTimedEventPhase1(KeroFiber *dest, void *stackRaw);
void OpAppendTimedEventPhase0(KeroFiber *dest, void *stackRaw);
void OpAppendTimedEventPhase3(KeroFiber *dest, void *stackRaw);
void OpResetTimedEventPhaseLogs(KeroFiber *record, void *stack);
void OpInitBomb(KeroFiber *record, void *stack);
void OpLinkRenderSlot(KeroFiber *dest, void *stackRaw);
void OpInitElectricBall(KeroFiber *dest, void *stackRaw);
void OpEmpty471(KeroFiber *record, void *stack);
void OpSpawnTaskWithResolvedOffset(KeroFiber *dest, void *stackRaw);
void InitTaskFromSpawnTemplate(void *task, void *tmpl);
void OpFindNthChildOfType(KeroFiber *dest, void *stackRaw);

/* The `n`th (from 0) child of `parent` whose treeState is `treeState`, or NULL. */
Actor *FindNthChildByTreeState(Actor *parent, s32 treeState, s32 n);

void OpInitSpiderweb(KeroFiber *record, void *stack);
void OpInitActorCode11Config(KeroFiber *record, void *stack);
void OpThreeLookupsOneFloatClampNegative1(KeroFiber *record, void *stack);
void OpThreeLookupsOneFloatClampNegative2(KeroFiber *record, void *stack);
void OpAddSalamanderBonusBubble(KeroFiber *dest, void *stackRaw);
void OpSlotGroundPosition(KeroFiber *dest, void *stackRaw);
void OpSpawnSalamanderController(KeroFiber *dest, void *stackRaw);
void OpAppendS32RingBufferEntry(KeroFiber *dest, void *stackRaw);
void OpSetMountaintopTier(KeroFiber *dest, void *stackRaw);
void OpAppendSecondTimedPoint(KeroFiber *record, void *stack);
void OpAppendTimedPoint(KeroFiber *record, void *stack);
void OpInitMountaintop(KeroFiber *record, void *stack);
void OpAddDinoBirdBonusBubble(KeroFiber *dest, void *stackRaw);
void OpAddDinoBirdLastSegmentChoice(KeroFiber *dest, void *stackRaw);
void OpAppendDinoBirdSecondPathPoint(KeroFiber *record, void *stack);
void OpAppendDinoBirdPathPoint(KeroFiber *record, void *stack);
void OpInitDinoBird(KeroFiber *record, void *stack);
void OpAppendMotionTrailHistoryEntries(KeroFiber *record, void *stack);
void OpAppendMotionTrailActor(KeroFiber *dest, void *stackRaw);
void OpSetTrailBufferPairKindsAndMode(KeroFiber *record, void *stack);
void OpAppendTrailBufferEntry(KeroFiber *record, void *stack);
void OpResetTrailBufferAndComputeScale(KeroFiber *record, void *stack);
void OpInitFrogLauncher(KeroFiber *record, void *stack);
void OpInitLilyPad(KeroFiber *dest, void *stackRaw);
void OpIsSpiderwebPicked(KeroFiber *dest, void *stackRaw);

void OpPlaceActorsAtRandomCandidates(KeroFiber *owner, void *stack);
void OpPushCandidateActor(KeroFiber *owner, void *stack);

void OpLoadPickedActors(KeroFiber *dest, void *stackRaw);
void OpInitActorCollisionShapeAndLevelExitCallback(KeroFiber *record, void *stack);
void OpGetFlyKind(KeroFiber *dest, void *stackRaw);
void OpInitFly(KeroFiber *record, void *stack);
void OpSetYawSpinRate(KeroFiber *record, void *stack);

#endif
