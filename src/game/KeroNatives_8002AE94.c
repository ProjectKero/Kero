#include <dolphin/types.h>
#include <game/KeroVM.h>
#include "game/SinCosPoly.h"
#include <dolphin/mtx.h>
#include "game/SetVecXYZ.h"
#include "game/SpawnPositionedSfxActor.h"
#include "game/PlayUISound.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/Scene.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/OpPlayUISound.h"
#include "game/OpKeyOffSfxVoice.h"
#include "game/OpSpawnSfxEmitterActor.h"
#include "game/OpSpawnPositionedSfxEmitterActor.h"
#include "game/OpSoundParams3.h"
#include "game/OpSoundParams4.h"
#include "game/OpSwappedToInvokeSoundFnWithCriticalSection.h"
#include "game/OpSetSfxPitchBend.h"
#include "game/OpSetSfxModulation.h"
#include "game/OpSetSfxReverb.h"
#include "game/OpSetSfxChorus.h"
#include "game/OpStartSfx.h"
#include "game/OpPlaySfxPanned.h"
#include "game/OpSetSfxVolume.h"
#include "game/OpSetSfxPanning.h"
#include "game/OpSetSfxSurroundPanning.h"
#include "game/OpSpawnActorWithColor1.h"

#include "game/InvokeMarkerCallbackD.h"
#include "game/ForwardToInvokeSoundFnWithCriticalSectionCategory0x40.h"

#include "game/ForwardTwoValuesHandlerCluster_800CB970.h"
#include "game/SpawnSfxActor.h"
#include "game/SpawnPositionedSfxEmitterActor.h"
#include "game/ActorInitValueSecondHopTargets.h"


#include "game/InvokeMarkerCallbackA.h"
#include "game/KeroVM.h"
#include "game/OpRemoveSoundListener.h"
#include "game/ActorCounterByte0x1D_3.h"
#include "game/ActorCounterByte0x1E_2.h"
#include "game/HitSnake.h"
#include "game/ReleasePoolNodeTree.h"
#include "game/SetFrogTeleporterOrbitRadius.h"
#include "game/SetFrogTeleporterLaunchSpread.h"
#include "game/SpawnActorCode0F.h"
#include "game/InitSnake.h"
#include "game/SetFrogTeleporterTextures.h"
#include "game/SetFrogTeleporterLaunch.h"
#include "game/HitFrogTeleporter.h"
#include "game/InitFrogTeleporter.h"
#include "game/NumberPopup.h"
#include "game/AttachType8ControllerActor.h"
#include "game/OpDecrementActorCounterByte0x1E_2.h"
#include "game/OpIncrementActorCounterByte0x1E_2.h"
#include "game/OpDecrementActorCounterByte0x1D_3.h"
#include "game/OpIncrementActorCounterByte0x1D_3.h"
#include "game/OpSetFrogTeleporterLaunchSpread.h"
#include "game/OpSetFrogTeleporterLaunch.h"
#include "game/OpHitSnake.h"
#include "game/OpHitFrogTeleporter.h"
#include "game/OpReleaseActorTree.h"
#include "game/OpSetSnakeLaunch.h"
#include "game/OpInitSnake.h"
#include "game/OpSpawnActorCode0F.h"
#include "game/OpSpawnNumberPopup.h"
#include "game/OpInitFrogTeleporter.h"
#include "game/OpSetNumberPopupMode.h"
#include "game/OpSetFrogTeleporterTextures.h"
#include "game/OpAttachType8ControllerActor.h"
#include "game/MathConstants.h"
#include "game/OpPlaySfxAtActorA.h"
#include "game/OpPlaySfxAtActorB.h"
#include "game/OpPlaySfxAtActorOffsetA.h"
#include "game/OpPlaySfxAtActorOffsetB.h"
#include "game/OpSetFrogTeleporterOrbitRadius.h"
#include "game/OpSetScenePositionFromRotatedOffset.h"
#include "game/OpSpawnActorExtended1.h"
#include "game/OpSpawnPositionedSfxActor.h"
#include "game/OpSpawnSfxActor.h"




extern Vec kOpPlaySfxAtActorAOrigin;


extern Vec kOpPlaySfxAtActorBOrigin;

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
    Vec pos = kOpPlaySfxAtActorAOrigin;

    while (actor != NULL) {
        AddVecInPlace(&pos, &actor->pos);
        actor = actor->parent;
    }

    PlaySfxAtPositionA(argStack[-4], &pos, argStack[-1], *(f32 *) &argStack[-2]);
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
    Vec pos = kOpPlaySfxAtActorBOrigin;

    while (actor != NULL) {
        AddVecInPlace(&pos, &actor->pos);
        actor = actor->parent;
    }

    PlaySfxAtPositionB(argStack[-3], &pos, *(f32 *) &argStack[-1]);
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
