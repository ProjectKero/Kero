#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>
#include <string.h>
#include "doom/z_zone.h"
#include "game/Actor.h"
#include "game/ActorStateContext.h"
#include "game/AppendTableEntry8.h"
#include "game/CalcProjectileRange.h"
#include "game/CandidateActors.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/CosPoly.h"
#include "game/FastSqrt.h"
#include "game/FindNearestShapePoint.h"
#include "game/FireActorMovementEvent.h"
#include "game/GameState.h"
#include "game/GetShapeVertexHeight.h"
#include "game/HitSpiderwebTrampoline.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/RenderSlotExtraData.h"
#include "game/ResetLevelExitGlobalsGroupA.h"
#include "game/ResetWalkerForLaunch.h"
#include "game/RingShapeIndices.h"
#include "game/SaveSlotState.h"
#include "game/Scene.h"
#include "game/SetSpiderwebSpokeDepth.h"
#include "game/SharedConstants.h"
#include "game/ShapeRecord.h"
#include "game/SinCosPoly.h"
#include "game/SpiderwebExtraData.h"
#include "game/StartActorEvent.h"
#include "game/TickSpiderwebTrampoline.h"
#include "game/UnlockBottleCap.h"
#include "game/Vec3NormalizeH.h"
#include "game/fabsf.h"
#include "game/CreateActorRingShapeRecord.h"


#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include "game/MTRandom.h"
#include "game/PlaceActorsAtRandomCandidates.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/DolphinRuntimeState.h"
#include "game/LoadPickedActors.h"
#include "game/ResetPickedActorsSettled.h"
#include "game/ActorCode.h"
#include "game/RenderSlotFlags.h"
#include "game/FlagParentGroup.h"

extern const f32 lbl_8029E578;
extern const f32 lbl_8029E580;
extern const f32 lbl_8029E584;
extern const f32 lbl_8029E588;
extern const f32 lbl_8029E594;
extern const f32 lbl_8029E5A0;
extern const f32 lbl_8029E5A4;
extern const f32 lbl_8029E5A8;
extern const f32 lbl_8029E5AC;
extern const f32 lbl_8029E5B0;
extern const f32 lbl_8029E5B4;
extern const f32 lbl_8029E5B8;
extern const f32 lbl_8029E5BC;
extern const f32 lbl_8029E5C0;
extern const f32 lbl_8029E5C4;


/* Real names/values confirmed via direct retail .sdata2 byte reads (same
 * method as game/InitActorCollisionShapeAndLevelExitCallback.c's own
 * pooled-constant block). Referencing these instead of bare literals
 * closes the relocation-name gap against retail's own real symbols with
 * no byte/instruction change - see kero-register-tiebreak's
 * anonymous-vs-named pooled constant note. */
extern const f32 lbl_8029E57C; /* 4.0f */


extern const f32 lbl_8029E58C; /* pi/4 (0.7853981853f) */


extern const f32 lbl_8029E590; /* 1024.0f */



/* A per-point "fan" index triple - unconfirmed real purpose beyond the
 * write pattern itself (see this file's own top comment). */
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} FanIndexEntry;

 /* 6 bytes */

/* A 4-short "quad" index group, written 2-per-iteration by the trailing
 * ring-to-ring connectivity table below - unconfirmed real purpose. */
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} QuadIndexEntry;

 /* 8 bytes */

typedef struct {
    QuadIndexEntry a;
    QuadIndexEntry b;
} QuadIndexPair;



static s32 StepSpiderwebRebound(Scene *scene, Actor *actor, SpiderwebExtraData *web);


/* Real named pooled-constant globals (not bare literals) - see
 * kero-register-tiebreak skill's "anonymous-vs-named pooled constant"
 * note: referencing these instead of literal 1.0f/0.0f/etc. closes the
 * relocation-name gap against retail's own real .sdata2 symbols with no
 * byte/instruction change. */
extern const f32 lbl_8029E5C8; /* -1.0f */


extern const f32 lbl_8029E5CC; /* -0.1f */


extern const f32 lbl_8029E5D0; /* pi */


extern const f32 lbl_8029E5D4; /* 0.125f */

/**
 * @note Address: 0x800851B8
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Returns the height of vertex `index` of the first primitive of `actor`'s
 * shape.
 */
f32 GetShapeVertexHeight(Actor *actor, s32 index) {
    ShapeRecord *shape = g_scene->shapeTable->entries[actor->param2].shape;

    return shape->firstPrimitive.vertices[index].pos.y;
}

/**
 * @note Address: 0x800851E0
 * @note Size: 0x2D0
 * @note Match: 98.63% (fuzzy)
 *
 * Presses the spiderweb's ring point `spoke` down to `depth` and drags the
 * rest of the ring's points with it, each by the share of `depth` that its
 * distance from the web's edge leaves (measured along whichever of x and z
 * it is farther out on, scaled by the web's radius). Then it rebuilds the
 * stored normals of the points from the heights it left, and flushes the
 * points to memory.
 */
void SetSpiderwebSpokeDepth(SpiderwebExtraData *web, ShapeRecord *shape, s32 spoke, f32 depth) {
    ShapeVertex *vertices = shape->firstPrimitive.vertices;
    ShapeVertex *pressed;
    ShapeVertex *vertex;
    Vec normal;
    Vec up;
    Vec down;
    Vec left;
    Vec right;
    Vec before;
    Vec after;
    Vec inner;
    Vec outer;
    s32 i;
    s32 ring;
    s32 side;
    s32 ringStart;
    s32 ringEnd;

    SetGQR6(PSVEC_GQR6_FIXED14);
    vertex = vertices;
    pressed = vertices + spoke;
    pressed->pos.y = depth;
    for (i = 0; i < 25; vertex++, i++) {
        if (i != spoke) {
            if (fabsf(vertex->pos.x - pressed->pos.x) > fabsf(vertex->pos.z - pressed->pos.z)) {
                f32 whole;
                f32 part;

                if (vertex->pos.x > pressed->pos.x) {
                    whole = web->radius - pressed->pos.x;
                    part = web->radius - vertex->pos.x;
                } else {
                    whole = web->radius + pressed->pos.x;
                    part = web->radius + vertex->pos.x;
                }
                vertex->pos.y = part * depth / whole;
            } else {
                f32 whole;
                f32 part;

                if (vertex->pos.z > pressed->pos.z) {
                    whole = web->radius - pressed->pos.z;
                    part = web->radius - vertex->pos.z;
                } else {
                    whole = web->radius + pressed->pos.z;
                    part = web->radius + vertex->pos.z;
                }
                vertex->pos.y = part * depth / whole;
            }
        }
    }

    S16VecToVecGQR6(&up, &vertices[1].normal);
    S16VecToVecGQR6(&down, &vertices[5].normal);
    S16VecToVecGQR6(&right, &vertices[8].normal);
    S16VecToVecGQR6(&left, &vertices[7].normal);
    normal.x = right.y - left.y;
    normal.z = up.y - down.y;
    normal.y = web->normalY;
    NormalizeVec3(&normal);
    VecToS16VecGQR6(&vertices[0].normal, &normal);

    ringStart = 0;
    ringEnd = 8;
    for (ring = 0; ring < 3; ring++, ringStart += 8, ringEnd += 8) {
        s32 index = ringStart;
        s32 innerIndex = (ring - 1) * 8;
        s32 outerIndex = (ring + 1) * 8;

        for (side = 0; side < 8; index++, innerIndex++, outerIndex++, side++) {
            s32 beforeIndex = side != 0 ? side : ringEnd;
            s32 afterIndex = side != 7 ? side + 2 : index + 2;
            s32 innerOf = ring == 0 ? 0 : innerIndex + 1;

            S16VecToVecGQR6(&before, &vertices[beforeIndex].normal);
            S16VecToVecGQR6(&after, &vertices[afterIndex].normal);
            S16VecToVecGQR6(&outer, &vertices[outerIndex + 1].normal);
            S16VecToVecGQR6(&inner, &vertices[innerOf].normal);
            normal.x = before.y - after.y;
            normal.z = inner.y - outer.y;
            normal.y = web->normalY;
            NormalizeVec3(&normal);
            VecToS16VecGQR6(&vertices[index + 1].normal, &normal);
        }
    }
    DCFlushRange(vertices, shape->firstPrimitive.vertexCount * sizeof(ShapeVertex));
}

/* Computes 4.0f / sqrtf(2.0f) (a fixed constant, independent of both of
 * this file's own arguments) using the real Gekko paired-single
 * `ps_rsqrte` + 3-round Newton-Raphson refinement idiom - the exact same
 * hardware sequence include/math.h's own `sqrtf()` uses, but inlined
 * directly here (retail's own disasm shows straight-line code with no
 * `x > 0.0f` guard branch at all, i.e. the guard was compile-time-folded
 * away because `x` is a literal constant at this specific call site -
 * `sqrtf()` itself can't reproduce that fold when handed a non-literal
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

 /* 0x10 bytes */

/**
 * @note Address: 0x800854B0
 * @note Size: 0x4D0
 * @note Match: 79.54% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Real
 * signature confirmed via both real argument registers (r3=texId, f1=
 * scale) and result register (r3) - matches
 * game/InitActorCollisionShapeAndLevelExitCallback.c's own
 * placeholder `extern s32 CreateActorRingShapeRecord(s32 texId, f32 scale);`, now
 * backed by this real definition.
 *
 * Allocates a fresh 0x45C-byte "shape" record (Z_Malloc, memset to
 * 0xFF first), then:
 *  - fills a fixed AABB-ish box (extentMin/extentMax, independent of
 *    both arguments - always +-(4/sqrt(2)) on X/Z, +-2/sqrt(2) on Y),
 *    duplicated into a second copy 0x20 bytes later in the record,
 *  - stores `scale` at +0x1c (ShapeRecord.radius) and `texId` at +0x2e
 *    (its first primitive's textureId, which game/GetSceneTextureId.c
 *    reads back),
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
 *    to `g_scene->shapeTable` via game/AppendTableEntry8.c,
 *    returning ITS return value (the new shape's own index)
 *    as this function's own result - this is the value
 *    game/InitActorCollisionShapeAndLevelExitCallback.c caches into
 *    g_ringShapeIndex/g_ringTargetShapeIndex and writes back into `actor->shapeIndex`.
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
    void *raw = Z_Malloc(0x45C);
    u8 *entry = (u8 *) raw;
    Vec *extentMin = (Vec *) (entry + 0x0);
    Vec *extentMax = (Vec *) (entry + 0x10);
    Vec *extentMinCopy = (Vec *) (entry + 0x20);
    Vec *extentMaxCopy = (Vec *) (entry + 0x30);
    Vec *zeroVec = (Vec *) (entry + 0x50);
    ShapeVertex *vtx;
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

    vtx = (ShapeVertex *) (entry + 0x68);

    for (ring = 0; ring < 4; ring++) {
        f32 ringFactor = lbl_8029E588 * (f32) (ring + 1);
        f32 radius = ringFactor * scale;

        for (i = 0; i < 8; i++) {
            f32 s, c;

            SinCosPoly(&s, &c, (f32) i * lbl_8029E58C);

            vtx->pos.x = c * radius;
            vtx->pos.y = lbl_8029E580;
            vtx->pos.z = s * radius;
            vtx->normal.x = 0;
            vtx->normal.y = 0x4000;
            vtx->normal.z = 0;
            vtx->pad12 = 0;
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
    return AppendTableEntry8(g_scene->shapeTable, raw);
}

/**
 * @note Address: 0x80085980
 * @note Size: 0x154
 * @note Match: 100.00% (fuzzy)
 *
 * Finds the point of the actor's shape (the shape table entry its param2
 * picks) nearest to `pos`, comparing on the ground plane after scaling
 * the points by the actor's extraData scale. Gives up with -1 when `pos`
 * is farther than that scale from the actor. Returns the point's index,
 * or -1 when none is close enough. The last 8 vertices are not searched.
 */
s32 FindNearestShapePoint(Actor *actor, Vec *pos) {
    ShapeRecord *shape = g_scene->shapeTable->entries[actor->param2].shape;
    s32 best = -1;
    ShapeVertex *points = shape->firstPrimitive.vertices;
    ShapeVertex *vertex;
    SpiderwebExtraData *extra = actor->extraData;
    f32 bestDist = lbl_8029E5A0;
    Vec delta;
    Vec point;
    f32 dist;
    s32 i;

    SubVec(&delta, pos, &actor->pos);
    delta.y = lbl_8029E580;
    if (extra->radius < ComputeDistance3D(&delta.x)) {
        return -1;
    }
    vertex = points;
    for (i = 0; i < shape->firstPrimitive.vertexCount - 8; vertex++, i++) {
        point.x = vertex->pos.x;
        point.y = lbl_8029E580;
        point.z = vertex->pos.z;
        ScaleVec(&point, &point, extra->radius);
        dist = SquareDistVec(&point, &delta);
        if (bestDist > dist) {
            bestDist = dist;
            best = i;
        }
    }
    return best;
}

/**
 * @note Address: 0x80085AD4
 * @note Size: 0x2B0
 * @note Match: 99.61% (fuzzy)
 *
 * The spiderweb's hit handler: a frog that lands within the web's reach
 * sinks into the nearest ring point, which starts the web pressing. The web
 * becomes the one the frog is on (a previous web is put to rest) and is
 * drawn with the ring shape. Returns 0 for a frog that can't be caught, 2
 * for a miss or when input is locked.
 */
s32 HitSpiderwebTrampoline(Actor *target, Actor *mover, Vec *moverPos) {
    RenderSlotExtraData *moverExtra = mover->extraData;
    Vec delta;
    s32 spoke;
    s32 course;
    SpiderwebExtraData *web;

    if (moverExtra->flags & 0x80) {
        return 0;
    }
    if (g_levelData->flags & 0x820) {
        return 2;
    }
    spoke = FindNearestShapePoint(target, moverPos);
    if (spoke >= 0) {
        web = target->extraData;
        web->idleTimer = lbl_8029E580;
        FireActorMovementEvent(mover, 8);
        web->holder = mover;
        moverExtra->markerTime = 0;
        web->timer = lbl_8029E580;
        web->spoke = spoke;
        web->mass = moverExtra->scale;
        web->depth = lbl_8029E5A4;
        web->state = SPIDERWEB_PRESSING;
        SubVec(&delta, &moverExtra->unkEC, &web->holder->pos);
        web->holderDistance = lbl_8029E5A8 * ComputeDistance3D(&delta.x);
        if (target->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, target->eventIndex, target, 1);
        }
        course = g_levelData->courseIndex;
        if (course == 0x14 || (u32) (course - 0x15) <= 1 || course == 0x17) {
            PlaySfxAtPositionB(0xE4, &mover->pos, lbl_8029E5AC);
        } else {
            PlaySfxAtPositionB(0x16D, &mover->pos, lbl_8029E5AC);
        }
        if (g_currentSpiderweb != NULL) {
            SpiderwebExtraData *previous = g_currentSpiderweb->extraData;

            if (previous != web) {
                previous->state = SPIDERWEB_DONE;
            }
            g_currentSpiderweb->param2 = g_ringShapeIndex;
        }
        g_currentSpiderweb = target;
        target->param2 = g_ringTargetShapeIndex;
        target->flags &= ~4;
        return 1;
    }
    return 2;
}

/**
 * @note Address: 0x80085D84
 * @note Size: 0x29C
 * @note Match: 99.22% (fuzzy)
 *
 * Per-frame update of a spiderweb: while pressing, the frog sinks along a
 * cosine until the press time is up, then the web rebounds
 * (StepSpiderwebRebound); a finished web is put back to rest. Once per level
 * it also lets the picked actors play their first animation through, and
 * moves them onto their candidate positions when it ends.
 */
void TickSpiderwebTrampoline(Scene *scene, Actor *actor) {
    SpiderwebExtraData *web = actor->extraData;
    s32 i;

    switch (web->state) {
    case SPIDERWEB_IDLE:
        break;
    case SPIDERWEB_PRESSING: {
        Actor *holder = web->holder;

        web->timer = web->timer + scene->frameDt;
        if (web->timer >= lbl_8029E5B0) {
            web->timer = lbl_8029E580;
            web->amplitude = web->depth;
            web->state = SPIDERWEB_REBOUND;
            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 2);
            }
        } else {
            SetSpiderwebSpokeDepth(web, g_scene->shapeTable->entries[actor->param2].shape, web->spoke,
                                   web->depth * CosPoly(web->timer / lbl_8029E5B0));
            holder->pos.y = actor->scale.y * GetShapeVertexHeight(actor, web->spoke) + actor->pos.y;
        }
        break;
    }
    case SPIDERWEB_REBOUND:
        StepSpiderwebRebound(scene, actor, web);
        break;
    case SPIDERWEB_DONE:
        actor->flags |= 4;
        web->state = SPIDERWEB_IDLE;
        actor->param2 = g_ringShapeIndex;
        if (g_currentSpiderweb == actor) {
            g_currentSpiderweb = NULL;
        }
        break;
    }
    if (g_pickedActorsSettled == 0) {
        for (i = 0; i < g_pickedCount; i++) {
            Actor *picked = g_pickedActors[i];
            RenderSlotExtraData *pickedExtra = picked->extraData;

            AdvanceAnimTimerAndEvaluate(picked, scene->frameDt);
            if (fabsf(pickedExtra->rootDelta.y) > lbl_8029E5B4) {
                Vec moved;

                ScaleAddVec(&moved, &picked->rot[2], pickedExtra->rootDelta.y, &picked->pos);
                picked->pos = moved;
            }
            if (!(pickedExtra->flags & RENDER_SLOT_ANIM_HOLD)) {
                pickedExtra->flags |= RENDER_SLOT_ANIM_HOLD;
            }
            if (pickedExtra->flags & RENDER_SLOT_ANIM_DONE) {
                s32 candidate = g_pickedIndex[i];

                picked->pos.x = g_candidateActors[candidate]->pos.x;
                picked->pos.z = g_candidateActors[candidate]->pos.z;
                pickedExtra->flags &= ~RENDER_SLOT_ANIM_HOLD;
                SwitchAnimChannel(picked, 0);
            }
        }
        g_pickedActorsSettled = 1;
    }
}

/**
 * @note Address: 0x80086020
 * @note Size: 0x358
 * @note Match: 99.42% (fuzzy)
 *
 * The spring-back after a press: the pressed spoke rings at a period set by
 * the holder's weight, its swing dying away over six seconds, the holder
 * riding it. When the swing first goes upward the holder is launched (the
 * speed from the web's reach and the shot power, the angle from the
 * holder's own, kept between two limits). When the time is up the web is
 * done and the launch counts toward the 50-launch Bottle Cap. Returns 1
 * when the web is done.
 */
static s32 StepSpiderwebRebound(Scene *scene, Actor *actor, SpiderwebExtraData *web) {
    f32 remaining;
    f32 amplitude;
    Actor *holder;
    s32 course;
    u16 count;

    web->timer = web->timer + scene->frameDt;
    holder = web->holder;
    remaining = lbl_8029E5B8 - web->timer;
    if (remaining <= lbl_8029E580) {
        web->timer = lbl_8029E580;
        web->amplitude = lbl_8029E580;
        web->state = SPIDERWEB_DONE;
        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 4);
        }
        count = g_currentSaveSlot->webBounceCount;
        if (count < 50) {
            count++;
            g_currentSaveSlot->webBounceCount = count;
            if (count >= 50) {
                UnlockBottleCap(0x13);
            }
        }
        return 1;
    }
    remaining = remaining / lbl_8029E5B8;
    amplitude = web->amplitude * CosPoly(web->timer * FastSqrt(lbl_8029E5AC / web->mass)) * remaining;
    SetSpiderwebSpokeDepth(web, g_scene->shapeTable->entries[actor->param2].shape, web->spoke, amplitude);
    if (holder != NULL) {
        holder->pos.y = actor->scale.y * GetShapeVertexHeight(actor, web->spoke) + actor->pos.y;
    } else if (!(actor->flags & 4)) {
        web->idleTimer = web->idleTimer + scene->frameDt;
        if (web->idleTimer >= lbl_8029E584) {
            actor->flags |= 4;
        }
    }
    if (amplitude > lbl_8029E580 && holder != NULL) {
        RenderSlotExtraData *holderExtra = holder->extraData;
        MotionSweep *part = holderExtra->sweep;
        f32 angle;
        f32 speed;

        part->sideAccel = lbl_8029E580;
        part->anchor = holderExtra->unkF8;
        NormalizeVec3(&part->anchor);
        angle = part->angle;
        if (angle >= lbl_8029E5BC) {
            angle = lbl_8029E5C0;
            speed = CalcProjectileSpeed(lbl_8029E578 * web->radius, angle, web->mass);
        } else {
            f32 projected;

            if (angle < lbl_8029E5C4) {
                angle = lbl_8029E5C4;
            }
            speed = web->launchPower * g_levelData->shot.power;
            projected = CalcProjectileSpeed(lbl_8029E578 * web->radius, angle, web->mass);
            if (speed < projected) {
                speed = projected;
            }
        }
        course = g_levelData->courseIndex;
        if (course == 0x14 || (u32) (course - 0x15) <= 1 || course == 0x17) {
            PlaySfxAtPositionB(0xE5, &actor->pos, lbl_8029E5AC);
        } else {
            PlaySfxAtPositionB(0x16E, &actor->pos, lbl_8029E5AC);
        }
        ResetWalkerForLaunch(holder, 0, speed, angle);
        web->holder = NULL;
        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            StartActorEvent(g_scene->eventRecords, actor->eventIndex, actor, 3);
        }
    }
    return 0;
}

/**
 * @note Address: 0x80086378
 * @note Size: 0xC
 * @note Match: 100.00% (fuzzy)
 *
 * Reads a u16 from the actor's own extra-data buffer at +0x2E. Confirmed
 * caller is OpForwardValueToDestField0x10_15
 * (game/ActorEventHandlerCluster_8002E934.c), reached only through
 * g_actorEventOpcodeTable.
 */
s32 GetActorExtraDataShortField0x2E(Actor *actor) {
    void *extraData = actor->extraData;
    return *(u16 *) ((u8 *) extraData + 0x2E);
}

/**
 * @note Address: 0x80086384
 * @note Size: 0xD8
 * @note Match: 100% (fuzzy)
 *
 * Draws `count` distinct random candidates from g_candidateActors (one
 * whose short flag at extraData+0x2E is not yet 1), records the drawn index
 * and marks the candidate, moves the next picked actor onto the candidate's
 * position with its 0x40 flag cleared, snaps it to the ground and restarts
 * its animation 0. Real struct names past the offsets used here are
 * unconfirmed - kept as raw offset casts.
 */
void PlaceActorsAtRandomCandidates(s32 count) {
    s32 i;

    g_pickedCount = 0;
    for (i = 0; i < count; i++) {
        Actor *candidate;
        s32 pick;
        u8 *candidateExtra;
        Actor *placed;
        s32 n;

        do {
            pick = MTRandomSmall() % g_candidateCount;
            candidate = g_candidateActors[pick];
            candidateExtra = (u8 *) candidate->extraData;
        } while (*(u16 *) (candidateExtra + 0x2E) == 1);
        n = g_pickedCount;
        g_pickedIndex[n] = pick;
        placed = g_pickedActors[n];
        g_pickedCount = n + 1;
        placed->pos = candidate->pos;
        placed->flags &= ~0x40;
        SnapActorToGroundHeight(placed);
        SwitchAnimChannel(placed, 0);
        *(u16 *) (candidateExtra + 0x2E) = 1;
    }
}

/**
 * @note Address: 0x8008645C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Pushes arg0 onto the end of g_candidateActors's pool and bumps its count
 * (g_candidateCount). Retail-contiguous with PlaceActorsAtRandomCandidates above and
 * LoadPickedActors below (both still unclaimed) - all 3 clearly share this
 * same pool (LoadPickedActors resets it to empty, PlaceActorsAtRandomCandidates randomly draws
 * from it, reading each entry's own extra-data +0x2E field the same way
 * game/GetActorExtraDataShortField0x2E.c does). No confirmed caller found
 * yet.
 */
void PushCandidateActor(Actor *actor) {
    g_candidateActors[g_candidateCount++] = actor;
}

/**
 * @note Address: 0x8008647C
 * @note Size: 0x1A8
 * @note Match: 86.82% (fuzzy)
 *
 * Empties the candidate pool of PushCandidateActor and loads g_pickedActors with the
 * actors of the `count` render slot handles that start at 1-based slot
 * `firstSlot`, then remembers `count` in g_pickedLoadCount.
 *
 * NonMatching: retail zeroes the pool without a trip-count guard and shares
 * its zero register with the count; this compile keeps the guard.
 */
void LoadPickedActors(s32 firstSlot, s32 count) {
    s32 i;

    for (i = 0; i < 30; i++) {
        g_candidateActors[i] = NULL;
    }
    g_candidateCount = 0;
    for (i = 0; i < count; i++) {
        s32 index = firstSlot + i - 1;

        g_pickedActors[i] = g_actorTable[index];
    }
    g_pickedLoadCount[0] = count;
}

/**
 * @note Address: 0x80086624
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Resets 6 s32 globals: g_ringShapeIndex/g_ringTargetShapeIndex to -1,
 * g_pickedActorsSettled/g_currentSpiderweb/g_pickedCount/g_pickedLoadCount to 0. Confirmed
 * caller is ResetLevelExitState (game/ResetLevelExitGlobals.c), called
 * unconditionally as the first step of ExitLevelState
 * (game/LevelStateExit.c). Real per-global meaning unconfirmed. True
 * 100%. Graduated out of the sweep pile.
 */
void ResetPickedActorGlobals(void) {
    g_ringShapeIndex = -1;
    g_ringTargetShapeIndex = -1;
    g_currentSpiderweb = NULL;
    g_pickedLoadCount[0] = 0;
    g_pickedCount = 0;
    g_pickedActorsSettled = 0;
}

/**
 * @note Address: 0x80086648
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Retail-contiguous sibling of ResetPickedActorGlobals above: resets just
 * g_pickedActorsSettled (one of the 6 globals above) to 0 and returns 1.
 */
s32 ResetPickedActorsSettled(void) {
    g_pickedActorsSettled = 0;
    return 1;
}

/**
 * @note Address: 0x80086658
 * @note Size: 0x158
 * @note Match: 100.00% (fuzzy)
 *
 * Real signature (see
 * include/game/InitActorCollisionShapeAndLevelExitCallback.h and the
 * arity-discrepancy note below): `actor` (r3), `b` (f1), `c` (f2). `actor` is
 * treated as a `Actor *` for its own
 * `flags`/`shapeIndex`/`extentMin`/`extentMax` fields (same convention as
 * game/ResolveActorSweepCollision.c's own `self`), and separately as a
 * generic actor for its `+0x74` extraData pointer / `+0x78` callback slot
 * (same convention as game/SetActorField0x17AndExtraDataShortField0x56.c).
 *
 * Arity discrepancy resolution: game/ActorEventHandlerCluster_8002F1E8.c's
 * OpInitActorCollisionShapeAndLevelExitCallback (0x8002F210) passes all 3 real args
 * explicitly. game/SetActorField0x17AndExtraDataShortField0x56.c (0x80053624)
 * calls it with 0 C-level args, but its own real disasm shows this is a
 * genuine dead-argument-setup pass-through, NOT a bug: that caller's own
 * single `actor` parameter is already sitting in r3 with no intervening float
 * op, so all 3 real args (actor via r3 reuse, b/c via whatever floats happen
 * to already be live in f1/f2) arrive "for free" with zero explicit setup
 * instructions - declaring real params at that call site would insert fmr/mr
 * instructions retail's own compiled bytes never have and regress that
 * caller's own verified match.
 *
 * Installs ResetPickedActorsSettled (game/ResetLevelExitGlobalsGroupA.c's own sibling,
 * which resets g_pickedActorsSettled and returns 1) as `actor`'s own `+0x78` callback,
 * then dispatches `InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_SPIDERWEB_TRAMPOLINE)`. Re-fetches the actor's `+0x74`
 * extraData pointer afterward and sets its own `+0x28`/`+0x44` floats to
 * `b`/`c`, `+0x2e` u16 to 0, `+0x56` u16 to 3.
 *
 * Lazily computes and caches 2 values (g_ringShapeIndex/g_ringTargetShapeIndex, reset to -1
 * by ResetPickedActorGlobals/ResetLevelExitGlobalsGroupA) from
 * `CreateActorRingShapeRecord(shape's first texture id, 1.0f)` - `shape` being
 * `g_scene->shapeTable->entries[actor's own original shapeIndex].shape`. The cached
 * g_ringShapeIndex is then written back into `actor->shapeIndex` itself,
 * repurposing that field (same dual-role ambiguity game/Actor.h's own
 * top comment already documents for this struct).
 *
 * Resets `actor`'s own collision extents to a fixed box
 * (extentMin=(-1,-0.1,-1), extentMax=(1,0,1)); if `b` isn't exactly 1.0f,
 * also sets `scale` to a uniform `b` and ORs flag bit 0x10000000. Always ORs
 * flag bit 0x20, then calls FlagParentGroup(actor) (real `void**` cast
 * confirmed - see that file's own comment). Finally writes extraData->0x38 =
 * extraData->0x28 * 0.25 + (pi * extraData->0x28) * 0.125 (re-reads the field
 * from memory rather than reusing `b`, matching retail's own `lfs` after the
 * call). No return value used at either real call site.
 *
 * CreateActorRingShapeRecord (0x800854B0, size 0x4D0) is now landed - see
 * game/CreateActorRingShapeRecord.c for its own full writeup (a 0x45C-byte
 * "shape" record holding a 4-ring/32-point circular fan + a fixed AABB-ish
 * box + this file's own `texId`/`scale` args, appended to
 * g_scene->shapeTable). Its (s32, f32) -> s32 calling convention,
 * confirmed independently here via its 2 real argument registers (r3/f1) and
 * its result register (r3), matches exactly.
 *
 * Every named pooled float constant (lbl_8029E594/580/5C8/5CC/588/5D0/5D4) is
 * a real `.sdata2` global (extern const, per the register-tiebreak skill's
 * anonymous-vs-named pooled constant note) rather than a bare literal. A
 * `cached` local reloads g_ringShapeIndex only on the recompute path (retail's
 * own skip-branch reuses the pre-comparison register instead of re-loading),
 * and a separate named `piStoredB` temp computes `pi * storedB` with `pi` as
 * the LEFT multiply operand - both the temp's existence and its exact operand
 * order are necessary for retail's register choice/operand-order in the
 * fmuls/fmadds chain.
 */
void InitActorCollisionShapeAndLevelExitCallback(void *actor, f32 b, f32 c) {
    Actor *node = (Actor *) actor;
    ShapeTable *table = g_scene->shapeTable;
    u16 shapeIdx = node->shapeIndex;
    void *extra;
    ShapeRecord *shape = table->entries[shapeIdx].shape;

    *(void **) ((u8 *) actor + 0x78) = (void *) ResetPickedActorsSettled;
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_SPIDERWEB_TRAMPOLINE);

    extra = *(void **) ((u8 *) actor + 0x74);
    *(f32 *) ((u8 *) extra + 0x28) = b;
    *(f32 *) ((u8 *) extra + 0x44) = c;
    *(u16 *) ((u8 *) extra + 0x2e) = 0;
    *(u16 *) ((u8 *) extra + 0x56) = 3;

    {
        s32 cached = g_ringShapeIndex;

        if (cached == -1) {
            g_ringShapeIndex = CreateActorRingShapeRecord(shape->firstPrimitive.textureId, lbl_8029E594);
            g_ringTargetShapeIndex = CreateActorRingShapeRecord(shape->firstPrimitive.textureId, lbl_8029E594);
            cached = g_ringShapeIndex;
        }

        node->shapeIndex = cached;
    }

    node->extentMax.x = lbl_8029E594;
    node->extentMax.y = lbl_8029E580;
    node->extentMax.z = lbl_8029E594;
    node->extentMin.x = lbl_8029E5C8;
    node->extentMin.y = lbl_8029E5CC;
    node->extentMin.z = lbl_8029E5C8;

    if (lbl_8029E594 != b) {
        node->scale.x = b;
        node->scale.y = b;
        node->scale.z = b;
        node->flags |= 0x10000000;
    }

    node->flags |= 0x20;
    FlagParentGroup(actor);

    {
        f32 storedB = *(f32 *) ((u8 *) extra + 0x28);
        f32 piStoredB = lbl_8029E5D0 * storedB;
        *(f32 *) ((u8 *) extra + 0x38) = storedB * lbl_8029E588 + piStoredB * lbl_8029E5D4;
    }
}
