#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/OpDispatchLevelDataField.h"
#include "game/BuildRotationMatrices.h"
#include "game/CalcProjectileRange.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ComputeNormalizedXZDelta.h"
#include "game/GetReflectionAngle.h"
#include "game/RotatePoint.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_8000942C.h"
#include "game/fn_8003ED64.h"
#include "game/fn_80040FEC.h"
#include "game/fn_80041A14.h"
#include "game/fn_8012F588.h"
#include "game/fn_80141044.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kActorEventFloatZero;
extern const f32 kPi;
extern const f32 kHalfCircleDegrees;
extern const f32 kHalfPi;
extern f32 lbl_8029CFB4;

/* fn_801405A4 (game/GetReflectionAngle.c) is `kHalfPi - ArcSinPoly(x)`, i.e.
 * a real arccos(x) - see game/QuatSlerp.c's own confirmed writeup. Ground
 * truth disasm at THIS file's own 2 angle-from-dot call sites (cases 0 and
 * 23) confirmed retail calls fn_801405A4/ArcSinPoly here too (an earlier
 * pass's m2c-guessed `fn_801406e8` was simply the wrong callee - a real
 * bug, not a tie-break). Calling the exposed ArcSinPoly directly with an
 * explicit `dot` argument (rather than relying on retail's own fragile
 * "hidden f1 forward" bare fn_801405A4() idiom - fine for retail's own
 * compile, but not guaranteed to keep `dot` sitting in f1 across this
 * dispatcher's many other cases) - same local-extern convention
 * game/QuatSlerp.c already established for this exact ABI mismatch. */
extern f32 ArcSinPoly(f32 x);

/* ComputeXZDistance/ComputeDistance3D (game/ComputeDistanceHelpers.c,
 * 0x80140F1C/0x80140F5C, 0x40/0x44 bytes) are a real sibling pair of small
 * homogeneous-magnitude helpers (same ps_rsqrte/ps_nmsub Newton-Raphson
 * idiom as game/Vec3NormalizeH.c, confirmed via disasm): ComputeXZDistance
 * reads only a delta's x/z (a horizontal/XZ-plane distance, y ignored
 * entirely), ComputeDistance3D reads the full x/y/z (a real 3D distance).
 * CORRECTED a stale claim this comment used to make: ground-truth disasm
 * confirms NEITHER function adds a "+1" bias to the sum-of-squares before
 * rsqrt - the paired-single `ps_sum0`'s real semantics discard the
 * leftover 1.0*1.0 filler term from the W=1 single-element `psq_l` loads
 * entirely (see game/ComputeDistanceHelpers.c's own doc comment for the
 * exact mechanism). Plain unbiased sqrt(x^2+z^2)/sqrt(x^2+y^2+z^2).
 * Ground-truth disasm at every one of this file's own 8 "delta + distance
 * helper" call sites (cases 9/10/12/13/15/16/27/28) confirmed retail calls
 * THESE two functions, not the previously-guessed `fn_80141060`/
 * `fn_801410a0` (both addresses that turned out to have no other real
 * caller anywhere in the project - a pure m2c misattribution, not a
 * tie-break). */

/**
 * @note Address: 0x80025F50
 * @note Size: 0x640
 * @note Match: 71.66%
 *
 * Entry 472 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via a raw
 * table-bytes scan of the retail DOL. A 33-case (`((u32 *) stack)[-2]` in 0-0x20,
 * jump table at .data:0x80167C90) dispatcher writing various fields of the
 * current level/actor state (`g_levelData`, a still-mostly-untyped blob -
 * see game/GameState.h) - float-ratio conversions, simple field forwarding,
 * and several real 3D-vector "distance/angle between two points"
 * computations feeding a still-unclaimed cluster of small math helpers in
 * the 0x80140000-0x80142000 range (several already independently landed
 * and named: CalcProjectileRange, Vec3NormalizeH, GetReflectionAngle - the
 * rest are declared `extern` above with call-shape-inferred signatures
 * only, their own bodies not yet reversed).
 *
 * Decompiled via m2c after fixing a real m2c bug (github.com/matt-kempster/
 * m2c/pull/360, not yet merged upstream - re-applied locally in this
 * session's tools/m2c clone, see flow_graph.py's "Kero-local patch"
 * comments; note tools/m2c/ is gitignored/machine-local, so this patch
 * needs re-applying again whenever that clone gets wiped/recreated, same
 * as it did between sessions this time): this jump table's own .rodata
 * range was auto-bucketed by dtk into a DIFFERENT generated object than
 * this function, so every entry serializes as `fn_80025F50+offset` (a
 * self-relative symbol+addend) instead of a bare label - m2c's jtbl-
 * parsing loop treated the first such entry as end-of-table padding and
 * silently emptied the whole case list. Fixed by synthesizing real labels
 * for these offsets before block-splitting.
 *
 * NonMatching. UPDATED - a systematic sweep of this dispatcher's real
 * callees (ground-truth disasm at every individual call site, not m2c's
 * own symbolication) found and fixed 4 separate genuinely-wrong-callee
 * bugs left by an earlier m2c-based pass (real logic bugs, not cosmetic
 * register tie-breaks - each compiled fine and "looked plausible" since
 * every guessed callee was itself a real, existing address, just the
 * WRONG one for these call sites):
 *   - case 0's delta computation was calling the raw, non-normalizing
 *     `fn_80140df8`-style helper instead of the real
 *     game/ComputeNormalizedXZDelta.c (a NEW decompile this pass, TRUE
 *     100%) - retail normalizes both delta vectors before the dot/
 *     cross-product angle test, this file's earlier version did not.
 *   - cases 0 and 23's "angle from dot" call was `fn_801406e8` (an
 *     address with no other real caller anywhere in the project - a pure
 *     m2c misattribution) instead of the real arccos helper
 *     (`fn_801405A4`/`ArcSinPoly`, `kHalfPi - ArcSinPoly(x)` - see
 *     game/QuatSlerp.c's own confirmed writeup of this exact function).
 *   - case 23's whole delta/dot construction was rebuilt from scratch:
 *     retail computes a full 3D delta AND its own horizontal (XZ-plane,
 *     y=0) projection, normalizes BOTH via the already-landed
 *     game/Vec3NormalizeH.c (fn_80140E6C - NOT the earlier guess of
 *     `fn_80140fb0`), then dots them to get the elevation angle between
 *     two points - not a "repack, purpose unknown" as previously flagged.
 *   - cases 9/10/12/13/15/16/27/28's "delta + distance helper" cluster
 *     was calling `fn_80141060`/`fn_801410a0` (again, addresses with no
 *     other real caller project-wide) instead of the real sibling pair
 *     `ComputeXZDistance` (horizontal/XZ distance) and `ComputeDistance3D` (full 3D
 *     distance) - see the extern comment above for the disasm detail.
 *   - case 3/6 was calling `fn_8014223c`/`fn_80140670`/`fn_80140fb0`
 *     (none ever really called here) instead of the real sequence: build
 *     a Y-axis rotation matrix (already-landed game/BuildRotationMatrices.c,
 *     fn_801420F8), apply it in place via the already-landed
 *     game/RotatePoint.c, then re-normalize via fn_80140E6C.
 *
 * Two of the above (cases 0 and 23) are still real, multi-step Gekko
 * paired-single vector-angle computations that this file reproduces with
 * ordinary scalar C float math instead of hand-transcribed paired-single
 * asm - now calling the CORRECT real callees with the CORRECT real
 * control flow (cross-checked instruction-by-instruction against the raw
 * disasm), but not attempting to reproduce retail's exact instruction
 * scheduling/selection there, so still NonMatching at the byte level.
 * The repeated "delta vector + call a distance helper" cases use one of
 * 2 real small asm helpers below, transcribed directly from disasm -
 * CORRECTED from an earlier pass's single shared shape (which matched
 * only the ComputeDistance3D-feeding sites): the 4 sites feeding
 * ComputeXZDistance (cases 9/12/15/27) use a real, DIFFERENT instruction
 * sequence that never loads or stores a real y component at all (both
 * x and z are loaded via a W=1 single-element `psq_l`, and `ps_sub`ing
 * two such W=1 loads cancels their 1.0 fillers to a real, if unused,
 * 0.0 in the delta's y slot) - since ComputeXZDistance itself never
 * reads delta[1]/y, retail's real source apparently used a genuinely
 * different, y-skipping helper for these 4 sites rather than paying for
 * a real y subtraction it would just discard. The 4 sites feeding
 * ComputeDistance3D (cases 10/13/16/28) keep the original W=0-paired-xy
 * + W=1-single-z shape below (real y needed, real y computed).
 *
 * The dispatcher had a duplicate bounds check: a separate `if (code >
 * 0x20) return;` guard sat right before the switch, but the switch's own
 * jump-table dispatch (no `default` case, all 33 values 0-0x20 covered)
 * already emits the identical `cmplwi`/`bgt` bounds check on its own -
 * confirmed via disasm retail has exactly ONE such branch, this file had
 * two. Removed the redundant guard (falling off the switch with no match
 * already returns void, same behavior). Residual past that: a real,
 * separate size gap (retail 0x640 bytes vs this file's 0x578, and retail
 * saves a second callee-saved float register f30 this file's compile
 * never uses) - not a register-tiebreak, likely a real missing/incomplete
 * piece of logic in one of the float-heavy cases; not chased further this
 * pass. */
static void MaybeComputeVec4Delta(register f32 *dst, register void *a, register void *b) {
    ASM {
        psq_l f3, 0(a), 0, 0
        psq_l f1, 0(b), 0, 0
        psq_l f2, 8(a), 1, 0
        psq_l f0, 8(b), 1, 0
        ps_sub f3, f3, f1
        ps_sub f2, f2, f0
        psq_st f3, 0(dst), 0, 0
        psq_st f2, 8(dst), 1, 0
    }
}

static void ComputeVec4DeltaXZ(register f32 *dst, register void *a, register void *b) {
    ASM {
        psq_l f3, 0(a), 1, 0
        psq_l f1, 0(b), 1, 0
        psq_l f2, 8(a), 1, 0
        psq_l f0, 8(b), 1, 0
        ps_sub f3, f3, f1
        ps_sub f2, f2, f0
        psq_st f3, 0(dst), 0, 0
        psq_st f2, 8(dst), 1, 0
    }
}

void OpDispatchLevelDataField(ActorEventRecord *record, void *stack) {
    u32 code = ((u32 *) stack)[-2];
    u8 *level = (u8 *) g_levelData;
    u8 *ctx = level + 0x300;
    u8 *slot = level + (*(u8 *) (level + 0xE) * 0xA0 + 0x14);

    switch (code) {
    case 4:
        *(f32 *) (ctx + 0xC) = (kPi * ((f32 *) stack)[-1]) / kHalfCircleDegrees;
        return;
    case 7:
        *(f32 *) (ctx + 0xC) += (kPi * ((f32 *) stack)[-1]) / kHalfCircleDegrees;
        /* fallthrough */
    case 1:
        *(f32 *) &record->result = (kHalfCircleDegrees * *(f32 *) (ctx + 0xC)) / kPi;
        return;
    case 0: {
        /* Real callee is ComputeNormalizedXZDelta (was misidentified as the
         * raw, non-normalizing fn_80140df8 - a genuine logic bug, not a
         * cosmetic gap: ground-truth disasm at this exact call site
         * confirmed retail normalizes BOTH delta vectors before the dot/
         * cross-product angle test below, see that function's own header
         * comment). */
        f32 delta1[4] __attribute__((aligned(16)));
        f32 delta2[4] __attribute__((aligned(16)));
        f32 dot, mag;
        s32 sign = 1;

        ComputeNormalizedXZDelta(delta1, ctx + 0x18, ctx + 0x54);
        ComputeNormalizedXZDelta(delta2, ctx + 0x18, ctx + 0x6C);
        dot = delta1[0] * delta2[0] + delta1[1] * delta2[1] + delta1[2] * delta2[2];
        if (dot < lbl_8029CFB4) {
            /* CORRECTED a real logic bug (operands swapped, not a
             * cosmetic tie-break): this is the Y component of the full
             * 3D cross product `delta1 x delta2` (cross.y = A.z*B.x -
             * A.x*B.z), which determines which side of pointA's facing
             * line pointB2 falls on - NOT the X-Y-plane cross term the
             * previous `delta1[0]*delta2[2] - delta1[2]*delta2[0]` form
             * computed (that's the exact NEGATION of this, confirmed via
             * full instruction-by-instruction ground-truth disasm trace
             * of retail's real ps_merge10/ps_muls0/ps_msub/ps_merge01/
             * ps_neg sequence) - the old form silently inverted every
             * facing-side decision this case makes. Transcribed as
             * scalar math, not retail's exact paired-single sequence. */
            f32 cross = delta1[2] * delta2[0] - delta1[0] * delta2[2];
            if (cross < kActorEventFloatZero) {
                sign = -1;
            }
        }
        mag = kHalfPi - ArcSinPoly(dot);
        *(f32 *) &record->result = (f32) sign * ((kHalfCircleDegrees * mag) / kPi);
        return;
    }
    case 3:
    case 6: {
        /* CORRECTED (was calling 3 wrong callees - fn_8014223c/fn_80140670/
         * fn_80140fb0 - none of which retail actually calls here, a real
         * bug not a tie-break, confirmed via ground-truth disasm): builds
         * a real Y-axis rotation matrix via the already-landed
         * game/BuildRotationMatrices.c (fn_801420F8) for the converted
         * angle, applies it to `ctx+0x24` in place via the already-landed
         * game/RotatePoint.c, then re-normalizes it via
         * game/Vec3NormalizeH.c (fn_80140E6C) - the same "rotate then
         * re-normalize a direction vector" idiom used all over this
         * codebase's course/actor-facing code. */
        Mtx44 rotMtx;
        fn_801420F8(rotMtx, (kPi * ((f32 *) stack)[-1]) / kHalfCircleDegrees);
        RotatePoint(ctx + 0x24, ctx + 0x24, rotMtx);
        fn_80140E6C(ctx + 0x24);
        fn_8000942C(level, ctx);
        return;
    }
    case 5:
        *(f32 *) (level + 0x300) = ((f32 *) stack)[-1];
        return;
    case 8:
        *(f32 *) (level + 0x300) += ((f32 *) stack)[-1];
        if (*(f32 *) (level + 0x300) > *(f32 *) (ctx + 4)) {
            *(f32 *) (level + 0x300) = *(f32 *) (ctx + 4);
            record->result = 0.0f;
            return;
        }
        /* fallthrough */
    case 2:
        *(f32 *) &record->result = *(f32 *) (level + 0x300);
        return;
    case 9: {
        f32 delta[4] __attribute__((aligned(16)));
        ComputeVec4DeltaXZ(delta, ctx + 0x18, ctx + 0x6C);
        *(f32 *) &record->result = ComputeXZDistance(delta);
        return;
    }
    case 10: {
        f32 delta[4] __attribute__((aligned(16)));
        void *p = *(void **) (slot + 0x10);
        MaybeComputeVec4Delta(delta, ctx + 0x6C, (u8 *) p + 0x38);
        *(f32 *) &record->result = ComputeDistance3D(delta);
        return;
    }
    case 11:
        *(f32 *) &record->result = *(f32 *) (ctx + 0x70) - *(f32 *) (ctx + 0x1C);
        return;
    case 12: {
        f32 delta[4] __attribute__((aligned(16)));
        ComputeVec4DeltaXZ(delta, ctx + 0x54, ctx + 0x18);
        *(f32 *) &record->result = ComputeXZDistance(delta);
        return;
    }
    case 13: {
        f32 delta[4] __attribute__((aligned(16)));
        MaybeComputeVec4Delta(delta, ctx + 0x54, ctx + 0x18);
        *(f32 *) &record->result = ComputeDistance3D(delta);
        return;
    }
    case 14:
        *(f32 *) &record->result = *(f32 *) (ctx + 0x58) - *(f32 *) (ctx + 0x1C);
        return;
    case 15: {
        f32 delta[4] __attribute__((aligned(16)));
        ComputeVec4DeltaXZ(delta, level + 0x2DC, ctx + 0x18);
        *(f32 *) &record->result = ComputeXZDistance(delta);
        return;
    }
    case 16: {
        f32 delta[4] __attribute__((aligned(16)));
        MaybeComputeVec4Delta(delta, level + 0x2DC, ctx + 0x18);
        *(f32 *) &record->result = ComputeDistance3D(delta);
        return;
    }
    case 17:
        *(f32 *) &record->result = *(f32 *) (level + 0x2E0) - *(f32 *) (ctx + 0x1C);
        return;
    case 18:
        *(f32 *) &record->result = CalcProjectileRange(*(f32 *) (level + 0x300), *(f32 *) (ctx + 0xC), *(f32 *) (ctx + 0x10));
        return;
    case 19:
        *(s32 *) (level + 4) |= 0x1000;
        return;
    case 20:
        *(s32 *) (level + 4) &= ~0x1000;
        return;
    case 21:
        /* CORRECTED - a real wrong-callee bug (fn_8012f6cc has no other
         * real caller anywhere in the project, the same misattribution
         * class this file's earlier pass already fixed elsewhere; the
         * real callee, fn_8012F588, is a genuinely-used function with
         * real callers in game/LevelStateUpdate.c and siblings, confirmed
         * via ground-truth disasm at this exact call site). */
        if (*(u32 *) (level + 0x378) == 0) {
            *(void **) (level + 0x378) = fn_8012F588(0xC, 0x100, 0x40);
        }
        if (fn_80040FEC(level + 0x300, level + 0x354, 1) != 0) {
            fn_8003ED64(level + 0x300);
        }
        return;
    case 22:
        *(f32 *) (ctx + 0) = fn_80041A14(((f32 *) stack)[-1], *(f32 *) (ctx + 0xC), *(f32 *) (ctx + 0x10));
        return;
    case 23: {
        /* Real elevation-angle computation - CORRECTED (an earlier pass's
         * "repack + fn_80140fb0 x2, purpose not understood" guess was
         * wrong on 2 counts, confirmed via ground-truth disasm): retail
         * computes `delta = b - a` (full xyz, `b`=ctx+0x6C, `a`=ctx+0x18),
         * builds a SECOND vector by reusing delta's own x/z components
         * with y forced to 0 (delta's horizontal/XZ-plane projection, not
         * a repacked call - the "pooled constant" was correctly guessed
         * as the 0.0 fill, just not its real source), normalizes BOTH
         * vectors in place via game/Vec3NormalizeH.c (fn_80140E6C) - NOT
         * fn_80140fb0 - then dots them (`deltaHat . deltaHatXZ`) to get
         * cos(elevation), feeds that through the real arccos
         * (fn_801405A4/ArcSinPoly, see this file's own top-of-file
         * comment) to get the elevation angle in radians, and negates the
         * final degrees-scaled ratio when delta.y > 0 (b sits above a -
         * normalizing by a positive scale preserves y's sign, so testing
         * the un-normalized delta.y first is equivalent to retail's own
         * post-normalize test and lets this reuse a single `delta` local
         * ((f32 *) stack)[-1] is NOT used here - an earlier pass's guess). */
        f32 delta[4] __attribute__((aligned(16)));
        f32 deltaXZ[4] __attribute__((aligned(16)));
        f32 dot, angle, ratio, rawDeltaY;

        MaybeComputeVec4Delta(delta, ctx + 0x6C, ctx + 0x18);
        rawDeltaY = delta[1];
        deltaXZ[0] = delta[0];
        deltaXZ[1] = kActorEventFloatZero;
        deltaXZ[2] = delta[2];
        fn_80140E6C(delta);
        fn_80140E6C(deltaXZ);
        dot = delta[0] * deltaXZ[0] + delta[2] * deltaXZ[2];
        angle = kHalfPi - ArcSinPoly(dot);
        ratio = (kHalfCircleDegrees * angle) / kPi;
        if (rawDeltaY > kActorEventFloatZero) {
            ratio = -ratio;
        }
        *(f32 *) &record->result = ratio;
        return;
    }
    case 24:
        *(f32 *) (slot + 0x8C) = ((f32 *) stack)[-1];
        return;
    case 25:
        *(f32 *) &record->result = *(f32 *) (level + ((s32 *) stack)[-1] * 0xA0 + 0xA0);
        return;
    case 26:
        *(f32 *) &record->result = *(f32 *) (slot + 0x8C);
        return;
    case 27: {
        f32 delta[4] __attribute__((aligned(16)));
        ComputeVec4DeltaXZ(delta, level + 0x2DC, ctx + 0x6C);
        *(f32 *) &record->result = ComputeXZDistance(delta);
        return;
    }
    case 28: {
        f32 delta[4] __attribute__((aligned(16)));
        MaybeComputeVec4Delta(delta, level + 0x2DC, ctx + 0x6C);
        *(f32 *) &record->result = ComputeDistance3D(delta);
        return;
    }
    case 29:
        *(f32 *) &record->result = *(f32 *) (level + 0x2E0) - *(f32 *) (ctx + 0x70);
        return;
    case 30:
        *(f32 *) (level + 0x710) = ((f32 *) stack)[-1];
        return;
    case 31:
        /* CORRECTED - another wrong-callee bug, same misattribution class
         * as case 21 above: fn_80141188 has no other real caller anywhere
         * in the project, while fn_80141044 (zero-arg, f32-returning,
         * same signature) has 4 genuine real callers elsewhere - confirmed
         * via ground-truth disasm at this exact call site. */
        *(f32 *) &record->result = fn_80141044();
        return;
    case 32:
        *(s8 *) (slot + 0x7F) = ((s8 *) stack)[-1];
        return;
    }
}
