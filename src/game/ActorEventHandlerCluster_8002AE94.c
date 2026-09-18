#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/SinCosPoly.h"
#include <dolphin/vec.h>
#include "game/SetVec3Fields.h"
#include "game/fn_800CBDD4.h"
#include "game/PlayUISound.h"
#include "game/fn_800CC540.h"
#include "game/ActorManager.h"
#include "game/SpawnActorMarker.h"
#include "game/OpForwardActorInitValue12.h"
#include "game/OpForwardActorInitValue36.h"
#include "game/OpForwardSoundParams1.h"
#include "game/OpForwardSoundParams2.h"
#include "game/OpForwardSoundParams3.h"
#include "game/OpForwardSoundParams4.h"
#include "game/OpForwardSoundParams7.h"
#include "game/OpForwardTwoValues10.h"
#include "game/OpForwardTwoValues11.h"
#include "game/OpForwardTwoValues12.h"
#include "game/OpForwardTwoValues13.h"
#include "game/OpForwardTwoValues5.h"
#include "game/OpForwardTwoValues6.h"
#include "game/OpForwardTwoValues7.h"
#include "game/OpForwardTwoValues8.h"
#include "game/OpForwardTwoValues9.h"
#include "game/OpSpawnActorWithColor1.h"

/* fn_800CC56C/ForwardToInvokeSoundFnWithCriticalSectionCategory0x40's real signatures (u16,u8) are
 * narrower than this file's own original (s32,s32) shape - kept local
 * since matching the real headers' narrower types changes these
 * already-matched functions' generated code (register allocation is
 * sensitive to the exact declared types here). */
extern void fn_800CC56C(s32 a, s32 b);
extern void ForwardToInvokeSoundFnWithCriticalSectionCategory0x40(s32 a, s32 b);

extern f32 lbl_8029CFD8;
extern Vec lbl_80144574;
extern Vec lbl_80144568;
/* ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0x5D..800CBA30's real bodies (game/ForwardTwoValuesHandlerCluster_800CB970.c)
 * are confirmed True 100% void(void) - each one ignores both incoming
 * argSlot values and tail-calls its own unnamed target with no arguments
 * of its own. This dispatcher's own call sites still set up the 2 real
 * argSlot values in r3/r4 per retail's disasm (a generic 2-arg ABI shared
 * with every other handler in this cluster), so the local 2-arg extern
 * here is the correct match for THIS call site, not the real 0-arg
 * header - matching ForwardToThunk800CD3A8's already-commented case below. */
extern void ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0x5D(s32 a, s32 b);
extern void ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0x5B(s32 a, s32 b);
extern void ForwardZeroArgToMaybeSafeCallFn801090E0Category0x1(s32 a, s32 b);
extern void ForwardZeroArgToMaybeSafeCallFn801090E0Category0x80(s32 a, s32 b);
extern void ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0x83(s32 a, s32 b);
extern void ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0xA(s32 a, s32 b);
extern void ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0x7(s32 a, s32 b);
extern void ForwardToThunk800CD3A8(s32 arg);  /* real body (game/sweep/sweep_800CBD38.c) takes
                           no args - this generic wrapper still forwards a value
                           the same way as its unnamed-target siblings */

/**
 * @note Address: 0x8002AE94
 * @note Size: 0xCC
 * @note Match: 99.41%
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * stack[-4] is a pointer to some struct with a base-position Vec3 at
 * +0x38/+0x3C/+0x40 and a 2D offset (dx,dz) at +0x64/+0x5C. Rotates
 * that offset by `stack[-3]` degrees (converted via lbl_8029CFD8, a
 * degrees-to-radians constant) using SinCosPoly, scales the rotated
 * vector by `stack[-2]`, adds it to the base position (Y gets
 * `stack[-1]` added directly, unrotated), and writes the result via
 * fn_8012D274 (Vec3 setter, see game/SetVec3Fields.c) into the
 * pointer stored at g_actorManager's own +0xC field.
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
void OpSetActorManagerPositionFromRotatedOffset(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    f32 *dest = (f32 *) g_actorManager->primaryWidget;
    u8 *base = (u8 *) argStack[-4];
    f32 angle = lbl_8029CFD8 * *(f32 *) &argStack[-3];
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

    fn_8012D274(dest, x, y, z);
}

/**
 * @note Address: 0x8002AF60
 * @note Size: 0x68
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable, entry 317 (see
 * game/ActorEventRecord.h; no direct `bl` callers found anywhere else
 * in the project). Forwards 8 argSlots values (2 int, 4 float, 2 int,
 * in that order) to fn_800CBDD4 (target not independently landed -
 * signature a working guess from this call site), then calls
 * Nop_800CBA50 (an empty stub per symbols.txt) with the returned
 * pointer and stack[-1]. Stores the returned pointer into
 * record->result.
 */
void OpSpawnActorExtended1(ActorEventRecord *record, void *stack) {
    extern void Nop_800CBA50(void *a, f32 b);

    s32 *argStack = (s32 *) stack;
    void *obj = fn_800CBDD4(argStack[-9], argStack[-8], *(f32 *) &argStack[-7], *(f32 *) &argStack[-6], *(f32 *) &argStack[-5],
                             *(f32 *) &argStack[-4], argStack[-3], argStack[-2]);

    Nop_800CBA50(obj, *(f32 *) &argStack[-1]);
    record->result = (s32) obj;
}

/**
 * @note Address: 0x8002AFC8
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Event-forwarder: unpacks 6 argSlots values (2 ints, 4 floats) into
 * fn_800CC04C, then forwards a 7th float argSlot into the no-op-
 * bodied Nop_800CBA50, storing fn_800CC04C's return in dest->result.
 * Sibling of game/ForwardSoundParams3.c (same fn_800CC04C callee,
 * fewer args). Reached only through g_actorEventOpcodeTable.
 */
void OpForwardSoundParams4(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    extern s32 fn_800CC04C(s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);
    extern void Nop_800CBA50(f32 a);

    s32 result = fn_800CC04C(stack[-7], stack[-6], *(f32 *) &stack[-5], *(f32 *) &stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2]);
    Nop_800CBA50(*(f32 *) &stack[-1]);
    dest->result = result;
}

/**
 * @note Address: 0x8002B028
 * @note Size: 0x5C
 * @note Match: 100%
 *
 * `dest`/`stack` are the real record/argSlots pair, not independent
 * pointers. Spawns via fn_800CBF34 (2 int, 1 float, 2 int args; target
 * not independently landed - signature shared with the confirmed call
 * shape in game/OpSpawnActorWithColor2.c), then calls the confirmed
 * no-op Nop_800CBA50 with another float argSlot. Stores the spawn
 * result into dest->result.
 */
void OpSpawnActorWithColor1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    extern s32 fn_800CBF34(s32 a, s32 b, f32 c, s32 d, s32 e);
    extern void Nop_800CBA50(f32 a);

    s32 result = fn_800CBF34(stack[-6], stack[-5], *(f32 *) &stack[-4], stack[-3], stack[-2]);

    Nop_800CBA50(*(f32 *) &stack[-1]);
    dest->result = result;
}

/**
 * @note Address: 0x8002B084
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Event-forwarder: unpacks 3 argSlots values into SpawnActorMarker, then
 * forwards a 4th float argSlot into the no-op-bodied Nop_800CBA50,
 * storing SpawnActorMarker's return in dest->result. Sibling of
 * game/ForwardSoundParams4.c and game/ForwardSoundParams1.c (same
 * Nop_800CBA50 tail call). Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardSoundParams3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    extern void Nop_800CBA50(f32 a);

    s32 result = (s32) SpawnActorMarker(stack[-4], (void *) stack[-3], *(f32 *) &stack[-2]);
    Nop_800CBA50(*(f32 *) &stack[-1]);
    dest->result = result;
}

/**
 * @note Address: 0x8002B0D8
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable, entry 313 (see
 * game/ActorEventRecord.h; no direct `bl` callers found anywhere else
 * in the project). Forwards 8 argSlots values (2 int, 4 float, 2 int,
 * in that order) to fn_800CBDD4 (see game/OpSpawnActorExtended1.c
 * for the same target) and stores the returned pointer into
 * record->result.
 */
void OpSpawnActorExtended2(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    record->result = (s32) fn_800CBDD4(argStack[-8], argStack[-7], *(f32 *) &argStack[-6], *(f32 *) &argStack[-5],
                                        *(f32 *) &argStack[-4], *(f32 *) &argStack[-3], argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002B12C
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Event-forwarder: unpacks 2 int argSlots plus the `stack` pointer itself
 * and 4 float argSlots into fn_800CC04C (same callee as
 * game/ForwardSoundParams4.c, different arg shape), storing its return
 * in dest->result. Reached only through g_actorEventOpcodeTable. True
 * 100%. Graduated out of the sweep pile.
 */
void OpForwardSoundParams2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    extern s32 fn_800CC04C(s32 a, s32 b, void *c, f32 d, f32 e, f32 f, f32 g);

    dest->result = fn_800CC04C(stack[-6], stack[-5], (void *) stack, *(f32 *) &stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002B178
 * @note Size: 0x48
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable, entry 219 (see
 * game/ActorEventRecord.h; no direct `bl` callers found anywhere else
 * in the project). Forwards 5 argSlots values (2 int, 1 float, 2 int,
 * in that order) to fn_800CBF34 (target not independently landed - a
 * working guess from this call site) and stores the returned pointer
 * into record->result.
 */
void OpSpawnActorWithColor2(ActorEventRecord *record, void *stack) {
    extern void *fn_800CBF34(s32 a, s32 b, f32 c, s32 d, s32 e);

    s32 *argStack = (s32 *) stack;

    record->result = (s32) fn_800CBF34(argStack[-5], argStack[-4], *(f32 *) &argStack[-3], argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002B1C0
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Event-forwarder: unpacks 2 int argSlots and 1 float argSlot into
 * SpawnActorMarker (same callee as game/ForwardSoundParams3.c, different
 * arg shape), storing its return in dest->result. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardSoundParams1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnActorMarker(stack[-3], (void *) stack[-2], *(f32 *) &stack[-1]);
}

/* MaybeInvokeMarkerCallbackA's real signature is (s32 flags16, void *pos,
 * f32 extraFloat) - see game/InvokeMarkerCallbackA.c. `c` (r5) here is a
 * genuinely dead extra int register: this call site's own real disasm
 * still loads a real (non-garbage) value into r5 before the `bl` (this
 * exact call site, 0x8002B26C, is listed among MaybeInvokeMarkerCallbackA's
 * confirmed callers there), matching retail's own compiled bytes even
 * though the real callee never reads r5. `d` (f1) is NOT dead - it's the
 * real `extraFloat` parameter, threaded through to fn_80119718's own
 * float argument (see game/InvokeMarkerCallbackA.c/game/InvokeMarker.c). */
extern void MaybeInvokeMarkerCallbackA(s32 a, void *pos, s32 c, f32 d);

/**
 * @note Address: 0x8002B200
 * @note Size: 0x80
 * @note Match: 93.28%
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Builds a Vec3 from
 * stack[-5]/stack[-4]/stack[-3], then walks a singly-linked list starting
 * at stack[-6] (next pointer at each node's own +0x0), accumulating
 * each node's own Vec3 at +0x38/+0x3C/+0x40 into it (real Gekko
 * paired-single add: xy as one pair, z alone - m2c can't decode ps_*
 * math, see kero_ps_math_asm_blocks memory - hand-transcribed directly
 * from disasm). Finally forwards the accumulated Vec3 (plus stack[-7],
 * stack[-1], stack[-2]) to MaybeInvokeMarkerCallbackA.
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

    MaybeInvokeMarkerCallbackA(argStack[-7], vec, argStack[-1], *(f32 *) &argStack[-2]);
}

/* MaybeInvokeMarkerCallbackB's real signature is (s32 flags16, void *pos,
 * f32 extraFloat) - see game/InvokeMarkerCallbackA.c. This exact 3-param
 * shape already matches the real shared header
 * (include/game/InvokeMarkerCallbackA.h); declared locally here rather
 * than included, matching this file's own established local-extern
 * style for MaybeInvokeMarkerCallbackA (which genuinely needs a wider,
 * non-header-matching local shape - see that extern's own comment). */
extern void MaybeInvokeMarkerCallbackB(s32 a, void *pos, f32 c);

/**
 * @note Address: 0x8002B280
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same shape as
 * game/OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA1.c: builds a Vec3 from stack[-4]/stack[-3]/stack[-2],
 * walks a singly-linked list starting at stack[-5] (next pointer at
 * each node's own +0x0), accumulating each node's own Vec3 at
 * +0x38/+0x3C/+0x40 into it (real Gekko paired-single add - see
 * kero_ps_math_asm_blocks memory - hand-transcribed directly from
 * disasm). Finally forwards the accumulated Vec3 (plus stack[-6],
 * stack[-1]) to MaybeInvokeMarkerCallbackB.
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

    MaybeInvokeMarkerCallbackB(argStack[-6], vec, *(f32 *) &argStack[-1]);
}

/* MaybeInvokeMarkerCallbackA's real signature is (s32 flags16, void *pos,
 * f32 extraFloat) - see game/InvokeMarkerCallbackA.c. `c` (r5) is a
 * genuinely dead extra int register matching this call site's own real
 * register setup (retail loads a real, non-garbage r5 value before the
 * `bl` even though the real callee never reads it). `d` (f1) is NOT
 * dead - it's the real `extraFloat` parameter, threaded through to
 * fn_80119718's own float argument. */
extern void MaybeInvokeMarkerCallbackA(s32 a, void *pos, s32 c, f32 d);

/**
 * @note Address: 0x8002B2FC
 * @note Size: 0x88
 * @note Match: 94.12%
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
 * MaybeInvokeMarkerCallbackA.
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

    MaybeInvokeMarkerCallbackA(argStack[-4], &vec, argStack[-1], *(f32 *) &argStack[-2]);
}

/* See this file's earlier MaybeInvokeMarkerCallbackB extern comment
 * (game/OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackB1, above). */
extern void MaybeInvokeMarkerCallbackB(s32 a, void *pos, f32 c);

/**
 * @note Address: 0x8002B384
 * @note Size: 0x84
 * @note Match: 100%
 *
 * Entry in the g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same shape as
 * game/OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA2.c, except the starting Vec3 constant is
 * lbl_80144568 and the target is MaybeInvokeMarkerCallbackB: walks a
 * singly-linked list starting at stack[-2] (next pointer at each node's
 * own +0x0), accumulating each node's own Vec3 at +0x38/+0x3C/+0x40
 * into it (real Gekko paired-single add - see kero_ps_math_asm_blocks
 * memory - hand-transcribed directly from disasm). Finally forwards
 * the accumulated Vec3 (plus stack[-3], stack[-1]) to
 * MaybeInvokeMarkerCallbackB.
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

    MaybeInvokeMarkerCallbackB(argStack[-3], &vec, *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002B408
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues13(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0x5D(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B430
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues12(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0x5B(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B458
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues11(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardZeroArgToMaybeSafeCallFn801090E0Category0x1(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B480
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues10(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardZeroArgToMaybeSafeCallFn801090E0Category0x80(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B4A8
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues9(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0x83(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B4D0
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues8(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0xA(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B4F8
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues7(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardZeroArgToMaybeSafeCallFn80108FFCCategory0x7(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B520
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; target's real purpose
 * unconfirmed. Forwards 3 argSlots values (see game/ActorEventRecord.h)
 * to fn_800CC540 - same 0x800CCxxx address region as the earlier-landed
 * sound-param forwarders (game/ForwardSoundParams1-6), likely a
 * sibling of the same subsystem. Reached only through
 * g_actorEventOpcodeTable, entry 161 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardSoundParams7(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_800CC540(stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B550
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues6(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_800CC56C(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B578
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues5(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    ForwardToInvokeSoundFnWithCriticalSectionCategory0x40(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002B5A0
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to MaybePlayUISound (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue12(ActorEventRecord *unused, void *ctx) {
    MaybePlayUISound(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B5C4
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to ForwardToThunk800CD3A8 (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue36(ActorEventRecord *unused, void *ctx) {
    ForwardToThunk800CD3A8(*(s32 *) ((u8 *) ctx - 4));
}
