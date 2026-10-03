#include <dolphin/types.h>
#include "game/BlendShapePrimitiveVertices.h"
#include "game/ShapeRecord.h"
#include "game/SharedConstants.h"

#include "game/SkinBoundsSeed.h"
#include "game/Scene.h"
#include "game/PoolNodeList.h"
#include "game/AllocActor.h"
#include "game/Actor.h"
#include "game/ActorType8ExtraData.h"
#include "game/SetActorExtraDataShortField0x28.h"
#include "game/AppendActorHistoryEntry.h"
#include "game/ReleaseActorPoolNode.h"
#include "doom/z_zone.h"

extern const f32 lbl_8029D010;
extern const f32 lbl_8029D014;


/* A primitive vertex without its optional color: position, then a normal
 * quantized to 1/16384 (GQR6). */
typedef struct BlendVertex {
    Vec pos;
    S16Vec normal;
} BlendVertex;

/**
 * @note Address: 0x8002F2F0
 * @note Size: 0x1B4
 *
 * Returns the vertices of `from` blended toward `to` by `t`: `from`'s or
 * `to`'s own vertices at the ends of the range, otherwise `dst` filled
 * with the lerped positions and normals (colors copied from `from`), in
 * which case `from`'s bounds are refitted to the blended positions.
 *
 * Hand-written paired-single code: it keeps the bounds in paired-single
 * registers across the loop and folds them with ps_sel, which MWCC for
 * GameCube has no C spelling for. The C below is the portable equivalent.
 */
#ifdef __MWERKS__
asm void *BlendShapePrimitiveVertices(register void *dst, register ShapePrimitive *from,
                                      register ShapePrimitive *to, register f32 t) {
    // clang-format off
    nofralloc
    fmr        f8, f1
    lfs        f0, lbl_8029D010(r0)
    fcmpo      cr0, f8, f0
    cror       eq, lt, eq
    bne        notLow
    addi       r3, r4, 0x30
    blr
notLow:
    lfs        f0, lbl_8029D014(r0)
    fcmpo      cr0, f8, f0
    cror       eq, gt, eq
    bne        blend
    addi       r3, r5, 0x30
    blr
blend:
    la         r6, lbl_8029C004(r0)
    lhz        r0, 0xc(r4)
    psq_l      f2, 0x0(r6), 0, 0
    psq_l      f0, 0x8(r6), 0, 0
    rlwinm.    r0, r0, 0, 30, 30
    ps_mr      f3, f2
    ps_mr      f1, f0
    bne        withColor
    mr         r6, r3
    addi       r7, r4, 0x30
    addi       r8, r5, 0x30
    li         r5, 0
    b          plainTest
plainLoop:
    psq_l      f4, 0x0(r7), 0, 0
    psq_l      f6, 0x0(r8), 0, 0
    psq_l      f5, 0x8(r7), 1, 0
    psq_l      f7, 0x8(r8), 1, 0
    ps_sub     f6, f6, f4
    ps_sub     f7, f7, f5
    ps_madds0  f6, f6, f8, f4
    ps_madds0  f7, f7, f8, f5
    ps_sub     f4, f0, f6
    psq_st     f6, 0x0(r6), 0, 0
    ps_sub     f5, f1, f7
    psq_st     f7, 0x8(r6), 1, 0
    ps_sel     f0, f4, f6, f0
    ps_sub     f4, f2, f6
    ps_sel     f1, f5, f7, f1
    ps_sub     f5, f3, f7
    ps_sel     f2, f4, f2, f6
    ps_sel     f3, f5, f3, f7
    psq_l      f4, 0xc(r7), 0, 6
    psq_l      f5, 0x10(r7), 1, 6
    psq_l      f6, 0xc(r8), 0, 6
    psq_l      f7, 0x10(r8), 1, 6
    ps_sub     f6, f6, f4
    ps_sub     f7, f7, f5
    ps_madds0  f6, f6, f8, f4
    ps_madds0  f7, f7, f8, f5
    psq_st     f6, 0xc(r6), 0, 6
    psq_st     f7, 0x10(r6), 1, 6
    addi       r6, r6, 0x14
    addi       r7, r7, 0x14
    addi       r8, r8, 0x14
    addi       r5, r5, 1
plainTest:
    lhz        r0, 0x1c(r4)
    cmpw       r5, r0
    blt        plainLoop
    b          storeBounds
withColor:
    mr         r6, r3
    addi       r7, r4, 0x30
    addi       r8, r5, 0x30
    li         r5, 0
    b          colorTest
colorLoop:
    psq_l      f4, 0x0(r7), 0, 0
    psq_l      f6, 0x0(r8), 0, 0
    psq_l      f5, 0x8(r7), 1, 0
    psq_l      f7, 0x8(r8), 1, 0
    ps_sub     f6, f6, f4
    ps_sub     f7, f7, f5
    ps_madds0  f6, f6, f8, f4
    ps_madds0  f7, f7, f8, f5
    ps_sub     f4, f0, f6
    psq_st     f6, 0x0(r6), 0, 0
    ps_sub     f5, f1, f7
    psq_st     f7, 0x8(r6), 1, 0
    ps_sel     f0, f4, f6, f0
    ps_sub     f4, f2, f6
    ps_sel     f1, f5, f7, f1
    ps_sub     f5, f3, f7
    ps_sel     f2, f4, f2, f6
    ps_sel     f3, f5, f3, f7
    psq_l      f4, 0xc(r7), 0, 6
    psq_l      f5, 0x10(r7), 1, 6
    psq_l      f6, 0xc(r8), 0, 6
    psq_l      f7, 0x10(r8), 1, 6
    ps_sub     f6, f6, f4
    ps_sub     f7, f7, f5
    ps_madds0  f6, f6, f8, f4
    ps_madds0  f7, f7, f8, f5
    psq_st     f6, 0xc(r6), 0, 6
    psq_st     f7, 0x10(r6), 1, 6
    addi       r8, r8, 0x18
    addi       r5, r5, 1
    lwz        r0, 0x14(r7)
    addi       r7, r7, 0x18
    stw        r0, 0x14(r6)
    addi       r6, r6, 0x18
colorTest:
    lhz        r0, 0x1c(r4)
    cmpw       r5, r0
    blt        colorLoop
storeBounds:
    psq_st     f0, 0x0(r4), 0, 0
    psq_st     f1, 0x8(r4), 1, 0
    psq_st     f2, 0x10(r4), 0, 0
    psq_st     f3, 0x18(r4), 1, 0
    blr
    // clang-format on
}
#else
void *BlendShapePrimitiveVertices(void *dst, ShapePrimitive *from, ShapePrimitive *to, f32 t) {
    u8 *out;
    u8 *srcA;
    u8 *srcB;
    s32 stride;
    f32 minX, minY, minZ;
    f32 maxX, maxY, maxZ;
    s32 i;

    if (t <= 0.0f) {
        return from->vertices;
    }
    if (t >= 1.0f) {
        return to->vertices;
    }

    out = dst;
    srcA = (u8 *) from->vertices;
    srcB = (u8 *) to->vertices;
    stride = (from->flags & SHAPE_PRIMITIVE_HAS_COLOR) ? 0x18 : 0x14;
    minX = lbl_8029C004[2];
    minY = lbl_8029C004[3];
    minZ = lbl_8029C004[2];
    maxX = lbl_8029C004[0];
    maxY = lbl_8029C004[1];
    maxZ = lbl_8029C004[0];

    for (i = 0; i < from->vertexCount; i++) {
        BlendVertex *va = (BlendVertex *) srcA;
        BlendVertex *vb = (BlendVertex *) srcB;
        BlendVertex *vo = (BlendVertex *) out;
        Vec pos;

        pos.x = va->pos.x + t * (vb->pos.x - va->pos.x);
        pos.y = va->pos.y + t * (vb->pos.y - va->pos.y);
        pos.z = va->pos.z + t * (vb->pos.z - va->pos.z);
        vo->pos = pos;
        vo->normal.x = (s16) (va->normal.x + t * (vb->normal.x - va->normal.x));
        vo->normal.y = (s16) (va->normal.y + t * (vb->normal.y - va->normal.y));
        vo->normal.z = (s16) (va->normal.z + t * (vb->normal.z - va->normal.z));
        if (stride == 0x18) {
            *(u32 *) (out + 0x14) = *(u32 *) (srcA + 0x14);
        }

        if (pos.x <= minX) {
            minX = pos.x;
        }
        if (pos.y <= minY) {
            minY = pos.y;
        }
        if (pos.z <= minZ) {
            minZ = pos.z;
        }
        if (pos.x >= maxX) {
            maxX = pos.x;
        }
        if (pos.y >= maxY) {
            maxY = pos.y;
        }
        if (pos.z >= maxZ) {
            maxZ = pos.z;
        }

        out += stride;
        srcA += stride;
        srcB += stride;
    }

    from->min.x = minX;
    from->min.y = minY;
    from->min.z = minZ;
    from->max.x = maxX;
    from->max.y = maxY;
    from->max.z = maxZ;
    return dst;
}
#endif

/**
 * @note Address: 0x8002F4A4
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Sole caller is OpReleasePoolNodeFromScene, one of the per-actor-type
 * dispatch table's forwarding wrappers.
 */
void ReleasePoolNodeFromScene(s32 arg0) {
    ReleasePoolNode(g_scene->actorPool, (void *) arg0);
}

/**
 * @note Address: 0x8002F4D0
 * @note Size: 0x68
 * @note Match: 97.69% (fuzzy)
 *
 * Same AllocActor(8, initData, -1) shape as the already-landed
 * game/AllocActorWithBytes.c, but hardcoding a fixed
 * `ActorType8Kind12Data` (kind=0x12) into the new actor's own extraData
 * instead of taking the fields as parameters. No `actor != NULL` guard
 * in the real disasm (matches AllocActorWithBytes.c's own re-fetch
 * idiom otherwise: `actor->extraData` is read twice, not cached across
 * all 8 stores). No caller found yet; function name and the meaning of
 * kind 0x12 are unconfirmed.
 *
 * NonMatching: real logic/control-flow/offsets confirmed via disasm
 * cross-check (branch-free, matches instruction-for-instruction in
 * shape). 14/26 real word diffs, a register-allocation tie: retail
 * keeps `actor` (r3) live across both +0x74 re-fetches and reuses the
 * SAME register (r5) for both fetches; this compile picks a fresh
 * register for the first fetch and clobbers `actor`'s own register for
 * the second. Tried hoisting the 2 float constants into named locals
 * (closed a separate, real early-vs-late-load ordering gap) but the
 * fetch-register tie itself persisted. Not chased further.
 */
void AllocActorType8Kind12(s32 initData) {
    Actor *actor = AllocActor(8, initData, -1);
    ActorType8Kind12Data *extra;
    f32 a, b;

    extra = (ActorType8Kind12Data *) actor->extraData;
    extra->kind = 0x12;
    a = lbl_8029D010;
    b = lbl_8029D014;
    extra = (ActorType8Kind12Data *) actor->extraData;
    extra->unk5 = 0;
    extra->unk8 = a;
    extra->unkC = b;
    extra->unk6 = 0x2000;
    extra->unk2A = 0;
    ((u8 *) extra)[0x29] = 0;
    ((u8 *) extra)[0x28] = 0;
}

/**
 * @note Address: 0x8002F538
 * @note Size: 0xC
 * @note Match: 100.00% (fuzzy)
 *
 * Stores a s16 into the actor's own extra-data buffer at +0x28. Reached
 * only through g_actorEventOpcodeTable via game/ForwardTwoValues2.c,
 * which forwards 2 raw argSlots values as (actor, value).
 */
void *SetActorExtraDataShortField0x28(Actor *actor, s32 value) {
    void *extraData = actor->extraData;
    *(s16 *) ((u8 *) extraData + 0x28) = value;
    return extraData;
}

/**
 * @note Address: 0x8002F544
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Real
 * argument order `(void *actor, a, b, f32 c)` confirmed via m2c/
 * ground-truth disasm - disagreed with BOTH pre-existing guesses at
 * this address (the former include/game/fn_8002F544.h and game/
 * TickAimCurve.c's own local extern, which disagreed with each other on
 * the 3rd/4th argument order too). All 4 real call sites (game/
 * TickAimCurve.c, game/TickActorCode06.c, game/ActorEventHandlerCluster_
 * 8002C040.c, and this file's own header) re-audited against this real
 * order and fixed. Declared with wider caller-side types (`u16 a, s32 b`
 * rather than this function's own narrower `s16`/`s8` storage - see
 * include/game/AppendActorHistoryEntry.h's own comment for why).
 *
 * Writes into 3 parallel arrays inside `actor`'s own +0x74 extra-data
 * substruct's own +0x10 sub-block: a s16 array at +0x30 indexed by the
 * SUBSTRUCT's own +0x25 byte counter (not the same counter used below),
 * a f32 array at +0x5C and an s8 array at +0x1A both indexed by the
 * sub-block's own +0x15 byte counter (shared, incremented once at the
 * end) - a 3-parallel-array circular log/history buffer whose real
 * field names, counter roles, and array capacities are unconfirmed.
 *
 * Each array is indexed from a base that already has its offset added,
 * `((s16 *) (block + 0x30))[index]`; that gives retail's `add` then
 * displacement store where `*(T *) (block + index * size + off)` gives an
 * offset-then-indexed store.
 *
 * Declared here with wider `u16`/`s32` parameter types (not the `s16`/
 * `s8` these values are semantically truncated to) - see include/game/
 * AppendActorHistoryEntry.h's own comment for why: every confirmed
 * caller's real disasm has no sign-extension instruction, and the
 * `sth`/`stb` stores below truncate regardless of the incoming
 * register's declared width.
 */
void AppendActorHistoryEntry(void *actor, u16 a, s32 b, f32 c) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    u8 *block = extraData + 0x10;

    ((s16 *) (block + 0x30))[extraData[0x25]] = a;

    ((f32 *) (block + 0x5C))[block[0x15]] = c;
    ((s8 *) (block + 0x1A))[block[0x15]] = b;

    block[0x15] = block[0x15] + 1;
}

/**
 * @note Address: 0x8002F588
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Initializes a record pointed to by arg0's own +0x74 field: clears
 * its +5 byte, sets +8/+0xC f32 fields from 2 shared constants (and
 * +0x14 to the same value as +8), sets +6 s16 to 0x2000, and clears
 * +0x28 s16/+0x25/+0x24 bytes. The lbl_8029D014 load needs its own
 * named local (`value2`) declared before `record`/`value`, with the
 * load itself positioned right after the +5 byte clear, to match
 * retail's real instruction order.
 */
void fn_8002F588(void *arg0) {
    f32 value2;
    void *record = ((Actor *) arg0)->extraData;
    f32 value = lbl_8029D010;

    *((s8 *)record + 5) = 0;
    value2 = lbl_8029D014;
    *(f32 *)((u8 *)record + 8) = value;
    *(f32 *)((u8 *)record + 0xC) = value2;
    *(s16 *)((u8 *)record + 6) = 0x2000;
    *(s16 *)((u8 *)record + 0x28) = 0;
    *((s8 *)record + 0x25) = 0;
    *((s8 *)record + 0x24) = 0;
    *(f32 *)((u8 *)record + 0x14) = value;
}

/**
 * @note Address: 0x8002F5C0
 * @note Size: 0x68
 * @note Match: 100.00% (fuzzy)
 *
 * Per-actor pool-node teardown: `*nodeRef` is the actor object itself
 * (`+0x74` is the extra-data buffer pointer, `+0x10`'s bit
 * 0x80000000 is the "borrowed, don't free" flag). If the actor's own
 * type byte (`+0x16`, real `s8`) is exactly 0xC, only clears flag bit
 * 0x04000000; otherwise also clears `+0x74` to 0 (without freeing
 * whatever it pointed to) and clears both 0x04000000 and 0x80000000.
 * Always finishes by calling ReleasePoolNode via g_scene's
 * own pool, passing its `+0x48` allocator context.
 */
void ReleaseActorPoolNode(void **nodeRef) {
    Actor *actor = *(Actor **) nodeRef;

    if ((s8) actor->type == 0xC) {
        actor->flags &= 0xFBFFFFFF;
    } else {
        actor->extraData = NULL;
        actor->flags &= 0x7BFFFFFF;
    }

    ReleasePoolNode(g_scene->actorPool, nodeRef);
}

/**
 * @note Address: 0x8002F628
 * @note Size: 0x2B0
 * @note Match: 76.20% (fuzzy)
 *
 * Allocates a new 8-byte actor via AllocActor(8, ctx, -1) (the same
 * "linked helper actor" shape as game/AllocActorType8Kind12.c/
 * game/AllocActorWithBytes.c). If `ctx`'s own +0x16 byte reads 0xC,
 * links the new actor into ctx's OWN existing extra-data sub-struct
 * (ctx+0x74) at +0x18 (a child-actor back-pointer), copies ctx's own
 * +0x14 index into it twice (+0/+2), plus a couple of fixed defaults
 * (+4/+0xc/+0x10), and sets bit 0x04000000 in ctx's own +0x10 flags
 * word. Otherwise, redirects ctx's OWN +0x74 extra-data pointer to
 * point 0x10 bytes into the NEW actor's own extra-data instead (ctx
 * "borrows" a slice of the new actor's own sub-struct as its own extra-
 * data from now on), and sets bits 0x84000000 in ctx's +0x10 flags word
 * instead.
 *
 * Either way, then stamps the new actor's own extra-data sub-struct
 * (newActor+0x74) with a fixed batch of fields (a "type 0x12" tag at
 * +4, zeroed +0xc8/+0xcc, a repeated float constant at +0xc4, ctx's own
 * +0x14 index copied to +0x10/+0x12, zeroed +0x1c/+0x20), then re-reads
 * the SAME sub-struct pointer fresh (this project's established
 * re-fetch idiom - never cache a re-read pointer field even when the
 * value can't have changed, see AllocActorType8Kind12.c's own doc comment) to
 * stamp a second batch of fields (+5/+8/+0xc/+6/+0x28/+0x25/+0x24/+0x14).
 *
 * Looks up ctx's shape (its +0x14 index into g_scene->shapeTable), sums
 * its primitives' vertex counts and ORs their flags (masked to just bit
 * 0x2) (retail auto-unrolls this as an 8-wide loop; reproduced
 * here as a plain `for`). If the sum is positive, allocates
 * `sum * (24 or 20)` bytes via Z_Malloc (24 if the OR'd mask has
 * bit 0x2 set, else 20) and stores the buffer pointer into whichever
 * sub-struct is NOW at ctx's own +0x74 (re-read fresh, so this targets
 * the redirected sub-struct in the "else" branch above) at +0xC, plus
 * the element size at +0x10 if the allocation succeeded. Returns the
 * newly allocated actor pointer.
 *
 * The new actor's own kind-0x12 extra-data sub-struct is now real
 * `ActorType8Kind12Data` field access (`include/game/ActorType8ExtraData.h`,
 * cross-referenced against sibling consumer game/AllocActorType8Kind12.c). `ctx`'s
 * own extra-data (`ctxExtra`/`dstExtra` in the body below) and the
 * meaning of ctx's own "type 0xC" byte remain unconfirmed - ctx's actual
 * actor type isn't known here, so its own extra-data struct can't be
 * named yet; kept as raw offset casts.
 *
 * Confirmed real single-argument signature via ground-truth disasm of
 * the function's own body: the incoming r4 (a second argument some
 * real callers - game/InitActorCode40.c, passing a literal 2 - set up) is
 * NEVER read here - r4 is overwritten (forwarded into AllocActor's own
 * 2nd arg slot as a copy of r3/ctx, not the incoming r4) before any
 * possible use. This is a genuine dead trailing argument some callers
 * happen to pass and others correctly omit, not a dropped-argument bug
 * - cross-checked against all 6 real call sites project-wide via
 * find_bl_callers against the retail DOL
 * (game/ActorEventHandlerCluster_8002C040.c,
 * game/InitActorCode1E.c (InitActorCode1E),
 * game/InitActorCode40.c, plus 3 more real single-argument call sites at
 * 0x80036fb8/0x80037b6c/0x800425dc/0x8004cf8c/0x8004cf98/0x800592d4/
 * 0x80059454/0x800595d4/0x8005ac4c/0x80060c20/0x80077770/0x8007777c/
 * 0x80077788/0x80077794 - every single one of the 17 total real `bl`
 * sites in the retail DOL sets up only r3).
 */
Actor *AllocChildActorWithShapeRecordBuffer(Actor *arg) {
    Actor *actor = AllocActor(8, (u32) arg, -1);
    u8 kind = *(u8 *) ((u8 *) arg + 0x16);
    ActorType8Kind12Data *newExtra = (ActorType8Kind12Data *) *(void **) ((u8 *) actor + 0x74);
    ShapeRecord *shape;
    ShapePrimitive *prim;
    u16 count;
    s32 sum;
    s32 orMask;

    if (kind == 0xC) {
        u16 idx = *(u16 *) ((u8 *) arg + 0x14);
        u8 *ctxExtra = *(void **) ((u8 *) arg + 0x74);
        *(void **) (ctxExtra + 0x18) = actor;
        *(u16 *) (ctxExtra + 2) = idx;
        *(u16 *) (ctxExtra + 0) = idx;
        *(f32 *) (ctxExtra + 4) = lbl_8029D010;
        *(s32 *) (ctxExtra + 0xc) = 0;
        *(s32 *) (ctxExtra + 0x10) = 0;
        *(u32 *) ((u8 *) arg + 0x10) |= 0x04000000;
    } else {
        *(void **) ((u8 *) arg + 0x74) = (u8 *) newExtra + 0x10;
        *(u32 *) ((u8 *) arg + 0x10) |= 0x84000000;
    }

    sum = 0;
    orMask = 0;
    newExtra->kind = 0x12;
    newExtra->callback = NULL;
    newExtra->callbackArg = NULL;
    {
        /* Loaded once here and reused for every later same-value store in
         * this straight-line common section (matches retail's own f1
         * register reuse across all 3 of these writes) - distinct from
         * the SEPARATE lbl_8029D010 read inside the `kind == 0xC` branch
         * above, which only executes conditionally. */
        f32 constA = lbl_8029D010;
        u16 idx2;

        newExtra->unkC4 = constA;
        idx2 = *(u16 *) ((u8 *) arg + 0x14);
        newExtra->unk12 = idx2;
        newExtra->unk10 = idx2;
        newExtra->unk1C = 0;
        newExtra->unk20 = 0;

        {
            ActorType8Kind12Data *newExtra2 = (ActorType8Kind12Data *) *(void **) ((u8 *) actor + 0x74);
            newExtra2->unk5 = 0;
            newExtra2->unk8 = constA;
            newExtra2->unkC = lbl_8029D014;
            newExtra2->unk6 = 0x2000;
            newExtra2->unk28 = 0;
            newExtra2->unk25 = 0;
            newExtra2->unk24 = 0;
            newExtra2->unk14 = constA;
        }
    }

    shape = g_scene->shapeTable->entries[*(u16 *) ((u8 *) arg + 0x14)].shape;
    count = shape->primitiveCount;
    prim = &shape->firstPrimitive;

    {
        s32 i;
        for (i = 0; i < (s32) count; i++) {
            orMask |= prim->flags & 2;
            sum += prim->vertexCount;
            prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
        }
    }

    if (sum > 0) {
        s32 elemSize = (orMask & 2) ? 0x18 : 0x14;
        void *buf = Z_Malloc(sum * elemSize);
        u8 *dstExtra = *(void **) ((u8 *) arg + 0x74);
        *(void **) (dstExtra + 0xc) = buf;
        if (buf != NULL) {
            *(s32 *) (dstExtra + 0x10) = elemSize;
        }
    }

    return actor;
}
