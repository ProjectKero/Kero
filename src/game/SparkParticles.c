#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/fn_8004F678.h"
#include "game/SharedConstants.h"
#include "game/fn_8004F73C.h"
#include "game/MTRandomFloat.h"
#include <dolphin/mtx.h>
#include "m2c_macros.h"
#include "game/PsVec.h"
#include "game/fn_8004F950.h"
#include "game/LerpVec3.h"


#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


#include "game/fn_8004F99C.h"
#include "game/fn_8004FA08.h"
#include "game/AlignedMtx44.h"
#include "game/Actor.h"
#include "game/CurveKey.h"
#include "game/Mtx44Identity.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetActorTexturedBlendState.h"
#include "game/SetChannelMtx.h"
#include "game/DrawRingStrip.h"
#include "game/DrawParticleChannelQuads.h"
#include "game/sweep_data/DrawFadingParticleItem.h"
#include <dolphin/gx.h>
#include "game/DrawEngineFlush.h"
#include "game/SinCosPoly.h"
#include "game/ParticleTexCoords.h"
#include "game/fn_8004FE78.h"
#include "game/DrawParticleGlintQuads.h"
#include "game/GlintTask.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/ResolveTaskManagerTexture.h"
#include "game/SetSlotOption.h"
#include "game/TevStageSetters.h"
#include "game/IntegrateClampedValue.h"
#include "game/MTRandom.h"
#include "game/SparkPool.h"
#include "game/SpawnSpark.h"
#include "game/StepSparkPoolParticles.h"
#include "game/AddScaledVec4.h"
#include "game/AllocActor.h"
#include "game/AllocTask.h"
#include "game/DepthSortedDrawList.h"
#include "game/SparkleNodePools.h"
#include "game/fn_8004F704.h"
#include "game/SpawnSparkleNode.h"










/* Accessor search done: real callers found (disasm) - SetActorTexturedBlendState,
 * Mtx44Identity, SetChannelMtx, DrawRingStrip, EvaluatePackedCurve - the same real-
 * material/channel-matrix setup calls this file's TevStage/RenderState
 * clusters already use elsewhere, but no clean, fixed-offset field access
 * pattern was found (raw content mixes small integer counts and IEEE-754
 * floats, consistent with a per-slot particle/effect parameter block, not
 * confirmed). Left opaque - field-level layout not determined. */
u8 lbl_8016A5F8[0x130] = {
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x40,0x00,0x00,0x00,0x00,0x1E,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3C,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x03,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x1E,0x00,0x03,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x3E,0x2E,0xF5,0x2D,0x00,0x32,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,0x00,0x3C,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x3F,0xC0,0x00,0x00,0x00,0x1E,0x00,0x00,0x3F,0x80,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x03,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x0F,0x00,0x00,
    0x3F,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x70,0xA3,0xD7,
    0x00,0x28,0x00,0x00,0x3E,0xC7,0xAE,0x14,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x3F,0x80,0x00,0x00,0x00,0x3C,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x32,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x00,0x00,0x00,0x00,0x3C,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};















































/**
 * @note Address: 0x8004F678
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * If `g_levelData->0x2A0` (a "maybe absent" pointer, same idiom as
 * game/fn_8004F884.c) is non-NULL, sets bit 0x4 of that pointer's own
 * +0x74's +0x18 field, unless it is already set. Real struct/field
 * names unconfirmed. Address-contiguous with fn_8004F6A4 below, fused
 * into this file.
 */
void fn_8004F678(void) {
    void *temp = *(void **) ((u8 *) g_levelData + 0x2A0);

    if (temp != NULL) {
        u8 *inner = *(void **) ((u8 *) temp + 0x74);
        u16 flags = *(u16 *) (inner + 0x18);

        if (!(flags & 4)) {
            *(u16 *) (inner + 0x18) = flags | 4;
        }
    }
}

/**
 * @note Address: 0x8004F6A4
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Address-contiguous with the already-landed fn_8004F678.c/
 * fn_8004F858.c/fn_8004F884.c cluster (same `g_levelData->0x2A0`
 * "maybe absent" pointer, same +0x74 sub-object fn_8004F678.c already
 * operates on). If that sub-object exists, copies `arg0`'s own 3
 * leading words into its own +0x88/+0x8C/+0x90 fields, stores
 * `farg0`/0.0f/180.0f into its own +0x44/+0x48/+0x50
 * float fields, clears bit 0x4 of its own +0x18 flags field, stores
 * `arg1` into its own +0xA0 field, and returns 1; returns 0 if the
 * sub-object is absent. Real struct/field names and function name
 * unconfirmed.
 */

/* Permuter-found register-allocation perturbation (the volatile reads of
 * arg0's first two words, including the dead first `w0` read), needed to
 * keep the function below byte-exact - not confirmed to reflect retail's
 * real source shape. */
static inline volatile u32 PermReadS32(void *arg0) {
    return *(s32 *) arg0;
}

s32 fn_8004F6A4(void *arg0, s32 arg1, f32 farg0) {
    void *outer;
    u8 *inner;
    s32 w0, w1, w2;
    u16 *flagsPtr;
    f32 b;
    f32 a;

    outer = *(void **) ((u8 *) g_levelData + 0x2A0);
    if (outer != NULL) {
        inner = *(void **) ((u8 *) outer + 0x74);
        w0 = PermReadS32(arg0);
        w1 = PermReadS32((u8 *) arg0 + 4);
        w0 = *(s32 *) arg0;
        a = 0.0f;
        *(s32 *) (inner + 0x88) = w0;
        b = 180.0f;
        *(s32 *) (inner + 0x8C) = w1;
        w2 = *(s32 *) ((u8 *) arg0 + 8);
        *(s32 *) (inner + 0x90) = w2;
        flagsPtr = (u16 *) (inner + 0x18);

        *(f32 *) (inner + 0x44) = farg0;
        *(f32 *) (inner + 0x48) = a;

        *flagsPtr = *flagsPtr & ~4;

        *(f32 *) (inner + 0x50) = b;
        *(s32 *) (inner + 0xA0) = arg1;
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8004F704
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * If `field0 >= 0.8f * field4`, recomputes `field_0x4c`
 * as `(field4 - field0) / (0.2f * field4)`. Always
 * returns 1. Real struct/field names are unconfirmed.
 */

s32 fn_8004F704(void *self, void *data) {
    f32 *f = (f32 *) data;

    if (f[0] >= 0.8f * f[1]) {
        *(f32 *) ((u8 *) data + 0x4c) = (f[1] - f[0]) / (0.2f * f[1]);
    }
    return 1;
}

/**
 * @note Address: 0x8004F73C
 * @note Size: 0xA8
 * @note Match: 89.36% (fuzzy)
 *
 * NonMatching: same +0xA0 copy register/load-grouping tiebreak
 * documented in game/fn_8004F99C.c (retail keeps `other` in r4;
 * MWCC here picks r3 regardless of source statement order - tried
 * hoisting the loads into named temporaries, which only made the
 * residual worse) plus the same MTRandomFloat()-vs-pool scheduling
 * tie - 12/44-instruction residual, accepted as an honest tiebreak.
 *
 * If `a`'s own +0x44 float field is > `0.0f` (same sub-object
 * family/constant as game/fn_8004FE78.c's own function), subtracts
 * `b`; if the result is then <= that constant, sets bit 0x4 of `a`'s
 * own +0x18 flags word - same shape as game/fn_8004F99C.c so far. If
 * `a`'s own +0xA0 pointer is non-NULL, copies its own +0x38/+0x3C/
 * +0x40 words into `a`'s own +0x88/+0x8C/+0x90 (same raw word copy as
 * fn_8004F99C). Then, unlike fn_8004F99C, fills `a`'s own +0x74 float
 * with a random value (`MTRandomFloat() * 3.1415927f * 2.0f`)
 * and negates `a`'s own +0x78 float. Always returns 1. Was previously
 * unclaimed, address-contiguous right before game/fn_8004F7E4.c; no
 * real caller found via static analysis. Real struct/field names and
 * function name unconfirmed - kept as raw offsets.
 */
s32 fn_8004F73C(void *a, f32 b) {
    u8 *aB = (u8 *) a;
    f32 current = *(f32 *) (aB + 0x44);
    f32 threshold = 0.0f;
    u8 *other;

    if (current > threshold) {
        *(f32 *) (aB + 0x44) -= b;

        if (*(f32 *) (aB + 0x44) <= threshold) {
            *(u16 *) (aB + 0x18) |= 4;
        }
    }

    other = *(void **) (aB + 0xa0);
    if (other != NULL) {
        *(s32 *) (aB + 0x88) = *(s32 *) (other + 0x38);
        *(s32 *) (aB + 0x8c) = *(s32 *) (other + 0x3c);
        *(s32 *) (aB + 0x90) = *(s32 *) (other + 0x40);
    }

    *(f32 *) (aB + 0x74) = 2.0f * (3.1415927f * MTRandomFloat());
    *(f32 *) (aB + 0x78) = -*(f32 *) (aB + 0x78);

    return 1;
}

/**
 * @note Address: 0x8004F7E4
 * @note Size: 0x74
 * @note Match: 100.00% (fuzzy)
 *
 * Same `g_levelData->0x2A0` "maybe absent" pointer idiom as the
 * fn_8004F678/fn_8004F6A4/fn_8004F858/fn_8004F884 cluster
 * (game/fn_8004F6A4.c, game/fn_8004F858.c), reading its sub-object from
 * +0x70 (same sub-object fn_8004F858.c operates on). If present, copies
 * `actor`'s own 3 leading words (its own +0x38/+0x3C/+0x40 fields) into
 * the sub-object's +0x88/+0x8C/+0x90 fields, stores `farg0` and 3 pooled
 * float constants into its own +0x44/+0x48/+0x4C/+0x50/+0x68/+0x70
 * fields, clears bit 0x4 of its own +0x18 flags field, stores `actor`
 * itself into its own +0xA0 field, and returns 1; returns 0 if the
 * sub-object is absent. The position copy is a Vec struct copy (retail's
 * two-loads-two-stores shape). Real struct/field names and function name
 * unconfirmed.
 */
s32 fn_8004F7E4(void *actor, f32 farg0) {
    void *outer = *(void **) ((u8 *) g_levelData + 0x2A0);
    void *inner;
    u16 flags;
    f32 d, c, b, a;

    if (outer != NULL) {
        inner = *(void **) ((u8 *) outer + 0x70);

        *(Vec *) ((u8 *) inner + 0x88) = *(Vec *) ((u8 *) actor + 0x38);
        a = 0.0f;
        b = 0.25f;
        c = 1.0f;
        d = 180.0f;

        *(f32 *) ((u8 *) inner + 0x48) = a;
        *(f32 *) ((u8 *) inner + 0x44) = farg0;

        flags = *(u16 *) ((u8 *) inner + 0x18);
        *(u16 *) ((u8 *) inner + 0x18) = flags & ~4;

        *(f32 *) ((u8 *) inner + 0x4C) = a;
        *(f32 *) ((u8 *) inner + 0x68) = b;
        *(f32 *) ((u8 *) inner + 0x70) = c;
        *(f32 *) ((u8 *) inner + 0x50) = d;
        *(void **) ((u8 *) inner + 0xA0) = actor;

        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8004F858
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Same shape as game/fn_8004F678.c but reads the sub-pointer from
 * +0x70 instead of +0x74 (same +0x70 field game/fn_8004F884.c checks):
 * if `g_levelData->0x2A0` is non-NULL, sets bit 0x4 of that pointer's
 * own +0x70's +0x18 field, unless it is already set. Real struct/field
 * names unconfirmed.
 */
void fn_8004F858(void) {
    void *temp = *(void **) ((u8 *) g_levelData + 0x2A0);

    if (temp != NULL) {
        u8 *inner = *(void **) ((u8 *) temp + 0x70);
        u16 flags = *(u16 *) (inner + 0x18);

        if (!(flags & 4)) {
            *(u16 *) (inner + 0x18) = flags | 4;
        }
    }
}

/**
 * @note Address: 0x8004F884
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * g_levelData+0x2A0 is treated as a "maybe absent" pointer: if
 * non-NULL and bit 0x4 of its own +0x70's +0x18 field is clear,
 * returns 1; otherwise 0. Real struct/field names unconfirmed, no
 * caller found yet.
 */
s32 fn_8004F884(void) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(g_levelData, void **, 0x2A0);
    if ((temp_r3 != NULL) && !(M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x70), u16 *, 0x18) & 4)) {
        return 1;
    }
    return 0;
}

static inline s32 ReadS32At(void *base, s32 offset) {
    return *(s32 *) ((u8 *) base + offset);
}

/**
 * @note Address: 0x8004F8B4
 * @note Size: 0x9C
 * @note Match: 99.69% (fuzzy); NonMatching, 9/39 instructions differing.
 *   Improved from 95.59% (25/39 differing) by applying the same 2 levers
 *   that closed game/fn_8004F7E4.c's analogous residual: wrapping the
 *   first 2 of the 3 `pos` word reads in the same shared `static inline
 *   ReadS32At` helper (leaving the 3rd raw, matching fn_8004F7E4's own
 *   pattern - wrapping all 3 was also tried and made no further
 *   difference) and declaring the 3 leading float locals in REVERSE order
 *   (`f32 c, b, a;` instead of `a, b, c;`) - this alone got `inner` onto
 *   retail's real r6 (previously wrongly reusing `outer`'s r5) and closed
 *   16/25 raw-word diffs. What remains is 2 swapped-register-pair ties,
 *   the same class of residual fn_8004F7E4 already has a confirmed
 *   permuter plateau on: (1) `w0`/`w1` (the 2 leading `pos` words) land
 *   in r5/r0 with the offsets swapped relative to retail (retail: r5=
 *   pos+0x0, r0=pos+0x4; ours: r5=pos+0x4, r0=pos+0x0) despite matching
 *   source statement/declaration order - tried swapping both; (2) the
 *   null-actor branch's `e`/`f` pooled-float loads land in swapped FPRs
 *   (f0/f1) despite already matching retail's real e-then-f load order.
 *   Ran decomp-permuter (genetic, `-j 18`, ~20 min / plateaued at score
 *   20 within the first minute and never improved across 29 explored
 *   candidates) - consistent with fn_8004F7E4's own confirmed-plateau
 *   story on the identical residual shape; not chased further.
 *
 * Same `g_levelData->0x2A0` "maybe absent" pointer idiom and same +0x70
 * sub-object as game/fn_8004F7E4.c. If present, copies `pos`'s own 3
 * leading words into the sub-object's +0x88/+0x8C/+0x90 fields, stores
 * `farg0` and 2 pooled float constants into its own
 * +0x44/+0x48/+0x4C/+0x68/+0x70 fields, and clears bit 0x4 of its own
 * +0x18 flags field - same as fn_8004F7E4 so far. Then branches on
 * `actor`: if non-NULL, stores a 3rd pooled float constant into +0x50
 * and `actor` itself into +0xA0 (same tail as fn_8004F7E4, but `actor`
 * is optional here); if NULL, instead stores a different pooled float
 * constant into +0x50, stores a 4th pooled float constant (as a raw
 * float, not a pointer) into +0xA0, and subtracts a 5th pooled float
 * constant from the sub-object's own +0x8C field in place. Always
 * returns 1 once the sub-object is found, 0 otherwise. Real struct/
 * field names and function name unconfirmed.
 */
s32 fn_8004F8B4(void *pos, void *actor, f32 farg0) {
    void *outer = *(void **) ((u8 *) g_levelData + 0x2A0);
    void *inner;
    u16 flags;
    s32 w0, w1, w2;
    f32 c, b, a;

    if (outer != NULL) {
        inner = *(void **) ((u8 *) outer + 0x70);

        w0 = ReadS32At(pos, 0x0);
        w1 = ReadS32At(pos, 0x4);
        a = 0.0f;
        *(s32 *) ((u8 *) inner + 0x88) = w0;
        b = 0.5f;
        *(s32 *) ((u8 *) inner + 0x8C) = w1;
        c = 2.0f;
        w2 = *(s32 *) ((u8 *) pos + 0x8);
        *(s32 *) ((u8 *) inner + 0x90) = w2;

        *(f32 *) ((u8 *) inner + 0x48) = a;
        *(f32 *) ((u8 *) inner + 0x44) = farg0;

        flags = *(u16 *) ((u8 *) inner + 0x18);
        *(u16 *) ((u8 *) inner + 0x18) = flags & ~4;

        *(f32 *) ((u8 *) inner + 0x4C) = b;
        *(f32 *) ((u8 *) inner + 0x68) = b;
        *(f32 *) ((u8 *) inner + 0x70) = c;

        if (actor != NULL) {
            f32 d = 180.0f;
            *(f32 *) ((u8 *) inner + 0x50) = d;
            *(void **) ((u8 *) inner + 0xA0) = actor;
        } else {
            f32 e = 90.0f;
            f32 f = 0.25f;
            *(f32 *) ((u8 *) inner + 0x50) = e;
            *(f32 *) ((u8 *) inner + 0xA0) = a;
            *(f32 *) ((u8 *) inner + 0x8C) = *(f32 *) ((u8 *) inner + 0x8C) - f;
        }

        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8004F950
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Scales `a`'s own +0x28 Vec3 by the pooled constant 0.25f into
 * a local buffer, then calls LerpVec3 to lerp `a`'s own +0x28 Vec3
 * TOWARD that scaled buffer by `t`, in place. Always returns 1.
 * `unused` (the real first param) is dead - retail's own body
 * overwrites r3 before ever reading it. Was previously unclaimed; no
 * real caller (direct `bl` or function-pointer table) found via static
 * analysis - may be reached via a still-unidentified indirect call.
 */
s32 fn_8004F950(void *unused, void *a, f32 t) {
    Vec *pos = (Vec *) ((u8 *) a + 0x28);
    Vec scaled;

    ScaleVec(&scaled, pos, 0.25f);
    LerpVec3(pos, pos, &scaled, t);

    return 1;
}

/**
 * @note Address: 0x8004F99C
 * @note Size: 0x6C
 * @note Match: 91.30% (fuzzy)
 *
 * NonMatching: same MWCC independent-scalar-load scheduling tiebreak
 * (a->0x44 vs the pooled threshold constant) documented in game/
 * fn_8004FE78.c, plus a minor register/load-grouping tie in the +0xA0
 * copy - 9/28-instruction residual, accepted as an honest tiebreak.
 *
 * If `a`'s own +0x44 float field is > `0.0f` (same sub-object
 * family/constant as game/fn_8004FE78.c's own function), subtracts
 * `b`; if the result is then <= that constant, sets bit 0x4 of `a`'s
 * own +0x18 flags word. If `a`'s own +0xA0 pointer is non-NULL, copies
 * its own +0x38/+0x3C/+0x40 words into `a`'s own +0x88/+0x8C/+0x90
 * (raw word copies). Always negates `a`'s own +0x78 float. Always
 * returns 1. Was previously unclaimed, address-contiguous right after
 * this file's own fn_8004F950; no real caller found via static
 * analysis.
 */
s32 fn_8004F99C(void *a, f32 b) {
    u8 *aB = (u8 *) a;
    f32 current = *(f32 *) (aB + 0x44);
    f32 threshold = 0.0f;
    u8 *other;

    if (current > threshold) {
        *(f32 *) (aB + 0x44) -= b;

        if (*(f32 *) (aB + 0x44) <= threshold) {
            *(u16 *) (aB + 0x18) |= 4;
        }
    }

    other = *(void **) (aB + 0xa0);
    if (other != NULL) {
        *(s32 *) (aB + 0x88) = *(s32 *) (other + 0x38);
        *(s32 *) (aB + 0x8c) = *(s32 *) (other + 0x3c);
        *(s32 *) (aB + 0x90) = *(s32 *) (other + 0x40);
    }

    *(f32 *) (aB + 0x78) = -*(f32 *) (aB + 0x78);

    return 1;
}

/**
 * @note Address: 0x8004FA08
 * @note Size: 0x58
 * @note Match: 88.64% (fuzzy)
 *
 * If `g_levelData->0x2A0` (the same "maybe absent" pointer game/
 * fn_8004F678.c's own doc comment documents) is NULL, returns 0.
 * Otherwise, into that pointer's own +0x6c sub-object (a sibling of
 * game/fn_8004F6A4.c's own +0x74 sub-object, same outer struct):
 * copies `actor`'s own +0x38/+0x3c/+0x40 position fields into the
 * sub-object's own +0x88/+0x8c/+0x90 fields, stores fixed constants
 * into its own +0x44/+0x48 float fields, clears bit 0x4 of its own
 * +0x18 flags word, and returns 1. Was previously unclaimed; confirmed
 * 1 real caller (game/SwingAndYAxisMovementStates.c). Real struct/
 * field names beyond the confirmed g_levelData->0x2A0 outer offset
 * unconfirmed - kept as raw offsets.
 */
s32 fn_8004FA08(void *actor) {
    u8 *outer = *(void **) ((u8 *) g_levelData + 0x2A0);

    if (outer != NULL) {
        u8 *inner = *(void **) (outer + 0x6c);
        u8 *a = (u8 *) actor;
        f32 constA = 0.75f;
        f32 constB = 0.0f;

        *(s32 *) (inner + 0x88) = *(s32 *) (a + 0x38);
        *(s32 *) (inner + 0x8c) = *(s32 *) (a + 0x3c);
        *(s32 *) (inner + 0x90) = *(s32 *) (a + 0x40);
        *(f32 *) (inner + 0x44) = constA;
        *(u16 *) (inner + 0x18) &= ~0x4;
        *(f32 *) (inner + 0x48) = constB;

        return 1;
    }

    return 0;
}

/**
 * @note Address: 0x8004FA60
 * @note Size: 0x200
 * @note Match: 93.01% (fuzzy)
 *
 * The draw handler of a particle item that fades out over its last
 * moments: while the item's timer (+0x44) is positive, it takes the elapsed
 * share of the fade, puts an identity matrix at the item's position,
 * switches to the textured blend state and draws two glow layers
 * (DrawRingStrip) whose sizes and tints follow the packed curves in
 * lbl_8016A5F8. Items with a count in +0x38 go on to DrawParticleChannelQuads. When it
 * changed the render state it puts fog, depth writes, blending and lighting
 * back. Real item struct names are unconfirmed - kept as raw offsets.
 *
 * NonMatching: register numbering and scheduling of the curve results (retail
 * keeps them in f30/f31 in a different order and reloads the shared
 * constants).
 */
void DrawFadingParticleItem(SceneView *view, Actor *node, void *item) {
    u8 *itemBytes = (u8 *) item;
    AlignedMtx44 mtx;
    u8 *curves = lbl_8016A5F8;
    f32 fade;
    f32 curve;
    f32 sizeA;
    f32 sizeB;
    f32 widthLo;
    s32 drawn = 0;
    s32 blend = 0;

    if (*(f32 *) (itemBytes + 0x44) > 0.0f) {
        fade = 2.0f * (0.75f - *(f32 *) (itemBytes + 0x44));
        Mtx44Identity(mtx.m);
        mtx.m[3][0] = *(f32 *) (itemBytes + 0x88);
        mtx.m[3][1] = *(f32 *) (itemBytes + 0x8C);
        mtx.m[3][2] = *(f32 *) (itemBytes + 0x90);
        SetChannelMtx(0, mtx.m);
        blend = SetActorTexturedBlendState(item);
        drawn = 1;
        curve = EvaluatePackedCurve((PackedCurveKey *) curves, 3, fade);
        DrawRingStrip(0x21, -0x100, 0.25f, 0.25f, 0.5f * curve,
                    EvaluatePackedCurve((PackedCurveKey *) (curves + 0x3C), 4, fade));
        sizeB = EvaluatePackedCurve((PackedCurveKey *) (curves + 0x8C), 2, fade);
        widthLo = EvaluatePackedCurve((PackedCurveKey *) (curves + 0x104), 2, fade);
        if (fade < 0.5f) {
            sizeA = 0.4f;
        } else {
            curve = EvaluatePackedCurve((PackedCurveKey *) (curves + 0xB4), 4, fade);
            sizeB = -1.01f * curve + 1.5f;
            sizeA = 1.2f * curve + 0.4f;
        }
        DrawRingStrip(0x20, -0x100, 0.5f * sizeA, 0.2f, 0.5f * sizeB, widthLo);
    }
    if (*(s32 *) (itemBytes + 0x38) > 0) {
        DrawParticleChannelQuads(view, node, item);
        return;
    }
    if (drawn) {
        if (blend) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
    }
}

/**
 * @note Address: 0x8004FC60
 * @note Size: 0x218
 * @note Match: 96.31% (fuzzy)
 *
 * Draws a ring as a two-pass (both faces) triangle strip of 17 segments:
 * `a` picks the texture rectangle row of lbl_8024FAA0, `color` is the RGB
 * packed in its bytes 0-2, `outer` and `inner` are the radii of the two edges
 * (at heights `height` and 0) and `fade` (0 to 1) sets the alpha byte to fade
 * out. Each vertex is a position, a color and a texture coordinate pair;
 * the texture coordinate steps along the row's width.
 *
 * NonMatching: register allocation - retail keeps the four floats it is
 * given in f27-f29 and reloads 0.0f for the inner ring where this
 * compile hoists it into a callee-saved register (one register more).
 */
void DrawRingStrip(s32 a, s32 color, f32 outer, f32 inner, f32 height, f32 fade) {
    s16 *row = (s16 *) (lbl_8024FAA0 + a * 8);
    u8 *rgba = (u8 *) &color;
    f32 angle;
    f32 sine;
    f32 cosine;
    s16 u;
    s16 step;
    s32 pass;
    u32 cull;
    s32 segment;

    rgba[3] = (s32) (255.0f * (1.0f - fade));
    for (pass = 0; pass < 2; pass++) {
        cull = 2;
        if (pass == 0) {
            cull = 1;
        }
        SetRenderOption(RENDER_OPTION_CULL_MODE, cull);
        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        u = row[0];
        angle = 0.0f;
        step = (row[4] - row[0]) / 16;
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 0x22);
        for (segment = 0; segment <= 0x10; segment++) {
            SinCosPoly(&sine, &cosine, angle);
            angle += 0.3926991f;
            GXPosition3f32(outer * sine, height, outer * cosine);
            GXColor4u8(rgba[0], rgba[1], rgba[2], rgba[3]);
            GXTexCoord2s16(u, row[1]);
            GXPosition3f32(inner * sine, 0.0f, inner * cosine);
            GXColor4u8(rgba[0], rgba[1], rgba[2], rgba[3]);
            GXTexCoord2s16(u, row[3]);
            u += step;
        }
        GXEnd();
    }
}

/**
 * @note Address: 0x8004FE78
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 *
 * NonMatching: MWCC's own -O4 scheduler picks the opposite order for
 * the first pair of independent scalar loads (a->0x44 vs the pooled
 * constant) regardless of C source statement order (tried both
 * orderings, both compiled identically) - 2/16-instruction residual,
 * accepted as an honest scheduling tiebreak.
 *
 * If `a`'s own +0x44 float field is `> 0.0f` (the same pooled
 * constant game/fn_8004FA08.c's own sub-object family uses), subtracts
 * `b` from it; if the result is then `<= 0.0f`, sets bit 0x4
 * of `a`'s own +0x18 flags word and clamps +0x44 back to
 * `0.0f`. Always returns 1. Was previously unclaimed; no real
 * caller (direct `bl` or function-pointer table) found via static
 * analysis - may be reached via a still-unidentified indirect call.
 * Real struct/field names unconfirmed - kept as raw offsets.
 */
s32 fn_8004FE78(void *a, f32 b) {
    u8 *aB = (u8 *) a;
    f32 current = *(f32 *) (aB + 0x44);
    f32 threshold = 0.0f;

    if (current > threshold) {
        *(f32 *) (aB + 0x44) -= b;

        if (*(f32 *) (aB + 0x44) <= threshold) {
            *(u16 *) (aB + 0x18) |= 4;
            *(f32 *) (aB + 0x44) = threshold;
        }
    }

    return 1;
}

/**
 * @note Address: 0x8004FEB8
 * @note Size: 0x5B8
 * @note Match: 99.73% (fuzzy)
 *
 * Draw callback of a GlintTask: each live particle is a quad in its own color,
 * `size` either side of its position, lying flat in the world (turned by
 * `angle` about the vertical), drawn with two textures at once (rows `rowA` and
 * `rowB` of the texture-coordinate table) and the task's texture, found first
 * if it has not been. Fog and lighting are off, Z is not written and the blend
 * adds to what is there while it draws. The four color bytes are read into
 * registers in the opposite order to retail.
 */
void DrawParticleGlintQuads(SceneView *view, Actor *node, void *item) {
    AlignedMtx44 channelMtx;
    s32 fogWasOn;
    u32 packed;
    f32 sinA;
    f32 cosA;
    u8 color[4];
    u8 *c;
    s32 i;
    GlintParticle *p;

    if (((GlintTask *) item)->liveCount > 0) {
        Mtx44Identity(channelMtx.m);
        SetChannelMtx(0, channelMtx.m);
        GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &fogWasOn);
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
        }
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        BindTextTexture(-1);
        if (((GlintTask *) item)->texture == -1U) {
            ResolveTaskManagerTexture(item, ((GlintTask *) item)->textureName);
        }
        SetSlotOption(0, 1, 2);
        SetSlotOption(0, 2, 2);
        SetSlotOption(0, 4, 2);
        SetSlotOption(0, 5, 2);
        SetSlotOption(1, 1, 4);
        SetSlotOption(1, 2, 2);
        SetSlotOption(1, 3, 1);
        SetSlotOption(1, 4, 4);
        SetSlotOption(1, 5, 2);
        SetSlotOption(1, 6, 1);
        SetSlotOption(2, 1, 4);
        SetSlotOption(2, 2, 1);
        SetSlotOption(2, 3, 0);
        SetSlotOption(2, 4, 4);
        SetSlotOption(2, 5, 1);
        SetSlotOption(2, 6, 0);
        SetSlotOption(3, 1, 1);
        SetSlotOption(3, 4, 1);
        SetTexObjByIndex(0, ((GlintTask *) item)->texture);
        SetTexObjByIndex(1, ((GlintTask *) item)->texture);
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        DisableTexCoordGen(1, 0, 5, 0x3C);
        SetTevOrder(0, 0, 0, 0xFF);
        SetTevOrder(1, 1, 1, 0xFF);
        SetTevOrder(2, 0xFF, 0xFF, 4);
        SetTexCoordGenCount(2);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 1);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX8, GX_TEX_ST, GX_S16, 14);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX1, GX_INDEX8, GX_TEX_ST, GX_S16, 14);
        FlushChannelState();
        p = ((GlintTask *) item)->particles;
        for (i = 0; i < ((GlintTask *) item)->count; i++, p++) {
            if (p->age >= 0.0f) {
                f32 b;
                f32 a;

                SinCosPoly(&sinA, &cosA, p->angle);
                b = p->size * (sinA - cosA);
                a = p->size * (sinA + cosA);
                QuantizeColor4f(color, p->color);
                packed = *(u32 *) color;
                c = (u8 *) &packed;
                GXSetArray(GX_VA_TEX0, lbl_8024FAA0 + p->rowA * 8, 4);
                GXSetArray(GX_VA_TEX1, lbl_8024FAA0 + p->rowB * 8, 4);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(p->pos.x + b, p->pos.y, p->pos.z + a);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 0;
                GXWGFifo.u8 = 0;
                GXPosition3f32(p->pos.x + a, p->pos.y, p->pos.z - b);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 2;
                GXWGFifo.u8 = 2;
                GXPosition3f32(p->pos.x - b, p->pos.y, p->pos.z - a);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 3;
                GXWGFifo.u8 = 3;
                GXPosition3f32(p->pos.x - a, p->pos.y, p->pos.z + b);
                GXColor4u8(c[0], c[1], c[2], c[3]);
                GXWGFifo.u8 = 1;
                GXWGFifo.u8 = 1;
            }
        }
        if (fogWasOn != 0) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
    }
}

/**
 * @note Address: 0x80050470
 * @note Size: 0x184
 * @note Match: 100.00% (fuzzy)
 *
 * Spawns a spark at the position `v` points to: finds the first free slot of
 * the level's particle pool (age below the starting age), starts it there,
 * gives it a random value, two values integrated from the pool's ranges and
 * a velocity that carries its start values to the pool's end values, and two
 * random small fields (+0x40, +0x42). Returns whether a slot was free.
 *
 * NonMatching: a swapped register pair in the age test.
 */
BOOL SpawnSpark(f32 *v) {
    SparkSystem *system = *(SparkSystem **) ((u8 *) g_levelData + 0x2A0);
    SparkPool *pool;
    SparkParticle *p;
    f32 rate;
    s32 i;

    if (system != NULL) {
        pool = system->pool;
        p = pool->particles;
        for (i = pool->count; i > 0; i--, p++) {
            if (p->age >= 0.0f) {
                continue;
            }
            p->age = 0.0f;
            p->pos = *(Vec *) v;
            p->unk10 = 2.0f * (3.1415927f * MTRandomFloat());
            p->lifetime = IntegrateClampedValue(pool->range0Start, pool->range0End, 0.01f, 30.0f);
            rate = 1.0f / p->lifetime;
            p->size = IntegrateClampedValue(pool->range1Start, pool->range1End, 0.001f, 10.0f);
            p->growth = rate * (pool->unk48 - p->size);
            p->start = pool->start;
            SubScaleFloat4(p->velocity.v, pool->end.v, p->start.v, rate);
            p->unk42 = (MTRandomSmall() & 1) ? 1 : 5;
            p->unk40 = -(MTRandomSmall() & 1) + 0xE;
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @note Address: 0x800505F4
 * @note Size: 0x194
 * @note Match: 100.00% (fuzzy)
 *
 * Steps every live particle of `pool` (age not negative) by `dt` seconds:
 * ages it (retiring it with age -1 once it reaches its lifetime), grows its
 * size, advances its color toward its end values (AddScaledVec4) and grows the
 * pool's bounds to hold the particle's box (x and z by the size, y by the
 * point alone). `liveCount` becomes how many were stepped. Returns 0.
 */
s32 StepSparkPoolParticles(void *task, f32 dt) {
    SparkPool *pool = (SparkPool *) task;
    f32 zero;
    SparkParticle *p;
    s32 i;
    Actor *bounds = pool->bounds;

    zero = 0.0f;
    p = pool->particles;
    pool->liveCount = 0;
    for (i = 0; i < pool->count; i++, p++) {
        f32 age;

        if (p->age < zero) {
            continue;
        }
        age = p->age + dt;
        p->age = age;
        if (age >= p->lifetime) {
            p->age = -1.0f;
            continue;
        }
        p->size = p->growth * dt + p->size;
        AddScaledVec4(p->start.v, p->velocity.v, dt);
        if (bounds != NULL) {
            if (bounds->extentMin.x > p->pos.x - p->size) {
                bounds->extentMin.x = p->pos.x - p->size;
            }
            if (bounds->extentMin.y > p->pos.y) {
                bounds->extentMin.y = p->pos.y;
            }
            if (bounds->extentMin.z > p->pos.z - p->size) {
                bounds->extentMin.z = p->pos.z - p->size;
            }
            if (bounds->extentMax.x < p->pos.x + p->size) {
                bounds->extentMax.x = p->pos.x + p->size;
            }
            if (bounds->extentMax.y < p->pos.y) {
                bounds->extentMax.y = p->pos.y;
            }
            if (bounds->extentMax.z < p->pos.z + p->size) {
                bounds->extentMax.z = p->pos.z + p->size;
            }
        }
        pool->liveCount = pool->liveCount + 1;
    }
    return 0;
}

/**
 * @note Address: 0x80050788
 * @note Size: 0x378
 * @note Match: 99.48% (fuzzy)
 *
 * Builds the sparkle node: a type-5 actor whose four particle items (its
 * `particleItems`) are pools allocated as tasks. The first is a light pool
 * of 0x20 particles (kind 7) ticked by StepSparkPoolParticles, each particle starting
 * out unused (its age set to -1.0f). The other three are glow pools
 * with 0x80, 0x80 and 0x40 slots (the first is kind 0xC; the last two are
 * drawn by fn_8004F950 and fn_8004F704), ticked by fn_8004FE78, fn_8004F99C
 * and fn_8004F73C; each gets its own set of start values. The node is
 * flagged (bit 0x40000 set, bits 0x20000040 cleared) and returned.
 *
 * NonMatching: not only numbering - retail counts the light pool's particles
 * in the register that already holds the zero stored to its flags, where this
 * compile loads a second zero (one instruction more).
 */
Actor *SpawnSparkleNode(void) {
    Actor *node = (Actor *) AllocActor(5, 0, -1);
    SparkleLightPool *light;
    SparkleGlowPool *glow;
    f32 (*particle)[0x50 / 4];
    s32 i;

    if (node != NULL) {
        light = AllocTask(0x20, NULL, StepSparkPoolParticles, 0, 0x50);
        if (light != NULL) {
            light->owner = (Actor *) node;
            light->flags = 0;
            light->unkA = 1;
            light->kind = 7;
            light->unk34 = 0;
            light->unk38 = 1.0f;
            light->unk3C = 0.5f;
            light->unk40 = 0.2f;
            light->unk44 = 0.1f;
            light->unk48 = 1.0f;
            light->unk50 = 0.4f;
            light->unk54 = 0.4f;
            light->unk58 = 0.8f;
            light->unk5C = 0.6f;
            light->unk60 = 0.8f;
            light->unk64 = 0.8f;
            light->unk68 = 0.8f;
            light->unk6C = 0.1f;
            particle = light->particleAge;
            for (i = 0; i < light->count; i++, particle++) {
                (*particle)[0] = -1.0f;
            }
        }
        node->particleItems[0] = (ParticleItem *) light;

        glow = AllocTask(0x80, NULL, fn_8004FE78, 0, 0x70);
        if (glow != NULL) {
            glow->owner = (Actor *) node;
            glow->unk34 = 0x20;
            glow->unk54 = 0.25f;
            glow->unk58 = 0.1f;
            glow->unk4C = 0.25f;
            glow->unk50 = 25.0f;
            glow->unk3C = 2.0f;
            glow->unk40 = 0.1f;
            glow->unk64 = 0.0f;
            glow->unk5C = 0.0f;
            glow->unk68 = 0.01f;
            glow->unk70 = 0.025f;
            glow->unkE0 = 0.06666667f;
            glow->unkE4 = 0.21960784f;
            glow->unkE8 = 1.0f;
            glow->unkEC = 1.0f;
            glow->unk100 = 1.0f;
            glow->unk104 = 1.0f;
            glow->unk108 = 1.0f;
            glow->unk10C = 0.5f;
            glow->unk78 = 0.7853982f;
            glow->unkA = 0x1E;
            glow->flags |= 0x44;
            glow->kind = 0xC;
        }
        node->particleItems[1] = (ParticleItem *) glow;

        glow = AllocTask(0x80, NULL, fn_8004F99C, (s32) fn_8004F950, 0x70);
        if (glow != NULL) {
            glow->owner = (Actor *) node;
            glow->unk34 = 0x20;
            glow->unk54 = 0.5f;
            glow->unk58 = 0.25f;
            glow->unk4C = 0.5f;
            glow->unk50 = 90.0f;
            glow->unk3C = 0.0f;
            glow->unk40 = 0.0f;
            glow->unk5C = 0.0f;
            glow->unk64 = 0.0f;
            glow->unk68 = 0.5f;
            glow->unk70 = 2.0f;
            glow->unkE0 = 0.7137255f;
            glow->unkE4 = 0.5764706f;
            glow->unkE8 = 0.3882353f;
            glow->unkEC = 0.1f;
            glow->unk100 = 0.90588236f;
            glow->unk104 = 0.827451f;
            glow->unk108 = 0.627451f;
            glow->unk10C = 0.0f;
            glow->unk78 = 0.7853982f;
            glow->unkA = 0xD;
            glow->flags |= 0x44;
        }
        node->particleItems[2] = (ParticleItem *) glow;

        glow = AllocTask(0x40, NULL, fn_8004F73C, (s32) fn_8004F704, 0x70);
        if (glow != NULL) {
            glow->owner = (Actor *) node;
            glow->unk34 = 8;
            glow->unk54 = 0.5f;
            glow->unk58 = 0.25f;
            glow->unk4C = 0.5f;
            glow->unk50 = 0.0f;
            glow->unk3C = 0.0f;
            glow->unk40 = 0.0f;
            glow->unk5C = 0.0f;
            glow->unk64 = -0.05f;
            glow->unk68 = 0.05f;
            glow->unk6C = 0.1f;
            glow->unk70 = 0.5f;
            glow->unkE0 = 0.78431374f;
            glow->unkE4 = 0.3372549f;
            glow->unkE8 = 0.0f;
            glow->unkEC = 1.0f;
            glow->unk100 = 0.78431374f;
            glow->unk104 = 0.78431374f;
            glow->unk108 = 0.78431374f;
            glow->unk10C = 1.0f;
            glow->unk78 = 0.5235988f;
            glow->unkA = 0x1F;
            glow->flags |= 0x44;
        }
        node->particleItems[3] = (ParticleItem *) glow;

        node->flags &= 0xDFFFFFBF;
        node->flags |= 0x40000;
    }
    return node;
}
