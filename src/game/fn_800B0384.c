#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"
#include "game/ActorManager.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/TransformPoint.h"
#include "game/fn_800B0384.h"
#include "game/AlignedMtx44.h"

extern f32 lbl_8029ED38; /* running-tracker init sentinel (f27/f29 roles); ALSO doubles as the
                           * per-face closest-vertex squared-distance acceptance threshold, same
                           * dual role/value as game/fn_800AFC50.c's own identically-named constant. */
extern f32 lbl_8029ED3C; /* per-edge outside tolerance for the point-in-polygon cross-product test
                           * below - same constant/role as game/fn_800AFC50.c's own lbl_8029ED3C
                           * (that file's comment independently confirms its real value, 8400.0f,
                           * against raw .sdata2 bytes). */
extern f32 lbl_8029ED40; /* running-tracker init sentinel (f28/f30 roles) */

/**
 * @note Address: 0x800B0384
 * @note Size: 0x504
 * @note Match: 55.86% (fuzzy)
 *
 * Ground/ceiling classification search - part of the same cluster as
 * game/fn_800B6FE0.c/game/TestVerticalProbeVsCollisionNode.c. Walks BOTH
 * of `g_actorManager`'s own secondary `CollisionNode` list heads in turn
 * (`field0x18` first, then `field0x14` - see include/game/ActorManager.h's
 * own comment on both fields, `field0x14` retyped from a stale `s32` to
 * `void *` while landing this function), each via the node's own `next`
 * field (+0x4, same as `CollisionNode::next`).
 *
 * Per node: computes the probe point (`outBuf+4`, a `Vec` - see this
 * file's own struct-layout note below) in `node`-local space - either a
 * genuine `BuildNodeWorldToLocalMtx`+`TransformPoint` when
 * `COLLISION_NODE_FLAG_ROTATED` is set, or a plain `probe - node->pos`
 * otherwise - and early-outs unless the LOCAL x/z falls within `node`'s
 * own `extentMin`/`extentMax` footprint (Y is ignored at this stage - a
 * top-down XZ containment test, matching `fn_800B6FE0.c`'s own type-0/1
 * box test but without threshold padding).
 *
 * On a footprint hit, looks up `node`'s own shape data - the SAME real
 * 3-sub-array layout `game/fn_800AFC50.c` already confirmed and this
 * function's own body matches field-for-field: `vtxTable` (Vec3 vertex
 * positions, `shapeData+0x30`), then `planeTable` (one Vec3 plane-normal
 * PER FACE, `shapeData->0x20` entries after `vtxTable`, advanced by a
 * flat `+0xc` per face - NOT derived from any per-face index), then
 * `faceStream` (`shapeData->0x22` entries after `planeTable`, a
 * `shapeData->0x24`-count run of variable-length `u16` vertex-count +
 * index-list records). Gated by the same `shapeData->0xc & 1` flag byte
 * check as `game/fn_800AFC50.c`/`fn_800B6FE0.c`'s array-table path.
 *
 * Per face, walks its vertex index list (`idxArr`, wraparound-seeded with
 * the LAST vertex as `prev`) running the same dominant-axis-free XZ
 * cross-product edge test as `game/fn_800AFC50.c`/`TestSegmentVsFaceNode.c`/
 * `TestVerticalProbeVsCollisionNode.c` against the probe's own LOCAL-space
 * XZ point (`localX`/`localZ` - NOT the raw input point; a real bug in an
 * earlier draft of this port used the untransformed point here and in the
 * plane-solve below, caught by cross-referencing `game/fn_800AFC50.c`'s
 * own already-landed, near-identical algorithm), SHORT-CIRCUITING on the
 * first failing edge (a plain point-in-polygon test, not the sweep/
 * threshold variant those other functions run) - while also tracking,
 * across all PASSING edges, which vertex is closest (smallest XZ distance
 * to the probe, measured from ITS OWN preceding edge's start vertex) within
 * `lbl_8029ED38`.
 *
 * If every edge passes, solves the face's own local-space Y at the local
 * XZ point via the current face's own `planeTable` normal and the
 * CLOSEST vertex found during the loop as a point on that plane -
 * `hitY = (dot(plane, closestVertex) - plane.x*localX - plane.z*localZ) /
 * plane.y` (same formula/derivation as `game/fn_800AFC50.c`'s own
 * confirmed plane-solve; cross-checked here via an independent m2c pass
 * of the real paired-single `ps_sum0`/`ps_madd` fold). A successful face
 * hit skips every REMAINING face of this node's own shape and moves
 * straight to the next NODE (not the next face) - confirmed via both
 * ground-truth disasm and m2c.
 *
 * Writes the winning plane's own raw normal into `outBuf+0x34/0x38/0x3c`
 * (scratch, overwritten on every hit across the whole search - dead as
 * far as this function's own known caller, game/fn_80011BA8.c, is
 * concerned) and builds the local-space hit point `(localX, hitY,
 * localZ)`, transforming it back to world space the same way
 * `game/fn_800AFC50.c`/`TestVerticalProbeVsCollisionNode.c`'s own hit
 * paths do (world-to-local inverse via `BuildNodeLocalToWorldMtx`+
 * `TransformPoint` if `COLLISION_NODE_FLAG_ROTATED`, else a plain
 * `+= node->pos`).
 *
 * Classifies the resulting world-space hit Y into one of 4 running
 * trackers (`f27`/`f28`/`f29`/`f30`, matching real register names 1:1
 * since their exact per-branch update polarity is confirmed via disasm
 * but their real semantic identity beyond "running best" is not) based
 * on 2 still-unnamed `node->flags` bits (`0x800`/`0x400`) plus a default
 * case, each comparing the hit Y against `outBuf+8` (the probe's own Y).
 * The `0x400` branch has 2 extra chained fallback conditions beyond its
 * primary compare - reproduced exactly, not simplified, since the exact
 * fallback trigger conditions materially affect behavior. Whichever node
 * wins a tracker update is stored into `outBuf+0x20/0x28/0x30`.
 *
 * After both lists are exhausted, builds the return bitmask: bit 0 if
 * `f30` was ever updated past `lbl_8029ED40` (writing its value to
 * `outBuf+0x24` unconditionally first), bit 1 if `f29` was ever updated
 * past `lbl_8029ED38` (writing to `outBuf+0x1c` unconditionally first),
 * and bit 2 (with `outBuf+0x2c` set to whichever of `f27`/`f28` actually
 * updated, else the `f28` sentinel `lbl_8029ED40` itself) if either `f27`
 * or `f28` moved from their own init sentinel.
 *
 * `outBuf` is a caller-owned scratch struct, real full layout unconfirmed
 * beyond the offsets this function itself touches: +4 (`Vec`, the query
 * point - CONFIRMED to alias `+8` as the Vec's own Y component, i.e.
 * `outBuf+8` is NOT a separate field, it's `((Vec*)(outBuf+4))->y`),
 * +0x1c/+0x20/+0x24/+0x28/+0x2c/+0x30 (outputs, see above), +0x34/
 * +0x38/+0x3c (dead scratch per the only known caller). REAL BUG FOUND in
 * this function's only known caller (game/fn_80011BA8.c): its own local
 * `sp24`/`outBuf` scratch buffer never initializes `+4..+0x10` (the query
 * point) before calling this function - retail's real stack layout there
 * places `sp24` immediately before `localPos` (this function's own
 * `+4`..`+0x10` reads land exactly on `localPos.x/y/z`), so retail reads
 * a real, intentional value there; our own decompiled `fn_80011BA8.c`
 * doesn't reproduce that adjacency and currently passes this function
 * uninitialized stack content instead. NOT fixed here - doing so means
 * editing `fn_80011BA8.c`'s own logic, which would change that file's
 * already-baselined compiled bytes (out of this pass's scope; flagging
 * for a follow-up pass instead).
 *
 * `node` is now a real `CollisionNode *` per this cluster's established
 * conventions. NonMatching first pass, written as scalar C rather than
 * retail's real paired-single instruction selection (same class of gap
 * already documented on game/TestSegmentVsFaceNode.c/
 * game/TestSegmentVsCapsuleNode.c/game/fn_800B6FE0.c in this exact
 * cluster) - control flow, every field offset, and the plane-fit formula
 * cross-checked against both ground-truth disasm
 * (build/GKREB2/asm/auto_01_800AFFB4_text.s) and an independent m2c pass.
 */
s32 fn_800B0384(void *outBuf) {
    u8 *ob = (u8 *) outBuf;
    f32 probeX = *(f32 *) (ob + 0x4);
    f32 probeY = *(f32 *) (ob + 0x8);
    f32 probeZ = *(f32 *) (ob + 0xc);
    f32 f27 = lbl_8029ED38;
    f32 f28 = lbl_8029ED40;
    f32 f29 = lbl_8029ED38;
    f32 f30 = lbl_8029ED40;
    s32 listPhase = 0;
    CollisionNode *node = (CollisionNode *) g_actorManager->field0x18;
    s32 bits;

    for (;;) {
        while (node != NULL) {
            u32 flags = node->flags;
            f32 localX, localZ;

            if (flags & COLLISION_NODE_FLAG_ROTATED) {
                AlignedMtx44 mtx;
                Vec local;

                BuildNodeWorldToLocalMtx(mtx.m, node);
                TransformPoint(&local, ob + 4, mtx.m);
                localX = local.x;
                localZ = local.z;
            } else {
                localX = probeX - node->pos.x;
                localZ = probeZ - node->pos.z;
            }

            if (node->extentMin.x <= localX && node->extentMax.x >= localX &&
                node->extentMin.z <= localZ && node->extentMax.z >= localZ) {
                u8 *shapeEntry = (u8 *) g_actorManager->shapeTable + node->shapeIndex * 8;
                u8 *shapeData = *(u8 **) (shapeEntry + 8);

                if (*(u8 *) (shapeData + 0xc) & 1) {
                    u8 *vtxTable = shapeData + 0x30;
                    u8 *planeTable = vtxTable + *(u16 *) (shapeData + 0x20) * 0xc;
                    u8 *faceStream = planeTable + *(u16 *) (shapeData + 0x22) * 0xc;
                    u16 faceCount = *(u16 *) (shapeData + 0x24);
                    s32 fi;

                    for (fi = 0; fi < faceCount; fi++) {
                        u16 vtxCount = *(u16 *) faceStream;
                        u16 *idxArr = (u16 *) (faceStream + 2);
                        f32 scratch[64][3];
                        s32 closestIdx = 0;
                        f32 minDistSq = lbl_8029ED38;
                        s32 faceHit = 1;

                        if (vtxCount > 0) {
                            u16 lastIdx = idxArr[vtxCount - 1];
                            u8 *lastVtx = vtxTable + lastIdx * 0xc;
                            f32 *prev;
                            s32 j;

                            scratch[vtxCount - 1][0] = *(f32 *) (lastVtx + 0);
                            scratch[vtxCount - 1][1] = *(f32 *) (lastVtx + 4);
                            scratch[vtxCount - 1][2] = *(f32 *) (lastVtx + 8);
                            prev = scratch[vtxCount - 1];

                            for (j = 0; j < vtxCount; j++) {
                                u8 *vtx = vtxTable + idxArr[j] * 0xc;
                                f32 *cur = scratch[j];
                                f32 edgeX, edgeZ, vx, vz, cross, distSq;

                                cur[0] = *(f32 *) (vtx + 0);
                                cur[1] = *(f32 *) (vtx + 4);
                                cur[2] = *(f32 *) (vtx + 8);

                                edgeX = cur[0] - prev[0];
                                edgeZ = cur[2] - prev[2];
                                vx = localX - prev[0];
                                vz = localZ - prev[2];
                                cross = edgeX * vz - edgeZ * vx;

                                if (cross > lbl_8029ED3C) {
                                    faceHit = 0;
                                    break;
                                }

                                distSq = vx * vx + vz * vz;
                                if (distSq < minDistSq) {
                                    minDistSq = distSq;
                                    closestIdx = j;
                                }

                                prev = cur;
                            }
                        }

                        if (faceHit) {
                            f32 *bestVtx = scratch[closestIdx];
                            f32 planeX = *(f32 *) (planeTable + 0);
                            f32 planeY = *(f32 *) (planeTable + 4);
                            f32 planeZ = *(f32 *) (planeTable + 8);
                            f32 d = planeX * bestVtx[0] + planeY * bestVtx[1] + planeZ * bestVtx[2];
                            f32 hitY = (d - planeX * localX - planeZ * localZ) / planeY;
                            Vec hitPt;

                            *(f32 *) (ob + 0x34) = planeX;
                            *(f32 *) (ob + 0x38) = planeY;
                            *(f32 *) (ob + 0x3c) = planeZ;

                            hitPt.x = localX;
                            hitPt.y = hitY;
                            hitPt.z = localZ;

                            if (flags & COLLISION_NODE_FLAG_ROTATED) {
                                AlignedMtx44 mtx2;

                                BuildNodeLocalToWorldMtx(mtx2.m, node);
                                TransformPoint(&hitPt, &hitPt, mtx2.m);
                            } else {
                                hitPt.x += node->pos.x;
                                hitPt.y += node->pos.y;
                                hitPt.z += node->pos.z;
                            }

                            if (flags & 0x800) {
                                if (hitPt.y <= probeY) {
                                    if (f28 < hitPt.y) {
                                        f28 = hitPt.y;
                                        *(void **) (ob + 0x30) = node;
                                    }
                                } else if (f27 > hitPt.y) {
                                    f27 = hitPt.y;
                                    *(void **) (ob + 0x30) = node;
                                }
                            } else if (flags & 0x400) {
                                if (hitPt.y > probeY) {
                                    if (f29 > hitPt.y) {
                                        f29 = hitPt.y;
                                        *(void **) (ob + 0x20) = node;
                                    }
                                } else if (f30 > hitPt.y) {
                                    f30 = hitPt.y;
                                    *(void **) (ob + 0x28) = node;
                                } else if (f29 < lbl_8029ED38) {
                                    f29 = lbl_8029ED38;
                                    *(void **) (ob + 0x28) = node;
                                    f30 = hitPt.y;
                                } else if (f30 == lbl_8029ED40) {
                                    f30 = hitPt.y;
                                    *(void **) (ob + 0x28) = node;
                                }
                            } else {
                                if (hitPt.y <= probeY) {
                                    if (f30 < hitPt.y) {
                                        f30 = hitPt.y;
                                        *(void **) (ob + 0x28) = node;
                                    }
                                } else if (f29 > hitPt.y) {
                                    f29 = hitPt.y;
                                    *(void **) (ob + 0x20) = node;
                                }
                            }

                            /* a successful face hit skips every remaining face of this
                             * node's own shape entirely and moves straight on to the next
                             * NODE (not the next face) - confirmed via both ground-truth
                             * disasm and an independent m2c cross-check. */
                            break;
                        }

                        planeTable += 0xc;
                        faceStream += (vtxCount + 1) * 2;
                    }
                }
            }

            node = node->next;
        }

        if (listPhase == 0) {
            listPhase = 1;
            node = (CollisionNode *) g_actorManager->field0x14;
            if (node != NULL) {
                continue;
            }
        }
        break;
    }

    bits = 0;
    *(f32 *) (ob + 0x24) = f30;
    if (f30 > lbl_8029ED40) {
        bits |= 1;
    }
    *(f32 *) (ob + 0x1c) = f29;
    if (f29 < lbl_8029ED38) {
        bits |= 2;
    }
    if (f27 < lbl_8029ED38) {
        *(f32 *) (ob + 0x2c) = f27;
        return bits | 4;
    }
    if (f28 > lbl_8029ED40) {
        *(f32 *) (ob + 0x2c) = f28;
        return bits | 4;
    }
    *(f32 *) (ob + 0x2c) = lbl_8029ED40;
    return bits;
}

#include "game/fn_800B0888.h"

/**
 * @note Address: 0x800B0888
 * @note Size: 0x60
 * @note Match: 63.33% (fuzzy)
 *
 * Looks up `ctx`'s own +0x14 field (a u16 "shapeIndex", same offset/
 * role as CollisionNode's own confirmed field - game/CollisionNode.h)
 * into `g_actorManager->shapeTable[shapeIndex + 1]`'s own +0 pointer
 * field (the same "+1" shape-table indexing idiom game/fn_800AFFB4.c's
 * own doc comment documents) to find a list head. If that head exists,
 * walks up to `head->0xe` (u16 count) variable-stride elements starting
 * at `head+0x20` (each element's own +0x20 field is the byte offset to
 * advance to the next element - a real variable-length record chain,
 * not a fixed stride), looking for the `index`-th element (0-based);
 * returns that element's own +0xe field (u16) on a match, -1 if `index`
 * is out of range or the head/list is empty. Was previously unclaimed;
 * confirmed 2 real callers (game/CourseSelectStateInit.c, 3 call
 * sites) pass a render-slot-handle-table entry or `&g_resolvedCourseHandle`
 * as `ctx`. Real struct/field names beyond the confirmed shapeIndex
 * offset are unconfirmed - kept as raw offsets.
 */
s32 fn_800B0888(void *ctx, s32 index) {
    u16 shapeIndex = *(u16 *) ((u8 *) ctx + 0x14);
    u8 *entry = *(u8 **) ((u8 *) g_actorManager->shapeTable + (shapeIndex + 1) * 8);
    s32 i;
    u16 count;

    if (entry == NULL) {
        return -1;
    }

    count = *(u16 *) (entry + 0xe);
    entry += 0x20;

    if (count == 0) {
        return -1;
    }

    for (i = 0; i < (s32) count; i++) {
        if (i == index) {
            return *(u16 *) (entry + 0xe);
        }

        entry += *(u32 *) (entry + 0x20);
    }

    return -1;
}
