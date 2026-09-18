#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <string.h>
#include "game/ActorManager.h"
#include "game/GameHeap.h"
#include "game/SinCosPoly.h"
#include <dolphin/os/OSCache.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* Real names/values confirmed via direct retail .sdata2 byte reads (same
 * method as game/MaybeInitActorCollisionShapeAndLevelExitCallback.c's own
 * pooled-constant block). Referencing these instead of bare literals
 * closes the relocation-name gap against retail's own real symbols with
 * no byte/instruction change - see kero-register-tiebreak's
 * anonymous-vs-named pooled constant note. */
extern const f32 lbl_8029E578; /* 2.0f */
extern const f32 lbl_8029E57C; /* 4.0f */
extern const f32 lbl_8029E580; /* 0.0f */
extern const f32 lbl_8029E584; /* 0.5f */
extern const f32 lbl_8029E588; /* 0.25f */
extern const f32 lbl_8029E58C; /* pi/4 (0.7853981853f) */
extern const f32 lbl_8029E590; /* 1024.0f */
extern const f32 lbl_8029E594; /* 1.0f */

/* Real {3.0f, 0.5f} pair - the classic Gekko paired-single Newton-Raphson
 * rsqrt refinement coefficient, see game/Vec3NormalizeH.c. */
extern const f32 kRsqrtNRCoeffs;

/* Computes 4.0f / sqrtf(2.0f) (a fixed constant, independent of both of
 * this file's own arguments) using the real Gekko paired-single
 * `ps_rsqrte` + 3-round Newton-Raphson refinement idiom - the exact same
 * hardware sequence include/math.h's own `dolsqrtf()` uses, but inlined
 * directly here (retail's own disasm shows straight-line code with no
 * `x > 0.0f` guard branch at all, i.e. the guard was compile-time-folded
 * away because `x` is a literal constant at this specific call site -
 * `dolsqrtf()` itself can't reproduce that fold when handed a non-literal
 * extern operand, so this is hand-transcribed directly from disasm
 * instead, same convention as game/Vec3NormalizeH.c/
 * game/ComputeXZInverseDistance.c - m2c can't decode any of this real
 * Gekko paired-single SIMD). */
static f32 ComputeBoxDiag(void) {
    register f32 ps_x, ps_guess, ps_coef, ps_num, ps_t;
    register const f32 *pX = &lbl_8029E578;
    register const f32 *pCoef = &kRsqrtNRCoeffs;
    register const f32 *pNum = &lbl_8029E57C;
    f32 diag;
    register f32 *pDiag = &diag;

#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs       ps_x, 0(pX)
        psq_l     ps_coef, 0(pCoef), 0, 0
        ps_rsqrte ps_guess, ps_x
        lfs       ps_num, 0(pNum)

        fmuls     ps_t, ps_guess, ps_guess
        ps_muls1  ps_guess, ps_guess, ps_coef
        fnmsubs   ps_t, ps_t, ps_x, ps_coef
        fmuls     ps_guess, ps_t, ps_guess

        fmuls     ps_t, ps_guess, ps_guess
        ps_muls1  ps_guess, ps_guess, ps_coef
        fnmsubs   ps_t, ps_t, ps_x, ps_coef
        fmuls     ps_guess, ps_t, ps_guess

        fmuls     ps_t, ps_guess, ps_guess
        ps_muls1  ps_guess, ps_guess, ps_coef
        fnmsubs   ps_t, ps_t, ps_x, ps_coef
        fmuls     ps_t, ps_t, ps_guess
        fmuls     ps_t, ps_t, ps_x
        fdivs     ps_guess, ps_num, ps_t
        stfs      ps_guess, 0(pDiag)
    }
#endif // clang-format on
    return diag;
}

/* fn_8012A508 (0x8012A508, size 0x34): still an unclaimed gap - out of
 * this function's own scope. Confirmed via disasm to append `entry` to
 * `list`'s own 8-byte-stride array (header: {s32 field0; s32 count;},
 * entries starting right after at list+8 - same TableEntry8 convention
 * as game/GetActorManagerTextureId.c), returning the entry's own new
 * index (pre-increment count). Also clears bit 0x80 of `entry`'s own
 * byte at +0xc. */
extern s32 fn_8012A508(void *list, void *entry);

/* One vertex of the 4-ring/8-point-per-ring "target" fan built below -
 * position in the actor's local XZ plane (y always 0), a fixed
 * unk_C/E/10/12 quad (always {0, 0x4000, 0, 0} - likely a GX
 * color/normal-index constant, unconfirmed), and a radially-mapped
 * texture coordinate pair. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    s16 u;
    s16 v;
} RingVertex; /* 0x18 bytes */

/* A per-point "fan" index triple - unconfirmed real purpose beyond the
 * write pattern itself (see this file's own top comment). */
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} FanIndexEntry; /* 6 bytes */

/* A 4-short "quad" index group, written 2-per-iteration by the trailing
 * ring-to-ring connectivity table below - unconfirmed real purpose. */
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} QuadIndexEntry; /* 8 bytes */

typedef struct {
    QuadIndexEntry a;
    QuadIndexEntry b;
} QuadIndexPair; /* 0x10 bytes */

/**
 * @note Address: 0x800854B0
 * @note Size: 0x4D0
 *
 * First-time decompile of a previously fully-unclaimed gap. Real
 * signature confirmed via both real argument registers (r3=texId, f1=
 * scale) and result register (r3) - matches
 * game/MaybeInitActorCollisionShapeAndLevelExitCallback.c's own
 * placeholder `extern s32 CreateActorRingShapeRecord(s32 texId, f32 scale);`, now
 * backed by this real definition.
 *
 * Allocates a fresh 0x45C-byte "shape" record (GameHeapAlloc, memset to
 * 0xFF first), then:
 *  - fills a fixed AABB-ish box (extentMin/extentMax, independent of
 *    both arguments - always +-(4/sqrt(2)) on X/Z, +-2/sqrt(2) on Y),
 *    duplicated into a second copy 0x20 bytes later in the record,
 *  - stores `scale` at +0x1c and `texId` at +0x2e (the SAME offset
 *    game/GetActorManagerTextureId.c's own TableEntry8 indirection reads
 *    back as the shape's texture id),
 *  - stamps a run of fixed constant fields (+0xc/0xd/0xe, +0x2c, +0x3c,
 *    +0x3e, +0x40, +0x44/0x48/0x4a, +0x4c/0x4d/0x4e, +0x50-0x58 (zero
 *    Vec), +0x5c-0x66),
 *  - builds a 32-vertex (4 rings * 8 points/ring) circular fan at +0x68:
 *    each ring's radius is `0.25*(ring+1)*scale` (a linear 0.25/0.5/
 *    0.75/1.0 ramp to the caller's own `scale`), each point's angle is
 *    `i * (pi/4)` via the already-landed SinCosPoly (a full 8-point
 *    octagon per ring), position (x,z) = (cos,sin)*radius with y=0, and
 *    a texture coordinate radially mapped into [0,1024] via the
 *    standard `1024*((cos_or_sin*ringFactor)+1)*0.5` transform (ringFactor
 *    being the SAME 0.25/0.5/0.75/1.0 ramp, not multiplied by scale) -
 *    i.e. a radial gradient UV, consistent with a bullseye/target-ring
 *    texture,
 *  - builds 2 small trailing index-ish tables at +0x36c (8 "fan" triples,
 *    6 bytes each) and +0x39c (12 "quad" groups, 0x10 bytes each,
 *    2 QuadIndexEntry apiece) - both write real confirmed VALUES (see
 *    the FanIndexEntry/QuadIndexEntry writers below) but their deeper
 *    semantic role (display-list connectivity for the ring fan, almost
 *    certainly) is not independently confirmed,
 *  - flushes the whole record from cache (DCFlushRange) and appends it
 *    to `g_actorManager->shapeTable` via the still-unclaimed
 *    fn_8012A508, returning ITS return value (the new shape's own index)
 *    as this function's own result - this is the value
 *    game/MaybeInitActorCollisionShapeAndLevelExitCallback.c caches into
 *    lbl_8029BD60/lbl_8029BD64 and writes back into `actor->shapeIndex`.
 *
 * NonMatching, 79.54% fuzzy - every struct write/loop bound/constant
 * confirmed via full disasm cross-check (see
 * build/GKREB2/asm/auto_01_800850E0_text.s). The fixed-box sqrt
 * computation is hand-transcribed real Gekko paired-single asm
 * (`ComputeBoxDiag`, m2c can't decode it - see kero_ps_math_asm_blocks
 * memory); getting that block byte-close (plus moving the `fan`/`quad`/
 * `vtx` pointer setup to match retail's own interleaved -O4 scheduling
 * point) already took this from 65.88% to the current 79.54% and closed
 * a real SIZE mismatch (was 1260 bytes, now the exact real 0x4D0/1232).
 * Real residual: retail saves only 7 callee-saved GPRs (r25-r31) where
 * this compile needs 9 (r23-r31) - a genuine register-allocation-
 * pressure tie-break across a function this size, not chased further
 * (the task's own size warranted an honest partial rather than an
 * indefinite chase); one anonymous-vs-named pooled-constant-shaped hit
 * on a `lfd f28, ...@sda21` load is actually MWCC's own synthesized
 * int-to-double bias constant (0x4330000080000000, from the `(f32)(ring
 * + 1)` cast) - not a real fixable C-level literal, see
 * kero-register-tiebreak's own note on this exact byte pattern.
 */
s32 CreateActorRingShapeRecord(s32 texId, f32 scale) {
    void *raw = GameHeapAlloc(0x45C);
    u8 *entry = (u8 *) raw;
    Vec *extentMin = (Vec *) (entry + 0x0);
    Vec *extentMax = (Vec *) (entry + 0x10);
    Vec *extentMinCopy = (Vec *) (entry + 0x20);
    Vec *extentMaxCopy = (Vec *) (entry + 0x30);
    Vec *zeroVec = (Vec *) (entry + 0x50);
    RingVertex *vtx;
    FanIndexEntry *fan;
    QuadIndexPair *quad;
    f32 diag;
    s32 ring, i;
    s32 idx;

    memset(raw, 0xFF, 0x45C);

    fan = (FanIndexEntry *) (entry + 0x36c);
    quad = (QuadIndexPair *) (entry + 0x39c);

    diag = ComputeBoxDiag();

    *(u8 *) (entry + 0xc) = 0x40;
    *(u8 *) (entry + 0xd) = 1;
    *(u16 *) (entry + 0xe) = 1;

    extentMax->x = diag;
    extentMax->y = lbl_8029E580;
    extentMax->z = diag;

    extentMin->x = -diag;
    extentMin->y = -diag * lbl_8029E584;
    extentMin->z = -diag;

    *(f32 *) (entry + 0x1c) = scale;

    *extentMinCopy = *extentMin;
    *extentMaxCopy = *extentMax;

    *(u16 *) (entry + 0x2c) = 5;
    *(u16 *) (entry + 0x2e) = (u16) texId;
    *(u16 *) (entry + 0x3c) = 0x21;
    *(u16 *) (entry + 0x3e) = 0x7a;
    *(u16 *) (entry + 0x4a) = 0x20;
    *(u32 *) (entry + 0x40) = 0x43c;

    *(u32 *) (entry + 0x44) = 0;
    *(u16 *) (entry + 0x48) = 0;
    *(u8 *) (entry + 0x4c) = 1;
    *(u8 *) (entry + 0x4d) = 1;
    *(u16 *) (entry + 0x4e) = 0;
    *(u16 *) (entry + 0x368) = 8;
    *(u16 *) (entry + 0x36a) = 0x18;

    zeroVec->x = lbl_8029E580;
    zeroVec->y = lbl_8029E580;
    zeroVec->z = lbl_8029E580;

    *(u16 *) (entry + 0x66) = 0x200;
    *(u16 *) (entry + 0x64) = 0x200;
    *(u16 *) (entry + 0x5c) = 0;
    *(u16 *) (entry + 0x5e) = 0x4000;
    *(u16 *) (entry + 0x60) = 0;
    *(u16 *) (entry + 0x62) = 0;

    vtx = (RingVertex *) (entry + 0x68);

    for (ring = 0; ring < 4; ring++) {
        f32 ringFactor = lbl_8029E588 * (f32) (ring + 1);
        f32 radius = ringFactor * scale;

        for (i = 0; i < 8; i++) {
            f32 s, c;

            SinCosPoly(&s, &c, (f32) i * lbl_8029E58C);

            vtx->x = c * radius;
            vtx->y = lbl_8029E580;
            vtx->z = s * radius;
            vtx->unkC = 0;
            vtx->unkE = 0x4000;
            vtx->unk10 = 0;
            vtx->unk12 = 0;
            vtx->u = (s16) (lbl_8029E590 * ((c * ringFactor) + lbl_8029E594) * lbl_8029E584);
            vtx->v = (s16) (lbl_8029E590 * ((s * ringFactor) + lbl_8029E594) * lbl_8029E584);
            vtx++;
        }
    }

    idx = 0;
    for (i = 0; i < 2; i++) {
        s32 j;

        for (j = 0; j < 4; j++) {
            fan->unk4 = 0;
            fan->unk2 = (u16) (idx + 1);
            fan->unk0 = (idx != 7) ? (u16) (idx + 2) : 1;
            fan++;
            idx++;
        }
    }

    {
        s32 gap;
        s32 lo = 0;
        s32 hi = 8;

        for (gap = 0; gap < 3; gap++) {
            for (i = 0; i < 4; i++) {
                s32 v0 = i * 2;
                s32 v1 = v0 + 1;

                if (v0 == 7) {
                    quad->a.unk0 = (u16) (lo + 1);
                    quad->a.unk2 = (u16) (hi + 1);
                    quad->a.unk4 = (u16) (hi + 8);
                    quad->a.unk6 = (u16) (lo + 8);
                } else {
                    quad->a.unk0 = (u16) (v0 + lo + 2);
                    quad->a.unk2 = (u16) (v0 + hi + 2);
                    quad->a.unk4 = (u16) (v0 + hi + 1);
                    quad->a.unk6 = (u16) (v0 + lo + 1);
                }

                if (v1 == 7) {
                    quad->b.unk0 = (u16) (lo + 1);
                    quad->b.unk2 = (u16) (hi + 1);
                    quad->b.unk4 = (u16) (hi + 8);
                    quad->b.unk6 = (u16) (lo + 8);
                } else {
                    quad->b.unk0 = (u16) (v1 + lo + 2);
                    quad->b.unk2 = (u16) (v1 + hi + 2);
                    quad->b.unk4 = (u16) (v1 + hi + 1);
                    quad->b.unk6 = (u16) (v1 + lo + 1);
                }

                quad++;
            }

            lo += 8;
            hi += 8;
        }
    }

    DCFlushRange(raw, 0x45C);
    return fn_8012A508(g_actorManager->shapeTable, raw);
}
