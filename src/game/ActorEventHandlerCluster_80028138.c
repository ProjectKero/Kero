#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>
#include <dolphin/mtx.h>
#include "game/MaybeInitActorVec6AndAngleFields.h"
#include "game/fn_800BD57C.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/fn_8012CEC0.h"
#include "game/SetupActorFogCurveParams.h"
#include "game/SetVec3Fields.h"
#include "game/BuildRotationMatrices.h"
#include "game/CopyActorManagerSlotWidget.h"
#include "game/fn_800ABF8C.h"
#include "game/ActorManager.h"
#include "game/OpForwardActorPoolValue.h"
#include "game/OpForwardAspectRatio.h"
#include "game/OpForwardAxisAngleToActorManagerRotation.h"
#include "game/OpForwardFloatAdd.h"
#include "game/OpForwardFloatDiv.h"
#include "game/OpForwardFloatMul.h"
#include "game/OpForwardFloatSub.h"
#include "game/OpForwardGlobalTwoValues1.h"
#include "game/OpForwardIntAdd.h"
#include "game/OpForwardIntDiv.h"
#include "game/OpForwardIntMul.h"
#include "game/OpForwardIntSub.h"
#include "game/OpForwardPtrThreeFloats1.h"

extern const f32 kPi;
extern const f32 kHalfCircleDegrees;
extern f32 lbl_8029CFC0;
extern const f32 kActorEventFloatZero;
extern Vec lbl_80166450[3]; /* real identity axis/basis table, see game/ActorEventHandlerCluster_80028B24.c's own extern comment */

/**
 * @note Address: 0x80028138
 * @note Size: 0xA0 total (8 functions, 0x14 each)
 * @note Match: 100%
 *
 * A retail-contiguous cluster of 8 two-value arithmetic ops on
 * argSlots, all reached only through g_actorEventOpcodeTable: each
 * reads `stack[-2]`/`stack[-1]` (as f32 or s32 depending on the op),
 * combines them, and stores the result into dest->result (float
 * results reinterpreted via `*(f32 *) &dest->result`, matching the
 * shared-scratch-slot convention documented in game/ActorEventRecord.h).
 */
void OpForwardFloatDiv(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    *(f32 *) &dest->result = *(f32 *) &stack[-2] / *(f32 *) &stack[-1];
}

void OpForwardFloatMul(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    *(f32 *) &dest->result = *(f32 *) &stack[-2] * *(f32 *) &stack[-1];
}

void OpForwardIntDiv(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = stack[-2] / stack[-1];
}

void OpForwardIntMul(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = stack[-2] * stack[-1];
}

void OpForwardFloatSub(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    *(f32 *) &dest->result = *(f32 *) &stack[-2] - *(f32 *) &stack[-1];
}

void OpForwardFloatAdd(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    *(f32 *) &dest->result = *(f32 *) &stack[-2] + *(f32 *) &stack[-1];
}

void OpForwardIntSub(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = stack[-2] - stack[-1];
}

void OpForwardIntAdd(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = stack[-2] + stack[-1];
}

/**
 * @note Address: 0x800281D8
 * @note Size: 0xB8
 * @note Match: 100%
 *
 * Entry 441 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Builds a
 * 3-Euler-angle rotation matrix via fn_801421E8 from
 * `stack[-3]`/`stack[-2]`/`stack[-1]` (each scaled by a shared
 * const-over-const ratio), then scatters the resulting 3x3 rotation
 * submatrix into g_actorManager's own +0xC nested struct's own
 * +0xC..+0x2C fields.
 */
void OpSetActorManagerRotationFromEulerAngles(ActorEventRecord *record, void *stack) {
    f32 *listF = (f32 *) stack;
    Mtx44 mtx __attribute__((aligned(16)));
    f32 c2 = kHalfCircleDegrees;
    f32 product;
    f32 c1 = kPi;
    u8 *rot = (u8 *) g_actorManager->primaryWidget;

    product = c1;
    product = product * listF[-3];
    fn_801421E8(mtx, product / c2, (c1 * listF[-2]) / c2, (c1 * listF[-1]) / c2);

    *(f32 *) (rot + 0xC) = mtx[0][0];
    *(f32 *) (rot + 0x10) = mtx[1][0];
    *(f32 *) (rot + 0x14) = mtx[2][0];
    *(f32 *) (rot + 0x18) = mtx[0][1];
    *(f32 *) (rot + 0x1C) = mtx[1][1];
    *(f32 *) (rot + 0x20) = mtx[2][1];
    *(f32 *) (rot + 0x24) = mtx[0][2];
    *(f32 *) (rot + 0x28) = mtx[1][2];
    *(f32 *) (rot + 0x2C) = mtx[2][2];
}

/**
 * @note Address: 0x80028290
 * @note Size: 0x64
 * @note Match: 78.80%
 *
 * Entry 379 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: builds a 6-float array from `stack[-6..-1]`
 * and forwards it plus `stack[-7]` and `g_actorManager->primaryWidget`
 * to MaybeInitActorVec6AndAngleFields (now independently landed, game/MaybeInitActorVec6AndAngleFields.c - the
 * earlier "3-arg signature ... not independently landed" note here was
 * stale/wrong, apparently checked against an unrelated asm dump;
 * MaybeInitActorVec6AndAngleFields's real signature has a 4th `f32 *vec3` parameter, and
 * retail's own disasm here confirms it's `&vec[3]` - the array's own
 * back half, not a separate value). NonMatching: correct control
 * flow/values, but a residual register-allocation/scheduling gap
 * remains (retail computes a dead intermediate pointer to the array's
 * own +0xC offset that we couldn't reproduce the exact effect of).
 */
void OpForwardActorSixFloatArray1(ActorEventRecord *record, void *stack) {
    f32 *listF = (f32 *) stack;
    f32 vec[6];
    ActorManager *mgr;
    void *actor;

    vec[0] = listF[-6];
    vec[1] = listF[-5];
    vec[2] = listF[-4];
    vec[3] = listF[-3];
    vec[4] = listF[-2];
    vec[5] = listF[-1];

    mgr = g_actorManager;
    actor = mgr->primaryWidget;
    MaybeInitActorVec6AndAngleFields(actor, vec, listF[-7], &vec[3]);
}

/**
 * @note Address: 0x800282F4
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Entry 187 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards
 * g_actorManager's own +0xC actor pointer, `(stack[-3]*c1)/c2`,
 * `(stack[-2]*c1)/c2` and `stack[-1]` directly (unscaled) to fn_800BD57C
 * (not independently landed).
 */
void OpForwardActorTwoScaledFloatsOneFloat1(ActorEventRecord *record, void *stack) {
    f32 *listF = (f32 *) stack;
    f32 c1 = kPi;
    f32 c2 = kHalfCircleDegrees;
    f32 mulA = c1 * listF[-3];
    f32 mulB = c1 * listF[-2];
    f32 arg = listF[-1];
    void *actor = g_actorManager->primaryWidget;

    fn_800BD57C(actor, mulA / kHalfCircleDegrees, mulB / c2, arg);
}

/**
 * @note Address: 0x80028340
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Forwards g_actorManager
 * itself (the raw pointer, not a dereferenced field) plus 2 argSlots
 * values to a 3-arg target, no result stored. Target not independently
 * landed.
 */
void OpForwardGlobalTwoValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    CopyActorManagerSlotWidget(g_actorManager, stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80028370
 * @note Size: 0x28
 * @note Match: 100%
 *
 * A tiny forwarding wrapper reached only through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries):
 * passes the global actor pool (`g_actorManager`) and `*(arg1-4)` (a
 * field just before the incoming pointer) to fn_800ABF8C (not
 * independently landed). The first parameter (`unused`) is genuinely
 * dead - retail never touches r3, only reads r4 directly.
 */
void OpForwardActorPoolValue(ActorEventRecord *unused, void *arg1) {
    fn_800ABF8C(g_actorManager, *(s32 *) ((u8 *) arg1 - 4));
}

/**
 * @note Address: 0x80028398
 * @note Size: 0x48
 * @note Match: 78.89%
 *
 * Entry 184 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: sets g_actorManager's own +0xC actor
 * pointer's own +0x164 field to `(c1 * (actor->0x160 * stack[-1])) /
 * c2`, then calls SetupActorFogCurveParams(actor) (not independently landed).
 * NonMatching: correct control flow/values, but a residual instruction-
 * scheduling gap remains in the constant/global-load ordering (retail
 * loads `lbl_8029CFC0` before dereferencing `g_actorManager`'s own +0xC
 * field; this compile does the reverse - 4/18 words differ,
 * raw_bytes_match-confirmed). decomp-permuter (`-j 8 --better-only
 * --stop-on-zero`, real GC/2.7 flags incl. `-use_lmw_stmw on -lang=c`)
 * ran 34,600+ iterations from an isolated single-function base and never
 * beat the base score once - a genuine plateau, not a short-run false
 * negative, not chased further.
 */
void OpScaleActorField0x160IntoField0x164(ActorEventRecord *record, void *stack) {
    f32 *listF = (f32 *) stack;
    f32 c1 = kPi;
    f32 c2 = lbl_8029CFC0;
    ActorManager *mgr = g_actorManager;
    f32 arg = listF[-1];
    void *actor = mgr->primaryWidget;
    f32 val = c1 * (*(f32 *) ((u8 *) actor + 0x160) * arg);

    *(f32 *) ((u8 *) actor + 0x164) = val / c2;
    SetupActorFogCurveParams(actor);
}

/**
 * @note Address: 0x800283E0
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable, 0-arg (no `stack` use).
 * Reads the RenderState pointer off g_actorManager's own +0xC field and
 * computes its projection aspect ratio (+0x164/+0x160, scaled by the
 * shared kPi/lbl_8029CFC0 constants) into dest->result.
 */
void OpForwardAspectRatio(ActorEventRecord *dest, void *stack) {
    extern const f32 kPi;
    extern f32 lbl_8029CFC0;

    void *renderState = g_actorManager->primaryWidget;

    *(f32 *) &dest->result = (lbl_8029CFC0 * *(f32 *) ((u8 *) renderState + 0x164))
        / (kPi * *(f32 *) ((u8 *) renderState + 0x160));
}

/**
 * @note Address: 0x8002840C
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Entry 182 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards
 * g_actorManager's own +0xC actor pointer, `stack[-2]` (as a pointer), a
 * shared float constant, `stack[-1]` (as a float), and the same constant
 * again to SetupVec3AddPairedSingle (real 5-arg signature: stores srcVec + 3 floats
 * into the actor's own +0x300/+0x2F4/+0x2F8/+0x2FC fields, then derives
 * +0x304/+0x30C from them; not independently landed).
 */
void OpForwardActorVecAndFloatToField0x300Group(ActorEventRecord *record, void *stack) {
    SetupVec3AddPairedSingle(g_actorManager->primaryWidget,
                *(void **) ((u8 *) stack - 8),
                kActorEventFloatZero,
                *(f32 *) ((u8 *) stack - 4),
                kActorEventFloatZero);
}

/**
 * @note Address: 0x80028448
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Entry 181 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: both `record`/`stack` are genuinely unused
 * (classic dead-K&R-argument shape, cf. game/ForwardGlobalTwoValues1.c's
 * OpForwardActorPoolValue). Forwards g_actorManager's own +0xC actor
 * pointer (twice) plus that actor+0x304 and a fixed table entry
 * (lbl_80166450+0xC) to fn_8012CEC0 - same 4-arg call shape used in
 * game/OpSpawnActorFromDirectionVector.c's alloc path.
 */
void OpForwardActorPair(ActorEventRecord *record, void *stack) {
    void *actor = g_actorManager->primaryWidget;

    fn_8012CEC0(actor, actor, (u8 *) actor + 0x304, &lbl_80166450[1]);
}

/**
 * @note Address: 0x80028484
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Entry 180 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Another g_actorManager->0xC cluster sibling
 * (see game/OpForwardActorTwoScaledFloatsOneFloat1.c/OpScaleActorField0x160IntoField0x164.c). Builds a local Vec3 from
 * `stack[-3..-1]` and forwards the actor pointer (twice), that vec, and
 * `lbl_80166450 + 0xC` to fn_8012CEC0 (same 4-pointer helper as
 * game/OpSpawnActorFromDirectionVector.c's tail call, not independently landed).
 */
void OpForwardActorPairWithBuiltVec3(ActorEventRecord *record, void *stack) {
    f32 *listF = (f32 *) stack;
    f32 vec[3];
    void *actor = g_actorManager->primaryWidget;

    vec[0] = listF[-3];
    vec[1] = listF[-2];
    vec[2] = listF[-1];
    fn_8012CEC0(actor, actor, vec, &lbl_80166450[1]);
}

/**
 * @note Address: 0x800284D8
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Reads g_actorManager's
 * own +0xC field and forwards it plus 3 argSlots values (all float) to
 * a 4-arg target, no result stored. Target not independently landed.
 */
void OpForwardPtrThreeFloats1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8012D274((f32 *) g_actorManager->primaryWidget, *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002850C
 * @note Size: 0xB0
 * @note Match: 100%
 *
 * Real logic 100% confirmed via ground-truth disasm. Builds a rotation
 * matrix via AxisAngleToMtx44 from an axis (stack[-4..-2], a Vec3) and
 * an angle (stack[-1]), then scatters the resulting 3x3 rotation
 * submatrix (skipping the translation row/homogeneous column) into
 * g_actorManager's own +0xC nested struct, flattened row-major into 9
 * consecutive floats at +0xC/+0x10/+0x14, +0x18/+0x1C/+0x20,
 * +0x24/+0x28/+0x2C - real field name/struct not yet identified.
 */
void OpForwardAxisAngleToActorManagerRotation(ActorEventRecord *owner, void *stack) {
    f32 axis[3];
    Mtx44 mtx __attribute__((aligned(16)));
    u8 *rot = (u8 *) g_actorManager->primaryWidget;

    axis[0] = ((f32 *) stack)[-4];
    axis[1] = ((f32 *) stack)[-3];
    axis[2] = ((f32 *) stack)[-2];
    AxisAngleToMtx44(mtx, axis, ((f32 *) stack)[-1]);

    *(f32 *) (rot + 0xC) = mtx[0][0];
    *(f32 *) (rot + 0x10) = mtx[1][0];
    *(f32 *) (rot + 0x14) = mtx[2][0];
    *(f32 *) (rot + 0x18) = mtx[0][1];
    *(f32 *) (rot + 0x1C) = mtx[1][1];
    *(f32 *) (rot + 0x20) = mtx[2][1];
    *(f32 *) (rot + 0x24) = mtx[0][2];
    *(f32 *) (rot + 0x28) = mtx[1][2];
    *(f32 *) (rot + 0x2C) = mtx[2][2];
}
