#include <dolphin/types.h>
#include "game/NormalizeVec3Into.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


extern const f32 kZeroInitDefault;          /* 0.0f */
extern const f32 lbl_8029EE1C;              /* -1.0f */
extern const f32 kTwoPointFive;             /* 2.5f */
extern const f32 kZeroPointFiveInitDefault; /* 0.5f */
extern const f32 kThreePointEight;
extern const f32 kNegativeTenDegreesInRadians;

/**
 * @note Address: 0x800BD990
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * Real 4-argument signature, confirmed via ground-truth disasm of both
 * this callee's own body AND every one of its 7 real call sites
 * project-wide (`find_bl_callers` against build/orig_main.dol):
 * 0x8000884C (UpdateChampionResultsTransitionPhase.c), 0x8000B028
 * (UpdateChampionAimPhase.c), 0x8008FF90 (fn_8008FE64, not yet
 * decompiled), 0x80092368/0x80092990 (fn_80092000.c, both call sites),
 * 0x80094CD4 (UpdateAttractModeTransitionPhase), 0x800969B8
 * (SetupAimTurnState.c).
 *
 * `marker` (r3) is the object being initialized - written at nearly
 * every offset below. `refPos` (r4) is only READ, at +0x0/+0x8 (its X/Z
 * only - Y is skipped). `dirVec` (r5) is never dereferenced directly by
 * this function; it's forwarded whole as NormalizeVec3Into's own input
 * (NormalizeVec3Into itself is confirmed r3=out/r4=in via its own disasm - a
 * Vec3-normalize-with-near-zero-guard). `height` (f1) is a plain scalar
 * float, stored straight into `marker`.
 *
 * Sets marker's own position-like Vec3 at +0x0/+0x4/+0x8 to
 * {refPos.x, height, refPos.z} - refPos's own Y is discarded and
 * replaced by the caller-supplied `height` scalar. Normalizes `dirVec`
 * into marker+0x18/+0x1c/+0x20 (NormalizeVec3Into). Derives a perpendicular
 * vector at marker+0xc/+0x10/+0x14 by rotating that normalized heading
 * through the fixed constant vector {0.0, -1.0, 0.0} via the same
 * cross-style paired-single blend already confirmed and shared as
 * GROUND_PROBE_TANGENT_ROTATE (include/game/GroundProbeAsm.h) elsewhere
 * in this codebase - kept as its own hand-transcribed instance here
 * (not the shared macro) since retail picked a different literal scratch
 * FPR trio (f3/f4/f5) at this one call site than every macro user seen
 * so far (which all use f0/f1/f2) - see `dont_macro_single_call_site`
 * project convention. Finally resets several far marker fields to fixed
 * defaults (+0x33c/+0x340=0.0, +0x348=2.5, +0x34c=0.5 - the exact same
 * named constants game/fn_800BCBF8.c's and fn_800BDA6C's own sibling
 * init-style setters already use at the same offsets, on what is
 * evidently the same marker/waypoint struct family) and a 2-byte
 * kind/flag pair at +0x2f0=2, +0x2f1=0.
 *
 * All Gekko paired-single math hand-transcribed as inline asm (m2c
 * cannot decode ps_* math) plus the surrounding constant loads/stores
 * that retail schedules interleaved with it, to reproduce -O4's exact
 * instruction ordering/register choices for this block. Plain C proved
 * unable to pin -O4's own chosen scratch FPR (f0, reused across all 3
 * ref-position/constant loads) or its real instruction interleaving
 * (`stfs height` lands physically between the two `ref` loads) - both
 * needed hand ordering/register control to close from an initial
 * partial match to this file's real TRUE 100%. The small-data constant
 * loads use bare `lfs fN, symbolName` (no explicit base register) so
 * MWCC emits the real R_PPC_EMB_SDA21 relocation with retail's own
 * placeholder base-register encoding (0, patched by the linker) -
 * writing `(r2)` explicitly compiles fine but bakes in the wrong
 * placeholder register bits, a real byte-level (not just relocation-type)
 * mismatch against retail.
 */
void SetupAimTrailMarker(void *marker, void *refPos, void *dirVec, f32 height) {
    register void *base = marker;
    register void *ref = refPos;

    ASM {
        lfs f0, 0x0(ref)
        stfs f0, 0x0(base)
    }
    *(f32 *) ((u8 *) base + 0x4) = height;
    ASM {
        lfs f0, 0x8(ref)
        stfs f0, 0x8(base)
    }

    NormalizeVec3Into((u8 *) base + 0x18, dirVec);

    ASM {
        lfs f2, kZeroInitDefault
        li r3, 2
        lfs f0, lbl_8029EE1C
        li r0, 0
        stfs f2, 0x24(base)
        lfs f1, kTwoPointFive
        stfs f0, 0x28(base)
        lfs f0, kZeroPointFiveInitDefault
        stfs f2, 0x2c(base)
        psq_l f4, 0x24(base), 0, 0
        lfs f30, 0x20(base)
        psq_l f5, 0x18(base), 0, 0
        ps_merge10 f3, f4, f4
        ps_mul f30, f4, f30
        lfs f31, 0x2c(base)
        ps_muls0 f4, f4, f5
        ps_msub f30, f5, f31, f30
        ps_msub f5, f5, f3, f4
        ps_merge11 f4, f30, f30
        ps_merge01 f5, f30, f5
        psq_st f4, 0xc(base), 1, 0
        ps_neg f5, f5
        psq_st f5, 0x10(base), 0, 0
        stfs f2, 0x340(base)
        stfs f2, 0x33c(base)
        stfs f1, 0x348(base)
        stfs f0, 0x34c(base)
        stb r3, 0x2f0(base)
        stb r0, 0x2f1(base)
    }
}

/**
 * @note Address: 0x800BDA6C
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Init-style setter, same family as fn_800BCBF8 (game/fn_800BCBF8.c):
 * +0x300=0 (s32), +0x340/+0x344/+0x33c=kThreePointEight (shared register
 * across all 3 stores), +0x334/+0x338=kNegativeTenDegreesInRadians (shared
 * register), +0x348=kTwoPointFive (shared with fn_800BCBF8),
 * +0x34c=kZeroPointFiveInitDefault (shared with fn_800BCBF8), +0x2f1=0 (s8).
 * Real struct/field names unconfirmed.
 */
void fn_800BDA6C(void *arg0) {
    u8 *base = (u8 *) arg0;

    *(s32 *) (base + 0x300) = 0;
    *(f32 *) (base + 0x340) = kThreePointEight;
    *(f32 *) (base + 0x344) = kThreePointEight;
    *(f32 *) (base + 0x33c) = kThreePointEight;
    *(f32 *) (base + 0x334) = kNegativeTenDegreesInRadians;
    *(f32 *) (base + 0x338) = kNegativeTenDegreesInRadians;
    *(f32 *) (base + 0x348) = kTwoPointFive;
    *(f32 *) (base + 0x34c) = kZeroPointFiveInitDefault;
    *(s8 *) (base + 0x2f1) = 0;
}
