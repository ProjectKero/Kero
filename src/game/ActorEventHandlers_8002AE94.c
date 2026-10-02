#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/SinCosPoly.h"
#include <dolphin/mtx.h>
#include "game/SetVec3Fields.h"
#include "game/SpawnPositionedSfxActor.h"
#include "game/PlayUISound.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/Scene.h"
#include "game/SpawnSfxEmitterActor.h"
#include "game/OpPlayUISound.h"
#include "game/OpForwardActorInitValue36.h"
#include "game/OpSpawnSfxEmitterActor.h"
#include "game/OpSpawnPositionedSfxEmitterActor.h"
#include "game/OpForwardSoundParams3.h"
#include "game/OpForwardSoundParams4.h"
#include "game/OpForwardSwappedToInvokeSoundFnWithCriticalSection.h"
#include "game/OpSetSfxPitchBend.h"
#include "game/OpSetSfxModulation.h"
#include "game/OpSetSfxReverb.h"
#include "game/OpSetSfxChorus.h"
#include "game/OpInvokeSoundFnWithCriticalSectionCategory0x40.h"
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
#include "game/ActorEventRecord.h"
#include "game/ForwardVoidCallToFn800CD028.h"
#include "game/ActorCounterByte0x1D_3.h"
#include "game/ActorCounterByte0x1E_2.h"
#include "game/CheckAndMarkSlotFlag.h"
#include "game/ReleasePoolNodeTree.h"
#include "game/SetActorExtraDataFloatField0x68.h"
#include "game/SetActorSubStateAnglesAt0x6C.h"
#include "game/SpawnActorCode0F.h"
#include "game/InitActorCode0C.h"
#include "game/fn_800511C8.h"
#include "game/fn_8005128C.h"
#include "game/SetLevelSlotStateByteAndFlag.h"
#include "game/fn_80051DF4.h"
#include "game/fn_800529E4.h"
#include "game/fn_80052ED0.h"
#include "game/AttachType8ControllerActor.h"
#include "game/OpDecrementActorCounterByte0x1E_2.h"
#include "game/OpIncrementActorCounterByte0x1E_2.h"
#include "game/OpDecrementActorCounterByte0x1D_3.h"
#include "game/OpIncrementActorCounterByte0x1D_3.h"
#include "game/OpSetActorSubStateAnglesAt0x6C.h"
#include "game/OpForwardIntTwoFloats1.h"
#include "game/OpCheckAndMarkSlotFlag.h"
#include "game/OpSetLevelSlotStateByteAndFlag.h"
#include "game/OpForwardPoolFieldToReleaseNodeChain.h"
#include "game/OpSetActorExtraDataFloatFields0x3CAnd0x40.h"
#include "game/OpForwardSpawnParams1.h"
#include "game/OpSpawnActorCode0F.h"
#include "game/OpForwardSpawnParams3.h"
#include "game/OpForwardSpawnParams5.h"
#include "game/OpForwardSpawnParams6.h"
#include "game/OpForwardTwoValuesAndArrayPtr.h"
#include "game/OpAttachType8ControllerActor.h"
#include "game/MathConstants.h"




extern Vec lbl_80144574;


extern Vec lbl_80144568;

/**
 * @note Address: 0x8002AE94
 * @note Size: 0xCC
 * @note Match: 99.41% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * stack[-4] is a pointer to some struct with a base-position Vec3 at
 * +0x38/+0x3C/+0x40 and a 2D offset (dx,dz) at +0x64/+0x5C. Rotates
 * that offset by `stack[-3]` degrees (converted via 0.017453292f, a
 * degrees-to-radians constant) using SinCosPoly, scales the rotated
 * vector by `stack[-2]`, adds it to the base position (Y gets
 * `stack[-1]` added directly, unrotated), and writes the result via
 * SetVecXYZ (Vec3 setter, see game/SetVec3Fields.c) into the
 * pointer stored at g_scene's own +0xC field.
 *
 * NOT byte-matched (4/51 real instructions differ per raw_bytes_match,
 * 99.41% fuzzy - improved from 8/49 via an earlier decomp-permuter run,
 * ~10,700 genetic-mode iterations, base score 65 -> 50): pre-computing
 * `dz * sinVal` into `rotZ` as a scratch BEFORE `rotZ` is overwritten
 * with its real value mirrors retail's own real register program, which
 * computes that same product first (into what becomes retail's `f1`) so
 * it's available as the subtrahend for a single `fmsubs` - MWCC's
 * register allocator visibly keys off this decl/use order, not just
 * final value, same lever already catalogued project-wide.
 *
 * 2026-09-10: 2 more dedicated decomp-permuter passes (~70,000 then
 * ~115,000 genetic-mode iterations, the 2nd re-seeded from this file's
 * own improved state) found and confirmed 2 more real fixes via ninja
 * rebuild + rawdiff: (1) reusing `rotZ` as scratch for the raw
 * `*(base+0x40)` load before `z = rotZ` (instead of loading straight
 * into `z`) shrank 7->5 diffs; (2) rewriting the final `z += rotZ;` as
 * `z = rotZ + z;` - a source-level commutative-operand-order swap that
 * DID move MWCC's own `fadds` operand order here (unlike the AND/OR
 * case documented elsewhere in this project, where operand swaps don't
 * help and only relative computation order does) - shrank 5->4 diffs.
 * Manually tried reordering `x`'s load earlier/later relative to the
 * `rotZ`/`rotX` computation chain and swapping `x`'s declaration
 * position - both regressed or had no effect, reverted. Residual 4
 * diffs are pure f1/f3/f5 register-number rotation across the
 * rotZ(first assignment)/x/rotX chain, not chased further this pass.
 */
void OpSetScenePositionFromRotatedOffset(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    f32 *dest = (f32 *) g_scene->activeView;
    u8 *base = (u8 *) argStack[-4];
    f32 angle = DEG_TO_RAD(1.0f) * *(f32 *) &argStack[-3];
    f32 dx = *(f32 *) (base + 0x64);
    f32 dz = *(f32 *) (base + 0x5C);
    f32 cosVal, sinVal;
    f32 rotZ, rotX, radius, x, y, z;

    SinCosPoly(&sinVal, &cosVal, angle);

    radius = *(f32 *) &argStack[-2];
    x = *(f32 *) (base + 0x38);
    rotZ = *(f32 *) (base + 0x40);
    z = rotZ;
    rotZ = dz * sinVal;
    rotX = dx * cosVal - rotZ;
    rotZ = dz * cosVal + dx * sinVal;
    y = *(f32 *) (base + 0x3C) + *(f32 *) &argStack[-1];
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
 * Forwards 8 argSlots values (2 int, 4 float, 2 int, in that order) to
 * SpawnPositionedSfxActor (target not independently landed - signature a working guess
 * from this call site), then calls Nop_800CBA50 (an empty stub per
 * symbols.txt) with the returned pointer and stack[-1]. Stores the returned
 * pointer into record->result.
 */
void OpSpawnActorExtended1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    Actor *obj = SpawnPositionedSfxActor(argStack[-9], (Actor *) argStack[-8], *(f32 *) &argStack[-7], *(f32 *) &argStack[-6], *(f32 *) &argStack[-5],
                             *(f32 *) &argStack[-4], argStack[-3], argStack[-2]);

    Nop_800CBA50(obj, *(f32 *) &argStack[-1]);
    record->result = (s32) obj;
}

/**
 * @note Address: 0x8002AFC8
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Event-forwarder: unpacks 6 argSlots values (2 ints, 4 floats) into
 * SpawnPositionedSfxEmitterActor, then passes its result and a 7th float argSlot to the
 * no-op-bodied Nop_800CBA50, storing the result in dest->result.
 * Sibling of game/ForwardSoundParams3.c (same SpawnPositionedSfxEmitterActor callee,
 * fewer args). Reached only through g_actorEventOpcodeTable.
 */
void OpForwardSoundParams4(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    s32 result = (s32) SpawnPositionedSfxEmitterActor(stack[-7], stack[-6], *(f32 *) &stack[-5], *(f32 *) &stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2]);
    Nop_800CBA50((void *) result, *(f32 *) &stack[-1]);
    dest->result = result;
}

/**
 * @note Address: 0x8002B028
 * @note Size: 0x5C
 * @note Match: 100.00% (fuzzy)
 *
 * `dest`/`stack` are the real record/argSlots pair, not independent
 * pointers. Spawns via SpawnSfxActor (2 int, 1 float, 2 int args; target
 * not independently landed - signature shared with the confirmed call
 * shape in game/OpSpawnActorWithColor2.c), then calls the confirmed
 * no-op Nop_800CBA50 with the spawn result and another float argSlot.
 * Stores the spawn result into dest->result.
 */
void OpSpawnActorWithColor1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    s32 result = (s32) SpawnSfxActor(stack[-6], (Actor *) stack[-5], *(f32 *) &stack[-4], stack[-3], stack[-2]);

    Nop_800CBA50((void *) result, *(f32 *) &stack[-1]);
    dest->result = result;
}

/**
 * @note Address: 0x8002B084
 * @note Size: 0x54
 * @note Match: 100.00% (fuzzy)
 *
 * Event-forwarder: unpacks 3 argSlots values into SpawnSfxEmitterActor, then
 * passes its result and a 4th float argSlot to the no-op-bodied
 * Nop_800CBA50, storing the result in dest->result. Sibling of
 * game/ForwardSoundParams4.c and game/ForwardSoundParams1.c (same
 * Nop_800CBA50 tail call). Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardSoundParams3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    s32 result = (s32) SpawnSfxEmitterActor(stack[-4], (void *) stack[-3], *(f32 *) &stack[-2]);
    Nop_800CBA50((void *) result, *(f32 *) &stack[-1]);
    dest->result = result;
}

/**
 * @note Address: 0x8002B0D8
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Forwards 8 argSlots values (2 int, 4 float, 2 int, in that order) to
 * SpawnPositionedSfxActor (see game/OpSpawnActorExtended1.c for the same target) and
 * stores the returned pointer into record->result.
 */
void OpSpawnActorExtended2(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) SpawnPositionedSfxActor(argStack[-8], (Actor *) argStack[-7], *(f32 *) &argStack[-6], *(f32 *) &argStack[-5],
                                        *(f32 *) &argStack[-4], *(f32 *) &argStack[-3], argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002B12C
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Event-forwarder: unpacks 2 int argSlots plus the `stack` pointer itself
 * and 4 float argSlots into SpawnPositionedSfxEmitterActor (same callee as
 * game/ForwardSoundParams4.c, different arg shape), storing its return
 * in dest->result. Reached only through g_actorEventOpcodeTable. True
 * 100%. Graduated out of the sweep pile.
 */
void OpSpawnPositionedSfxEmitterActor(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = (s32) SpawnPositionedSfxEmitterActor(stack[-6], stack[-5], *(f32 *) &stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B178
 * @note Size: 0x48
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards 5 argSlots values (2 int, 1 float, 2 int, in that order) to
 * SpawnSfxActor (target not independently landed - a working guess from this
 * call site) and stores the returned pointer into record->result.
 */
void OpSpawnActorWithColor2(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) SpawnSfxActor(argStack[-5], (Actor *) argStack[-4], *(f32 *) &argStack[-3], argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002B1C0
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: unpacks 2 int argSlots and 1 float argSlot into
 * SpawnSfxEmitterActor (same callee as game/ForwardSoundParams3.c, different
 * arg shape), storing its return in dest->result. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpSpawnSfxEmitterActor(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnSfxEmitterActor(stack[-3], (void *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B200
 * @note Size: 0x80
 * @note Match: 93.28% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Builds a Vec3 from
 * stack[-5]/stack[-4]/stack[-3], then walks a singly-linked list starting
 * at stack[-6] (next pointer at each node's own +0x0), accumulating
 * each node's own Vec3 at +0x38/+0x3C/+0x40 into it (real Gekko
 * paired-single add: xy as one pair, z alone - m2c can't decode ps_*
 * math, see kero_ps_math_asm_blocks memory - hand-transcribed directly
 * from disasm). Finally forwards the accumulated Vec3 (plus stack[-7],
 * stack[-1], stack[-2]) to PlaySfxAtPositionA.
 *
 * NOT byte-matched (4/33 words differ): retail keeps the saved `stack`
 * copy in r5 (this file's compile picks r6) and loads the final
 * stack[-2]/stack[-1] pair in the opposite order - both pure MWCC -O4
 * register-allocation/scheduling tie-breaks, not logic differences;
 * every other instruction (including the hand-transcribed ps_add loop)
 * matches byte-for-byte.
 */
void OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *iter = (void *) argStack[-6];
    f32 vec[3];

    vec[0] = *(f32 *) &argStack[-5];
    vec[1] = *(f32 *) &argStack[-4];
    vec[2] = *(f32 *) &argStack[-3];

    while (iter != NULL) {
        register f32 ps0, ps1, ps2, ps3;
        register u8 *node = iter;
        register f32 *out = vec;
        asm {
            psq_l ps3, 0(out), 0, 0
            psq_l ps1, 0x38(node), 0, 0
            psq_l ps2, 8(out), 1, 0
            psq_l ps0, 0x40(node), 1, 0
            ps_add ps3, ps3, ps1
            ps_add ps2, ps2, ps0
            psq_st ps3, 0(out), 0, 0
            psq_st ps2, 8(out), 1, 0
        }
        iter = *(void **) iter;
    }

    PlaySfxAtPositionA(argStack[-7], vec, argStack[-1], *(f32 *) &argStack[-2]);
}

/**
 * @note Address: 0x8002B280
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same shape as
 * game/OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA1.c: builds a Vec3 from stack[-4]/stack[-3]/stack[-2],
 * walks a singly-linked list starting at stack[-5] (next pointer at
 * each node's own +0x0), accumulating each node's own Vec3 at
 * +0x38/+0x3C/+0x40 into it (real Gekko paired-single add - see
 * kero_ps_math_asm_blocks memory - hand-transcribed directly from
 * disasm). Finally forwards the accumulated Vec3 (plus stack[-6],
 * stack[-1]) to PlaySfxAtPositionB.
 */
void OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackB1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *iter = (void *) argStack[-5];
    f32 vec[3];

    vec[0] = *(f32 *) &argStack[-4];
    vec[1] = *(f32 *) &argStack[-3];
    vec[2] = *(f32 *) &argStack[-2];

    while (iter != NULL) {
        register f32 ps0, ps1, ps2, ps3;
        register u8 *node = iter;
        register f32 *out = vec;
        asm {
            psq_l ps3, 0(out), 0, 0
            psq_l ps1, 0x38(node), 0, 0
            psq_l ps2, 8(out), 1, 0
            psq_l ps0, 0x40(node), 1, 0
            ps_add ps3, ps3, ps1
            ps_add ps2, ps2, ps0
            psq_st ps3, 0(out), 0, 0
            psq_st ps2, 8(out), 1, 0
        }
        iter = *(void **) iter;
    }

    PlaySfxAtPositionB(argStack[-6], vec, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002B2FC
 * @note Size: 0x88
 * @note Match: 94.12% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same shape as
 * game/OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA1.c, except the starting Vec3 is a fixed constant
 * (lbl_80144574) rather than argSlots values: walks a singly-linked
 * list starting at stack[-3] (next pointer at each node's own +0x0),
 * accumulating each node's own Vec3 at +0x38/+0x3C/+0x40 into it (real
 * Gekko paired-single add - see kero_ps_math_asm_blocks memory - hand-
 * transcribed directly from disasm). Finally forwards the accumulated
 * Vec3 (plus stack[-4], stack[-1], stack[-2]) to
 * PlaySfxAtPositionA.
 *
 * NOT byte-matched (2/35 words differ): retail loads the final
 * stack[-2]/stack[-1] pair in the opposite order (float before int) -
 * a pure MWCC -O4 scheduling tie-break, not a logic difference; every
 * other instruction (including the whole-struct constant copy and the
 * hand-transcribed ps_add loop) matches byte-for-byte.
 */
void OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA2(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *iter = (void *) argStack[-3];
    Vec vec = lbl_80144574;

    while (iter != NULL) {
        register f32 ps0, ps1, ps2, ps3;
        register u8 *node = iter;
        register f32 *out = (f32 *) &vec;
        asm {
            psq_l ps3, 0(out), 0, 0
            psq_l ps1, 0x38(node), 0, 0
            psq_l ps2, 8(out), 1, 0
            psq_l ps0, 0x40(node), 1, 0
            ps_add ps3, ps3, ps1
            ps_add ps2, ps2, ps0
            psq_st ps3, 0(out), 0, 0
            psq_st ps2, 8(out), 1, 0
        }
        iter = *(void **) iter;
    }

    PlaySfxAtPositionA(argStack[-4], &vec, argStack[-1], *(f32 *) &argStack[-2]);
}

/**
 * @note Address: 0x8002B384
 * @note Size: 0x84
 * @note Match: 100% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same shape as
 * game/OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA2.c, except the starting Vec3 constant is
 * lbl_80144568 and the target is PlaySfxAtPositionB: walks a
 * singly-linked list starting at stack[-2] (next pointer at each node's
 * own +0x0), accumulating each node's own Vec3 at +0x38/+0x3C/+0x40
 * into it (real Gekko paired-single add - see kero_ps_math_asm_blocks
 * memory - hand-transcribed directly from disasm). Finally forwards
 * the accumulated Vec3 (plus stack[-3], stack[-1]) to
 * PlaySfxAtPositionB.
 */
void OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackB2(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *iter = (void *) argStack[-2];
    Vec vec = lbl_80144568;

    while (iter != NULL) {
        register f32 ps0, ps1, ps2, ps3;
        register u8 *node = iter;
        register f32 *out = (f32 *) &vec;
        asm {
            psq_l ps3, 0(out), 0, 0
            psq_l ps1, 0x38(node), 0, 0
            psq_l ps2, 8(out), 1, 0
            psq_l ps0, 0x40(node), 1, 0
            ps_add ps3, ps3, ps1
            ps_add ps2, ps2, ps0
            psq_st ps3, 0(out), 0, 0
            psq_st ps2, 8(out), 1, 0
        }
        iter = *(void **) iter;
    }

    PlaySfxAtPositionB(argStack[-3], &vec, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002B408
 * @note Size: 0x28
 *
 * Sets the chorus of sound-effect voice argSlots[-2] to argSlots[-1].
 */
void OpSetSfxChorus(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardTwoArgsToSndFXChorus(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B430
 * @note Size: 0x28
 *
 * Sets the reverb of sound-effect voice argSlots[-2] to argSlots[-1].
 */
void OpSetSfxReverb(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardTwoArgsToSndFXReverb(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B458
 * @note Size: 0x28
 *
 * Sets the modulation of sound-effect voice argSlots[-2] to argSlots[-1].
 */
void OpSetSfxModulation(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardTwoArgsToSndFXModulation(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B480
 * @note Size: 0x28
 *
 * Sets the pitch bend of sound-effect voice argSlots[-2] to argSlots[-1].
 */
void OpSetSfxPitchBend(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardTwoArgsToSndFXPitchBend(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B4A8
 * @note Size: 0x28
 *
 * Sets the surround panning of sound-effect voice argSlots[-2] to argSlots[-1].
 */
void OpSetSfxSurroundPanning(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardTwoArgsToSndFXSurroundPanning(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B4D0
 * @note Size: 0x28
 *
 * Sets the panning of sound-effect voice argSlots[-2] to argSlots[-1].
 */
void OpSetSfxPanning(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardTwoArgsToSndFXPanning(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B4F8
 * @note Size: 0x28
 *
 * Sets the volume of sound-effect voice argSlots[-2] to argSlots[-1].
 */
void OpSetSfxVolume(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardTwoArgsToSndFXVolume(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B520
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Target's real purpose unconfirmed. Forwards 3 argSlots values (see
 * game/ActorEventRecord.h) to ForwardSwappedToInvokeSoundFnWithCriticalSection - same 0x800CCxxx address region as
 * the earlier-landed sound-param forwarders (game/ForwardSoundParams1-6),
 * likely a sibling of the same subsystem.
 */
void OpForwardSwappedToInvokeSoundFnWithCriticalSection(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardSwappedToInvokeSoundFnWithCriticalSection(stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B550
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer.
 */
void OpPlaySfxPanned(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    PlaySfxPanned(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B578
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer.
 */
void OpInvokeSoundFnWithCriticalSectionCategory0x40(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardToInvokeSoundFnWithCriticalSectionCategory0x40(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B5A0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to PlayUISound (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpPlayUISound(ActorEventRecord *unused, void *ctx) {
    PlayUISound(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B5C4
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards the top argument-stack value (a sound voice ID) to
 * ForwardToThunk800CD3A8, which keys that voice off. Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue36(ActorEventRecord *unused, void *ctx) {
    s32 *stack = (s32 *) ctx;
    ForwardToThunk800CD3A8(stack[-1]);
}

/**
 * @note Address: 0x8002B5E8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Transparent void(void) forwarder to ForwardToFn800CD028
 * (game/ActorInitValueSecondHopTargets.c).
 */
void ForwardVoidCallToFn800CD028(ActorEventRecord *record, void *stack) {
    ForwardToFn800CD028();
}

/**
 * @note Address: 0x8002B608
 * @note Size: 0x38
 * @note Match: 100.00% (fuzzy)
 *
 * Event-forwarder: forwards 2 argSlots values into AttachType8ControllerActor, storing
 * its return in dest->result. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpAttachType8ControllerActor(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) AttachType8ControllerActor((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B640
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards 1 argSlots value to CheckAndMarkSlotFlag, discarding
 * its return value, with no mover.
 */
void OpCheckAndMarkSlotFlag(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    CheckAndMarkSlotFlag((void *) stack[-1], NULL, NULL);
}

/**
 * @note Address: 0x8002B66C
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards 2 argSlots values plus a pointer to a 3rd argSlots slot (not its
 * value) to a 3-arg target, no result stored. Target not independently
 * landed.
 */
void OpForwardTwoValuesAndArrayPtr(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_800511C8(stack[-6], stack[-5], &stack[-4]);
}

/**
 * @note Address: 0x8002B698
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards 4 argSlots values (1 int/pointer, 3 float) to
 * game/SetActorSubStateAnglesAt0x6C.c, no result stored.
 */
void OpSetActorSubStateAnglesAt0x6C(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorSubStateAnglesAt0x6C((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B6C8
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Same shape as OpCheckAndMarkSlotFlag, forwarding to
 * SetLevelSlotStateByteAndFlag instead.
 */
void OpSetLevelSlotStateByteAndFlag(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetLevelSlotStateByteAndFlag((void *) stack[-1], NULL, NULL);
}

/**
 * @note Address: 0x8002B6F4
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards stack[-2] (actor pointer) and stack[-1] (float) to
 * SetActorExtraDataFloatField0x68 (game/SetActorExtraDataFloatField0x68.c) -
 * this is that function's previously-unidentified caller.
 */
void OpSetActorExtraDataFloatField0x68(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetActorExtraDataFloatField0x68((Actor *) argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002B71C
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards 3 argSlots values (1 int/pointer, 2 float) to a 3-arg target, no
 * result stored. Same shape as game/ForwardIntTwoFloats2.c's call to
 * SetProjectileVelocity - likely a sibling function, target not independently
 * landed.
 */
void OpForwardIntTwoFloats1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8005128C((void *) stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B748
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards to DecrementActorCounterByte0x1E_2 (game/ActorCounterByte0x1E_2.c, formerly fn_80051DCC) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpDecrementActorCounterByte0x1E_2(ActorEventRecord *unused, void *ctx) {
    DecrementActorCounterByte0x1E_2(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B76C
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards to IncrementActorCounterByte0x1E_2 (game/ActorCounterByte0x1E_2.c, formerly fn_80051DE0) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpIncrementActorCounterByte0x1E_2(ActorEventRecord *unused, void *ctx) {
    IncrementActorCounterByte0x1E_2(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B790
 * @note Size: 0x48
 * @note Match: 100.00% (fuzzy)
 *
 * Event-forwarder: unpacks 3 int argSlots and 2 float argSlots into fn_80051DF4, storing its return in
 * dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardSpawnParams5(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) fn_80051DF4((Actor *) stack[-5], stack[-4], stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B7D8
 * @note Size: 0x2C
 * @note Match: 100.00% (fuzzy)
 *
 * Byte-for-byte identical shape to game/ForwardPoolFieldToReleaseNode.c,
 * forwarding to ReleasePoolNodeTree (game/ReleasePoolNodeTree.c)
 * instead.
 */
void OpForwardPoolFieldToReleaseNodeChain(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ReleasePoolNodeTree(g_scene->actorPool, (void *) stack[-1]);
}

/**
 * @note Address: 0x8002B804
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Target not independently landed. Forwards 4 argSlots values (2 int, 2
 * float) to a 4-arg target, no result stored. Part of the same SpawnParams
 * family as game/ForwardSpawnParams1-5.c.
 */
void OpForwardSpawnParams6(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80052ED0(stack[-4], stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B838
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Event-forwarder: forwards 2 int argSlots, a NULL pointer literal,
 * and 3 more int argSlots into fn_800529E4, storing its return in
 * dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardSpawnParams3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = fn_800529E4(stack[-5], stack[-4], 0, stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B884
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * Event-forwarder: forwards 3 int argSlots, the `stack` pointer
 * itself, and 1 float argSlot into SpawnActorCode0F, storing its return in
 * dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpSpawnActorCode0F(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnActorCode0F(stack[-4], (Actor *) stack[-3], (Actor *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B8C8
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Real logic 100% correct (confirmed via ground-truth disasm). Forwards
 * 1 argSlots value plus 2 float argSlots values to a 3-arg target - the
 * last float is converted from degrees to radians first (multiplied by
 * 0.01745323f, matching include/dolphin/mtx.h's MTXDegToRad constant).
 * `0.01745323f * x` (not `x * 0.01745323f`) gets the fmuls operand order
 * right, but 2 bytes still differ: the prologue's LR-save `stw` and the
 * 0.01745323f constant load swap order versus retail. Confirmed resistant
 * to source-level fixes: ~20 manual rewrites (hoisted/volatile/register
 * locals, a helper-function extraction MWCC fully inlined back to the
 * same bytes, argument/declaration reordering, pointer-alias access,
 * function-local extern) plus 2 decomp-permuter runs (~30k+ combined
 * iterations, base score 60, zero improvement, no candidate ever beat
 * baseline) all reproduce the identical 2-instruction swap - a genuine
 * MWCC prologue-scheduling tie with no earlier statement to reorder
 * against, not the same class of gap the permuter has closed elsewhere
 * in this project. Target now landed as game/ActorCounterByte0x1D_3.c's
 * SetActorExtraDataFloatFields0x3CAnd0x40 (formerly fn_8004C27C).
 */
void OpSetActorExtraDataFloatFields0x3CAnd0x40(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorExtraDataFloatFields0x3CAnd0x40((Actor *) stack[-3], *(f32 *) &stack[-2], 0.01745323f * *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B8FC
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards to DecrementActorCounterByte0x1D_3 (game/ActorCounterByte0x1D_3.c, formerly fn_8004C28C) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpDecrementActorCounterByte0x1D_3(ActorEventRecord *unused, void *ctx) {
    DecrementActorCounterByte0x1D_3(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B920
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Forwards to IncrementActorCounterByte0x1D_3 (game/ActorCounterByte0x1D_3.c, formerly fn_8004C2A0) (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpIncrementActorCounterByte0x1D_3(ActorEventRecord *unused, void *ctx) {
    IncrementActorCounterByte0x1D_3(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B944
 * @note Size: 0x48
 * @note Match: 100.00% (fuzzy)
 *
 * Event-forwarder: forwards 3 int argSlots, the `stack` pointer
 * itself, and 2 float argSlots into InitActorCode0C, storing its return
 * in dest->result. Same "spawn"-shaped argument pattern as the other
 * game/ForwardSpawnParamsN.c siblings. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardSpawnParams1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = InitActorCode0C(stack[-5], stack[-4], stack[-3], (void *) stack, *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}
