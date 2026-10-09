/* Script natives for the course gimmicks: setup and tuning hooks the
 * course scripts call for each gimmick and creature. */
#include <dolphin/types.h>
#include "game/KeroVM.h"
#include "game/MotionNodeOps.h"
#include "game/Fly.h"

#include "game/PickedActors.h"
#include "game/GimmickNatives.h"
#include "game/DolphinRuntimeState.h"
#include "game/ActorTreeOps.h"
#include "game/ActorCode.h"
#include "game/FrontEnd.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include <dolphin/mtx.h>
#include "game/TinyTee.h"
#include "game/ParticleTasks.h"
#include "game/ParticleTemplate.h"
#include "game/KeroNatives.h"
#include "game/TypewriterText.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/CameraMatrices.h"
#include "game/MtxRowConcat.h"
#include "game/ActorAlloc.h"
#include "game/ActorWalker.h"

#include "game/GetActorExtraDataIntField0x24.h"
#include "game/SquareTarget.h"
#include "game/QuadParticleEmitters.h"
#include "game/SetCornerShotSpread.h"
#include "game/SceneViewModes.h"
#include "game/Switch.h"
#include "game/ResetSwitchList.h"
#include "game/LevelEffectActors.h"
#include "game/Salamander.h"
#include "game/LaunchPad.h"
#include "game/Elevator.h"
#include "game/IsInLocalBox.h"
#include "game/IsInLocalRadius.h"
#include "game/Scene.h"
#include "game/SceneViewCameras.h"
#include "game/AlignedMtx44.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"


#include "game/ProjectActorDecal.h"
#include "game/InitBubblePost.h"
#include "game/MeteorCrater.h"
#include "game/WeightedRollTable.h"
#include "game/GetMysterySpaceRadius.h"
#include "game/GetMysterySpaceKind.h"
#include "game/BlackHole.h"
#include "game/MysterySpace.h"
#include "game/SetMysterySpaceBobMode.h"
#include "game/SetMysterySpacePrize.h"
#include "game/SpawnGimmickModels.h"
#include "game/Ufo.h"
#include "game/InitTarget.h"
#include "game/SetCurrentActorContext.h"
#include "game/ResetSpawnParamRecordCluster.h"
#include "game/BubbleGhost.h"
#include "game/TimedEventLog.h"
#include "game/AddFrozoBonusBubble.h"
#include "game/BubbleTower.h"
#include "game/TargetZoneSets.h"
#include "game/SetCornerShotBase.h"
#include "game/SetCornerShotCorner.h"
#include "game/BillboardNumberActor.h"
#include "game/Chomp.h"
#include "game/TimedEventPhaseLog.h"
#include "game/Clod.h"
#include "game/ElectricBall.h"
#include "game/Bomb.h"
#include "game/ParticleEmitter.h"
#include "game/QuadParticleTask.h"
#include "game/ParticleTask.h"
#include "game/BonusBubbleExtraData.h"
#include <string.h>
#include "game/InitLilyPad.h"
#include "game/DinoBird.h"
#include "game/FrogLauncher.h"
#include "game/SetActorExtraDataVec3Field0x54.h"
#include "game/ActorCode11Config.h"
#include "game/ActorCode11.h"
#include "game/InitSpiderweb.h"
#include "game/RingBufferEntryHelpers.h"
#include "game/InitMountaintop.h"
#include "game/Atan2Poly.h"
#include "game/MotionTrailBuffer.h"
#include "game/SinCosPoly.h"
#include "game/MathConstants.h"
#include "game/Slimy.h"
#include "game/CountActorChainLength.h"
#include "game/MeshParticleBurst.h"
#include "game/Smushy.h"
#include "game/ActorCounterByte0x1D_4.h"
#include "game/ActorCode09.h"
#include "game/SpawnActorCopy.h"
#include "game/SceneCamera.h"
#include "game/SfxEmitters.h"
#include "game/PlayUISound.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"

#include "game/InvokeMarkerCallbackD.h"
#include "game/ForwardToInvokeSoundFnWithCriticalSectionCategory0x40.h"

#include "game/ForwardTwoValuesHandlerCluster_800CB970.h"
#include "game/ActorInitValueSecondHopTargets.h"


#include "game/ActorCode0C.h"
#include "game/FrogTeleporter.h"
#include "game/ReleasePoolNodeTree.h"
#include "game/ActorCode0F.h"
#include "game/NumberPopup.h"
#include "game/SpinMotion.h"
#include "game/PicwickState.h"
#include "game/PicwickScreen.h"
#include "game/ResetConfigThreshold.h"
#include "game/ResetConfigState.h"
#include "game/SetConfigStateWord.h"
#include "game/GetConfigStateWord0x4.h"
#include "game/SetTimingCountdownStep.h"
#include "game/StartTimingCountdown.h"
#include "game/GetTimingPressError.h"
#include "game/ApplyCustomizationEntry.h"
#include "game/MusicTracks.h"
#include "game/ForwardToSetMusicStreamVolumeRamp.h"
#include "game/GetItemPurchaseCount.h"
#include "game/SaveSlotState.h"
#include "game/SeedPreviewTransitionParams.h"
#include "game/InitActorSubStateType3.h"
#include "game/SpawnPositionedEmitter.h"
#include "game/AttractMode.h"
#include "game/StrokePlay.h"
#include "game/InitDirtClod.h"


extern MotionTrailBuffer g_motionTrailBuffer;


/* Padding after the switch table; kept here so the next split starts 8-byte aligned. */
u32 gap_05_80167D44_data[1] = {
    0x00000000,
};

/**
 * @note Address: 0x8002F2C8
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets actor stack[-2]'s yaw spin rate to stack[-1] degrees
 * (SetYawSpinRate).
 */
void OpSetYawSpinRate(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetYawSpinRate((Actor *) argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002F284
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Makes the actor in 1-based render slot stack[-3] a fly of kind stack[-2]
 * (3 for random), mirrored if stack[-1] (InitFly).
 */
void OpInitFly(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    InitFly(g_actorTable[argStack[-3] - 1], argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002F250
 * @note Size: 0x34
 *
 * Returns the fly stack[-1]'s kind (GetFlyKind).
 */
void OpGetFlyKind(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetFlyKind((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002F210
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Makes the actor in 1-based render slot stack[-3] a spiderweb trampoline
 * with radius stack[-2] and launch power stack[-1]
 * (InitActorCollisionShapeAndLevelExitCallback).
 */
void OpInitActorCollisionShapeAndLevelExitCallback(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    InitActorCollisionShapeAndLevelExitCallback(g_actorTable[argStack[-3] - 1], *(f32 *) &argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002F1E8
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Empties the candidate pool and loads the picked actors from stack[-1]
 * render slots starting at 1-based slot stack[-2] (LoadPickedActors).
 */
void OpLoadPickedActors(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    LoadPickedActors(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002F1C4
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Adds actor stack[-1] to the candidate pool (PushCandidateActor).
 */
void OpPushCandidateActor(KeroFiber *owner, void *stack) {
    PushCandidateActor(*(Actor **) ((u8 *) stack - 4));
}

/**
 * @note Address: 0x8002F1A0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Moves the next stack[-1] picked actors onto distinct random candidates
 * (PlaceActorsAtRandomCandidates).
 */
void OpPlaceActorsAtRandomCandidates(KeroFiber *owner, void *stack) {
    PlaceActorsAtRandomCandidates(*(s32 *) ((u8 *) stack - 4));
}

/* The actor in a script's 1-based actor slot. */
static inline Actor *ActorInSlot(s32 slot) {
    return g_actorTable[slot - 1];
}

/* Returns the wantedIndex'th (0-based) child of `parent` whose type is
 * `type`, or NULL if there are fewer. */
static inline Actor *FindNthChildOfType(Actor *parent, s32 type, s32 wantedIndex) {
    Actor *node = parent->child;
    s32 count = 0;

    while (node != NULL) {
        if (node->type == type) {
            if (wantedIndex == count) {
                return node;
            }
            count++;
        }
        node = node->next;
    }

    return NULL;
}

/**
 * @note Address: 0x8002F16C
 * @note Size: 0x34
 *
 * Returns IsSpiderwebPicked for the stack[-1] actor.
 */
void OpIsSpiderwebPicked(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = IsSpiderwebPicked((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002F114
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Calls InitLilyPad for the actor in slot stack[-5] with the floats
 * stack[-4..-1], converting stack[-3] from degrees to radians.
 */
void OpInitLilyPad(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    f32 scaled = (PI_F * *(f32 *) &stack[-3]) / 180.0f;

    InitLilyPad(g_actorTable[stack[-5] - 1], *(f32 *) &stack[-4], scaled, *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002F0A4
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * Sets up a frog launcher (InitFrogLauncher) from the marker in slot
 * stack[-4] and the landing in slot stack[-3], then sets its extra data
 * vector at +0x54 to (stack[-2], 0, stack[-1]).
 */
void OpInitFrogLauncher(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *obj = InitFrogLauncher(g_actorTable[argStack[-4] - 1], g_actorTable[argStack[-3] - 1]);
    Vec v;

    v.x = *(f32 *) &argStack[-2];
    v.y = 0.0f;
    v.z = *(f32 *) &argStack[-1];

    SetActorExtraDataVec3Field0x54(obj, (f32 *) &v);
}

/**
 * @note Address: 0x8002F050
 * @note Size: 0x54
 * @note Match: 100.00% (fuzzy)
 *
 * Zeroes g_motionTrailBuffer and sets its distanceScale to 0.4575 /
 * SinPoly(Atan2Poly(0.4575, 3.2)).
 */
void OpResetTrailBufferAndComputeScale(KeroFiber *record, void *stack) {
    memset(&g_motionTrailBuffer, 0, sizeof(g_motionTrailBuffer));
    g_motionTrailBuffer.distanceScale = 0.4575f / SinPoly(Atan2Poly(0.4575f, 3.2f));
}

/**
 * @note Address: 0x8002EFD0
 * @note Size: 0x80
 * @note Match: 100.00% (fuzzy)
 *
 * Appends an entry to g_motionTrailBuffer: the param2 of the actor in slot
 * stack[-2] as its kind and stack[-1] frames in seconds (1/30 s) as its
 * time.
 */
void OpAppendTrailBufferEntry(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *ptr = g_actorTable[argStack[-2] - 1];

    g_motionTrailBuffer.entryKinds[g_motionTrailBuffer.entryCount] = ptr->param2;
    g_motionTrailBuffer.entryTimes[g_motionTrailBuffer.entryCount] = (1.0f / 30.0f) * (f32) argStack[-1];
    g_motionTrailBuffer.entryCount++;
}

/**
 * @note Address: 0x8002EF84
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Sets g_motionTrailBuffer's pairKindA and pairKindADup to the param2 of
 * the actor in slot stack[-2], pairKindB to that of the actor in slot
 * stack[-1], and mode to 3.
 */
void OpSetTrailBufferPairKindsAndMode(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u16 kindA = g_actorTable[argStack[-2] - 1]->param2;

    g_motionTrailBuffer.pairKindA = kindA;

    {
        u16 kindB = g_actorTable[argStack[-1] - 1]->param2;

        g_motionTrailBuffer.pairKindB = kindB;
    }

    g_motionTrailBuffer.pairKindADup = kindA;
    g_motionTrailBuffer.mode = 3;
}

/**
 * @note Address: 0x8002EF24
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendMotionTrailActor with the actor in slot stack[-2] and
 * stack[-1] frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendMotionTrailActor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendMotionTrailActor(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002EDF4
 * @note Size: 0x130
 * @note Match: 93.42% (fuzzy)
 *
 * Appends to g_motionTrailBuffer. If stack[-3] >= 0, writes the color
 * (stack[-6], stack[-5], stack[-4], 0xFF) and stack[-3] frames in seconds
 * to ring[ringCounter], stores ringCounter in the previous entry's
 * prevCounter, and increments ringCounter without wrapping. If stack[-1] >=
 * 0, appends the param2 of the actor in slot stack[-2] and stack[-1] frames
 * in seconds to entryKinds2/entryTimes2.
 *
 * NonMatching: retail clamps the previous index (ringCounter - 1, at least
 * 0) with an addc/subfe idiom.
 */
void OpAppendMotionTrailHistoryEntries(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if (argStack[-3] >= 0) {
        u16 counter = g_motionTrailBuffer.ringCounter;
        u32 color = ((argStack[-6] & 0xFF) << 24) | ((argStack[-5] & 0xFF) << 16) | ((argStack[-4] & 0xFF) << 8) | 0xFF;
        s32 prevIdx = (counter > 0) ? counter - 1 : 0;

        g_motionTrailBuffer.ring[counter].color = color;
        g_motionTrailBuffer.ring[counter].time = (1.0f / 30.0f) * (f32) argStack[-3];
        g_motionTrailBuffer.ring[prevIdx].prevCounter = counter;
        g_motionTrailBuffer.ringCounter++;
    }

    if (argStack[-1] >= 0) {
        Actor *ptr = g_actorTable[argStack[-2] - 1];

        g_motionTrailBuffer.entryKinds2[g_motionTrailBuffer.entryCount2] = ptr->param2;
        g_motionTrailBuffer.entryTimes2[g_motionTrailBuffer.entryCount2] = (1.0f / 30.0f) * (f32) argStack[-1];
        g_motionTrailBuffer.entryCount2++;
    }
}

/**
 * @note Address: 0x8002ED9C
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitDinoBird for the actors in slots stack[-2] and stack[-1].
 */
void OpInitDinoBird(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    Actor *source = ActorInSlot(argStack[-2]);

    record->result = (s32) InitDinoBird(source, ActorInSlot(argStack[-1]));
}

/**
 * @note Address: 0x8002ED54
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Calls AppendDinoBirdPathPoint with stack[-5], the point (stack[-4],
 * stack[-3], stack[-2]) and the float stack[-1].
 */
void OpAppendDinoBirdPathPoint(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    AppendDinoBirdPathPoint(argStack[-5], &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002ED0C
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Calls AppendDinoBirdSecondPathPoint with stack[-5], the point (stack[-4],
 * stack[-3], stack[-2]) and the float stack[-1].
 */
void OpAppendDinoBirdSecondPathPoint(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    AppendDinoBirdSecondPathPoint(argStack[-5], &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002ECE4
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls AddDinoBirdLastSegmentChoice on the stack[-2] actor with stack[-1].
 */
void OpAddDinoBirdLastSegmentChoice(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AddDinoBirdLastSegmentChoice((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002ECBC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls AddDinoBirdBonusBubble on the stack[-2] actor with stack[-1].
 */
void OpAddDinoBirdBonusBubble(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AddDinoBirdBonusBubble((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002EC60
 * @note Size: 0x5C
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitMountaintop for the actor in slot stack[-2] with the position
 * of the actor in slot stack[-1].
 */
void OpInitMountaintop(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *source = ActorInSlot(argStack[-2]);

    record->result = (s32) InitMountaintop(source, &ActorInSlot(argStack[-1])->pos);
}

/**
 * @note Address: 0x8002EC18
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Calls AppendTimedPoint with stack[-5], the point (stack[-4], stack[-3],
 * stack[-2]) and the float stack[-1].
 */
void OpAppendTimedPoint(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 a = argStack[-5];
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    AppendTimedPoint(a, &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002EBD0
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Calls AppendSecondTimedPoint with stack[-5], the point (stack[-4],
 * stack[-3], stack[-2]) and the float stack[-1].
 */
void OpAppendSecondTimedPoint(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 a = argStack[-5];
    Vec v;

    v.x = *(f32 *) &argStack[-4];
    v.y = *(f32 *) &argStack[-3];
    v.z = *(f32 *) &argStack[-2];

    AppendSecondTimedPoint(a, &v, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002EB9C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Calls SetMountaintopTier with stack[-4], stack[-3], the float stack[-2]
 * and stack[-1].
 */
void OpSetMountaintopTier(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetMountaintopTier(stack[-4], stack[-3], *(f32 *) &stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002EB74
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls AppendS32RingBufferEntry(stack[-2], stack[-1]).
 */
void OpAppendS32RingBufferEntry(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendS32RingBufferEntry(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002EB40
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns SpawnSalamanderController for the stack[-1] parent.
 */
void OpSpawnSalamanderController(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnSalamanderController((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002EAF8
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Calls SetSlotVec3Field on the stack[-4] actor with the point (stack[-2],
 * 0, stack[-1]) and mode stack[-3].
 */
void OpSlotGroundPosition(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    f32 values[3];

    values[0] = *(f32 *) &stack[-2];
    values[1] = 0.0f;
    values[2] = *(f32 *) &stack[-1];

    SetSlotVec3Field((Actor *) stack[-4], values, stack[-3]);
}

/**
 * @note Address: 0x8002EAD0
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls AddSalamanderBonusBubble(stack[-2], stack[-1]).
 */
void OpAddSalamanderBonusBubble(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AddSalamanderBonusBubble(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002EA5C
 * @note Size: 0x74
 * @note Match: 100.00% (fuzzy)
 *
 * The same as OpThreeLookupsOneFloatClampNegative1, in another
 * g_keroNatives slot.
 */
void OpThreeLookupsOneFloatClampNegative2(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *a = (argStack[-4] >= 0) ? ActorInSlot(argStack[-4]) : NULL;
    Actor *b = ActorInSlot(argStack[-3]);

    LinkActorPair(a, b, ActorInSlot(argStack[-2]), *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E9E8
 * @note Size: 0x74
 * @note Match: 100.00% (fuzzy)
 *
 * Calls LinkActorPair with the actor in slot stack[-4] (NULL when stack[-4]
 * is negative), the actors in slots stack[-3] and stack[-2], and the float
 * stack[-1].
 */
void OpThreeLookupsOneFloatClampNegative1(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *a = (argStack[-4] >= 0) ? ActorInSlot(argStack[-4]) : NULL;
    Actor *b = ActorInSlot(argStack[-3]);

    LinkActorPair(a, b, ActorInSlot(argStack[-2]), *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E974
 * @note Size: 0x74
 * @note Match: 100.00% (fuzzy)
 *
 * Calls InitActorCode11Config with the actors in slots stack[-7],
 * stack[-6], stack[-4], stack[-3] and stack[-2] and the floats stack[-5]
 * and stack[-1], in stack order.
 *
 * Not byte-identical: retail loads the stack[-5] float between the slot
 * lookups (scheduling).
 */
void OpInitActorCode11Config(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    InitActorCode11Config(g_actorTable[argStack[-7] - 1], g_actorTable[argStack[-6] - 1], *(f32 *) &argStack[-5],
                g_actorTable[argStack[-4] - 1], g_actorTable[argStack[-3] - 1], g_actorTable[argStack[-2] - 1],
                *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E934
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Calls InitSpiderweb for the actor in slot stack[-3] with the floats
 * stack[-2] and stack[-1].
 */
void OpInitSpiderweb(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    InitSpiderweb(g_actorTable[argStack[-3] - 1], *(f32 *) &argStack[-2],
                                                      *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E8FC
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Returns the wantedIndex'th (0-based) child of `parent` whose treeState is
 * `treeState`, or NULL if there are fewer.
 */
Actor *FindNthChildByTreeState(Actor *parent, s32 treeState, s32 wantedIndex) {
    Actor *node = parent->child;
    s32 count = 0;

    while (node != NULL) {
        if (node->treeState == treeState) {
            if (wantedIndex == count) {
                return node;
            }
            count++;
        }
        node = node->next;
    }

    return NULL;
}

/**
 * @note Address: 0x8002E8B0
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Returns the stack[-1]'th (0-based) child of the stack[-3] actor whose
 * type is stack[-2], or 0 if there are fewer.
 */
void OpFindNthChildOfType(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *container = (Actor *) stack[-3];
    s32 type = stack[-2];
    s32 wantedIndex = stack[-1];

    dest->result = (s32) FindNthChildOfType(container, type, wantedIndex);
}

/**
 * @note Address: 0x8002E708
 * @note Size: 0x1A8
 * @note Match: 100% (fuzzy)
 *
 * Fills emitter task `task` from EmitterTemplate `tmpl`: kind 2, stride
 * 0x70, the template's rates, lifetimes, channels and colors (channel 3's
 * angles converted from degrees to radians), and marks every particle free
 * (age -1).
 */
void InitTaskFromSpawnTemplate(void *task, void *tmpl) {
    ParticleEmitter *t = (ParticleEmitter *) task;
    EmitterTemplate *s = (EmitterTemplate *) tmpl;
    s32 i;

    t->vertexArray = s->vertexArray;
    t->kind = 2;
    t->flags = 0;
    t->stride = 0x70;
    t->emitRate = s->emitRate;
    t->liveCount = 0;
    t->channel0Start = s->channel0Start;
    t->channel0Spread = s->channel0Spread;
    t->field44 = 0.0f;
    t->emitAccum = 0.0f;
    t->field4C = 0.0f;
    t->delay = s->delay;
    t->life = s->life;
    t->lifeSpread = s->lifeSpread;
    t->channel1Rate = s->channel1Rate;
    t->channel1Spread = s->channel1Spread;
    t->channel2Start = s->channel2Start;
    t->channel2End = s->channel2End;
    t->channel3Start = (3.1415927f * s->channel3Start) / 180.0f;
    t->channel3Spread = (3.1415927f * s->channel3Spread) / 180.0f;
    t->channel3End = (3.1415927f * s->channel3End) / 180.0f;
    t->colorAStart[0] = s->colorAStart[0];
    t->colorAStart[1] = s->colorAStart[1];
    t->colorAStart[2] = s->colorAStart[2];
    t->colorAStart[3] = s->colorAStart[3];
    t->colorASpread[0] = s->colorASpread[0];
    t->colorASpread[1] = s->colorASpread[1];
    t->colorASpread[2] = s->colorASpread[2];
    t->colorASpread[3] = s->colorASpread[3];
    t->colorAEnd[0] = s->colorAEnd[0];
    t->colorAEnd[1] = s->colorAEnd[1];
    t->colorAEnd[2] = s->colorAEnd[2];
    t->colorAEnd[3] = s->colorAEnd[3];
    t->colorBStart[0] = s->colorBStart[0];
    t->colorBStart[1] = s->colorBStart[1];
    t->colorBStart[2] = s->colorBStart[2];
    t->colorBStart[3] = s->colorBStart[3];
    t->colorBSpread[0] = s->colorBSpread[0];
    t->colorBSpread[1] = s->colorBSpread[1];
    t->colorBSpread[2] = s->colorBSpread[2];
    t->colorBSpread[3] = s->colorBSpread[3];
    t->colorBEnd[0] = s->colorBEnd[0];
    t->colorBEnd[1] = s->colorBEnd[1];
    t->colorBEnd[2] = s->colorBEnd[2];
    t->colorBEnd[3] = s->colorBEnd[3];

    /* through `task`, not `t`: retail keeps a second copy of the pointer */
    for (i = 0; i < t->count; i++) {
        ((ParticleEmitter *) task)->particles[i].age = -1.0f;
    }
}

/**
 * @note Address: 0x8002E66C
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * Allocates an emitter task (UpdateDelayedEmitter, UpdateEmitterParticles,
 * stride 0x70) of stack[-2] particles at the stack[-4] actor's position,
 * stores it in that actor's particleTasks[stack[-3]], and on success fills
 * it from spawn template resource stack[-1] (InitTaskFromSpawnTemplate) and
 * binds it to the actor.
 *
 * GetKeroResource is called in the argument list; a named local adds a
 * move.
 */
void OpSpawnTaskWithResolvedOffset(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *owner = (Actor *) stack[-4];
    s32 idx3 = stack[-3];
    void *task;

    task = AllocTask(stack[-2], &owner->pos, UpdateDelayedEmitter, (s32) UpdateEmitterParticles, 0x70);
    *(void **) ((u8 *) owner + idx3 * 4 + 0x68) = task;

    if (task != NULL) {
        InitTaskFromSpawnTemplate(task, GetKeroResource(dest->vm, stack[-1]));
        ((ParticleEmitter *) task)->bounds = owner;
    }
}

/**
 * @note Address: 0x8002E668
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Does nothing.
 */
void OpEmpty471(KeroFiber *record, void *stack) {
}

/**
 * @note Address: 0x8002E640
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls InitElectricBall with the stack[-2] owner and the stack[-1] actor.
 */
void OpInitElectricBall(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitElectricBall((Actor *) stack[-2], (Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002E610
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Calls LinkRenderSlot with stack[-3], link stack[-2] and scale stack[-1].
 */
void OpLinkRenderSlot(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    LinkRenderSlot((void *) stack[-3], (void *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E5E8
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls InitBomb with stack[-2] and the float stack[-1].
 */
void OpInitBomb(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    InitBomb(argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E5C8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Calls ResetTimedEventPhaseLogs.
 */
void OpResetTimedEventPhaseLogs(KeroFiber *record, void *stack) {
    ResetTimedEventPhaseLogs();
}

/**
 * @note Address: 0x8002E568
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventPhase3 with the actor in slot stack[-2] and
 * stack[-1] frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendTimedEventPhase3(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventPhase3(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E508
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventPhase0 with the actor in slot stack[-2] and
 * stack[-1] frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendTimedEventPhase0(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventPhase0(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E4A8
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventPhase1 with the actor in slot stack[-2] and
 * stack[-1] frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendTimedEventPhase1(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventPhase1(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E448
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventPhase2 with the actor in slot stack[-2] and
 * stack[-1] frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendTimedEventPhase2(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventPhase2(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E400
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Returns InitChomp for the actor in slot stack[-1].
 */
void OpInitChomp(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) InitChomp(g_actorTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002E3CC
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Calls SetChompLaunch on the stack[-4] actor with stack[-3], stack[-2] and
 * the float stack[-1].
 */
void OpSetChompLaunch(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetChompLaunch((void *) stack[-4], stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E3A0
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Calls AppendTimedEventPhaseLogEntry with the float stack[-3], stack[-2]
 * and stack[-1].
 */
void OpAppendTimedEventPhaseLogEntry(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventPhaseLogEntry(*(f32 *) &stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002E304
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * Returns InitClod for the actor in slot stack[-10] with the points
 * (stack[-9..-7]), (stack[-6..-4]) and (stack[-3..-1]).
 *
 * The Vec locals are declared v1, v3, v2 and filled v3 first to match
 * retail's frame layout.
 */
void OpInitClod(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Vec v1, v3, v2;
    Actor *actor = g_actorTable[stack[-10] - 1];

    v3.x = *(f32 *) &stack[-3];
    v3.y = *(f32 *) &stack[-2];
    v3.z = *(f32 *) &stack[-1];
    v2.x = *(f32 *) &stack[-6];
    v2.y = *(f32 *) &stack[-5];
    v2.z = *(f32 *) &stack[-4];
    v1.x = *(f32 *) &stack[-9];
    v1.y = *(f32 *) &stack[-8];
    v1.z = *(f32 *) &stack[-7];

    dest->result = (s32) InitClod(actor, &v1, &v2, &v3);
}

/**
 * @note Address: 0x8002E2D4
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Calls SetClodLinkedActor on the stack[-3] actor with stack[-2] and the
 * float stack[-1], which the callee ignores.
 */
void OpSetClodLinkedActor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    SetClodLinkedActor((Actor *) stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E2AC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls SetActorExtraDataByteField0x25 on the stack[-2] actor with
 * stack[-1].
 */
void OpSetActorExtraDataByteField0x25(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorExtraDataByteField0x25((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002E28C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Calls ResetTimedEventLogSet.
 */
void OpResetTimedEventLogSet(KeroFiber *record, void *stack) {
    ResetTimedEventLogSet();
}

/**
 * @note Address: 0x8002E22C
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventLog0 with the actor in slot stack[-2] and stack[-1]
 * frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendTimedEventLog0(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventLog0(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E1CC
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventLog1 with the actor in slot stack[-2] and stack[-1]
 * frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendTimedEventLog1(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventLog1(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E16C
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventLog2 with the actor in slot stack[-2] and stack[-1]
 * frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendTimedEventLog3.
 */
void OpAppendTimedEventLog2(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventLog2(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E10C
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendTimedEventLog3 with the actor in slot stack[-2] and stack[-1]
 * frames in seconds (1/30 s).
 *
 * Not byte-identical: the int-to-float constant is this file's own pooled
 * double rather than retail's, and two loads are scheduled later.
 */
void OpAppendTimedEventLog3(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventLog3(g_actorTable[stack[-2] - 1], (1.0f / 30.0f) * (f32) stack[-1]);
}

/**
 * @note Address: 0x8002E0B8
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Returns InitBubbleGhost for the ghost in slot stack[-2] and the partner
 * in slot stack[-1].
 */
void OpInitBubbleGhost(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) InitBubbleGhost(g_actorTable[argStack[-2] - 1], g_actorTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002E08C
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Calls SetBubbleGhostTimes with the floats stack[-3..-1].
 */
void OpSetBubbleGhostTimes(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetBubbleGhostTimes(*(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002E054
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Calls SetBubbleGhostLaunch with stack[-5], stack[-4], stack[-3] and the
 * floats stack[-2] and stack[-1].
 */
void OpSetBubbleGhostLaunch(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetBubbleGhostLaunch((void *) argStack[-5], argStack[-4], argStack[-3], *(f32 *) &argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002E030
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Calls TriggerBubbleGhostEffect on the stack[-1] actor.
 */
void OpTriggerBubbleGhostEffect(KeroFiber *owner, void *stack) {
    TriggerBubbleGhostEffect(((Actor **) stack)[-1]);
}

/**
 * @note Address: 0x8002E008
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets the stack[-2] bubble ghost's point tier to stack[-1].
 */
void OpSetBubbleGhostPointTier(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetBubbleGhostPointTier((void *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DFDC
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Calls AppendTimedEventLogEntry with the float stack[-3], stack[-2] and
 * stack[-1].
 */
void OpAppendTimedEventLogEntry(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendTimedEventLogEntry(*(f32 *) &stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DEB8
 * @note Size: 0x124
 * @note Match: 89.90% (fuzzy)
 *
 * Sets up the bubble tower (InitBubbleTower) from the actors in slots
 * stack[-17..-1], passing slot stack[-15] before slot stack[-16].
 */
void OpInitBubbleTower(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    InitBubbleTower(g_actorTable[argStack[-0x11] - 1], g_actorTable[argStack[-0xF] - 1], g_actorTable[argStack[-0x10] - 1],
                g_actorTable[argStack[-0xE] - 1], g_actorTable[argStack[-0xD] - 1], g_actorTable[argStack[-0xC] - 1],
                g_actorTable[argStack[-0xB] - 1], g_actorTable[argStack[-0xA] - 1], g_actorTable[argStack[-9] - 1],
                g_actorTable[argStack[-8] - 1], g_actorTable[argStack[-7] - 1], g_actorTable[argStack[-6] - 1],
                g_actorTable[argStack[-5] - 1], g_actorTable[argStack[-4] - 1], g_actorTable[argStack[-3] - 1],
                g_actorTable[argStack[-2] - 1], g_actorTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002DE6C
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Calls SetBubbleTowerParams with the floats stack[-5..-1], converting
 * stack[-5] and stack[-3] from degrees to radians.
 *
 * Not byte-identical: retail loads both constants up front (scheduling).
 */
void OpSetBubbleTowerParams(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetBubbleTowerParams(PI_F * *(f32 *) &argStack[-5] / 180.0f, *(f32 *) &argStack[-4],
                PI_F * *(f32 *) &argStack[-3] / 180.0f, *(f32 *) &argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002DE24
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Returns SpawnFrozo for the actor in slot stack[-1].
 */
void OpSpawnFrozo(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) SpawnFrozo(g_actorTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002DDFC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls AddFrozoBonusBubble(stack[-2], stack[-1]).
 */
void OpAddFrozoBonusBubble(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AddFrozoBonusBubble(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DDE0
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Sets the stack[-1] bonus bubble's mode to 1.
 */
void OpSetExtraDataFlagBits0x1F(KeroFiber *owner, void *stack) {
    Actor *actor = ((Actor **) stack)[-1];
    BonusBubbleExtraData *extraData = actor->extraData;

    extraData->mode = 1;
}

/**
 * @note Address: 0x8002DDBC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Brings back the stack[-1] bonus bubble (ResetBonusBubble).
 */
void OpResetBonusBubble(KeroFiber *owner, void *stack) {
    ResetBonusBubble(((Actor **) stack)[-1]);
}

/**
 * @note Address: 0x8002DD9C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Makes the stack[-1] bonus bubble one-shot (mode 0x10): once popped, it
 * is not brought back. No NULL check.
 */
void OpSetBonusBubbleOneShot(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    BonusBubbleExtraData *extraData = ((Actor *) stack[-1])->extraData;

    extraData->mode |= 0x10;
}

/**
 * @note Address: 0x8002DD74
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets the stack[-2] bonus bubble's points to stack[-1]
 * (SetBonusBubblePoints).
 */
void OpSetBonusBubblePoints(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetBonusBubblePoints((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DD50
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Calls SetCornerShotField4 with the float stack[-1].
 */
void OpSetCornerShotField4(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetCornerShotField4(*(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002DD2C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Calls SetCornerShotSpread with the float stack[-1].
 */
void OpSetCornerShotSpread(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetCornerShotSpread(*(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002DD08
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Calls SetCornerShotCorner(stack[-1]).
 */
void OpSetCornerShotCorner(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetCornerShotCorner(stack[-1]);
}

/**
 * @note Address: 0x8002DCE4
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Calls SetCornerShotBase with the stack[-1] actor.
 */
void OpSetCornerShotBase(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetCornerShotBase((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002DCAC
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Calls InitTarget for the actor in slot stack[-1].
 */
void OpInitTarget(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitTarget(g_actorTable[stack[-1] - 1]);
}

/**
 * @note Address: 0x8002DC58
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Calls AddTargetRingRadius0 (stack[-3] 0) or AddTargetRingRadius1
 * (stack[-3] 1) with stack[-2] and the float stack[-1]; other values do
 * nothing.
 */
void OpAddTargetRingRadius(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    switch (argStack[-3]) {
    case 0:
        AddTargetRingRadius0(argStack[-2], *(f32 *) &argStack[-1]);
        break;
    case 1:
        AddTargetRingRadius1(argStack[-2], *(f32 *) &argStack[-1]);
        break;
    }
}

/**
 * @note Address: 0x8002DC24
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Calls AddTargetBox with table stack[-4], index stack[-3] and
 * half-extents stack[-2] (X) and stack[-1] (Z).
 */
void OpAddTargetBox(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AddTargetBox(stack[-4], stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002DC04
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Calls ResetSpawnParamRecordCluster.
 */
void ForwardVoidCallToResetSpawnParamRecordCluster(KeroFiber *record, void *stack) {
    ResetSpawnParamRecordCluster();
}

/**
 * @note Address: 0x8002DBCC
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Makes the actor in slot stack[-1] the current actor
 * (SetCurrentActorContext).
 */
void OpLookupToSetCurrentActorContext(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetCurrentActorContext(g_actorTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002DB84
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * stack[0] is the argument count. With 1, sets the current bonus bubble's
 * points to stack[-1]; with 2, arms the current bonus bubble with the
 * stack[-2] actor and stack[-1] (ArmCurrentBonusBubble).
 *
 * Written as if/else-if, not switch, to keep retail's compare order.
 */
void OpSetCurrentBonusBubblePoints(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if (argStack[0] == 1) {
        SetCurrentBonusBubblePoints(argStack[-1]);
    } else if (argStack[0] == 2) {
        ArmCurrentBonusBubble((Actor *) argStack[-2], argStack[-1]);
    }
}

/**
 * @note Address: 0x8002DB5C
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls SetTargetTable on the stack[-2] actor with stack[-1].
 */
void OpSetTargetTable(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetTargetTable((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DAEC
 * @note Size: 0x70
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitUfo for the button in slot stack[-4] and the parts in
 * slots stack[-3..-1].
 */
void OpInitUfo(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *a = ActorInSlot(argStack[-4]);

    record->result = (s32) InitUfo(a, ActorInSlot(argStack[-3]), ActorInSlot(argStack[-2]), ActorInSlot(argStack[-1]));
}

/**
 * @note Address: 0x8002DABC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Calls SetUfoLaunch on the stack[-3] actor with stack[-2] and the float
 * stack[-1].
 */
void OpSetUfoLaunch(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetUfoLaunch((Actor *) stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002DA94
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls SetUfoFrontEffect on the stack[-2] actor with stack[-1].
 */
void OpSetUfoFrontEffect(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetUfoFrontEffect((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002DA70
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Releases the player held by the stack[-1] switch (ReleaseUfoPlayer).
 */
void OpReleaseUfoPlayer(KeroFiber *owner, void *stack) {
    ReleaseUfoPlayer(((Actor **) stack)[-1]);
}

/**
 * @note Address: 0x8002D9FC
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * Sets up a black hole pair (InitBlackHolePair) from the actors in slots
 * stack[-6..-1]: the first hole, its aux and tag, then the second's.
 */
void OpInitBlackHolePair(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    InitBlackHolePair(g_actorTable[argStack[-6] - 1], g_actorTable[argStack[-5] - 1], g_actorTable[argStack[-4] - 1],
                g_actorTable[argStack[-3] - 1], g_actorTable[argStack[-2] - 1], g_actorTable[argStack[-1] - 1]);
}

/**
 * @note Address: 0x8002D9D4
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets the stack[-2] black hole's launch speed to stack[-1].
 */
void OpSetBlackHoleLaunchSpeed(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetBlackHoleLaunchSpeed((Actor *) argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002D9B4
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Calls ResetTimedEventLog.
 */
void ForwardVoidCallToResetTimedEventLog(KeroFiber *record, void *stack) {
    ResetTimedEventLog();
}

/**
 * @note Address: 0x8002D948
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AddBlackHoleIdleFramePair with the actors in slots stack[-3] and
 * stack[-2] and stack[-1] frames in seconds (1/30 s).
 *
 * Not byte-identical: same residual as OpAppendPairedTimedEvent1.
 */
void OpAddBlackHoleIdleFramePair(KeroFiber *record, void *stack) {

    s32 *argStack = (s32 *) stack;

    AddBlackHoleIdleFramePair(g_actorTable[argStack[-3] - 1], g_actorTable[argStack[-2] - 1], (1.0f / 30.0f) * (f32) argStack[-1]);
}

/**
 * @note Address: 0x8002D8DC
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendPairedTimedEvent1 with the actors in slots stack[-3] and
 * stack[-2] and stack[-1] frames in seconds (1/30 s).
 *
 * Not byte-identical: retail loads the 1/30 constant before the slot
 * lookups (scheduling).
 */
void OpAppendPairedTimedEvent1(KeroFiber *record, void *stack) {

    s32 *argStack = (s32 *) stack;

    AppendPairedTimedEvent1(g_actorTable[argStack[-3] - 1], g_actorTable[argStack[-2] - 1], (1.0f / 30.0f) * (f32) argStack[-1]);
}

/**
 * @note Address: 0x8002D880
 * @note Size: 0x5C
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitMeteorCrater for the actors in slots stack[-2] and stack[-3],
 * with the float stack[-1].
 */
void OpInitMeteorCrater(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) InitMeteorCrater(ActorInSlot(argStack[-2]), ActorInSlot(argStack[-3]), *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002D850
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Calls SetMeteorCraterLaunch on the stack[-3] actor with stack[-2] and the
 * float stack[-1].
 */
void OpSetMeteorCraterLaunch(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetMeteorCraterLaunch((Actor *) stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002D81C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns GetMeteorCraterMeteor for the stack[-1] actor.
 */
void OpGetMeteorCraterMeteor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetMeteorCraterMeteor((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D7E8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns ClassifySlotHeight for the stack[-1] actor.
 */
void OpClassifySlotHeight(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = ClassifySlotHeight((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D778
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * Returns InitExplosion for parent stack[-6] and actor stack[-5], with
 * template resource stack[-4] and position (stack[-3], stack[-2],
 * stack[-1]).
 */
void OpInitExplosion(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec pos;

    pos.x = *(f32 *) &argStack[-3];
    pos.y = *(f32 *) &argStack[-2];
    pos.z = *(f32 *) &argStack[-1];

    record->result = (s32) InitExplosion((Actor *) argStack[-6], (Actor *) argStack[-5],
                                  (ExplosionTemplate *) GetKeroResource(record->vm, argStack[-4]), &pos);
}

/**
 * @note Address: 0x8002D750
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Makes the stack[-1] actor an alpha follower of the stack[-2] owner
 * (LinkAlphaFollower).
 */
void OpLinkAlphaFollower(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    LinkAlphaFollower((Actor *) stack[-2], (Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D730
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Clears every weighted roll table.
 */
void OpClearWeightedRollTables(KeroFiber *record, void *stack) {
    ClearWeightedRollTables();
}

/**
 * @note Address: 0x8002D700
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Adds outcome stack[-2] with weight stack[-1] to weighted table stack[-3].
 */
void OpAddWeightedRollOutcome(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AddWeightedRollOutcome(stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002D6E0
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Calls EmptyOp348Body, which does nothing.
 */
void OpEmpty348(KeroFiber *record, void *stack) {
    EmptyOp348Body();
}

/**
 * @note Address: 0x8002D6AC
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns a roll of weighted table stack[-1] (RollWeightedTable).
 */
void OpRollWeightedTable(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = RollWeightedTable(stack[-1]);
}

/**
 * @note Address: 0x8002D68C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Calls SpawnGimmickModels.
 */
void OpSpawnGimmickModels(KeroFiber *record, void *stack) {
    SpawnGimmickModels();
}

/**
 * @note Address: 0x8002D624
 * @note Size: 0x68
 * @note Match: 100% (fuzzy)
 *
 * stack[0] is the argument count. With 2, sets up the actor in slot
 * stack[-2] as a mystery space without a decal (InitMysterySpaceNoDecal);
 * with 3, sets up the actor in slot stack[-3] linked to the one in slot
 * stack[-2] (InitMysterySpace). Both get the float stack[-1].
 *
 * stack[0] is read at each compare rather than cached, to match retail's
 * register allocation.
 */
void OpInitMysterySpace(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    s32 idx1 = stack[-2];
    f32 dead = *(f32 *) &stack[-1];
    Actor *v1 = g_actorTable[idx1 - 1];

    if (stack[0] == 2) {
        InitMysterySpaceNoDecal(v1, dead);
    } else if (stack[0] == 3) {
        Actor *v2 = g_actorTable[stack[-3] - 1];

        InitMysterySpace(v2, v1, dead);
    }
}

/**
 * @note Address: 0x8002D5FC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Calls SetMysterySpacePrize(stack[-2], stack[-1]).
 */
void OpSetMysterySpacePrize(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetMysterySpacePrize(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002D5C8
 * @note Size: 0x34
 *
 * Returns the stack[-1] mystery space's kind.
 */
void OpGetMysterySpaceKind(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetMysterySpaceKind((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D5A0
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets the stack[-2] mystery space's bob mode to stack[-1].
 */
void OpSetMysterySpaceBobMode(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetMysterySpaceBobMode((void *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002D570
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Calls SetActorPosFromExtraData with source stack[-3], dest stack[-2] and
 * lift stack[-1].
 */
void OpSetActorPosFromExtraData(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorPosFromExtraData((Actor *) stack[-3], (Actor *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002D530
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Returns the stack[-1] mystery space's radius, truncated to an integer.
 */
void OpGetMysterySpaceRadius(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) GetMysterySpaceRadius((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D50C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Makes the stack[-1] actor a turning actor (InitCraneArm).
 */
void OpInitCraneArm(KeroFiber *unused, void *ctx) {
    InitCraneArm(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D4E8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Puts the stack[-1] turning actor back to its saved orientation and stops
 * it (ResetCraneArm).
 */
void OpResetCraneArm(KeroFiber *unused, void *ctx) {
    ResetCraneArm(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D4C4
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Starts the stack[-1] turning actor turning (StartCraneArm).
 */
void OpStartCraneArm(KeroFiber *unused, void *ctx) {
    StartCraneArm(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D488
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Shakes the active view (StartSceneViewShake) with tag stack[-4] and the
 * right and up amplitudes and duration stack[-3..-1].
 */
void OpStartSceneViewShake(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    StartSceneViewShake(g_scene->activeView, argStack[-4], *(f32 *) &argStack[-3], *(f32 *) &argStack[-2],
                *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002D474
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Sets the active scene view's duelOrbit to stack[-1].
 */
void OpSetViewDuelOrbit(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    g_scene->activeView->duelOrbit = *(s32 *) (end - 4);
}

/**
 * @note Address: 0x8002D464
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Returns g_levelData->activePlayer.
 */
void OpGetActivePlayer(KeroFiber *dest, void *stack) {
    dest->result = g_levelData->activePlayer;
}

/**
 * @note Address: 0x8002D440
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Makes the stack[-1] actor a Bubble Post (InitBubblePost).
 */
void OpInitBubblePost(KeroFiber *unused, void *ctx) {
    InitBubblePost(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D420
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Clears the Bubble Post list and its toggle (ClearBubblePosts).
 */
void OpClearBubblePosts(KeroFiber *record, void *stack) {
    ClearBubblePosts();
}

/**
 * @note Address: 0x8002D3EC
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Calls ResetSwitchList with the actors stack[-4..-1].
 */
void OpResetSwitchList(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    ResetSwitchList((Actor *) argStack[-4], (Actor *) argStack[-3], (Actor *) argStack[-2], (Actor *) argStack[-1]);
}

/**
 * @note Address: 0x8002D3C4
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Calls InitSwitch with the stack[-2] owner and the stack[-1]
 * partner.
 */
void OpInitSwitch(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitSwitch((Actor *) stack[-2], (Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D39C
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Has the stack[-2] carrier try to pick up the stack[-1] item
 * (TryPickUpItem).
 */
void OpTryPickUpItem(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TryPickUpItem((Actor *) stack[-2], (Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002D350
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Gives the stack[-3] actor's particle task stack[-2] a spin of stack[-1]
 * degrees (stored in rollSpread as radians) and the SpinParticleEaseOut
 * hook; does nothing if the actor or the task is NULL.
 */
void OpSetTaskParticleSpin(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *iterBase = (Actor *) argStack[-3];
    ParticleTask *task;

    if (iterBase == NULL) {
        return;
    }

    task = iterBase->particleTasks[argStack[-2]];
    if (task == NULL) {
        return;
    }

    task->rollSpread = 3.1415927f * *(f32 *) &argStack[-1] / 180.0f;
    *(void **) &task->hook = (void *) SpinParticleEaseOut;
}

/**
 * @note Address: 0x8002D32C
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Sets the hook of the stack[-2] actor's particle task stack[-1] to
 * InterpolateEasedValue, without a NULL check.
 */
void OpInstallEasedValueInterpolator(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ParticleTask **channels = ((Actor *) stack[-2])->particleTasks;
    ParticleTask *target = channels[stack[-1]];

    *(void **) &target->hook = (void *) InterpolateEasedValue;
}

/**
 * @note Address: 0x8002D034
 * @note Size: 0x2F8
 * @note Match: 97.55% (fuzzy)
 *
 * Turns the spawn velocities of the stack[-6] actor's particle task
 * stack[-4] (-1: all four) by the angles stack[-3..-1] in degrees, and sets
 * PARTICLE_TASK_ROTATE_VELOCITY. For all four, it rotates about the
 * stack[-5] actor's rot axes (AxisAngleToMtx44), read even when that actor
 * is NULL; for one task, it uses RotXToMtx44/RotYToMtx44/RotZToMtx44. Does
 * nothing for a NULL stack[-6].
 *
 * NonMatching: register allocation across axisBase/iter/task, and 4 bytes
 * of length. Each path is duplicated on stack[-5] as in retail; `mtx` is an
 * AlignedMtx44 to reproduce retail's realigned stack frame.
 */
void OpApplyAxisAngleRotationToTaskSlots(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *iterBase = (Actor *) argStack[-6];
    Actor *axisBase = (Actor *) argStack[-5];
    s32 selector = argStack[-4];
    AlignedMtx44 mtx;

    if (iterBase == NULL) {
        return;
    }

    if (selector == -1) {
        s32 i;
        Actor *iter = iterBase;

        if (axisBase != NULL) {
            for (i = 0; i < 4; i++) {
                ParticleTask *task = iter->particleTasks[0];

                if (task != NULL) {
                    AxisAngleToMtx44(mtx.m, &axisBase->rot[0], PI_F * *(f32 *) &argStack[-3] / 180.0f);
                    ConcatMtx44(task->transform, task->transform, mtx.m);
                    AxisAngleToMtx44(mtx.m, &axisBase->rot[1], PI_F * *(f32 *) &argStack[-2] / 180.0f);
                    ConcatMtx44(task->transform, task->transform, mtx.m);
                    AxisAngleToMtx44(mtx.m, &axisBase->rot[2], PI_F * *(f32 *) &argStack[-1] / 180.0f);
                    ConcatMtx44(task->transform, task->transform, mtx.m);
                    task->flags |= PARTICLE_TASK_ROTATE_VELOCITY;
                }
                iter = (Actor *) ((u8 *) iter + 4);
            }
        } else {
            iter = iterBase;
            for (i = 0; i < 4; i++) {
                ParticleTask *task = iter->particleTasks[0];

                if (task != NULL) {
                    AxisAngleToMtx44(mtx.m, &axisBase->rot[0], PI_F * *(f32 *) &argStack[-3] / 180.0f);
                    ConcatMtx44(task->transform, task->transform, mtx.m);
                    AxisAngleToMtx44(mtx.m, &axisBase->rot[1], PI_F * *(f32 *) &argStack[-2] / 180.0f);
                    ConcatMtx44(task->transform, task->transform, mtx.m);
                    AxisAngleToMtx44(mtx.m, &axisBase->rot[2], PI_F * *(f32 *) &argStack[-1] / 180.0f);
                    ConcatMtx44(task->transform, task->transform, mtx.m);
                    task->flags |= PARTICLE_TASK_ROTATE_VELOCITY;
                }
                iter = (Actor *) ((u8 *) iter + 4);
            }
        }
        return;
    }

    if (axisBase != NULL) {
        ParticleTask *task = iterBase->particleTasks[selector];

        if (task != NULL) {
            RotXToMtx44(mtx.m, PI_F * *(f32 *) &argStack[-3] / 180.0f);
            RotYToMtx44(mtx.m, PI_F * *(f32 *) &argStack[-2] / 180.0f);
            RotZToMtx44(mtx.m, PI_F * *(f32 *) &argStack[-1] / 180.0f);
            ConcatMtx44(task->transform, task->transform, mtx.m);
            task->flags |= PARTICLE_TASK_ROTATE_VELOCITY;
        }
    } else {
        ParticleTask *task = iterBase->particleTasks[selector];

        if (task != NULL) {
            RotXToMtx44(mtx.m, PI_F * *(f32 *) &argStack[-3] / 180.0f);
            RotYToMtx44(mtx.m, PI_F * *(f32 *) &argStack[-2] / 180.0f);
            RotZToMtx44(mtx.m, PI_F * *(f32 *) &argStack[-1] / 180.0f);
            ConcatMtx44(task->transform, task->transform, mtx.m);
            task->flags |= PARTICLE_TASK_ROTATE_VELOCITY;
        }
    }
}

/**
 * @note Address: 0x8002CFF4
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 *
 * Blends the active view's camera from the stack[-5] actor to the stack[-4]
 * target (StartCameraBlendBetweenEyes), with near and far distance and
 * duration stack[-3..-1].
 */
void OpStartCameraBlendBetweenEyes(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    StartCameraBlendBetweenEyes(g_scene->activeView, (Actor *) argStack[-5], (Actor *) argStack[-4], *(f32 *) &argStack[-3],
                *(f32 *) &argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002CFA8
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Starts the active view's duel camera (StartSceneViewDuel): target
 * stack[-8], partner stack[-7], radius, angle, height, lift and blend
 * stack[-6..-2], keep-view flag stack[-1].
 */
void OpStartSceneViewDuel(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    StartSceneViewDuel(g_scene->activeView, (Actor *) argStack[-8], (Actor *) argStack[-7], *(f32 *) &argStack[-6],
                *(f32 *) &argStack[-5], *(f32 *) &argStack[-4], *(f32 *) &argStack[-3], *(f32 *) &argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002CF84
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Returns the stack[-1] actor's vecB.x, truncated to an integer.
 */
void OpExtraDataFloatField0x2C(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *actor = (Actor *) stack[-1];
    dest->result = (s32) actor->vecB.x;
}

/**
 * @note Address: 0x8002CF18
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * Calls SetSceneViewLookAt on the active view with stack[-8], stack[-7] and
 * the points (stack[-6..-4]) and (stack[-3..-1]).
 */
void OpSetSceneViewLookAt(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec v1, v2;

    v1.x = *(f32 *) &argStack[-6];
    v1.y = *(f32 *) &argStack[-5];
    v1.z = *(f32 *) &argStack[-4];
    v2.x = *(f32 *) &argStack[-3];
    v2.y = *(f32 *) &argStack[-2];
    v2.z = *(f32 *) &argStack[-1];

    SetSceneViewLookAt(g_scene->activeView, argStack[-8], argStack[-7], &v1, &v2);
}

/**
 * @note Address: 0x8002CEE4
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Returns GetActorExtraDataIntField0x24 for the stack[-1] actor.
 */
void OpGetActorExtraDataIntField0x24(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetActorExtraDataIntField0x24((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002CEB0
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Starts scene view stack[-2] for the stack[-3] owner (StartSceneView),
 * copying the camera when stack[-1] is set.
 */
void OpStartSceneView(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    StartSceneView(g_scene, (Actor *) stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002CE7C
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Hands scene view stack[-2] over to the stack[-3] actor
 * (HandOverSceneView), copying the camera when stack[-1] is set.
 */
void OpHandOverSceneView(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    HandOverSceneView(g_scene, (Actor *) stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002CE48
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Returns the level's effect actor stack[-1], made on first use.
 */
void OpGetLevelEffectActor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) GetLevelEffectActor(stack[-1]);
}

/**
 * @note Address: 0x8002CE14
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Starts the active view's close orbit camera around the stack[-1] actor;
 * does nothing for NULL.
 */
void OpStartCloseOrbitCamera(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (stack[-1] != 0) {
        StartSceneViewCloseOrbit(g_scene->activeView, (Actor *) stack[-1]);
    }
}

/**
 * @note Address: 0x8002CDD0
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitLaunchPad for the stack[-4] actor with the float stack[-3]
 * and the yaw and pitch stack[-2] and stack[-1].
 */
void OpInitLaunchPad(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) InitLaunchPad((Actor *) argStack[-4], *(f32 *) &argStack[-3], argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002CDA0
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AddLaunchPadPart with stack[-3], stack[-2] and the float stack[-1].
 */
void OpAddLaunchPadPart(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AddLaunchPadPart(stack[-3], stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002CD78
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Sets the stack[-2] launch pad's range to stack[-1].
 */
void OpSetLaunchPadRange(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetLaunchPadRange((Actor *) argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002CD18
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Returns component stack[-1] (0 x, 1 y, 2 z) of scene view stack[-2]'s
 * camera eye as raw float bits; any other component leaves the result
 * unchanged.
 */
void OpGetSceneElementField0x70Component(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 index = argStack[-2];
    s32 code = argStack[-1];
    SceneView *base = &g_scene->views[index];

    switch (code) {
        case 0:
            record->result = *(s32 *) &base->camera.eye.x;
            break;
        case 1:
            record->result = *(s32 *) &base->camera.eye.y;
            break;
        case 2:
            record->result = *(s32 *) &base->camera.eye.z;
            break;
    }
}

/**
 * @note Address: 0x8002CCE4
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Calls InitElevator on the stack[-4] actor with angle stack[-3] and the
 * floats stack[-2] and stack[-1].
 */
void OpInitElevator(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitElevator((Actor *) stack[-4], stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002CCA4
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 *
 * Adds (stack[-3], stack[-2], stack[-1]) as the stack[-4] elevator's next
 * waypoint.
 */
void OpAppendElevatorWaypoint(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec pos;

    pos.x = *(f32 *) &argStack[-3];
    pos.y = *(f32 *) &argStack[-2];
    pos.z = *(f32 *) &argStack[-1];

    AppendElevatorWaypoint((Actor *) argStack[-4], &pos);
}

/**
 * @note Address: 0x8002CC58
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Moves the stack[-5] actor to the stack[-4] actor's position plus
 * (stack[-3], stack[-2], stack[-1]); does nothing if either is NULL.
 */
void OpPlaceActorAtOffset(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *src = (Actor *) argStack[-4];
    Actor *dst = (Actor *) argStack[-5];

    if (src == NULL) {
        return;
    }
    if (dst == NULL) {
        return;
    }

    dst->pos.x = src->pos.x + *(f32 *) &argStack[-3];
    dst->pos.y = src->pos.y + *(f32 *) &argStack[-2];
    dst->pos.z = src->pos.z + *(f32 *) &argStack[-1];
}

/**
 * @note Address: 0x8002CB9C
 * @note Size: 0xBC
 * @note Match: 100.00% (fuzzy)
 *
 * If the stack[-1] actor is non-NULL, allocates a particle task with no
 * tick (stride 0x70) of stack[-3] particles at the stack[-5] actor's
 * position, stores it in that actor's particleTasks[stack[-4]], applies
 * spawn template resource stack[-2], and binds it to the actor. Uses the
 * stack[-1] actor's shape texture when vertexArray is 0, and sets kind 0xF.
 */
void OpAllocTaskAndApplySpawnTemplate(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *base = (Actor *) argStack[-5];
    s32 index = argStack[-4];
    Actor *actor = (Actor *) argStack[-1];

    if (actor != NULL) {
        ParticleTask *task = AllocTask(argStack[-3], &base->pos, NULL, 0, 0x70);

        *(void **) ((u8 *) base + 0x68 + index * 4) = task;

        if (task != NULL) {
            ApplySpawnTemplateToTask(task, GetKeroResource(record->vm, argStack[-2]));
            task->bounds = base;

            if (task->vertexArray == 0) {
                u16 idx = actor->shapeIndex;
                ShapeRecord *shape = g_scene->shapeTable->entries[idx].shape;

                task->textureName = shape->firstPrimitive.textureId;
            }
            task->kind = 0xF;
        }
    }
}

/**
 * @note Address: 0x8002CA48
 * @note Size: 0x154
 * @note Match: 100.00% (fuzzy)
 *
 * If the stack[-1] actor is non-NULL, allocates a quad particle task
 * (UpdateQuadParticleEmitter, StepQuadParticles, stride 0x5C) of stack[-3]
 * particles at the stack[-5] actor's position, stores it in that actor's
 * particleTasks[stack[-4]], and fills it from QuadParticleTemplate resource
 * stack[-2] (rolls in radians): table 2, textured from the stack[-1]
 * actor's shape, kind 0x10.
 *
 * Not byte-identical: retail hoists the `li r0,0x10` for `kind` between the
 * PI_F/180 loads. `k2` is declared in the outer block to match retail's
 * float registers.
 */
void OpSpawnQuadParticleTask(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *base = (Actor *) argStack[-5];
    s32 index = argStack[-4];
    Actor *actor = (Actor *) argStack[-1];

    if (actor != NULL) {
        f32 k2;
        QuadParticleTask *task = AllocTask(argStack[-3], &base->pos, UpdateQuadParticleEmitter, (s32) StepQuadParticles, 0x5C);

        *(void **) ((u8 *) base + 0x68 + index * 4) = task;

        if (task != NULL) {
            QuadParticleTemplate *tmpl;
            f32 k1;

            task->table = 2;

            tmpl = GetKeroResource(record->vm, argStack[-2]);

            task->emitRate = tmpl->emitRate;
            k1 = PI_F;
            k2 = 180.0f;
            task->life = tmpl->life;
            task->lifeSpread = tmpl->lifeSpread;
            task->cone = tmpl->cone;
            task->field58 = tmpl->field14;
            task->speed = tmpl->speed;
            task->speedEnd = tmpl->speedEnd;
            task->gravity = tmpl->gravity;
            task->gravityEnd = tmpl->gravityEnd;
            task->size = tmpl->size;
            task->sizeEnd = tmpl->sizeEnd;
            task->roll = k1 * tmpl->roll / k2;
            task->rollSpread = k1 * tmpl->rollSpread / k2;
            task->alpha = tmpl->alpha;
            task->alphaSpread = tmpl->alphaSpread;
            task->alphaEnd = tmpl->alphaEnd;
            task->vertexArray = (u16) tmpl->vertexArray;
            task->bounds = base;

            {
                u16 idx = actor->shapeIndex;
                ShapeRecord *shape = g_scene->shapeTable->entries[idx].shape;

                task->textureName = shape->firstPrimitive.textureId;
            }
            task->kind = 0x10;
        }
    }
}

/**
 * @note Address: 0x8002C990
 * @note Size: 0xB8
 * @note Match: 97.87% (fuzzy)
 *
 * ORs stack[-1] into the drawFlags of the stack[-3] actor's quad particle
 * task stack[-2] (-1: all four); does nothing for a NULL actor.
 *
 * NonMatching: register allocation only. The second pair is reached by
 * advancing `pair` by 8, as retail addresses it.
 */
void OpSetTaskDrawFlags(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    Actor *base = (Actor *) stack[-3];
    s32 index;
    QuadParticleTask *target;

    if (base == NULL) {
        return;
    }

    index = stack[-2];

    if (index == -1) {
        void **pair = (void **) base->particleTasks;

        target = pair[0];
        if (target != NULL) {
            target->drawFlags |= stack[-1];
        }
        target = pair[1];
        if (target != NULL) {
            target->drawFlags |= stack[-1];
        }

        pair = (void **) ((u8 *) pair + 8);

        target = pair[0];
        if (target != NULL) {
            target->drawFlags |= stack[-1];
        }
        target = pair[1];
        if (target != NULL) {
            target->drawFlags |= stack[-1];
        }
    } else {
        target = (QuadParticleTask *) base->particleTasks[index];
        if (target != NULL) {
            target->drawFlags |= stack[-1];
        }
    }
}

/**
 * @note Address: 0x8002C82C
 * @note Size: 0x164
 * @note Match: 100.00% (fuzzy)
 *
 * If the stack[-1] actor is non-NULL, allocates a quad particle task
 * (UpdateQuadParticleEmitter, StepQuadParticles, stride 0x5C) of stack[-3]
 * particles at the stack[-5] actor's position, stores it in that actor's
 * particleTasks[stack[-4]], and fills it from QuadParticleTemplate resource
 * stack[-2] (rolls in radians): animated (table 3, 6 frame rows, delay 2),
 * textured from the stack[-1] actor's shape, kind 0x10.
 *
 * Not byte-identical: retail hoists the `li r0,0x10` for `kind` between the
 * PI_F/180 loads. `k2` is declared in the outer block to match retail's
 * float registers.
 */
void OpAllocTaskAndApplyExtendedSpawnFields1(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *base = (Actor *) argStack[-5];
    s32 index = argStack[-4];
    Actor *actor = (Actor *) argStack[-1];

    if (actor != NULL) {
        f32 k2;
        QuadParticleTask *task = AllocTask(argStack[-3], &base->pos, UpdateQuadParticleEmitter, (s32) StepQuadParticles, 0x5C);

        *(void **) ((u8 *) base + 0x68 + index * 4) = task;

        if (task != NULL) {
            QuadParticleTemplate *tmpl;
            f32 k1;

            task->table = 3;
            task->frameRows = 6;
            task->frameDelay = 2;

            tmpl = GetKeroResource(record->vm, argStack[-2]);

            task->emitRate = tmpl->emitRate;
            k1 = PI_F;
            k2 = 180.0f;
            task->life = tmpl->life;
            task->lifeSpread = tmpl->lifeSpread;
            task->cone = tmpl->cone;
            task->field58 = tmpl->field14;
            task->speed = tmpl->speed;
            task->speedEnd = tmpl->speedEnd;
            task->gravity = tmpl->gravity;
            task->gravityEnd = tmpl->gravityEnd;
            task->size = tmpl->size;
            task->sizeEnd = tmpl->sizeEnd;
            task->roll = k1 * tmpl->roll / k2;
            task->rollSpread = k1 * tmpl->rollSpread / k2;
            task->alpha = tmpl->alpha;
            task->alphaSpread = tmpl->alphaSpread;
            task->alphaEnd = tmpl->alphaEnd;
            task->vertexArray = (u16) tmpl->vertexArray;
            task->bounds = base;

            {
                u16 idx = actor->shapeIndex;
                ShapeRecord *shape = g_scene->shapeTable->entries[idx].shape;

                task->textureName = shape->firstPrimitive.textureId;
            }
            task->kind = 0x10;
        }
    }
}

/**
 * @note Address: 0x8002C76C
 * @note Size: 0xC0
 * @note Match: 100.00% (fuzzy)
 *
 * When stack[-4] is 0, sets the cone of the stack[-3] owner's task
 * stack[-2] (-1: all four) to stack[-1].
 */
void OpSetTaskCone(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                switch (stack[-4]) {
                case 0:
                    owner->tasks[i]->cone = value;
                    break;
                }
            }
        }
    } else if (owner->tasks[index] != NULL) {
        switch (stack[-4]) {
        case 0:
            owner->tasks[index]->cone = value;
            break;
        }
    }
}

/**
 * @note Address: 0x8002C630
 * @note Size: 0x13C
 * @note Match: 99.62% (fuzzy)
 *
 * Allocates a particle task (UpdateParticleBoxEmitter, stride 0x70) of
 * stack[-2] particles at the stack[-4] actor's position, stores it in that
 * actor's particleTasks[stack[-3]], and applies spawn template resource
 * stack[-1] and binds it to the actor. If the stack[-5] actor is non-NULL,
 * sets the task's prevPos to (scale.x * X extent, 1.0, scale.z * Z extent)
 * of that actor (even when the allocation failed) and copies its pos and
 * rot to the stack[-4] actor.
 *
 * NonMatching: scheduling of the extent math around the 1.0f load, and the
 * rot copy's load/store pairing.
 */
void OpAllocTaskWithRateBlockAndSpawnTemplate(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *base = (Actor *) argStack[-4];
    s32 index = argStack[-3];
    ParticleTask *task = AllocTask(argStack[-2], &base->pos, UpdateParticleBoxEmitter, 0, 0x70);
    void *src;

    *(void **) ((u8 *) base + 0x68 + index * 4) = task;

    if (task != NULL) {
        ApplySpawnTemplateToTask(task, GetKeroResource(record->vm, argStack[-1]));
        task->bounds = base;
    }

    src = (void *) argStack[-5];
    if (src != NULL) {
        Actor *s = (Actor *) src;
        f32 v2c = s->extentMax.x;
        f32 v20 = s->extentMin.x;
        f32 v68 = s->scale.x;
        f32 diff1 = v2c - v20;
        f32 v34 = s->extentMax.z;
        f32 v28 = s->extentMin.z;
        f32 v70 = s->scale.z;
        f32 rate1 = v68 * diff1;
        f32 c = 1.0f;
        f32 diff2 = v34 - v28;

        task->prevPos.x = rate1;

        {
            f32 rate2 = v70 * diff2;

            task->prevPos.y = c;
            task->prevPos.z = rate2;
        }

        base->pos = s->pos;
        base->rot[0] = s->rot[0];
        base->rot[1] = s->rot[1];
        base->rot[2] = s->rot[2];
    }
}

/**
 * @note Address: 0x8002C5FC
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Calls ProjectActorDecal with the scene's octree, stack[-2] and the float
 * stack[-1].
 *
 * NonMatching: 4 bytes longer than retail; not investigated.
 */
void OpProjectActorDecal(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ProjectActorDecal((void *) g_scene->octree, (void *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002C5C0
 * @note Size: 0x3C
 * @note Match: 100.00% (fuzzy)
 *
 * Fades scene light stack[-4]'s intensity from stack[-3] to stack[-2] over
 * duration stack[-1].
 */
void OpStartSceneLightFade(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    StartSceneLightFade(g_scene->lights, argStack[-4], *(f32 *) &argStack[-3], *(f32 *) &argStack[-2],
                        *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002C594
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Restores scene light stack[-1]'s full-intensity color.
 */
void OpRestoreSceneLightColor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    RestoreSceneLightColor(g_scene->lights, stack[-1]);
}

/**
 * @note Address: 0x8002C560
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitWaterSplash for the stack[-1] node.
 */
void OpInitWaterSplash(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitWaterSplash((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002C52C
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Calls AppendWaterSplashFrame with stack[-4..-1].
 */
void OpAppendWaterSplashFrame(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    AppendWaterSplashFrame(stack[-4], stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002C4E8
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * Calls StartWaterSplash on the stack[-5] actor with parent stack[-4] and
 * offset (stack[-3], stack[-2], stack[-1]).
 */
void OpStartWaterSplash(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec pos;

    pos.x = *(f32 *) &argStack[-3];
    pos.y = *(f32 *) &argStack[-2];
    pos.z = *(f32 *) &argStack[-1];

    StartWaterSplash((Actor *) argStack[-5], (Actor *) argStack[-4], &pos);
}

/**
 * @note Address: 0x8002C4B0
 * @note Size: 0x38
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitSquareTarget for the stack[-2] actor with stack[-1].
 */
void OpInitSquareTarget(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitSquareTarget((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002C454
 * @note Size: 0x5C
 * @note Match: 100.00% (fuzzy)
 *
 * Returns whether the stack[-1] actor is within radius stack[-2] of
 * (stack[-4], 0, stack[-3]) in the stack[-5] node's local space.
 *
 * Not byte-identical: retail loads the 0.0f constant one instruction
 * earlier (scheduling).
 */
void OpIsInLocalRadius(KeroFiber *record, void *stack) {
    f32 y = 0.0f;
    s32 *argStack = (s32 *) stack;
    Vec pos;

    pos.x = *(f32 *) &argStack[-4];
    pos.y = y;
    pos.z = *(f32 *) &argStack[-3];

    record->result = IsInLocalRadius((Actor *) argStack[-5], &pos, *(f32 *) &argStack[-2], (Actor *) argStack[-1]);
}

/**
 * @note Address: 0x8002C3EC
 * @note Size: 0x68
 * @note Match: 100.00% (fuzzy)
 *
 * Returns whether the stack[-1] actor is in the XZ box (min/max X, min/max
 * Z: stack[-5..-2]) around (stack[-7], 0, stack[-6]) in the stack[-8]
 * node's local space.
 *
 * Not byte-identical: retail loads the 0.0f constant before the four floats
 * (scheduling).
 */
void OpIsInLocalBox(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Vec pos;
    f32 b = *(f32 *) &argStack[-5];
    f32 c = *(f32 *) &argStack[-4];
    f32 d = *(f32 *) &argStack[-3];
    f32 e = *(f32 *) &argStack[-2];

    pos.x = *(f32 *) &argStack[-7];
    pos.y = 0.0f;
    pos.z = *(f32 *) &argStack[-6];

    record->result = IsInLocalBox((Actor *) argStack[-8], &pos, b, c, d, e, (Actor *) argStack[-1]);
}

/**
 * @note Address: 0x8002C3C4
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Gives the stack[-2] square target the stack[-1] bonus bubble
 * (SetSquareTargetBubble).
 */
void OpSetSquareTargetBubble(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetSquareTargetBubble((Actor *) stack[-2], (Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002C33C
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Makes the stack[-2] actor an event bonus bubble (code 0x42). A nonzero stack[-1] becomes its
 * points; with bit 0x8000 set, the low 15 bits are stored and multiplier is
 * set to 1. Does nothing for a NULL actor.
 */
void OpInitEventBonusBubble(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *actor = (Actor *) argStack[-2];
    s32 flags;

    if (actor == NULL) {
        return;
    }

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_EVENT_BONUS_BUBBLE);

    flags = argStack[-1];
    if (flags != 0) {
        if (flags & 0x8000) {
            ((BonusBubbleExtraData *) actor->extraData)->points = flags & 0x7FFF;
            ((BonusBubbleExtraData *) actor->extraData)->multiplier = 1;
        } else {
            ((BonusBubbleExtraData *) actor->extraData)->points = (u16) flags;
        }
    }
}

/**
 * @note Address: 0x8002C308
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Sets LEVEL_FLAG_SCRIPT_CAMERA in g_levelData->flags when stack[-1] is
 * nonzero, and clears it otherwise.
 */
void OpSetScriptCamera(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (stack[-1] != 0) {
        g_levelData->flags |= LEVEL_FLAG_SCRIPT_CAMERA;
    } else {
        g_levelData->flags &= ~LEVEL_FLAG_SCRIPT_CAMERA;
    }
}

/**
 * @note Address: 0x8002C2D8
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Settles the stack[-1] actor onto the ground at its own position
 * (SettleYOnGround); does nothing for NULL.
 */
void OpSettleYOnGround(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *ctx = (void *) stack[-1];

    if (ctx != NULL) {
        SettleYOnGround((Actor *) ctx, &((Actor *) ctx)->pos);
    }
}

/**
 * @note Address: 0x8002C2A8
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Returns the current language (GetLanguage).
 */
void SetResultToCurrentLanguage(KeroFiber *dest, void *stack) {
    dest->result = GetLanguage();
}

/**
 * @note Address: 0x8002C274
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Returns AllocChildActorWithShapeRecordBuffer for the stack[-1] parent.
 */
void OpAllocChildActorWithShapeRecordBuffer(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) AllocChildActorWithShapeRecordBuffer((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002C250
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Calls ReleaseActorPoolNode on the stack[-1] node reference.
 */
void OpReleaseActorPoolNode(KeroFiber *unused, void *ctx) {
    ReleaseActorPoolNode((void **) *(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002C218
 * @note Size: 0x38
 * @note Match: 100.00% (fuzzy)
 *
 * Appends a motion frame to the stack[-4] actor: the stack[-3] actor's
 * shapeIndex as the frame, held stack[-2] seconds, with mode stack[-1].
 *
 * Not byte-identical: retail loads the float argument before the others
 * (scheduling).
 */
void OpAppendMotionFrame(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    AppendMotionFrame((void *) argStack[-4], ((Actor *) argStack[-3])->shapeIndex, *(f32 *) &argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002C1F0
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Calls SetActorExtraDataShortField0x28 with the stack[-2] actor and
 * stack[-1].
 */
void OpSetActorExtraDataShortField0x28(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorExtraDataShortField0x28((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002C1BC
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Returns AllocActorType8Kind12(stack[-1]).
 */
void OpAllocActorType8Kind12(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) AllocActorType8Kind12(stack[-1]);
}

/**
 * @note Address: 0x8002C198
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Calls ReleasePoolNodeFromScene(stack[-1]).
 */
void OpReleasePoolNodeFromScene(KeroFiber *unused, void *ctx) {
    ReleasePoolNodeFromScene(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002C110
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Sets the kind of the stack[-3] owner's task stack[-2] (-1: all four) to
 * stack[-1].
 */
void OpSetTaskField0C(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->kind = stack[-1];
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->kind = stack[-1];
    }
}

/**
 * @note Address: 0x8002C088
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Returns InitTinyTee for the stack[-11] actor with link stack[-10], event
 * stack[-9], child kind stack[-8], and the shapeIndex of each of the seven
 * actors stack[-7..-1].
 */
void OpInitTinyTee(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) InitTinyTee(
        (Actor *) argStack[-11], (Actor *) argStack[-10], argStack[-9], argStack[-8],
        ((Actor *) argStack[-7])->shapeIndex, ((Actor *) argStack[-6])->shapeIndex,
        ((Actor *) argStack[-5])->shapeIndex, ((Actor *) argStack[-4])->shapeIndex,
        ((Actor *) argStack[-3])->shapeIndex, ((Actor *) argStack[-2])->shapeIndex,
        ((Actor *) argStack[-1])->shapeIndex);
}

/**
 * @note Address: 0x8002C064
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Increments the stack[-1] actor's counter byte
 * (IncrementActorCounterByte0x32).
 */
void OpIncrementActorCounterByte0x32(KeroFiber *unused, void *ctx) {
    IncrementActorCounterByte0x32(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002C040
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Decrements the stack[-1] actor's counter byte
 * (DecrementActorCounterByte0x32).
 */
void OpDecrementActorCounterByte0x32(KeroFiber *unused, void *ctx) {
    DecrementActorCounterByte0x32(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002C00C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to OpAddActorCode1CLaunch
 * (game/OpAddActorCode1CLaunch.c) at a different target function,
 * including the dead first arg (r3 unused, real data is in r4).
 * Reached only through g_keroNatives, entry 264 (no direct
 * `bl` callers found anywhere else in the project).
 */
void OpAimTinyTeeLaunch(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    AimTinyTeeLaunch((void *) *(s32 *) (end - 0x14), *(f32 *) (end - 0x10), *(f32 *) (end - 0xC), *(f32 *) (end - 8), *(f32 *) (end - 4));
}

/**
 * @note Address: 0x8002BFDC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Sets the tiny tee stack[-4]'s launch spreads: aim (degrees) stack[-3],
 * speed stack[-2] and angle (degrees) stack[-1] (SetTinyTeeLaunchSpread).
 */
void OpSetTinyTeeLaunchSpread(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetTinyTeeLaunchSpread((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002BFA8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns how many tiny tees are chained after actor stack[-1]
 * (CountActorChainLength).
 */
void OpCountActorChainLength(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = CountActorChainLength((void *) stack[-1]);
}

/**
 * @note Address: 0x8002BF50
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Makes actor stack[-3] a Slimy (InitSlimy), its shape slots from resource
 * stack[-2] (past its 4-byte header) and its param stack[-1]; the result
 * is the actor.
 */
void OpInitSlimy(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitSlimy((Actor *) stack[-3], (SlimySlots *) ((u8 *) GetKeroResource(dest->vm, stack[-2]) + 4), stack[-1]);
}

/**
 * @note Address: 0x8002BF2C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Increments the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpIncrementActorCounterByte0x1D_1(KeroFiber *unused, void *ctx) {
    IncrementActorCounterByte0x1D_1(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BF08
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Decrements the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpDecrementActorCounterByte0x1D_1(KeroFiber *unused, void *ctx) {
    DecrementActorCounterByte0x1D_1(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BEE4
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Starts the Slimy stack[-1] animating to its first pose
 * (AnimateSlimyToFirstPose).
 */
void OpAnimateSlimyToFirstPose(KeroFiber *unused, void *ctx) {
    AnimateSlimyToFirstPose(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BEC0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Starts the Slimy stack[-1] animating to its second pose
 * (AnimateSlimyToSecondPose).
 */
void OpAnimateSlimyToSecondPose(KeroFiber *unused, void *ctx) {
    AnimateSlimyToSecondPose(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BE8C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns 1 if the Slimy stack[-1]'s state byte (extraData + 0x1C) is at
 * least 7, else 0 (IsSlimyInSecondPose).
 */
void OpIsSlimyInSecondPose(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = IsSlimyInSecondPose((void *) stack[-1]);
}

/**
 * @note Address: 0x8002BE4C
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Forwards 8 fields located immediately BEFORE `ctx` (an s32 at -0x20
 * followed by 7 floats spanning -0x1C..-4, i.e. the 0x20 bytes right before
 * this pointer) to SetSlimyLaunchParams (still auto-blob passthrough, not
 * independently landed) - same pattern as OpActivateView. Real
 * struct/field names unconfirmed - shape (id + 7 floats) suggests a
 * spawn/transform parameter block.
 */
void OpSetSlimyLaunchParams(KeroFiber *unused, void *ctx) {
    SetSlimyLaunchParams(*(s32 *) ((u8 *) ctx - 0x20),
                *(f32 *) ((u8 *) ctx - 0x1C),
                *(f32 *) ((u8 *) ctx - 0x18),
                *(f32 *) ((u8 *) ctx - 0x14),
                *(f32 *) ((u8 *) ctx - 0x10),
                *(f32 *) ((u8 *) ctx - 0xC),
                *(f32 *) ((u8 *) ctx - 8),
                *(f32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BE24
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets the Slimy actor stack[-2]'s body.unk5C to stack[-1]
 * (SetSlimyBounceSpeed).
 */
void OpSetSlimyBounceSpeed(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetSlimyBounceSpeed((Actor *) argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002BDCC
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Makes actor stack[-3] the Blizzard Monster (InitBlizzardMonster), its
 * shape slots from resource stack[-2] (past its 4-byte header) and its
 * param stack[-1]; the result is the actor.
 */
void OpInitBlizzardMonster(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitBlizzardMonster((Actor *) stack[-3], (ActorCode1CSlots *) ((u8 *) GetKeroResource(dest->vm, stack[-2]) + 4), stack[-1]);
}

/**
 * @note Address: 0x8002BDA8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Increments the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpIncrementActorCounterByte0x1D_5(KeroFiber *unused, void *ctx) {
    IncrementActorCounterByte0x1D_5(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BD84
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Decrements the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpDecrementActorCounterByte0x1D_5(KeroFiber *unused, void *ctx) {
    DecrementActorCounterByte0x1D_5(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BD50
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Real first arg (r3) is dead - unpacks 5 trailing fields from a
 * stack-relative request block ending at `end` (r4; an s32 at -0x14, then 4
 * f32s at -0x10/-0xC/-8/-4) and forwards them to AddActorCode1CLaunch - same shape as
 * OpSetSlimyLaunchParams (game/OpSetSlimyLaunchParams.c) and
 * OpAssignResultsPlaceBanners's cluster. AddActorCode1CLaunch not yet identified.
 */
void OpAddActorCode1CLaunch(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    AddActorCode1CLaunch(*(Actor **) (end - 0x14), *(f32 *) (end - 0x10), *(f32 *) (end - 0xC), *(f32 *) (end - 8), *(f32 *) (end - 4));
}

/**
 * @note Address: 0x8002BD20
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Sets the Blizzard Monster stack[-4]'s launch spreads: aim (degrees)
 * stack[-3], speed stack[-2] and angle (degrees) stack[-1].
 */
void OpSetActorSubStateAnglesAt0x80(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorSubStateAnglesAt0x80((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002BCF8
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Makes particle task stack[-1] of actor stack[-2] rotate its particles
 * about the emitter (SetParticleRotateHook).
 */
void OpSetParticleRotateHook(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetParticleRotateHook((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002BCB4
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Shatters actor stack[-5]'s shape into a particle burst
 * (SpawnMeshParticleBurstActor) with duration, speed, drag and gravity
 * stack[-4..-1]; the result is the burst actor.
 */
void OpSpawnMeshParticleBurstActor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnMeshParticleBurstActor((Actor *) stack[-5], *(f32 *) &stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002BCA0
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Real first arg (r3) is dead. Copies `end`-4's own +0x14 u16 field into
 * `end`-8's own +0x14 u16 field (both `end`-4/-8 are direct pointers here,
 * not a further +0x74 chase).
 */
void OpCopyActorSubStateField0x14(KeroFiber *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    *(u16 *) (*(u8 **) (end - 8) + 0x14) = *(u16 *) (*(u8 **) (end - 4) + 0x14);
}

/**
 * @note Address: 0x8002BC48
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Makes actor stack[-3] a Smushy (InitSmushy), its shapes from the render
 * slots in resource stack[-2] (past its 4-byte header) and its param
 * stack[-1]; the result is the actor.
 */
void OpInitSmushy(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitSmushy((Actor *) stack[-3], (s32 *) ((u8 *) GetKeroResource(dest->vm, stack[-2]) + 4), stack[-1]);
}

/**
 * @note Address: 0x8002BC24
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Increments the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpIncrementActorCounterByte0x1D_2(KeroFiber *unused, void *ctx) {
    IncrementActorCounterByte0x1D_2(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BC00
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Decrements the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpDecrementActorCounterByte0x1D_2(KeroFiber *unused, void *ctx) {
    DecrementActorCounterByte0x1D_2(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BBC8
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Spawns the Smushy's particle emitter under actor stack[-2] with
 * stack[-1] (SpawnSmushyEmitter); the result is the emitter.
 */
void OpSpawnSmushyEmitter(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnSmushyEmitter((Actor *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002BB9C
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Sets actor stack[-3]'s launch speed: horizontal stack[-2], vertical
 * (degrees) stack[-1] (SetProjectileVelocity).
 */
void OpSetProjectileVelocity(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetProjectileVelocity((Actor *) stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002BB6C
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Sets the Smushy stack[-4]'s spread: direction (degrees) stack[-3], speed
 * stack[-2] and angle (degrees) stack[-1] (SetActorSubStateAnglesAt0x44).
 */
void OpSetActorSubStateAnglesAt0x44(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorSubStateAnglesAt0x44((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002BB14
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Makes actor stack[-6] a cloud (InitCloud) with stack[-5], sequence order
 * stack[-4] and the shape indices of actors stack[-3], stack[-2] and
 * stack[-1]; the result is the actor.
 */
void OpInitCloud(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitCloud((Actor *) stack[-6], stack[-5], stack[-4],
        *(u16 *) ((u8 *) (void *) stack[-3] + 0x14),
        *(u16 *) ((u8 *) (void *) stack[-2] + 0x14),
        *(u16 *) ((u8 *) (void *) stack[-1] + 0x14));
}

/**
 * @note Address: 0x8002BAF0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Increments the byte at actor stack[-1]'s extraData + 0x1E.
 */
void OpIncrementActorCounterByte0x1E_1(KeroFiber *unused, void *ctx) {
    IncrementActorCounterByte0x1E_1(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BACC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Decrements the byte at actor stack[-1]'s extraData + 0x1E.
 */
void OpDecrementActorCounterByte0x1E_1(KeroFiber *unused, void *ctx) {
    DecrementActorCounterByte0x1E_1(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BA74
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Spawns an enlarged, flickering copy of actor stack[-3] with stack[-2]'s
 * param2 and textures from the render slots in resource stack[-1], past
 * its 4-byte header (SpawnScaledActorCopy); the result is the copy.
 */
void OpSpawnScaledActorCopy(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnScaledActorCopy((Actor *) stack[-3], (Actor *) stack[-2], (s32 *) ((u8 *) GetKeroResource(dest->vm, stack[-1]) + 4));
}

/**
 * @note Address: 0x8002BA20
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Spawns a code 0x0F actor for stack[-2] textured from the render slots in
 * resource stack[-1], past its 4-byte header
 * (SpawnActorCode0FWithTextures); the result is the actor.
 */
void OpSpawnActorCode0FWithTextures(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnActorCode0FWithTextures((Actor *) stack[-2], (s32 *) ((u8 *) GetKeroResource(dest->vm, stack[-1]) + 4));
}

/**
 * @note Address: 0x8002B9E0
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Spawns a copy of actor stack[-3] that remembers stack[-2] and stack[-1]
 * (SpawnActorCopy); the result is the copy.
 */
void OpSpawnActorCopy(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnActorCopy((Actor *) stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B9BC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Increments the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpIncrementActorCounterByte0x1D_4(KeroFiber *unused, void *ctx) {
    IncrementActorCounterByte0x1D_4(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B998
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Decrements the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpDecrementActorCounterByte0x1D_4(KeroFiber *unused, void *ctx) {
    DecrementActorCounterByte0x1D_4(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B994
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Sibling of OpEmpty373 above (retail-contiguous, immediately
 * following it): another real no-op stub.
 */
void OpEmpty368(KeroFiber *record, void *stack) {
}

/**
 * @note Address: 0x8002B990
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Sibling of OpEmpty374 above (retail-contiguous, immediately
 * following it): another real no-op stub.
 */
void OpEmpty373(KeroFiber *record, void *stack) {
}

/**
 * @note Address: 0x8002B98C
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub, not an unclaimed function.
 */
void OpEmpty374(KeroFiber *record, void *stack) {
}

/**
 * @note Address: 0x8002B944
 * @note Size: 0x48
 * @note Match: 100.00% (fuzzy)
 *
 * Makes actor stack[-4] a snake tied to actor stack[-5] (InitSnake), with
 * stack[-3], stack[-2] and stack[-1]; the result is the snake.
 */
void OpInitSnake(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitSnake((void *) stack[-5], (void *) stack[-4], stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B920
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Increments the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpIncrementActorCounterByte0x1D_3(KeroFiber *unused, void *ctx) {
    IncrementActorCounterByte0x1D_3(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B8FC
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Decrements the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpDecrementActorCounterByte0x1D_3(KeroFiber *unused, void *ctx) {
    DecrementActorCounterByte0x1D_3(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B8C8
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Sets snake stack[-3]'s launchSpeed to stack[-2] and its launchLift to
 * stack[-1] degrees, in radians (SetSnakeLaunch).
 *
 * `0.01745323f * x` gives retail's fmuls operand order; the LR save and
 * the constant load are still scheduled the other way round from retail.
 */
void OpSetSnakeLaunch(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetSnakeLaunch((Actor *) stack[-3], *(f32 *) &stack[-2], 0.01745323f * *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B884
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * Spawns a code 0xF actor of kind stack[-4] at actor stack[-3], shaped
 * like stack[-2], with scale stack[-1] (SpawnActorCode0F); the result is
 * the actor.
 */
void OpSpawnActorCode0F(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnActorCode0F(stack[-4], (Actor *) stack[-3], (Actor *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B838
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Spawns a number popup (SpawnNumberPopup) in mode stack[-5] with sign
 * flags stack[-4], glyph size 0, at least stack[-3] digits, value
 * stack[-2] and init data stack[-1]; the result is the popup actor.
 */
void OpSpawnNumberPopup(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnNumberPopup(stack[-5], stack[-4], 0, stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B804
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Sets number popup actor stack[-4]'s kind to stack[-3], its timer to
 * stack[-2] and unk08 to stack[-1], resetting its state
 * (SetNumberPopupMode).
 */
void OpSetNumberPopupMode(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetNumberPopupMode(stack[-4], stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B7D8
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Releases actor stack[-1] and all its descendants back to
 * g_scene->actorPool (ReleasePoolNodeTree).
 */
void OpReleaseActorTree(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ReleasePoolNodeTree(g_scene->actorPool, (void *) stack[-1]);
}

/**
 * @note Address: 0x8002B790
 * @note Size: 0x48
 * @note Match: 100.00% (fuzzy)
 *
 * Makes actor stack[-5] a Frog Teleporter (InitFrogTeleporter) with stack[-4],
 * stack[-3], stack[-2] and stack[-1]; the result is the actor.
 */
void OpInitFrogTeleporter(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitFrogTeleporter((Actor *) stack[-5], (Actor *) stack[-4], stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B76C
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Increments the byte at actor stack[-1]'s extraData + 0x1E.
 */
void OpIncrementActorCounterByte0x1E_2(KeroFiber *unused, void *ctx) {
    IncrementActorCounterByte0x1E_2(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B748
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Decrements the byte at actor stack[-1]'s extraData + 0x1E.
 */
void OpDecrementActorCounterByte0x1E_2(KeroFiber *unused, void *ctx) {
    DecrementActorCounterByte0x1E_2(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B71C
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Sets Frog Teleporter stack[-3]'s launch speed to stack[-2] and angle to
 * stack[-1] degrees (SetFrogTeleporterLaunch).
 */
void OpSetFrogTeleporterLaunch(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetFrogTeleporterLaunch((Actor *) stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B6F4
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Sets Frog Teleporter stack[-2]'s orbit radius to stack[-1]
 * (SetFrogTeleporterOrbitRadius).
 */
void OpSetFrogTeleporterOrbitRadius(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetFrogTeleporterOrbitRadius((Actor *) argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002B6C8
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Runs the Frog Teleporter's hit handler on actor stack[-1] with no mover, arming
 * the teleporter (HitFrogTeleporter).
 */
void OpHitFrogTeleporter(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    HitFrogTeleporter((void *) stack[-1], NULL, NULL);
}

/**
 * @note Address: 0x8002B698
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Sets Frog Teleporter stack[-4]'s launch spreads: aim (degrees) stack[-3], speed
 * stack[-2] and angle (degrees) stack[-1] (SetFrogTeleporterLaunchSpread).
 */
void OpSetFrogTeleporterLaunchSpread(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetFrogTeleporterLaunchSpread((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B66C
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Gives Frog Teleporter stack[-6] owner stack[-5] and the four textures of the
 * 1-based g_actorTable slots stack[-4..-1] (SetFrogTeleporterTextures).
 */
void OpSetFrogTeleporterTextures(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetFrogTeleporterTextures((Actor *) stack[-6], (Actor *) stack[-5], &stack[-4]);
}

/**
 * @note Address: 0x8002B640
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Runs the snake's hit handler on actor stack[-1] with no mover
 * (HitSnake).
 */
void OpHitSnake(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    HitSnake((void *) stack[-1], NULL, NULL);
}

/**
 * @note Address: 0x8002B608
 * @note Size: 0x38
 * @note Match: 100.00% (fuzzy)
 *
 * Attaches a kind stack[-1] spinner controller actor to actor stack[-2]
 * (AttachType8ControllerActor); the result is the controller.
 */
void OpAttachType8ControllerActor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) AttachType8ControllerActor((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B5E8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Removes the sound listener (RemoveSoundListenerThunk).
 */
void OpRemoveSoundListener(KeroFiber *record, void *stack) {
    RemoveSoundListenerThunk();
}

/**
 * @note Address: 0x8002B5C4
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Keys off sound voice stack[-1] (KeyOffSfxVoice).
 */
void OpKeyOffSfxVoice(KeroFiber *unused, void *ctx) {
    s32 *stack = (s32 *) ctx;
    KeyOffSfxVoice(stack[-1]);
}

/**
 * @note Address: 0x8002B5A0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Plays UI sound stack[-1] (PlayUISound).
 */
void OpPlayUISound(KeroFiber *unused, void *ctx) {
    PlayUISound(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B578
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Starts sound effect stack[-2] at volume stack[-1], centre pan.
 */
void OpStartSfx(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardToInvokeSoundFnWithCriticalSectionCategory0x40(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B550
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Starts sound effect stack[-2] at full volume with pan stack[-1]
 * (PlaySfxPanned).
 */
void OpPlaySfxPanned(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    PlaySfxPanned(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B520
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Starts sound effect stack[-3] at volume stack[-1] and pan stack[-2]
 * (ForwardToSndFXStartEx with the last two swapped).
 */
void OpSwappedToInvokeSoundFnWithCriticalSection(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardSwappedToInvokeSoundFnWithCriticalSection(stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B4F8
 * @note Size: 0x28
 *
 * Sets the volume of sound-effect voice stack[-2] to stack[-1].
 */
void OpSetSfxVolume(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardTwoArgsToSndFXVolume(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B4D0
 * @note Size: 0x28
 *
 * Sets the panning of sound-effect voice stack[-2] to stack[-1].
 */
void OpSetSfxPanning(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardTwoArgsToSndFXPanning(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B4A8
 * @note Size: 0x28
 *
 * Sets the surround panning of sound-effect voice stack[-2] to stack[-1].
 */
void OpSetSfxSurroundPanning(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardTwoArgsToSndFXSurroundPanning(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B480
 * @note Size: 0x28
 *
 * Sets the pitch bend of sound-effect voice stack[-2] to stack[-1].
 */
void OpSetSfxPitchBend(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardTwoArgsToSndFXPitchBend(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B458
 * @note Size: 0x28
 *
 * Sets the modulation of sound-effect voice stack[-2] to stack[-1].
 */
void OpSetSfxModulation(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardTwoArgsToSndFXModulation(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B430
 * @note Size: 0x28
 *
 * Sets the reverb of sound-effect voice stack[-2] to stack[-1].
 */
void OpSetSfxReverb(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardTwoArgsToSndFXReverb(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B408
 * @note Size: 0x28
 *
 * Sets the chorus of sound-effect voice stack[-2] to stack[-1].
 */
void OpSetSfxChorus(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardTwoArgsToSndFXChorus(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B384
 * @note Size: 0x84
 * @note Match: 100% (fuzzy)
 *
 * Script arguments (sound, actor, max distance): plays the sound at the
 * actor's world position (its position plus its parents'), through
 * PlaySfxAtPositionB.
 */
void OpPlaySfxAtActorB(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *actor = (Actor *) argStack[-2];
    Vec pos = {0.0f, 0.0f, 0.0f};

    while (actor != NULL) {
        AddVecInPlace(&pos, &actor->pos);
        actor = actor->parent;
    }

    PlaySfxAtPositionB(argStack[-3], &pos, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002B2FC
 * @note Size: 0x88
 * @note Match: 94.12% (fuzzy)
 *
 * Script arguments (sound, actor, max distance, unused): plays the sound
 * at the actor's world position (its position plus its parents'), through
 * PlaySfxAtPositionA.
 */
void OpPlaySfxAtActorA(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *actor = (Actor *) argStack[-3];
    Vec pos = {0.0f, 0.0f, 0.0f};

    while (actor != NULL) {
        AddVecInPlace(&pos, &actor->pos);
        actor = actor->parent;
    }

    PlaySfxAtPositionA(argStack[-4], &pos, argStack[-1], *(f32 *) &argStack[-2]);
}

/**
 * @note Address: 0x8002B280
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Script arguments (sound, actor, offset x/y/z, max distance): plays the
 * sound at `offset` from the actor (its position plus its parents'),
 * through PlaySfxAtPositionB.
 */
void OpPlaySfxAtActorOffsetB(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *actor = (Actor *) argStack[-5];
    Vec pos;

    pos.x = *(f32 *) &argStack[-4];
    pos.y = *(f32 *) &argStack[-3];
    pos.z = *(f32 *) &argStack[-2];

    while (actor != NULL) {
        AddVecInPlace(&pos, &actor->pos);
        actor = actor->parent;
    }

    PlaySfxAtPositionB(argStack[-6], &pos, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002B200
 * @note Size: 0x80
 * @note Match: 93.28% (fuzzy)
 *
 * Script arguments (sound, actor, offset x/y/z, max distance, unused):
 * plays the sound at `offset` from the actor (its position plus its
 * parents'), through PlaySfxAtPositionA.
 *
 * NonMatching: retail keeps the saved `stack` copy in r5 (ours r6) and
 * loads the final stack[-2]/stack[-1] pair in the opposite order.
 */
void OpPlaySfxAtActorOffsetA(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *actor = (Actor *) argStack[-6];
    Vec pos;

    pos.x = *(f32 *) &argStack[-5];
    pos.y = *(f32 *) &argStack[-4];
    pos.z = *(f32 *) &argStack[-3];

    while (actor != NULL) {
        AddVecInPlace(&pos, &actor->pos);
        actor = actor->parent;
    }

    PlaySfxAtPositionA(argStack[-7], &pos, argStack[-1], *(f32 *) &argStack[-2]);
}

/**
 * @note Address: 0x8002B1C0
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Spawns a sound emitter actor playing effect stack[-3] with init data
 * stack[-2] and range stack[-1] (SpawnSfxEmitterActor); the result is the
 * actor.
 */
void OpSpawnSfxEmitterActor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnSfxEmitterActor(stack[-3], (void *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B178
 * @note Size: 0x48
 * @note Match: 100.00% (fuzzy)
 *
 * Spawns a sound actor playing effect stack[-5] for parent stack[-4] with
 * range stack[-3], volume stack[-2] and tag stack[-1] (SpawnSfxActor); the
 * result is the actor.
 */
void OpSpawnSfxActor(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) SpawnSfxActor(argStack[-5], (Actor *) argStack[-4], *(f32 *) &argStack[-3], argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002B12C
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Spawns a sound emitter actor playing effect stack[-6] for parent
 * stack[-5] at (stack[-4], stack[-3], stack[-2]) with range stack[-1]
 * (SpawnPositionedSfxEmitterActor); the result is the actor.
 */
void OpSpawnPositionedSfxEmitterActor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = (s32) SpawnPositionedSfxEmitterActor(stack[-6], stack[-5], *(f32 *) &stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B0D8
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Spawns a sound actor playing effect stack[-8] for parent stack[-7] at
 * (stack[-6], stack[-5], stack[-4]) with range stack[-3], volume stack[-2]
 * and tag stack[-1] (SpawnPositionedSfxActor); the result is the actor.
 */
void OpSpawnPositionedSfxActor(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) SpawnPositionedSfxActor(argStack[-8], (Actor *) argStack[-7], *(f32 *) &argStack[-6], *(f32 *) &argStack[-5],
                                        *(f32 *) &argStack[-4], *(f32 *) &argStack[-3], argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002B084
 * @note Size: 0x54
 * @note Match: 100.00% (fuzzy)
 *
 * Spawns a sound emitter actor playing effect stack[-4] with init data
 * stack[-3] and range stack[-2] (SpawnSfxEmitterActor), then passes it and
 * stack[-1] to the empty ConfigureSpawnedSfxActor; the result is the
 * actor.
 */
void OpSoundParams3(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    s32 result = (s32) SpawnSfxEmitterActor(stack[-4], (void *) stack[-3], *(f32 *) &stack[-2]);
    ConfigureSpawnedSfxActor((void *) result, *(f32 *) &stack[-1]);
    dest->result = result;
}

/**
 * @note Address: 0x8002B028
 * @note Size: 0x5C
 * @note Match: 100.00% (fuzzy)
 *
 * Spawns a sound actor playing effect stack[-6] for parent stack[-5] with
 * range stack[-4], volume stack[-3] and tag stack[-2] (SpawnSfxActor),
 * then passes it and stack[-1] to the empty ConfigureSpawnedSfxActor; the
 * result is the actor.
 */
void OpSpawnActorWithColor1(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    s32 result = (s32) SpawnSfxActor(stack[-6], (Actor *) stack[-5], *(f32 *) &stack[-4], stack[-3], stack[-2]);

    ConfigureSpawnedSfxActor((void *) result, *(f32 *) &stack[-1]);
    dest->result = result;
}

/**
 * @note Address: 0x8002AFC8
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Spawns a sound emitter actor playing effect stack[-7] for parent
 * stack[-6] at (stack[-5], stack[-4], stack[-3]) with range stack[-2]
 * (SpawnPositionedSfxEmitterActor), then passes it and stack[-1] to the
 * empty ConfigureSpawnedSfxActor; the result is the actor.
 */
void OpSoundParams4(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    s32 result = (s32) SpawnPositionedSfxEmitterActor(stack[-7], stack[-6], *(f32 *) &stack[-5], *(f32 *) &stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2]);
    ConfigureSpawnedSfxActor((void *) result, *(f32 *) &stack[-1]);
    dest->result = result;
}

/**
 * @note Address: 0x8002AF60
 * @note Size: 0x68
 * @note Match: 100.00% (fuzzy)
 *
 * Spawns a sound actor playing effect stack[-9] for parent stack[-8] at
 * (stack[-7], stack[-6], stack[-5]) with range stack[-4], volume stack[-3]
 * and tag stack[-2] (SpawnPositionedSfxActor), then passes it and
 * stack[-1] to the empty ConfigureSpawnedSfxActor; the result is the
 * actor.
 */
void OpSpawnActorExtended1(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *obj = SpawnPositionedSfxActor(argStack[-9], (Actor *) argStack[-8], *(f32 *) &argStack[-7], *(f32 *) &argStack[-6], *(f32 *) &argStack[-5],
                             *(f32 *) &argStack[-4], argStack[-3], argStack[-2]);

    ConfigureSpawnedSfxActor(obj, *(f32 *) &argStack[-1]);
    record->result = (s32) obj;
}

/**
 * @note Address: 0x8002AE94
 * @note Size: 0xCC
 * @note Match: 99.41% (fuzzy)
 *
 * Sets g_scene->activeView to actor stack[-4]'s position plus its
 * horizontal vector (rot[2].z, rot[2].x) rotated by stack[-3] degrees and
 * scaled by stack[-2], raised by stack[-1].
 *
 * rotZ is reused as scratch and z is summed as `rotZ + z` to follow
 * retail's register order.
 *
 * NonMatching: f1/f3/f5 register numbering across the rotZ/x/rotX chain.
 */
void OpSetScenePositionFromRotatedOffset(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    f32 *dest = (f32 *) g_scene->activeView;
    Actor *base = (Actor *) argStack[-4];
    f32 angle = DEG_TO_RAD(1.0f) * *(f32 *) &argStack[-3];
    f32 dx = base->rot[2].z;
    f32 dz = base->rot[2].x;
    f32 cosVal, sinVal;
    f32 rotZ, rotX, radius, x, y, z;

    SinCosPoly(&sinVal, &cosVal, angle);

    radius = *(f32 *) &argStack[-2];
    x = base->pos.x;
    rotZ = base->pos.z;
    z = rotZ;
    rotZ = dz * sinVal;
    rotX = dx * cosVal - rotZ;
    rotZ = dz * cosVal + dx * sinVal;
    y = base->pos.y + *(f32 *) &argStack[-1];
    rotX *= radius;
    rotZ *= radius;
    x += rotX;
    z = rotZ + z;

    SetVecXYZ(dest, x, y, z);
}

/**
 * @note Address: 0x8002AE74
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Requests a transition of the top-level game-state machine (see
 * include/game/GameState.h) to state 4, a 3-tab FROGS/ITEMS/OPTIONS
 * management screen shown by the hub-world companion character
 * "Basket-kun" (English localization: Picwick): sets the 0x1000
 * "transition pending" bit and the next-state index MainLoop reads.
 *
 * This function has ZERO callers anywhere in the retail .text section
 * (confirmed via find_bl_callers/find_address_taken_refs over the whole
 * ~1.3MB .text range) - the real entry point into state 4 is a direct
 * inline store of GAME_STATE_PICWICK into g_nextGameStateIndex inside a
 * large, still-undecompiled function at 0x80063F84 (contains real 2D
 * cursor-grid navigation logic, consistent with browsing the inventory
 * grid), not through this wrapper. This sibling-style
 * "RequestXxxTransition" wrapper may simply be an alternate/unused entry
 * point (its Shop sibling shows the same zero-caller pattern).
 */
void RequestPicwickTransition(KeroFiber *record, void *stack) {

    g_picwickFromShop = 0;
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_PICWICK;
}

/**
 * @note Address: 0x8002AE5C
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Requests a transition to game state 5 (item Shop, per
 * [[kero_mainloop_exoskeleton]] memory). Byte-identical shape to
 * RequestBottleCapTransition (game/RequestBottleCapTransition.c).
 */
void RequestShopTransition(KeroFiber *record, void *stack) {
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_SHOP;
}

/**
 * @note Address: 0x8002AE34
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Activates g_configState with baseline stack[-1], scaling the threshold
 * by the active player's CPU accuracy when no pad drives it
 * (ResetConfigState); stack[-2] is unused.
 */
void OpResetConfigState(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ResetConfigState(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002AE00
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns g_configState.threshold (GetConfigStateWord0x4); stack[-1] is
 * passed but unused.
 */
void OpGetConfigStateWord0x4(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetConfigStateWord0x4(stack[-1]);
}

/**
 * @note Address: 0x8002ADDC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Clears g_configState.active (ResetConfigStateByte); stack[-1] is passed
 * but unused.
 */
void OpResetConfigStateByte(KeroFiber *unused, void *ctx) {
    ResetConfigStateByte(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002ADA8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns g_configState.word10 (GetConfigStateWord); stack[-1] is passed
 * but unused.
 */
void OpGetConfigStateWord(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetConfigStateWord(stack[-1]);
}

/**
 * @note Address: 0x8002AD80
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets g_configState.word10 to stack[-1] (SetConfigStateWord); stack[-2]
 * is unused.
 */
void OpSetConfigStateWord(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetConfigStateWord(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002AD5C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Restores g_configState.threshold from its baseline while active
 * (ResetConfigThreshold); stack[-1] is passed but unused.
 */
void OpResetConfigThreshold(KeroFiber *unused, void *ctx) {
    ResetConfigThreshold(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AD44
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Requests a transition to game state 6 (Sound Test debug menu, per
 * [[kero_mainloop_exoskeleton]] memory). Byte-identical shape to
 * RequestBottleCapTransition (game/RequestBottleCapTransition.c).
 */
void RequestSoundTestTransition(KeroFiber *record, void *stack) {
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_SOUND_TEST;
}

/**
 * @note Address: 0x8002AD0C
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Passes the player customization block (g_levelData + 0x808), resource
 * stack[-1] past its 4-byte header and g_levelData to
 * ApplyCustomizationEntry, which is empty in this build.
 */
void OpApplyCustomizationEntry(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    ApplyCustomizationEntry((s32) g_levelData + 0x808, (u8 *) GetKeroResource(dest->vm, stack[-1]) + 4, (s32) g_levelData);
}

/**
 * @note Address: 0x8002ACE8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Starts the timing countdown at 4 (StartTimingCountdown); stack[-1] is
 * passed but unused.
 */
void OpStartTimingCountdown(KeroFiber *unused, void *ctx) {
    StartTimingCountdown(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002ACC0
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets the timing countdown's remaining step to stack[-1] and plays its
 * tick sound (SetTimingCountdownStep); stack[-2] is unused.
 */
void OpSetTimingCountdownStep(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetTimingCountdownStep(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002AC9C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Stops the timing countdown (StopTimingCountdown); stack[-1] is passed
 * but unused.
 */
void OpStopTimingCountdown(KeroFiber *unused, void *ctx) {
    StopTimingCountdown(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AC68
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns the timing countdown's press error (GetTimingPressError);
 * stack[-1] is passed but unused.
 */
void OpGetTimingPressError(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetTimingPressError(stack[-1]);
}

/**
 * @note Address: 0x8002AC50
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Requests a transition to game state 8 (Gashapon capsule-toy
 * minigame, per [[kero_mainloop_exoskeleton]] memory). Byte-identical
 * shape to RequestBottleCapTransition
 * (game/RequestBottleCapTransition.c).
 */
void RequestGashaponTransition(KeroFiber *record, void *stack) {
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_GASHAPON;
}

/**
 * @note Address: 0x8002AC14
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Entry 329 of the 508-entry g_keroNatives dispatch table
 * (.data:0x80166C58, see game/KeroVM.h). `record` unused.
 * If stack[-1] is nonzero, calls PlayStreamTrackAsBgm(stack[-2]); otherwise
 * calls PlayStreamTrackAsSe(stack[-2]).
 */
void OpPlayStreamTrack(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if (argStack[-1] != 0) {
        PlayStreamTrackAsBgm(argStack[-2]);
    } else {
        PlayStreamTrackAsSe(argStack[-2]);
    }
}

/**
 * @note Address: 0x8002ABF4
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Transparent void(void) forwarder to the already-landed ForwardToSetDebugFlagByte0x4
 * (game/LevelExitDebugFlagAndSoundThunks.c), which itself forwards to
 * CancelMusicStream - same "ForwardVoidCallTo<Target>" convention
 * used throughout this project for this shape (see e.g.
 * game/ForwardToSndFXKeyOff.c). No direct `bl` caller exists
 * anywhere in .text; confirmed reached only through a data-held function
 * pointer at .data:0x80167180 (part of a large run of void(void)-shaped
 * .text addresses spanning roughly 0x80166C58-0x80167448, itself
 * immediately followed by the confirmed g_stateAssetTable at
 * .data:0x80167448 - see game/LevelState.c). That run is NOT one single
 * uniform table: it contains multiple internally-NULL-terminated
 * sub-runs (e.g. a 7-entry group at 0x80166C58-0x80166C74 matching the
 * OpRandom/OpSetEventFlag/
 * OpClearEventFlag (formerly ClearBitFlagInRecordArray1)
 * cluster's own addresses, followed
 * immediately by an unrelated descending 0x8002Axxx/0x8002 9xxx run) -
 * so this project's real underlying dispatch mechanism for THIS
 * particular table has not been reverse engineered, only the fact that
 * it lives in this data region. Graduated on the strength of the
 * confirmed forwarding target alone.
 */
void AlsoForwardToSetDebugFlagByte0x4(KeroFiber *record, void *stack) {
    ForwardToSetDebugFlagByte0x4();
}

/**
 * @note Address: 0x8002ABCC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Ramps the music stream's volume to stack[-2] over stack[-1] ms
 * (SetMusicStreamVolumeRamp).
 */
void OpSetMusicStreamVolumeRamp(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardToSetMusicStreamVolumeRamp(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002ABA8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Preloads music track stack[-1]'s file (PreloadMusicTrack).
 */
void OpPreloadMusicTrack(KeroFiber *unused, void *ctx) {
    PreloadMusicTrack(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AB8C
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Sibling of OpSetCpuAiScript - same (owner, list)
 * event-forwarder shape and g_levelData per-player records, but sets
 * that player record's own +0x94 byte field instead. Reached only
 * through g_keroNatives, entry 333 (no direct `bl` callers
 * found anywhere else in the project).
 */
void OpSetPlayerPendingItem(KeroFiber *owner, void *stack) {
    s32 index = *(s32 *) ((u8 *) stack - 8);
    s32 value = *(s32 *) ((u8 *) stack - 4);
    g_levelData->playerStates[index].pendingItem = (u8) value;
}

/**
 * @note Address: 0x8002AB54
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Returns the stocked item player stack[-1] threw last
 * (stockedItems[thrownCount - 1]), or 0 before any throw.
 */
void OpGetLastThrownItem(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    LevelData *level = g_levelData;
    u8 thrownCount = level->playerStates[stack[-1]].thrownCount;

    if ((s32) thrownCount == 0) {
        dest->result = 0;
    } else {
        dest->result = level->playerStates[stack[-1]].stockedItems[thrownCount - 1];
    }
}

/**
 * @note Address: 0x8002AAF4
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Adds one of item stack[-1] (item + 1; 0 does nothing) to the save slot's
 * itemCounts, unless GetItemPurchaseCount already gives 99.
 */
void OpAddItemToInventory(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    SaveSlotData *state = g_currentSaveSlot;
    s32 index = argStack[-1];

    if (index != 0) {
        if (GetItemPurchaseCount(state, index - 1) < 0x63) {
            state->itemCounts[index - 1]++;
        }
    }
}

/**
 * @note Address: 0x8002A9B4
 * @note Size: 0x140
 * @note Match: 99.31% (fuzzy)
 *
 * Gives player stack[-2] item stack[-1] (item + 1; 0 does nothing): puts
 * it in the player's first empty stockedItems slot, first capping the save
 * slot's count of it at 99 minus the matches among itemCounts[0..4]. With
 * no level loaded, or with all five slots full and the player's character
 * 0, adds one to the save slot's count instead (up to 99).
 *
 * The add-one block is OpAddItemToInventory's body duplicated inline at
 * both spots, as in retail; calling it would emit a bl.
 *
 * NonMatching: retail keeps the item-count loop as a ctr loop and reads
 * the slots with register-indexed loads.
 */
void OpGivePlayerItem(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 itemId = argStack[-1];

    if (itemId == 0) {
        return;
    }

    if (g_levelData == NULL) {
        /* OpAddItemToInventory's body, inlined by hand (retail re-tests itemId). */
        SaveSlotData *state = g_currentSaveSlot;
        if (itemId == 0) {
            return;
        }
        if (GetItemPurchaseCount(state, itemId - 1) < 0x63) {
            state->itemCounts[itemId - 1]++;
        }
    } else {
        SaveSlotData *state = g_currentSaveSlot;
        s32 i;
        s32 count;
        PlayerState *player = &g_levelData->playerStates[argStack[-2]];

        /* Retail counts matches in itemCounts[0..4], not in stockedItems. */
        for (i = count = 0; i < 5; i++) {
            if (state->itemCounts[i] == itemId) {
                count++;
            }
        }

        for (i = 0; i < 5; i++) {
            if (player->stockedItems[i] == 0) {
                if (GetItemPurchaseCount(state, itemId - 1) > 0x63 - count) {
                    state->itemCounts[itemId - 1] = 0x63 - count;
                }
                player->stockedItems[i] = (u8) itemId;
                return;
            }
        }

        if (player->character == 0) {
            if (itemId == 0) {
                return;
            }
            if (GetItemPurchaseCount(state, itemId - 1) < 0x63) {
                state->itemCounts[itemId - 1]++;
            }
        }
    }
}

/**
 * @note Address: 0x8002A99C
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Event op: gives frog `stack[-1]` at growth stage 1.
 */
void OpSetFrogGrowth1(KeroFiber *record, void *stack) {
    g_currentSaveSlot->frogGrowth[((s32 *) stack)[-1]] = 1;
}

/**
 * @note Address: 0x8002A984
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Event op: gives frog `stack[-1]` at growth stage 3.
 */
void OpSetFrogGrowth3(KeroFiber *record, void *stack) {
    g_currentSaveSlot->frogGrowth[((s32 *) stack)[-1]] = 3;
}

/**
 * @note Address: 0x8002A850
 * @note Size: 0x134
 * @note Match: 100.00% (fuzzy)
 *
 * Entry 457 of the 508-entry g_keroNatives dispatch table
 * (.data:0x80166C58, see game/KeroVM.h) - confirmed via
 * ground-truth disasm. `record`/`stack` are dead. Counts the save slot's
 * party frogs, then grows each of its 15 frogs a stage (1 becomes 2,
 * 2 becomes 3) and counts the fully grown ones. Twelve or more unlocks
 * bottle cap 0x2D. The 15-frog loop is unrolled by three by MWCC.
 */
void OpGrowFrogs(KeroFiber *record, void *stack) {
    s32 i;
    s32 count = 0;
    SaveSlotData *slot = g_currentSaveSlot;

    if (slot->partyFrogs[0] != 0) {
        count++;
    }
    if (slot->partyFrogs[1] != 0) {
        count++;
    }
    if (slot->partyFrogs[2] != 0) {
        count++;
    }

    for (i = 0; i < 15; i++) {
        switch (slot->frogGrowth[i]) {
        case 1:
            slot->frogGrowth[i] = 2;
            break;
        case 2:
            slot->frogGrowth[i] = 3;
            break;
        }
        if (slot->frogGrowth[i] > 2) {
            count++;
        }
    }

    if (count >= 12) {
        UnlockBottleCap(0x2d);
    }
}

/**
 * @note Address: 0x8002A838
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Requests a transition to game state 9 (golf scorecard/round-summary,
 * per [[kero_mainloop_exoskeleton]] memory). Byte-identical shape to
 * RequestBottleCapTransition (game/RequestBottleCapTransition.c).
 */
void RequestScorecardTransition(KeroFiber *record, void *stack) {
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_SCORECARD;
}

/**
 * @note Address: 0x8002A800
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Entry 345 of the 508-entry g_keroNatives dispatch table
 * (.data:0x80166C58, see game/KeroVM.h). `record` is dead.
 * Calls `SeedPreviewTransitionParams(stack[-1])` then requests a transition to
 * `GAME_STATE_SCORECARD` (9), same idiom as
 * OpRequestEndingTransition.c.
 */
void OpRequestScorecardTransition(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SeedPreviewTransitionParams(argStack[-1]);
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_SCORECARD;
}

/**
 * @note Address: 0x8002A7E8
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Requests a transition to game state 13 (VS mode setup, per
 * [[kero_mainloop_exoskeleton]] memory). Byte-identical shape to
 * RequestBottleCapTransition (game/RequestBottleCapTransition.c).
 */
void RequestVsSetupTransition(KeroFiber *record, void *stack) {
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_VS_SETUP;
}

/**
 * @note Address: 0x8002A7A8
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Spawns a type-8 kind-0x1D actor under stack[-4] at (stack[-3],
 * stack[-2], stack[-1]) (SpawnPositionedEmitter); the result is the new
 * actor.
 */
void OpSpawnPositionedEmitter(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = (s32) SpawnPositionedEmitter((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002A784
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Sets actor stack[-1]'s motion state status to 1
 * (SetActorExtraDataByteFlag0x10).
 */
void OpSetActorExtraDataByteFlag0x10(KeroFiber *unused, void *ctx) {
    SetActorExtraDataByteFlag0x10((void *) *(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A760
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Calls the empty ApplyActorInitValue35 with stack[-1].
 */
void OpApplyActorInitValue35(KeroFiber *unused, void *ctx) {
    ApplyActorInitValue35(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A730
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Puts actor stack[-2]'s motion state in status 3 with limit stack[-1] and
 * no hooks (InitActorSubStateType3).
 */
void OpInitActorSubStateType3(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitActorSubStateType3((Actor *) stack[-2], *(f32 *) &stack[-1], NULL, NULL);
}

/**
 * @note Address: 0x8002A718
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Requests a transition to game state 15 ("bocap" feature) by setting
 * g_nextGameStateIndex and MainLoop's own pending-transition bit
 * (g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING). The flags-OR must be written before
 * the index store (not the "natural" order) to match retail's real
 * register roles - a recurring tie-break across all 6
 * RequestXxxTransition siblings.
 */
void RequestBottleCapTransition(KeroFiber *record, void *stack) {
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_BOTTLE_CAP;
}

/**
 * @note Address: 0x8002A6FC
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Returns 1 if the save slot's bgmVolume is nonzero, else 0.
 */
void OpCheckMusicEnabled(KeroFiber *dest, void *stack) {
    dest->result = (g_currentSaveSlot->bgmVolume != 0);
}

/**
 * @note Address: 0x8002A6D4
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Makes actor stack[-2] a Dirt Clod whose dust takes its look from actor stack[-1]
 * (InitDirtClod).
 */
void OpInitDirtClod(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitDirtClod((void *) stack[-2], (void *) stack[-1]);
}

/**
 * @note Address: 0x8002A6A0
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Picks a random world and course order for the attract-mode demo
 * (SeedNewGameRandomOrder), then runs StartNewGameSetup; the result is its
 * return.
 */
void OpStartNewGameSetupWithSeed(KeroFiber *dest, void *stack) {

    SeedNewGameRandomOrder();
    dest->result = StartNewGameSetup();
}

/**
 * @note Address: 0x8002A670
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Runs the next attract-mode setup step (StartNewGameSetup); the result is
 * 0 once all steps are done.
 */
void OpStartNewGameSetup(KeroFiber *dest, void *stack) {

    dest->result = StartNewGameSetup();
}

/**
 * @note Address: 0x8002A3EC
 * @note Size: 0x284
 * @note Match: 97.80% (fuzzy)
 *
 * Starts tutorial preset stack[-1] (stored in g_strokePlaySelected): sets
 * up a two-player g_levelTransitionParams on course 0x1D (the tutorial)
 * with exit reason 7, the preset choosing mode0 and which player slot is
 * the computer opponent; g_pendingPlayMode is 2 for a nonzero preset, else
 * 0. Copies the save slot's controller type to both players, clears its
 * courseHole and requests GAME_STATE_NOW_LOADING.
 *
 * For a preset above 10 `flag` is left uninitialized, as in retail.
 *
 * NonMatching: register allocation through the shared tail (retail keeps
 * g_currentSaveSlot in another callee-saved register).
 */
void OpStartChampionOrStrokePlayPreset(KeroFiber *record, void *stack) {
    extern u8 g_strokePlaySelected;
    s32 flag;
    u8 controllerType;

    g_strokePlaySelected = (u8) ((s32 *) stack)[-1];
    g_levelTransitionParams.flags = 1;
    g_levelTransitionParams.playerCount = 2;
    memset(g_levelTransitionParams.players, 0, sizeof(g_levelTransitionParams.players));

    g_pendingPlayMode = (g_strokePlaySelected != 0) ? 2 : 0;

    if (g_strokePlaySelected <= 10) {
        switch (g_strokePlaySelected) {
        case 0:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 1:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 2:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 3:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 4:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 1;
            break;
        case 5:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 6:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 7:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 8:
            flag = 0;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 9:
            flag = 0;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 1;
            break;
        case 10:
            flag = 0;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        }
    }

    {
        /* players[flag ^ 1] is the computer opponent, players[flag] the player on pad 0. */
        g_pendingStageIndex = 0x1D;
        g_levelTransitionParams.players[flag ^ 1].id = 1;
        g_levelTransitionParams.players[flag ^ 1].field2 = 1;
        g_levelTransitionParams.players[flag ^ 1].padSlot = -1;
        g_levelTransitionParams.players[flag ^ 1].stockedItems[0] = 1;
        g_levelTransitionParams.players[flag ^ 1].stockedItems[1] = 5;
        g_levelTransitionParams.players[flag].id = 0;
        g_levelTransitionParams.players[flag].field2 = 0;
        g_levelTransitionParams.players[flag].padSlot = 0;

        g_levelTransitionParams.players[1].unk1 = 0;
        g_levelTransitionParams.players[0].unk1 = 0;
        g_levelTransitionParams.players[1].unk9 = 0;
        g_levelTransitionParams.players[0].unk9 = 0;
        g_levelTransitionParams.players[1].score = 0;
        g_levelTransitionParams.players[0].score = 0;
        g_levelTransitionParams.rank[3] = -1;
        g_levelTransitionParams.rank[2] = -1;
        g_levelTransitionParams.rank[1] = -1;
        g_levelTransitionParams.rank[0] = -1;
        g_levelTransitionParams.courseIndex = 0x1D; /* the tutorial course */
        g_levelTransitionParams.exitReason = 7;

        controllerType = g_currentSaveSlot->controllerType;
        g_levelTransitionParams.players[1].fieldA = controllerType;
        g_levelTransitionParams.players[0].fieldA = controllerType;
        g_currentSaveSlot->courseHole = 0;

        g_nextGameStateIndex = GAME_STATE_NOW_LOADING;
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    }
}

/**
 * @note Address: 0x8002A3E0
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Returns g_strokePlaySelected, the preset
 * OpStartChampionOrStrokePlayPreset last started.
 */
void OpUnlockByte0x156(KeroFiber *dest, void *stack) {
    extern u8 g_strokePlaySelected;

    dest->result = g_strokePlaySelected;
}

/**
 * @note Address: 0x8002A3BC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Sets the pending stroke-play throw kind to stack[-1]
 * (SetStrokePlayThrowKind).
 */
void OpSetStrokePlayThrowKind(KeroFiber *unused, void *ctx) {
    SetStrokePlayThrowKind(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A38C
 * @note Size: 0x30
 *
 * Returns the pending stroke-play throw kind (GetStrokePlayThrowKind).
 */
void OpGetStrokePlayThrowKind(KeroFiber *dest, void *stack) {
    dest->result = GetStrokePlayThrowKind();
}

/**
 * @note Address: 0x8002A358
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns the stroke-play result code (0-3) for case stack[-1]
 * (GetStrokePlayGrade).
 */
void OpGetStrokePlayGrade(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = GetStrokePlayGrade(stack[-1]);
}
