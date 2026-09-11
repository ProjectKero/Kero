#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <dolphin/mtx.h>
#include "game/fn_800BCB44.h"
#include "game/fn_800BD57C.h"
#include "game/fn_800BDC60.h"
#include "game/fn_8012CEC0.h"
#include "game/fn_8012D2B4.h"
#include "game/SetVec3Fields.h"
#include "game/BuildRotationMatrices.h"
#include "game/fn_800ABE58.h"
#include "game/fn_800ABF8C.h"

extern void *g_actorManager;
extern const f32 kPi;
extern const f32 kHalfCircleDegrees;
extern f32 lbl_8029CFC0;
extern const f32 kActorEventFloatZero;
extern u8 lbl_80166450[];

/**
 * @note Address: 0x80028138
 * @note Size: 0xA0 total (8 functions, 0x14/0x14/0x14/0x14/0x14/0x14/0x14/0x14)
 *
 * A cohesive, retail-contiguous cluster of 8 byte-identical-shape
 * two-value arithmetic ops on argSlots, all reached only through
 * g_actorInitValueHandlers: each reads `list[-2]`/`list[-1]` (as f32 or
 * s32 depending on the op), combines them, and stores the result into
 * dest->result (float results reinterpreted via `*(f32 *) &dest->result`,
 * matching the shared-scratch-slot convention documented in
 * game/ActorEventRecord.h). Math/algorithm reduction (plain arithmetic) -
 * no further ambiguity about intent. All 8 confirmed TRUE 100%. Graduated
 * out of the sweep pile as one unit.
 */
void MaybeForwardFloatDiv(ActorEventRecord *dest, s32 *list) {
    *(f32 *) &dest->result = *(f32 *) &list[-2] / *(f32 *) &list[-1];
}

void MaybeForwardFloatMul(ActorEventRecord *dest, s32 *list) {
    *(f32 *) &dest->result = *(f32 *) &list[-2] * *(f32 *) &list[-1];
}

void MaybeForwardIntDiv(ActorEventRecord *dest, s32 *list) {
    dest->result = list[-2] / list[-1];
}

void MaybeForwardIntMul(ActorEventRecord *dest, s32 *list) {
    dest->result = list[-2] * list[-1];
}

void MaybeForwardFloatSub(ActorEventRecord *dest, s32 *list) {
    *(f32 *) &dest->result = *(f32 *) &list[-2] - *(f32 *) &list[-1];
}

void MaybeForwardFloatAdd(ActorEventRecord *dest, s32 *list) {
    *(f32 *) &dest->result = *(f32 *) &list[-2] + *(f32 *) &list[-1];
}

void MaybeForwardIntSub(ActorEventRecord *dest, s32 *list) {
    dest->result = list[-2] - list[-1];
}

void MaybeForwardIntAdd(ActorEventRecord *dest, s32 *list) {
    dest->result = list[-2] + list[-1];
}

/**
 * @note Address: 0x800281D8
 * @note Size: 0xB8
 *
 * Entry 441 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: builds a 3-Euler-angle rotation matrix via
 * fn_801421E8 (real 4-arg signature confirmed via its own disasm at
 * build/GKREB2/asm/auto_01_801421E8_text.s - 3 SinCosPoly calls, same
 * family as game/BuildRotationMatrices.c's 1/2-angle siblings) from
 * `list[-3]`/`list[-2]`/`list[-1]` each scaled by a shared
 * const-over-const ratio, then scatters the resulting 3x3 rotation
 * submatrix into g_actorManager's own +0xC nested struct's own
 * +0xC..+0x2C fields - the exact same scatter shape
 * game/ForwardAxisAngleToActorManagerRotation.c uses. TRUE 100%
 * (2026-09-10, rawdiff-confirmed IDENTICAL). 2026-09-04: declaration-order
 * fix (c2/kHalfCircleDegrees declared before c1/kPi) closed 3 of 8 raw
 * diffs by getting kPi's own FPR to match retail exactly. 2026-09-10:
 * decomp-permuter (genetic, -j 18, ~12,300 iterations) found the last
 * fix - splitting the first `c1 * listF[-3]` product into 2 statements
 * (`product = c1; product = product * listF[-3];`) instead of one
 * expression, matching this project's own documented "computation-order"
 * register-tiebreak lever (see kero_register_tiebreak_playbook). Closed
 * the final 5-word gap to a real byte-exact match.
 */
void OpSetActorManagerRotationFromEulerAngles(ActorEventRecord *record, void *list) {
    f32 *listF = (f32 *) list;
    Mtx44 mtx __attribute__((aligned(16)));
    f32 c2 = kHalfCircleDegrees;
    f32 product;
    f32 c1 = kPi;
    u8 *rot = *(u8 **) ((u8 *) g_actorManager + 0xC);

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
 *
 * Entry 379 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: builds a 6-float array from `list[-6..-1]`
 * and forwards it plus `list[-7]` and g_actorManager's own +0xC actor
 * pointer to fn_800BCB44 (real 3-arg signature confirmed via its own
 * disasm at build/GKREB2/asm/auto_01_800BC168_text.s - not
 * independently landed). NonMatching: correct control flow/values, but
 * a residual register-allocation/scheduling gap remains (retail
 * computes a dead intermediate pointer to the array's own +0xC offset
 * that we couldn't reproduce the exact effect of).
 */
void OpForwardActorSixFloatArray1(ActorEventRecord *record, void *list) {
    f32 *listF = (f32 *) list;
    f32 vec[6];
    void *mgr;
    void *actor;

    vec[0] = listF[-6];
    vec[1] = listF[-5];
    vec[2] = listF[-4];
    vec[3] = listF[-3];
    vec[4] = listF[-2];
    vec[5] = listF[-1];

    mgr = g_actorManager;
    actor = *(void **) ((u8 *) mgr + 0xC);
    fn_800BCB44(actor, vec, listF[-7]);
}

/**
 * @note Address: 0x800282F4
 * @note Size: 0x4C
 *
 * Entry 187 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: forwards g_actorManager's own +0xC actor
 * pointer, `(list[-3]*c1)/c2`, `(list[-2]*c1)/c2` and `list[-1]`
 * directly (unscaled) to fn_800BD57C (not independently landed).
 *
 * TRUE 100% (raw_bytes_match confirmed byte-identical, cross-checked
 * against objdiff-cli - not just a rounded report.json percentage).
 * Found via decomp-permuter (genetic mode, 66 iterations, base score
 * 30 -> 0): the first division reads `kHalfCircleDegrees` directly
 * rather than through the cached `c2` local (the second division still
 * goes through `c2`) - both read the exact same value, so this is
 * behaviorally identical to using `c2` in both places, but it changes
 * which register MWCC allocates for `kPi`'s own local (`c1`), letting
 * it get reused for `arg` the way retail's own register program does.
 * This asymmetric local-vs-global usage is very likely just a compiler
 * codegen artifact (retail plausibly cached the global into a register
 * once per division site rather than reusing one across both, same net
 * effect) rather than evidence retail's source literally wrote it this
 * inconsistently - not chased further to disambiguate.
 */
void OpForwardActorTwoScaledFloatsOneFloat1(ActorEventRecord *record, void *list) {
    f32 *listF = (f32 *) list;
    f32 c1 = kPi;
    f32 c2 = kHalfCircleDegrees;
    f32 mulA = c1 * listF[-3];
    f32 mulB = c1 * listF[-2];
    f32 arg = listF[-1];
    void *actor = *(void **) ((u8 *) g_actorManager + 0xC);

    fn_800BD57C(actor, mulA / kHalfCircleDegrees, mulB / c2, arg);
}

/**
 * @note Address: 0x80028340
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards g_actorManager
 * itself (the raw pointer, not a dereferenced field) plus 2 argSlots
 * values to a 3-arg target, no result stored. Target not independently
 * landed.
 */
void OpForwardGlobalTwoValues1(ActorEventRecord *dest, s32 *list) {
    fn_800ABE58(g_actorManager, ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x80028370
 * @note Size: 0x28
 *
 * A tiny forwarding wrapper: passes the global actor pool
 * (`g_actorManager`, same pool game/AllocActor.c/MaybeReleaseActorPoolNode
 * use) and `*(arg1-4)` (a field just BEFORE the incoming pointer -
 * classic "get the enclosing header from an embedded field" shape) to
 * fn_800ABF8C (still auto-blob passthrough, not independently landed).
 * Real signature takes 2 params - the first (`unused`) is genuinely
 * dead, confirmed via disasm (retail never touches r3, only reads
 * r4 directly - the classic K&R-dead-first-argument shape this
 * project has hit before, e.g. game/LoadDvdAssetEntry.c never reading
 * its own `tableEntry` argument directly - though there it's still
 * forwarded on, read one level down by fn_8012E70C).
 * Not called via any direct `bl` in this binary - referenced only
 * through a real function-pointer table at g_actorInitValueHandlers (0x80166C58, 508 entries) (a big
 * per-actor-type dispatch table; immediate neighbors OpForwardActorTwoScaledFloatsOneFloat1/28398/
 * 2840C/28448/28484 in that same table remain unclaimed and may still be
 * near-identical wrappers, but 4 others originally lumped in with them
 * turned out to be independently-landed, behaviorally distinct functions,
 * not the same wrapper pattern: MaybeForwardAspectRatio (0x800283E0, an
 * aspect-ratio division), OpForwardPtrThreeFloats1 (0x800284D8),
 * OpForwardAxisAngleToActorManagerRotation (0x8002850C), and
 * MaybeSetGameContextByte0x2F0 (0x800285BC)). TRUE 100% match, confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_800281D8_text.s).
 */
void MaybeForwardActorPoolValue(s32 unused, void *arg1) {
    fn_800ABF8C(g_actorManager, *(s32 *) ((u8 *) arg1 - 4));
}

/**
 * @note Address: 0x80028398
 * @note Size: 0x48
 *
 * Entry 184 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: sets g_actorManager's own +0xC actor
 * pointer's own +0x164 field to `(c1 * (actor->0x160 * list[-1])) /
 * c2`, then calls fn_8012D2B4(actor) (not independently landed).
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
void OpScaleActorField0x160IntoField0x164(ActorEventRecord *record, void *list) {
    f32 *listF = (f32 *) list;
    f32 c1 = kPi;
    f32 c2 = lbl_8029CFC0;
    void *mgr = g_actorManager;
    f32 arg = listF[-1];
    void *actor = *(void **) ((u8 *) mgr + 0xC);
    f32 val = c1 * (*(f32 *) ((u8 *) actor + 0x160) * arg);

    *(f32 *) ((u8 *) actor + 0x164) = val / c2;
    fn_8012D2B4(actor);
}

/**
 * @note Address: 0x800283E0
 * @note Size: 0x2C
 *
 * True 100%. Reached only through g_actorInitValueHandlers, 0-arg (no
 * `list` use). Reads the RenderState pointer off g_actorManager's own
 * +0xC field (see game/RenderState field naming work) and computes its
 * projection aspect ratio (+0x164/+0x160, scaled by the shared
 * kPi/lbl_8029CFC0 constants) into dest->result. Graduated out
 * of the sweep pile - math reduction (aspect-ratio division) makes the
 * intent clear even though the RenderState field names aren't confirmed
 * beyond their offsets here.
 */
void MaybeForwardAspectRatio(ActorEventRecord *dest) {
    extern void *g_actorManager;
    extern const f32 kPi;
    extern f32 lbl_8029CFC0;

    void *renderState = *(void **) ((u8 *) g_actorManager + 0xC);

    *(f32 *) &dest->result = (lbl_8029CFC0 * *(f32 *) ((u8 *) renderState + 0x164))
        / (kPi * *(f32 *) ((u8 *) renderState + 0x160));
}

/**
 * @note Address: 0x8002840C
 * @note Size: 0x3C
 *
 * Entry 182 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: forwards g_actorManager's own +0xC actor
 * pointer (same field game/ForwardAxisAngleToActorManagerRotation.c
 * uses), `list[-2]` (as a pointer), a shared float constant, `list[-1]`
 * (as a float), and the same constant again to fn_800BDC60 (real 5-arg
 * signature confirmed via its own disasm at build/GKREB2/asm/auto_01_
 * 800BDC60_text.s - stores srcVec + 3 floats into the actor's own
 * +0x300/+0x2F4/+0x2F8/+0x2FC fields, then derives +0x304/+0x30C from
 * them). TRUE 100% (raw_bytes_match confirmed against target.o extracted
 * from the real DOL) - the previously-documented "5-byte instruction-
 * scheduling residual" was stale; a from-scratch isolated permuter-setup
 * compile with the file's real GC/2.7 flags (`-use_lmw_stmw on -lang=c`)
 * reproduces retail byte-for-byte with zero diffs.
 */
void OpForwardActorVecAndFloatToField0x300Group(ActorEventRecord *record, void *list) {
    fn_800BDC60(*(void **) ((u8 *) g_actorManager + 0xC),
                *(void **) ((u8 *) list - 8),
                kActorEventFloatZero,
                *(f32 *) ((u8 *) list - 4),
                kActorEventFloatZero);
}

/**
 * @note Address: 0x80028448
 * @note Size: 0x3C
 *
 * Entry 181 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: both `record`/`list` are genuinely unused
 * (classic dead-K&R-argument shape, cf. game/ForwardGlobalTwoValues1.c's
 * MaybeForwardActorPoolValue). Forwards g_actorManager's own +0xC actor
 * pointer (twice) plus that actor+0x304 and a fixed table entry
 * (lbl_80166450+0xC) to fn_8012CEC0 - same 4-arg call shape used in
 * game/OpSpawnActorFromDirectionVector.c's alloc path.
 */
void OpForwardActorPair(ActorEventRecord *record, void *list) {
    void *actor = *(void **) ((u8 *) g_actorManager + 0xC);

    fn_8012CEC0(actor, actor, (u8 *) actor + 0x304, lbl_80166450 + 0xC);
}

/**
 * @note Address: 0x80028484
 * @note Size: 0x54
 *
 * Entry 180 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Another g_actorManager->0xC cluster sibling
 * (see game/OpForwardActorTwoScaledFloatsOneFloat1.c/OpScaleActorField0x160IntoField0x164.c). Builds a local Vec3 from
 * `list[-3..-1]` and forwards the actor pointer (twice), that vec, and
 * `lbl_80166450 + 0xC` to fn_8012CEC0 (same 4-pointer helper as
 * game/OpSpawnActorFromDirectionVector.c's tail call, not independently landed).
 */
void OpForwardActorPairWithBuiltVec3(ActorEventRecord *record, void *list) {
    f32 *listF = (f32 *) list;
    f32 vec[3];
    void *actor = *(void **) ((u8 *) g_actorManager + 0xC);

    vec[0] = listF[-3];
    vec[1] = listF[-2];
    vec[2] = listF[-1];
    fn_8012CEC0(actor, actor, vec, lbl_80166450 + 0xC);
}

/**
 * @note Address: 0x800284D8
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm. Reads g_actorManager's
 * own +0xC field and forwards it plus 3 argSlots values (all float) to
 * a 4-arg target, no result stored. Target not independently landed.
 */
void OpForwardPtrThreeFloats1(ActorEventRecord *dest, s32 *list) {
    fn_8012D274(*(f32 **) ((u8 *) g_actorManager + 0xC), ARG(f32, 3), ARG(f32, 2), ARG(f32, 1));
}

/**
 * @note Address: 0x8002850C
 * @note Size: 0xB0
 *
 * Real logic 100% confirmed via ground-truth disasm. Builds a rotation
 * matrix via AxisAngleToMtx44 from an axis (list[-4..-2], a Vec3) and
 * an angle (list[-1]), then scatters the resulting 3x3 rotation
 * submatrix (skipping the translation row/homogeneous column) into
 * g_actorManager's own +0xC nested struct, flattened row-major into 9
 * consecutive floats at +0xC/+0x10/+0x14, +0x18/+0x1C/+0x20,
 * +0x24/+0x28/+0x2C - real field name/struct not yet identified.
 */
void OpForwardAxisAngleToActorManagerRotation(void *owner, void *list) {
    f32 axis[3];
    Mtx44 mtx __attribute__((aligned(16)));
    u8 *rot = *(u8 **) ((u8 *) g_actorManager + 0xC);

    axis[0] = ARG(f32, 4);
    axis[1] = ARG(f32, 3);
    axis[2] = ARG(f32, 2);
    AxisAngleToMtx44(mtx, axis, ARG(f32, 1));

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
