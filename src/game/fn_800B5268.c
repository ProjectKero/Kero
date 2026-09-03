#include <dolphin/types.h>

extern void *g_actorManager;
extern f32 lbl_8029ED5C; /* large "no hit yet" sentinel - see game/fn_800B504C.c */
extern f32 lbl_8029ED80; /* step-up "overlap must exceed this" threshold - see game/fn_800B4A04.c */
extern f32 lbl_8029ED88; /* octree AABB-query padding, unconfirmed real value */

extern void *fn_800B7810(void *root, void *queryMin, void *queryMax, s32 mask);
extern void fn_8012A03C(void *outMtx, void *a); /* game/fn_800B3C44.c - already landed elsewhere */
extern void fn_8014038C(void *mtx, void *dst, void *src, s32 count); /* game/fn_800B3C44.c - still undecompiled */
/* not independently landed - real signature/behavior unconfirmed. Fills
 * `out` from `node`, using `scratch` as extra working space; see
 * game/fn_800B4D38.c's own comment (same callee). Called here once up
 * front with `self` - the output isn't otherwise read by this driver, so
 * its purpose here is unclear (possibly a side effect on `self`/`node`). */
extern void fn_8012C8F4(void *out, void *node, void *scratch);
/* not independently landed - real signature/behavior unconfirmed, only
 * ever seen called as (mtx, candidateNode) right after a face-loop hit,
 * mirroring fn_8012A03C's own (outMtx, node) shape - presumably some kind
 * of inverse/world-to-local transform update. */
extern void fn_8012A244(void *mtx, void *node);
extern void fn_801404E0(f32 *dst, void *src1, void *src2); /* game/RenderSlotItems.c - still undecompiled */

extern s32 fn_800B4620(void *record, void *arrBase, void *header, f32 *normal, f32 threshold);
extern s32 fn_800B4A04(void *node, void *sweep, s32 canStepUp, f32 threshold, f32 yPad);
extern s32 fn_800B4D38(void *node, void *refPos, void *pos, f32 *outT, f32 radius, f32 yPad);

/**
 * @note Address: 0x800B5268
 * @note Size: 0x40C
 *
 * The per-actor collision-resolution driver: queries game/fn_800B7810.c's
 * octree for every node overlapping `self`'s own AABB (`self`'s position
 * @0x38/0x3c/0x40 expanded by its own per-axis extents @0x20/0x24/0x28
 * (min) and @0x2c/0x30/0x34 (max), padded outward by `lbl_8029ED88`,
 * mask 4), then walks the returned list testing each candidate node
 * against a single shared "sweep" record (local, referenced below by
 * offset from its own base):
 *   - `+0x00` = `self`
 *   - `+0x08` = winner candidate node (NULL until a hit improves) - also
 *     the exact field game/fn_800B4A04.c writes as its own `sweep->8`
 *     "hit node" output when passed this same record as its `sweep` arg
 *   - `+0x0c` = running best time-of-impact fraction (seeded from
 *     `lbl_8029ED5C`, the sentinel game/fn_800B504C.c also uses) - same
 *     dual role, doubling as fn_800B4A04.c's own `sweep->0xc`
 *   - `+0x10/0x14/0x18` = cached `other - self` delta, matching
 *     fn_800B4A04.c's `sweep->0x10/0x14/0x18` direction field
 *   - `+0x28/0x2c/0x30` / `+0x34/0x38/0x3c` = cached copies of `self`'s
 *     and `other`'s positions, matching fn_800B4A04.c's `sweep->0x28.../
 *     0x34...` prevPos/curPos fields
 *   - `+0xb8/0xc4` = posA/posB, the exact fields game/fn_800B4620.c and
 *     game/fn_800B3C44.c read/write
 *   - `+0x154/0x158/0x15c` = final contact-point output, copied to
 *     `*other` on commit
 *
 * Nodes with neither flag bit 0x8 nor 0x400000 set are skipped outright.
 * Remaining nodes are dispatched 3 ways by their own flags (matching this
 * cluster's other flag/type conventions):
 *   - bit 0x80 set: a face/polygon candidate. Resolves its face-list via
 *     the same `g_actorManager->0x4c[node->0x14+1]` table-entry trick as
 *     game/fn_800B3C44.c, builds `node`'s orientation matrix
 *     (fn_8012A03C) and transforms `self`'s cached position through it
 *     (fn_8014038C) into the record's posA field, then calls
 *     game/fn_800B4620.c once per face record (same variable-length
 *     iteration idiom as fn_800B3C44.c/fn_800B2F74.c) - it manages the
 *     shared `+0xc`/`+0x08` fields itself. Any face hit immediately
 *     re-derives `node`'s transform (fn_8012A244), nudges posB by the
 *     just-computed remaining-sweep delta, and writes the new contact
 *     point via fn_801404E0.
 *   - the node's low 2 flag bits (a 2-bit type field, same convention as
 *     game/fn_800B2058.c) equal 3: a capsule candidate, dispatched to
 *     game/fn_800B4A04.c (passed the whole record as its `sweep` arg, so
 *     it self-manages `+0x08`/`+0x0c`/`+0x154...` on success). Retail's
 *     real switch also has explicit (always-false-for-a-2-bit-field)
 *     range-check branches for the other cases here that collapse to the
 *     same fallthrough - reproduced below as a plain `else`, not a
 *     literal switch, since they can never actually diverge.
 *   - otherwise (type 0/1/2): a quad/box candidate, dispatched to
 *     game/fn_800B4D38.c with throwaway per-call locals (it has no
 *     `sweep`-shaped param to self-manage the shared fields through), so
 *     this driver applies `node`'s own step-up escape (mirroring
 *     fn_800B4A04.c's internal one: if `canStepUp` and `node`'s flag bit
 *     0x100 is set and `other`'s Y is close enough under `node`'s top,
 *     nudge `other`'s cached Y up and re-cache the delta instead of
 *     committing a hit) and, absent that, commits the result into the
 *     shared record itself when it improves `+0x0c`.
 * After the whole list is walked, if the accumulator improved past its
 * sentinel, the winning node's flags gain bit 0x400000 and `*other` is
 * set to the accumulated contact point.
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed.
 * NonMatching: the AABB query, octree walk, 3-way dispatch structure
 * (including the dead-but-real range-check branches), and the quad
 * path's external step-up/commit handling are confirmed via full
 * instruction cross-check against ground-truth disasm; the face branch's
 * exact helper call arguments are best-effort given
 * fn_8014038C/fn_8012A244/fn_801404E0/fn_8012C8F4 are not independently
 * landed. No byte-match attempted given those dependencies plus this
 * cluster's usual scalar/paired-single rewrite gap.
 */
s32 fn_800B5268(void *self, void *other, s32 canStepUp, f32 threshold, f32 yPad) {
    u8 *selfRec = (u8 *) self;
    u8 *otherRec = (u8 *) other;
    f32 qMin[3], qMax[3];
    u8 sweep[0x160];
    void *list;
    u8 initScratch[0x40];
    u8 initOut[0x80];
    u8 mtx[0x40] __attribute__((aligned(16)));

    qMin[0] = *(f32 *) (selfRec + 0x38) + *(f32 *) (selfRec + 0x20) - lbl_8029ED88;
    qMin[1] = *(f32 *) (selfRec + 0x3c) + *(f32 *) (selfRec + 0x24) - lbl_8029ED88;
    qMin[2] = *(f32 *) (selfRec + 0x40) + *(f32 *) (selfRec + 0x28) - lbl_8029ED88;
    qMax[0] = *(f32 *) (selfRec + 0x38) + *(f32 *) (selfRec + 0x2c) + lbl_8029ED88;
    qMax[1] = *(f32 *) (selfRec + 0x3c) + *(f32 *) (selfRec + 0x30) + lbl_8029ED88;
    qMax[2] = *(f32 *) (selfRec + 0x40) + *(f32 *) (selfRec + 0x34) + lbl_8029ED88;

    list = fn_800B7810(*(void **) ((u8 *) g_actorManager + 0x10), qMin, qMax, 4);
    if (list == NULL) {
        return 0;
    }

    /* purpose/output unclear - see extern comment above */
    fn_8012C8F4(initOut, self, initScratch);

    *(void **) (sweep + 0x00) = self;
    *(void **) (sweep + 0x08) = NULL;
    *(f32 *) (sweep + 0x0c) = lbl_8029ED5C;
    *(f32 *) (sweep + 0x28) = *(f32 *) (selfRec + 0x38);
    *(f32 *) (sweep + 0x2c) = *(f32 *) (selfRec + 0x3c);
    *(f32 *) (sweep + 0x30) = *(f32 *) (selfRec + 0x40);
    *(f32 *) (sweep + 0x34) = *(f32 *) (otherRec + 0);
    *(f32 *) (sweep + 0x38) = *(f32 *) (otherRec + 4);
    *(f32 *) (sweep + 0x3c) = *(f32 *) (otherRec + 8);
    *(f32 *) (sweep + 0x10) = *(f32 *) (sweep + 0x34) - *(f32 *) (sweep + 0x28);
    *(f32 *) (sweep + 0x14) = *(f32 *) (sweep + 0x38) - *(f32 *) (sweep + 0x2c);
    *(f32 *) (sweep + 0x18) = *(f32 *) (sweep + 0x3c) - *(f32 *) (sweep + 0x30);

    for (; list != NULL; list = *(void **) ((u8 *) list + 0x1c)) {
        u8 *node = (u8 *) list;
        u32 flags = *(u32 *) (node + 0x10);

        if (!(flags & 0x400008)) {
            continue;
        }

        if (flags & 0x80) {
            /* face/polygon candidate */
            u8 *table = *(u8 **) ((u8 *) g_actorManager + 0x4c);
            u16 shapeIdx = *(u16 *) (node + 0x14);
            u8 *entry = *(u8 **) (table + (shapeIdx + 1) * 8);
            u8 *arrBase = entry + 0x30;
            u8 *faceNode = arrBase + *(u16 *) (entry + 0x20) * 0xc;
            u8 *cur = faceNode + *(u16 *) (entry + 0x22) * 0xc;
            u16 faceCount = *(u16 *) (entry + 0x24);
            s32 anyFaceHit = 0;
            s32 i;

            fn_8012A03C(mtx, node);
            /* count=0xa here vs fn_800B3C44.c's count=2 for the same call
             * shape - real meaning of a non-2 count for this callee is
             * unconfirmed. */
            fn_8014038C(mtx, sweep + 0xb8, sweep + 0x28, 0xa);

            for (i = 0; i < faceCount; i++) {
                u16 len;

                if (fn_800B4620(sweep, arrBase, cur, (f32 *) faceNode, threshold) != 0) {
                    anyFaceHit = 1;
                    *(void **) (sweep + 0x08) = node;
                }

                len = *(u16 *) cur;
                faceNode += 0xc;
                cur += (len + 1) * 2;
            }

            if (anyFaceHit) {
                f32 faceDelta[3]; /* real source of this delta is the face
                                    * loop's own remaining-sweep output;
                                    * best-effort - not independently traced
                                    * through fn_8014038C's real behavior. */

                fn_8012A244(mtx, node);
                faceDelta[0] = *(f32 *) (sweep + 0xa0);
                faceDelta[1] = *(f32 *) (sweep + 0xa4);
                faceDelta[2] = *(f32 *) (sweep + 0xa8);
                *(f32 *) (sweep + 0xc4) += faceDelta[0];
                *(f32 *) (sweep + 0xc8) += faceDelta[1];
                *(f32 *) (sweep + 0xcc) += faceDelta[2];
                fn_801404E0((f32 *) (sweep + 0x154), sweep + 0xc4, mtx);
            }

            continue;
        }

        if ((flags & 3) == 3) {
            /* capsule candidate - self-manages +0x08/+0x0c/+0x154... */
            fn_800B4A04(node, sweep, canStepUp, threshold, yPad);
        } else {
            /* quad/box candidate (types 0/1/2 - retail's real range-check
             * branches for this can never actually diverge for a 2-bit
             * field, see this function's own doc comment) */
            f32 localPos[3];
            f32 localT;

            localPos[0] = *(f32 *) (sweep + 0x34);
            localPos[1] = *(f32 *) (sweep + 0x38);
            localPos[2] = *(f32 *) (sweep + 0x3c);

            if (fn_800B4D38(node, self, localPos, &localT, threshold, yPad) != 0) {
                if (canStepUp != 0 && (*(u32 *) (node + 0x10) & 0x100)) {
                    f32 overlap = (*(f32 *) (node + 0x3c) + *(f32 *) (node + 0x30)) -
                                  *(f32 *) (sweep + 0x38);

                    if (overlap < lbl_8029ED80) {
                        *(f32 *) (sweep + 0x38) += overlap;
                        *(f32 *) (sweep + 0x10) = *(f32 *) (sweep + 0x34) - *(f32 *) (sweep + 0x28);
                        *(f32 *) (sweep + 0x14) = *(f32 *) (sweep + 0x38) - *(f32 *) (sweep + 0x2c);
                        *(f32 *) (sweep + 0x18) = *(f32 *) (sweep + 0x3c) - *(f32 *) (sweep + 0x30);
                        continue;
                    }
                }

                if (localT < *(f32 *) (sweep + 0x0c)) {
                    *(f32 *) (sweep + 0x0c) = localT;
                    *(f32 *) (sweep + 0x154) = localPos[0];
                    *(f32 *) (sweep + 0x158) = localPos[1];
                    *(f32 *) (sweep + 0x15c) = localPos[2];
                    *(void **) (sweep + 0x08) = node;
                }
            }
        }
    }

    if (*(f32 *) (sweep + 0x0c) < lbl_8029ED5C) {
        u8 *winner = *(u8 **) (sweep + 0x08);

        *(u32 *) (winner + 0x10) |= 0x400000;
        *(f32 *) (otherRec + 0) = *(f32 *) (sweep + 0x154);
        *(f32 *) (otherRec + 4) = *(f32 *) (sweep + 0x158);
        *(f32 *) (otherRec + 8) = *(f32 *) (sweep + 0x15c);
        return 1;
    }

    return 0;
}
