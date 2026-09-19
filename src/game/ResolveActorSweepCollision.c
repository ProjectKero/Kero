#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/TestSweepVsFacePlaneAndPolygonWithThreshold.h"
#include "game/ResolveSweepVsCapsuleNode.h"
#include "game/ResolveSweepVsQuadFootprint.h"
#include "game/QueryCollisionTreeRange.h"
#include "game/TransformPoints.h"
#include "game/TransformPoint.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/BuildNodeWorldAabbCorners.h"
#include "game/ActorManager.h"
#include "game/SweepQueryContext.h"
#include "game/AlignedMtx44.h"

extern f32 lbl_8029ED5C; /* large "no hit yet" sentinel - see game/FindNearestSteppableNodeY.c */
extern f32 lbl_8029ED80; /* step-up "overlap must exceed this" threshold - see game/ResolveSweepVsCapsuleNode.c */
extern f32 lbl_8029ED88; /* octree AABB-query padding, unconfirmed real value */

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* This cluster's real paired-single delta idiom (same family as
 * game/OpDispatchLevelDataField.c's own MaybeComputeVec4Delta): the x/y
 * pair uses a real W=0 paired psq_l/psq_st (both lanes are real, live
 * data), while the z lane uses W=1 (a single-element load/store, leaving
 * the lane after z untouched rather than reading/writing real memory
 * there). Deliberately NOT factored into one shared helper function here -
 * ground-truth disasm shows this file's 3 real occurrences each get a
 * DIFFERENT instruction schedule (load/op order, and interleaving with a
 * neighboring call's own argument setup at the 3rd site) even though the
 * operation itself is identical, so each is transcribed directly inline
 * at its own call site instead (see [[dont_macro_single_call_site]] - a
 * shared function forces one fixed instruction order at every call site,
 * which would only match one of the 3 real occurrences). */

/* BuildNodeWorldAabbCorners(out, node, scratch) - fills `out` with `node`'s
 * own 8 world-space AABB corners (see game/BuildNodeWorldAabbCorners.c's
 * own doc comment). Called here once up front with `self` - the output
 * isn't otherwise read by this driver, an apparent dead/vestigial call at
 * this particular site (see that file's own comment). */

/**
 * @note Address: 0x800B5268
 * @note Size: 0x40C
 * @note Match: 72.76% (fuzzy)
 *
 * The per-actor collision-resolution driver: queries game/QueryCollisionTreeRange.c's
 * octree ONCE for every node overlapping `self`'s own AABB (`self`'s position
 * @0x38/0x3c/0x40 expanded by its own per-axis extents @0x20/0x24/0x28
 * (min) and @0x2c/0x30/0x34 (max), padded outward by `lbl_8029ED88`,
 * mask 4), then walks the returned node list against a single shared
 * "sweep" record (local, referenced below by offset from its own base)
 * REPEATEDLY - confirmed via ground-truth disasm to be a real do/while
 * retry loop around the whole list walk, not a single pass: whenever any
 * node updates the record's `+0x08` "winner" field during a pass, the
 * driver re-walks the SAME cached node list again (re-reading `*other`'s
 * now-possibly-moved position to reseed `+0x34.../+0x10...`), and only
 * returns once a full pass touches zero nodes. The one-time-only setup
 * (octree query, dead `BuildNodeWorldAabbCorners` scratch call, `self`'s
 * own position cache) sits outside this retry loop; only the "other"
 * position/delta reseed and the `+0x08`/`+0x0c` reset are per-retry:
 *   - `+0x00` = `self` (set once)
 *   - `+0x08` = winner candidate node (NULL until a hit improves) - also
 *     the exact field game/ResolveSweepVsCapsuleNode.c writes as its own `sweep->8`
 *     "hit node" output when passed this same record as its `sweep` arg;
 *     ALSO doubles as this driver's own retry condition (reset to NULL
 *     each pass, retry while non-NULL after a pass)
 *   - `+0x0c` = running best time-of-impact fraction (seeded from
 *     `lbl_8029ED5C`, the sentinel game/FindNearestSteppableNodeY.c also uses) - same
 *     dual role, doubling as ResolveSweepVsCapsuleNode.c's own `sweep->0xc`
 *   - `+0x10/0x14/0x18` = cached `other - self` delta, matching
 *     ResolveSweepVsCapsuleNode.c's `sweep->0x10/0x14/0x18` direction field -
 *     re-derived from `*other`'s CURRENT position at the top of every retry
 *   - `+0x28/0x2c/0x30` = `self`'s cached position, set ONCE (self never
 *     moves mid-resolve) / `+0x34/0x38/0x3c` = `other`'s cached position,
 *     RE-READ every retry pass (it can move between passes via the commit
 *     below) - matching ResolveSweepVsCapsuleNode.c's `sweep->0x28.../
 *     0x34...` prevPos/curPos fields
 *   - `+0xb8/0xc4` = posA/posB, the exact fields game/TestSweepVsFacePlaneAndPolygonWithThreshold.c and
 *     game/fn_800B3C44.c read/write
 *   - `+0x154/0x158/0x15c` = final contact-point output, copied to
 *     `*other` on commit (feeding the NEXT retry's `+0x34...` reseed)
 *
 * Nodes with EITHER flag bit 0x8 or 0x400000 set are skipped outright
 * (CORRECTED - ground-truth disasm's `and.`+`bne` branches away to the
 * loop's advance-to-next-node tail on a NONZERO AND result; an earlier
 * pass had this inverted before the outer retry loop above was known
 * about, which is what actually explains it: 0x400000 marks "already won
 * an earlier retry pass", so a real node must be excluded from being
 * re-tested on a later pass, not required to already carry it).
 * Remaining nodes are dispatched 3 ways by their own flags (matching this
 * cluster's other flag/type conventions):
 *   - bit 0x80 set: a face/polygon candidate. Resolves its face-list via
 *     the same `g_actorManager->0x4c[node->0x14+1]` table-entry trick as
 *     game/fn_800B3C44.c, builds `node`'s orientation matrix
 *     (BuildNodeWorldToLocalMtx) and transforms `self`'s cached position through it
 *     (TransformPoints) into the record's posA field, then calls
 *     game/TestSweepVsFacePlaneAndPolygonWithThreshold.c once per face record (same variable-length
 *     iteration idiom as fn_800B3C44.c/AccumulateSweepAgainstFaceRecordList.c) - it manages the
 *     shared `+0xc`/`+0x08` fields itself. Any face hit immediately
 *     re-derives `node`'s transform (BuildNodeLocalToWorldMtx), nudges posB by the
 *     just-computed remaining-sweep delta, and writes the new contact
 *     point via TransformPoint.
 *   - the node's low 2 flag bits (a 2-bit type field, same convention as
 *     game/fn_800B2058.c) equal 3: a capsule candidate, dispatched to
 *     game/ResolveSweepVsCapsuleNode.c (passed the whole record as its `sweep` arg, so
 *     it self-manages `+0x08`/`+0x0c`/`+0x154...` on success). Retail's
 *     real switch also has explicit (always-false-for-a-2-bit-field)
 *     range-check branches for the other cases here that collapse to the
 *     same fallthrough - reproduced below as a plain `else`, not a
 *     literal switch, since they can never actually diverge.
 *   - otherwise (type 0/1/2): a quad/box candidate, dispatched to
 *     game/ResolveSweepVsQuadFootprint.c with throwaway per-call locals (it has no
 *     `sweep`-shaped param to self-manage the shared fields through), so
 *     this driver applies `node`'s own step-up escape (mirroring
 *     ResolveSweepVsCapsuleNode.c's internal one: if `canStepUp` and `node`'s flag bit
 *     0x100 is set and `other`'s Y is close enough under `node`'s top,
 *     nudge `other`'s cached Y up and re-cache the delta instead of
 *     committing a hit) and, absent that, commits the result into the
 *     shared record itself when it improves `+0x0c`.
 * After each full pass, if the accumulator improved past its sentinel,
 * the winning node's flags gain bit 0x400000, `*other` is set to the
 * accumulated contact point, and the function's own return value is
 * latched to 1 (sticky across retries - once any pass commits a hit, the
 * final return is 1 even if a later retry pass finds nothing further).
 *
 * `self`/`node` are now real `CollisionNode *` (see include/game/CollisionNode.h),
 * and the local `sweep` record is now a real `SweepQueryContext` (see
 * include/game/SweepQueryContext.h - this file's own per-field derivation
 * above is what confirmed that struct) instead of a raw offset-cast byte
 * buffer - re-verified byte-for-byte unchanged (72.76% fuzzy, same as
 * before) after the conversion.
 * NonMatching: the AABB query, octree walk, retry-loop structure, 3-way
 * dispatch (including the dead-but-real range-check branches), and the
 * quad path's external step-up/commit handling are confirmed via full
 * instruction cross-check against ground-truth disasm. The face branch's
 * helper dependencies (BuildNodeWorldToLocalMtx, BuildNodeLocalToWorldMtx,
 * BuildNodeWorldAabbCorners, TransformPoints) are all now landed - this
 * function itself is not independently byte-matched given this cluster's
 * usual scalar/paired-single rewrite gap.
 */
s32 ResolveActorSweepCollision(void *self, void *other, s32 canStepUp, f32 threshold, f32 yPad) {
    f32 sentinel;
    CollisionNode *selfRec = (CollisionNode *) self;
    u8 *otherRec = (u8 *) other;
    f32 qMin[3], qMax[3];
    SweepQueryContext sweep;
    void *head;
    u8 initScratch[0x40];
    AlignedMtx44 mtx;
    s32 result = 0;
    /* retail materializes these 5 addresses (4 sub-fields of `sweep` plus
     * the flag mask constant) exactly ONCE, before the retry loop even
     * starts, and reuses them for the whole function rather than
     * re-deriving `sweep + CONST` at every use - confirmed via disasm. */
    u8 *selfPosPtr;
    f32 *posA;
    f32 *posB;
    f32 *contact;
    u32 skipMask;

    qMin[0] = selfRec->pos.x + selfRec->extentMin.x - lbl_8029ED88;
    qMin[1] = selfRec->pos.y + selfRec->extentMin.y - lbl_8029ED88;
    qMin[2] = selfRec->pos.z + selfRec->extentMin.z - lbl_8029ED88;
    qMax[0] = selfRec->pos.x + selfRec->extentMax.x + lbl_8029ED88;
    qMax[1] = selfRec->pos.y + selfRec->extentMax.y + lbl_8029ED88;
    qMax[2] = selfRec->pos.z + selfRec->extentMax.z + lbl_8029ED88;

    head = QueryCollisionTreeRange(g_actorManager->poolNodeListHead, qMin, qMax, 4);
    if (head == NULL) {
        return 0;
    }

    /* dead/vestigial at this call site - retail passes a slice of the
     * shared `sweep` buffer itself (sweep+0x40) as this dead `out` output,
     * not a separately-allocated local - reproduced here the same way so
     * the stack layout matches (confirmed via ground-truth disasm: this
     * call's `out` arg lands exactly at sweep's own base + 0x40, entirely
     * unread before sweep's own real fields there get written later).
     * `initScratch` stays a genuinely separate local - it doesn't alias
     * sweep. See game/BuildNodeWorldAabbCorners.c's own doc comment for
     * why both outputs are dead at this particular call site. */
    BuildNodeWorldAabbCorners(sweep.unk40, self, initScratch);

    /* retail caches the sentinel in a saved FP register (f29) once here,
     * before the retry loop even starts, and reuses that same cached copy
     * for BOTH the per-retry reseed below and the final commit test at the
     * bottom of the loop, rather than re-reading the global each time. */
    sentinel = lbl_8029ED5C;

    sweep.self = self;
    selfPosPtr = (u8 *) &sweep.srcPoints[0];
    posA = (f32 *) &sweep.transformedPoints[0];
    posB = (f32 *) &sweep.transformedPoints[1];
    contact = (f32 *) &sweep.contactPoint;
    skipMask = 0x400008;
    /* retail copies self's cached position as raw words (lwz/stw), not
     * through the FPU - a plain bit-for-bit copy, no arithmetic - so this
     * reproduces that with u32 loads/stores rather than f32 ones. */
    *(u32 *) selfPosPtr = *(u32 *) &selfRec->pos.x;
    *(u32 *) (selfPosPtr + 4) = *(u32 *) &selfRec->pos.y;
    *(u32 *) (selfPosPtr + 8) = *(u32 *) &selfRec->pos.z;

    do {
    void *list = head;

    sweep.winnerNode = NULL;
    sweep.bestFraction = sentinel;
    /* same raw-word-copy idiom as self's cache above - other's position is
     * re-read fresh every retry pass but still copied without FP math. */
    *(u32 *) &sweep.srcPoints[1].x = *(u32 *) (otherRec + 0);
    *(u32 *) &sweep.srcPoints[1].y = *(u32 *) (otherRec + 4);
    *(u32 *) &sweep.srcPoints[1].z = *(u32 *) (otherRec + 8);
    /* retail computes this delta straight from `other`/`self->pos`
     * (the ORIGINAL pointers), not from the sweep+0x34.../0x28... cache
     * words just stored above - same value either way, just a different
     * real source address, confirmed via ground-truth disasm. */
    {
        register void *a = otherRec;
        register void *b = self;
        register void *dst = &sweep;

        ASM {
            psq_l f3, 0(a), 0, 0
            psq_l f1, 0x38(b), 0, 0
            psq_l f2, 8(a), 1, 0
            psq_l f0, 0x40(b), 1, 0
            ps_sub f3, f3, f1
            ps_sub f2, f2, f0
            psq_st f3, 0x10(dst), 0, 0
            psq_st f2, 0x18(dst), 1, 0
        }
    }

    for (; list != NULL; list = ((CollisionNode *) list)->resultNext) {
        CollisionNode *node = (CollisionNode *) list;
        u32 flags = node->flags;

        /* CORRECTED - a real logic-inversion bug, not a tie-break: ground-
         * truth disasm's `and.`+`bne` (branches to the loop's advance-to-
         * next-node tail when the AND result is NONZERO) skips a node
         * when EITHER bit is SET, not when both are clear as the previous
         * `if (!(flags & mask))` form claimed. Makes sense once the outer
         * retry loop (this function's own doc comment) is accounted for:
         * 0x400000 is the same "already won a previous retry pass" mark
         * this function itself sets on commit, so a real node that won
         * pass N must be skipped on pass N+1 rather than re-tested against
         * the (now moved) `other` position. */
        if (flags & skipMask) {
            continue;
        }

        if (flags & 0x80) {
            /* face/polygon candidate */
            u8 *table = (u8 *) g_actorManager->shapeTable;
            u16 shapeIdx = node->shapeIndex;
            u8 *entry = *(u8 **) (table + (shapeIdx + 1) * 8);
            u8 *arrBase = entry + 0x30;
            u8 *faceNode = arrBase + *(u16 *) (entry + 0x20) * 0xc;
            u8 *cur = faceNode + *(u16 *) (entry + 0x22) * 0xc;
            s32 anyFaceHit = 0;
            s32 i;

            BuildNodeWorldToLocalMtx(mtx.m, node);
            /* count=0xa here vs fn_800B3C44.c's count=2 for the same call
             * shape - real meaning of a non-2 count for this callee is
             * unconfirmed. */
            TransformPoints(mtx.m, posA, selfPosPtr, 0xa);

            /* retail re-reads `entry->0x24` (faceCount) fresh from memory
             * every iteration of this loop condition rather than caching
             * it into a local before the loop, confirmed via disasm. */
            for (i = 0; i < *(u16 *) (entry + 0x24); i++) {
                u16 len;

                if (TestSweepVsFacePlaneAndPolygonWithThreshold(&sweep, arrBase, cur, (f32 *) faceNode, threshold) != 0) {
                    anyFaceHit = 1;
                    sweep.winnerNode = node;
                }

                len = *(u16 *) cur;
                faceNode += 0xc;
                cur += (len + 1) * 2;
            }

            if (anyFaceHit) {
                /* real source of this delta (sweep+0xa0) is the face loop's
                 * own remaining-sweep output; best-effort - not
                 * independently traced through TransformPoints's real
                 * behavior. Accumulated into posB (sweep+0xc4) in place via
                 * the same paired-single idiom used elsewhere in this file,
                 * just ps_add instead of ps_sub - confirmed via disasm. */
                BuildNodeLocalToWorldMtx(mtx.m, node);
                {
                    register void *dst = posB;
                    register void *delta = &sweep.delta;

                    ASM {
                        psq_l f3, 0(dst), 0, 0
                        psq_l f1, 0(delta), 0, 0
                        psq_l f2, 8(dst), 1, 0
                        psq_l f0, 8(delta), 1, 0
                        ps_add f3, f3, f1
                        ps_add f2, f2, f0
                        psq_st f3, 0(dst), 0, 0
                        psq_st f2, 8(dst), 1, 0
                    }
                }
                TransformPoint(contact, posB, mtx.m);
            }

            continue;
        }

        if ((flags & 3) == 3) {
            /* capsule candidate - self-manages +0x08/+0x0c/+0x154... */
            ResolveSweepVsCapsuleNode(node, &sweep, canStepUp, threshold, yPad);
        } else {
            /* quad/box candidate (types 0/1/2 - retail's real range-check
             * branches for this can never actually diverge for a 2-bit
             * field, see this function's own doc comment) */
            f32 localPos[3];
            f32 localT;

            localPos[0] = sweep.srcPoints[1].x;
            localPos[1] = sweep.srcPoints[1].y;
            localPos[2] = sweep.srcPoints[1].z;

            if (ResolveSweepVsQuadFootprint(node, self, localPos, &localT, threshold, yPad) != 0) {
                if (canStepUp != 0 && (node->flags & 0x100)) {
                    f32 overlap = (node->pos.y + node->extentMax.y) -
                                  sweep.srcPoints[1].y;

                    if (overlap < lbl_8029ED80) {
                        sweep.srcPoints[1].y += overlap;
                        /* same "other's cache + self's real pos" operand
                         * shape as the top-of-retry delta above, but retail
                         * schedules the z lane FIRST here (a different
                         * instruction order than the top-of-retry site,
                         * confirmed via disasm - not a shared helper). */
                        {
                            register void *a = &sweep;
                            register void *b = self;

                            ASM {
                                psq_l f2, 0x3c(a), 1, 0
                                psq_l f0, 0x40(b), 1, 0
                                psq_l f3, 0x34(a), 0, 0
                                psq_l f1, 0x38(b), 0, 0
                                ps_sub f2, f2, f0
                                ps_sub f3, f3, f1
                                psq_st f2, 0x18(a), 1, 0
                                psq_st f3, 0x10(a), 0, 0
                            }
                        }
                        continue;
                    }
                }

                if (localT < sweep.bestFraction) {
                    sweep.bestFraction = localT;
                    sweep.contactPoint.x = localPos[0];
                    sweep.contactPoint.y = localPos[1];
                    sweep.contactPoint.z = localPos[2];
                    sweep.winnerNode = node;
                }
            }
        }
    }

    if (sweep.bestFraction < sentinel) {
        CollisionNode *winner = (CollisionNode *) sweep.winnerNode;

        result = 1;
        winner->flags |= 0x400000;
        *(f32 *) (otherRec + 0) = sweep.contactPoint.x;
        *(f32 *) (otherRec + 4) = sweep.contactPoint.y;
        *(f32 *) (otherRec + 8) = sweep.contactPoint.z;
    }
    } while (sweep.winnerNode != NULL);

    return result;
}
