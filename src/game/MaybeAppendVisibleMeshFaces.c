#include <dolphin/types.h>
#include "game/ClipGeometry.h"
#include "game/ResizeIndexedElementArray.h"

extern f32 lbl_8029F120; /* 0.0f, confirmed via direct DOL byte read @ 0x8029F120 */
extern f32 lbl_8029F128; /* backface-cull dot-product threshold, real value unconfirmed */


/* Shared triangle/quad face record - both `node`'s +0x4c (triangle) and
 * +0x50 (quad) lists use this same 0x20-byte stride (confirmed via
 * disasm: both lists' walk advances their record pointer by exactly
 * 0x20). Only 3 index bytes are read for a triangle face, all 4 for a
 * quad face. Real fields beyond `idx`/`normal` are unconfirmed. */
typedef struct FaceRecord {
    u8 idx[4];
    u8 unk04[0xC];
    f32 normal[3]; /* +0x10; normal.y (+0x14) doubles as a cheap standalone
                     * facing test when planeCount != 6 (see below) */
    u8 unk1C[4];
} FaceRecord;

/**
 * @note Address: 0x800C91EC
 * @note Size: 0x488
 * @note Match: 66.77%
 *
 * For every triangle face in `node`'s +0x48/+0x4c list, then every quad
 * face in its +0x4a/+0x50 list: reads that face's 3 (or 4) vertex
 * indices into `node`'s +0x2d4 vertex pool (stride 0x24, only the first
 * 5 floats/0x14 bytes of each vertex are touched here - shared
 * `ClipVertex` shape with game/ClipPolygonAgainstPlane.c), then decides
 * whether the face survives clipping against `planeCount` planes:
 *
 *  - When `planeCount == 6` (the full 6-plane frustum/box case), skips a
 *    cheap backface cull instead of a real clip: dots the face's own
 *    precomputed normal against `planes[5]`'s normal and rejects if
 *    below `lbl_8029F128`.
 *  - Otherwise, skips only if the face's precomputed normal.y is <= 0.0f
 *    (`lbl_8029F120`) - a simpler standalone facing test used whenever
 *    this isn't the full-frustum case.
 *  - If not skipped, runs the real Sutherland-Hodgman multi-plane clip
 *    via game/ClipPolygonAgainstPlane.c, ping-ponging 2 scratch
 *    `ClipVertex` buffers seeded from the face's own vertices, one plane
 *    at a time, stopping early the moment the clipped polygon drops
 *    below 3 vertices.
 *
 * If the face survives (the clipped vertex count is still >= 3 once all
 * `planeCount` planes are applied, or immediately if `planeCount == 0`),
 * appends a NEW record to `outCtx` (via MaybeAppendIndexedElementArray,
 * matching the "kind word + that many 0x14-byte vertex records" shape
 * game/MaybeDrawActorMarkerGeometry.c's own doc comment already
 * documents for this same vertex-record-list convention) - but,
 * confirmed via disasm, copies the face's ORIGINAL (unclipped) vertices
 * into that record, not the clipped polygon's own vertices - the clip
 * loop is used purely as a boolean "is any part of this face visible"
 * test, discarding its actual clipped geometry. The `0x10`/`0x15`
 * literal element counts passed to MaybeAppendIndexedElementArray are
 * confirmed real immediates from disasm; their exact purpose (a fixed
 * batch-reservation size?) is not otherwise understood.
 *
 * `node` is NOT game/CollisionNode.h's `CollisionNode` (different,
 * unrelated cluster/address range - see include/game/CollisionNode.h's
 * own header comment for that struct's real 0x800B2000-0x800B7900
 * cluster) - real full struct name/fields beyond the ones this function
 * touches are unconfirmed.
 *
 * Confirmed void return: m2c mis-guessed an `f32` return purely from a
 * leftover live `f1`-adjacent value at one exit path (this function's
 * real prologue never touches `f1` as an incoming parameter) - checked
 * every one of the 9 real call sites (all inside still-undecompiled
 * fn_800C7AFC) and none ever uses r3/f1 after the `bl`, each instead
 * immediately branching away. A real dropped-return-type bug avoided,
 * not a return value this function actually produces.
 *
 * Part of the same previously fully-unclaimed 0x800C6F68-0x800C97C8 gap
 * as game/ClipPolygonAgainstPlane.c - see that file's own doc comment
 * for the cluster-wide "not sound-test related" finding.
 *
 * m2c can't decode the paired-single dot-product math (ps_mul/ps_madd/
 * ps_sum0) or the `cror`-combined range/facing comparisons; both hand-
 * derived from disasm (build/GKREB2/asm/auto_01_800C6F68_text.s)
 * instead. NonMatching - control flow and every field/global/callee
 * confirmed correct via disasm; exact paired-single register shape not
 * reproduced, not chased further.
 */
void MaybeAppendVisibleMeshFaces(void *node, s32 planeCount, Plane *planes, void *outCtx) {
    u16 triCount = *(u16 *) ((u8 *) node + 0x48);
    u16 quadCount = *(u16 *) ((u8 *) node + 0x4a);
    s32 i;

    if (triCount > 0) {
        FaceRecord *face = *(FaceRecord **) ((u8 *) node + 0x4c);

        for (i = 0; i < (s32) triCount; i++, face = (FaceRecord *) ((u8 *) face + 0x20)) {
            u8 *vertexPool = *(u8 **) ((u8 *) node + 0x2d4);
            ClipVertex *v0 = (ClipVertex *) (vertexPool + face->idx[0] * 0x24);
            ClipVertex *v1 = (ClipVertex *) (vertexPool + face->idx[1] * 0x24);
            ClipVertex *v2 = (ClipVertex *) (vertexPool + face->idx[2] * 0x24);
            s32 skip;

            if (planeCount == 6) {
                f32 dot = face->normal[0] * planes[5].nx + face->normal[1] * planes[5].ny + face->normal[2] * planes[5].nz;
                skip = !(dot >= lbl_8029F128);
            } else {
                skip = !(face->normal[1] > lbl_8029F120);
            }

            if (!skip) {
                ClipVertex bufA[3], bufB[3];
                ClipVertex *cur = bufA;
                ClipVertex *next = bufB;
                s32 n = 3;
                s32 p;

                cur[0] = *v0;
                cur[1] = *v1;
                cur[2] = *v2;

                for (p = 0; p < planeCount; p++) {
                    ClipVertex *tmp;

                    n = ClipPolygonAgainstPlane(n, cur, &planes[p], next);
                    if (n < 3) {
                        break;
                    }
                    tmp = cur;
                    cur = next;
                    next = tmp;
                }

                if (n >= 3) {
                    s32 *rec = (s32 *) MaybeAppendIndexedElementArray(outCtx, 0x10);

                    if (rec != NULL) {
                        ClipVertex *out = (ClipVertex *) (rec + 1);
                        rec[0] = 3;
                        out[0] = *v0;
                        out[1] = *v1;
                        out[2] = *v2;
                    }
                }
            }
        }
    }

    if (quadCount > 0) {
        FaceRecord *face = *(FaceRecord **) ((u8 *) node + 0x50);

        for (i = 0; i < (s32) quadCount; i++, face = (FaceRecord *) ((u8 *) face + 0x20)) {
            u8 *vertexPool = *(u8 **) ((u8 *) node + 0x2d4);
            ClipVertex *v0 = (ClipVertex *) (vertexPool + face->idx[0] * 0x24);
            ClipVertex *v1 = (ClipVertex *) (vertexPool + face->idx[1] * 0x24);
            ClipVertex *v2 = (ClipVertex *) (vertexPool + face->idx[2] * 0x24);
            ClipVertex *v3 = (ClipVertex *) (vertexPool + face->idx[3] * 0x24);
            s32 skip;

            if (planeCount == 6) {
                f32 dot = face->normal[0] * planes[5].nx + face->normal[1] * planes[5].ny + face->normal[2] * planes[5].nz;
                skip = !(dot >= lbl_8029F128);
            } else {
                skip = !(face->normal[1] > lbl_8029F120);
            }

            if (!skip) {
                ClipVertex bufA[4], bufB[4];
                ClipVertex *cur = bufA;
                ClipVertex *next = bufB;
                s32 n = 4;
                s32 p;

                cur[0] = *v0;
                cur[1] = *v1;
                cur[2] = *v2;
                cur[3] = *v3;

                for (p = 0; p < planeCount; p++) {
                    ClipVertex *tmp;

                    n = ClipPolygonAgainstPlane(n, cur, &planes[p], next);
                    if (n < 3) {
                        break;
                    }
                    tmp = cur;
                    cur = next;
                    next = tmp;
                }

                if (n >= 3) {
                    s32 *rec = (s32 *) MaybeAppendIndexedElementArray(outCtx, 0x15);

                    if (rec != NULL) {
                        ClipVertex *out = (ClipVertex *) (rec + 1);
                        rec[0] = 4;
                        out[0] = *v0;
                        out[1] = *v1;
                        out[2] = *v2;
                        out[3] = *v3;
                    }
                }
            }
        }
    }
}
