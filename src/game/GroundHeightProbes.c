#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/fn_800AFC50.h"
#include "game/CollisionNode.h"
#include "game/Scene.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/TransformPoint.h"
#include "game/fn_800AFFB4.h"
#include "game/AlignedMtx44.h"
#include "game/fn_800B0384.h"
#include "game/PsVec.h"
#include "game/GetNodePrimitiveTextureId.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/*
 * Whether `point` lies over one face of a collision mesh in XZ: `face` is
 * the face's vertex count followed by its vertex indices into `vtxTable`,
 * and `plane` is the face's plane normal. On a hit, stores the height of
 * the face plane under `point` in `*outY`.
 */
static inline BOOL ProjectOntoFace(Vec *point, Vec *vtxTable, Vec *plane, u16 *face, f32 *outY) {
    s32 j;
    Vec *cur;
    Vec *prev;
    s32 closestIdx = 0;
    u16 vtxCount = *face++;
    f32 minDistSq = 3.4028235e+38f;
    Vec scratch[32];
    f32 d;

    cur = scratch;
    prev = &cur[vtxCount - 1];
    *prev = vtxTable[face[vtxCount - 1]];
    for (j = 0; j < vtxCount; j++) {
        Vec edge;
        Vec v;
        f32 distSq;

        *cur = vtxTable[*face++];
        SubVecXZ(&edge, cur, prev);
        SubVecXZ(&v, point, prev);
        if (-edge.z * v.x + edge.x * v.z > 0.0f) {
            return FALSE;
        }
        distSq = v.z * v.z + v.x * v.x;
        if (distSq < minDistSq) {
            minDistSq = distSq;
            closestIdx = j;
        }
        prev = cur;
        cur++;
    }

    d = -DotVec(plane, &scratch[closestIdx]);
    *outY = -(plane->x * point->x + plane->z * point->z + d) / plane->y;
    return TRUE;
}

/**
 * @note Address: 0x800AFC50
 * @note Size: 0x364
 *
 * Probes one collision node (`probe->node`) straight down/up through
 * `probe->pos`. Converts the point to node-local space into `probe->local`,
 * rejects it outside the node's XZ footprint, then tests it against each
 * face of the node's collision mesh. The first face hit stores its normal
 * and index; its height, back in world space, goes to `probe->floorY` and
 * returns 1 when at or below the point, else to `probe->ceilY` and
 * returns 2. Returns 0 when nothing is hit.
 *
 * NonMatching: register numbering only (inside ProjectOntoFace).
 */
s32 fn_800AFC50(GroundProbe *probe) {
    CollisionNode *node = probe->node;
    AlignedMtx44 mtx;
    ShapeRecord *shape;
    Vec *planeTable;
    u16 *faceStream;
    s32 fi;
    Vec *vtxTable;

    if (node->flags & COLLISION_NODE_FLAG_ROTATED) {
        BuildNodeWorldToLocalMtx(mtx.m, node);
        TransformPoint(&probe->local, &probe->pos, mtx.m);
    } else {
        SubVec(&probe->local, &probe->pos, &node->pos);
    }

    if (node->extentMin.x > probe->local.x || node->extentMax.x < probe->local.x ||
        node->extentMin.z > probe->local.z || node->extentMax.z < probe->local.z) {
        return 0;
    }

    shape = g_scene->shapeTable->entries[node->shapeIndex].shape;
    if (shape->flags & SHAPE_RECORD_DISABLED) {
        vtxTable = shape->faceMesh.vertices;
        planeTable = vtxTable + shape->faceMesh.vertexCount;
        faceStream = (u16 *) (planeTable + shape->faceMesh.normalCount);

        for (fi = 0; fi < shape->faceMesh.faceCount;
             fi++, planeTable++, faceStream += faceStream[0] + 1) {
            f32 hitY;

            if (ProjectOntoFace(&probe->local, vtxTable, planeTable, faceStream, &hitY)) {
                Vec hitPt;

                probe->normal = *planeTable;
                probe->faceIndex = fi;
                hitPt.x = probe->local.x;
                hitPt.y = hitY;
                hitPt.z = probe->local.z;

                if (node->flags & COLLISION_NODE_FLAG_ROTATED) {
                    BuildNodeLocalToWorldMtx(mtx.m, node);
                    TransformPoint(&hitPt, &hitPt, mtx.m);
                } else {
                    AddVecInPlace(&hitPt, &node->pos);
                }

                if (hitPt.y <= probe->pos.y) {
                    probe->floorY = hitPt.y;
                    return 1;
                }
                probe->ceilY = hitPt.y;
                return 2;
            }
        }
    }

    return 0;
}

/* Conservative upper bound on a single convex face's own vertex count -
 * retail reserves this as a fixed-size stack scratch array (real size not
 * independently re-derived from the 0x250-byte frame), sized generously
 * since every real level face is a small polygon (<=12 verts observed). */
#define kMaxFaceVerts 29

/**
 * @note Address: 0x800AFFB4
 * @note Size: 0x3D0
 * @note Match: 69.29% (fuzzy)
 *
 * Real confirmed signature: only `out` is read - the incoming `x` (r4) is
 * overwritten with `g_scene` before ever being read, confirmed via
 * this function's own ground-truth disasm (the entry block's `mr r30,r3`
 * happens BEFORE `lwz r4, g_scene@sda21`, but r4's incoming value
 * is never otherwise touched). Re-verified independently (2026-09-18) by
 * disassembling real call sites in build/orig_main.dol: e.g.
 * UpdateSwingCorridorMovementState.c's own 0x80019368 call genuinely loads
 * BOTH r4 and r5 right before the `bl` from a dedicated 3-word copy (a
 * real, deliberate 3-arg call), while UpdateYBlendMovementState.c's own
 * 0x8001b998 call only deliberately sets r3/r4 - r5 there is leftover
 * residue from an unrelated preceding store, not a genuine 3rd argument.
 * Since the callee ignores r4 unconditionally, both shapes are harmless.
 *
 * Every real caller across this cluster (game/UpdateCorridorFollowMovementState.c,
 * game/UpdateYWindowMovementState.c, game/fn_80018320.c - all 3 already
 * matching this file's own real 2-arg `(void *out, s32 x)` signature -
 * plus game/UpdateYBlendMovementState.c [2 args, dead 2nd], and
 * game/UpdateSwingRotationMovementState.c/game/UpdateSwingCorridorMovementState.c/
 * game/UpdateCorridorFallbackSearchMovementState.c [each a real, deliberate
 * 3-arg call at that call site]) declares its own extern with a
 * genuinely-K&R-mismatched arg count/type - each caller's own real
 * 2nd/3rd-arg expression is left as-is per this project's established
 * practice for a benign K&R-unchecked-prototype mismatch. This can't be
 * collapsed into one shared ANSI-prototyped header: a real prototype
 * would hard-reject the 3-arg call sites, and trimming their genuinely
 * retail-present 3rd-argument register setup down to 2 args purely to fit
 * one header would regress those NonMatching files away from retail's own
 * real compiled bytes for no functional gain. game/DispatchActorMovementState.c
 * previously also declared this extern (3-arg, wrong `f32` return type)
 * but never actually called it - confirmed dead/unused and removed
 * entirely rather than reconciled.
 *
 * Walks the real `CollisionNode *` list rooted at `g_scene->field0x14`
 * (a THIRD, distinct list from `poolNodeListHead`/`field0x18` - see
 * include/game/Scene.h's own updated comment; every one of this
 * list's own node fields - `next`/`flags`/`shapeIndex`/`extentMin`/
 * `extentMax`/`pos` - matches the already-confirmed `CollisionNode` shape
 * exactly, cross-checked instruction-by-instruction). For each node,
 * transforms `out+4` (a caller-owned Vec3 input position - the SAME
 * scratch-record aliasing already documented by
 * game/UpdateCorridorFollowMovementState.c's own top comment) into the
 * node's local space (or a plain delta when the node has no rotation),
 * and tests the local X/Z against the node's own footprint AABB
 * (`extentMin.x/extentMax.x`, `extentMin.z/extentMax.z` - Y is NOT
 * tested here, unlike game/TestVerticalProbeVsCollisionNode.c's own AABB test).
 *
 * On an AABB hit, looks up the node's shape and, if it is a collision
 * face mesh (SHAPE_RECORD_DISABLED set), walks its vertex/plane-normal/
 * polygon-index arrays (same ShapeFaceMesh layout as
 * game/TestPointInsideConvexFaceRegion.c). For each
 * face, tests the local (x,z) point against every edge of that face's own
 * polygon via a 2D cross product (same half-plane convention as
 * game/TestPointInsideConvexFaceRegion.c's own dot-product test: the point
 * must stay on the "inside" side of every edge) while also tracking the
 * nearest vertex (squared XZ distance) as a fallback anchor. The first
 * face where every edge passes computes a ground height via that face's
 * own plane equation (`height = anchor.y - (normal.x*(x-anchor.x) +
 * normal.z*(z-anchor.z)) / normal.y`, anchor = the nearest vertex found),
 * copies the face's own plane-normal Vec3 VERBATIM into `out+0x34/0x38/
 * 0x3c` (confirmed via full instruction cross-check - NOT the computed
 * world-space hit point, which is a separate stack-local temporary the
 * caller never receives; a likely-unread field, but reproduced exactly as
 * retail does it since no landed caller currently touches these bytes),
 * transforms the local (x,height,z) point back to world space (or adds
 * the node's own `pos` directly when unrotated), stores the matching
 * `CollisionNode *` into `out+0x30`, and - critically - RETURNS
 * IMMEDIATELY on this very first (node, face) match found across the
 * WHOLE list (confirmed via the unconditional `b` right after the
 * `out->0x30` store) - so `out+0x1c` (ceiling) and `out+0x24` (floor)
 * can NEVER both be populated by one real call (any caller's own
 * "band == 3" switch case is therefore unreachable dead code from this
 * callee's side, not something to "fix" in those caller files).
 *
 * Whichever of the two the found match's own world height falls into -
 * `<=` the input position's own Y (`out+8`, floor) or `>` it (ceiling) -
 * gets written into `out+0x24`/`out+0x1c` respectively (both against a
 * FLT_MAX/-FLT_MAX "not found" sentinel comparison that's essentially
 * always true for a real height - kept faithfully anyway). If NO node in
 * the whole list produces a match, both fields keep their sentinel
 * values and the function returns 0. Return value is a bitmask: bit 0x1
 * if the floor field was populated, bit 0x2 if the ceiling field was.
 *
 * All 3 Gekko paired-single islands (the initial local-delta subtract,
 * the per-edge cross-product/distance test, and the final world-space
 * reconstruction add) are real SIMD retail code m2c can't decode; the
 * edge/distance one is re-expressed here as plain scalar C fed by a
 * faithful register-level asm extraction of the 2 paired subtracts
 * (mathematically identical, not yet re-verified against a byte-exact
 * retail schedule) rather than a full instruction-for-instruction asm
 * transcription, and the plane-height calc (originally 2 paired loads
 * + ps_mul/ps_madd/ps_sum0) is written as plain scalar loads/arithmetic -
 * both are "right shape first" NonMatching choices, not confirmed-exact
 * codegen. `kMaxFaceVerts` (29) was reverse-derived by shrinking the
 * scratch array until the emitted `subfic r11,r11,-N` prologue constant
 * matched retail's real -0x250 exactly (confirmed 8-byte-alignment
 * dynamic-realignment prologue, same technique as
 * game/TestPointInsideConvexFaceRegion.c's own `mtx` alignment fix) -
 * frame layout is now byte-identical, real fixed count still unconfirmed.
 * 66.75% fuzzy (per `ninja build/GKREB2/report.json`): control flow,
 * field offsets and struct reuse are confirmed correct end-to-end (nearly
 * every real branch/call appears in the SAME order as retail per a full
 * objdiff-cli instruction diff) - the residual is almost entirely
 * register choice, plus one real structural gap: retail keeps the
 * interpolated height alive in a 3rd callee-saved FPR (f29, alongside
 * floor/ceil's f30/f31) across the `BuildNodeLocalToWorldMtx`/
 * `TransformPoint` pair, where this version round-trips it through a
 * stack local instead - promoting it to a genuinely call-spanning local
 * (rather than storing into `hitLocal` before the call) is the likely
 * next lever, not yet tried.
 */
s32 fn_800AFFB4(void *out, s32 unused, s32 x) {
    u8 *o = (u8 *) out;
    CollisionNode *node = g_scene->field0x14;
    f32 floorHeight = -3.4028235e+38f;
    f32 ceilHeight = 3.4028235e+38f;
    s32 result;

    for (; node != NULL; node = node->next) {
        f32 pt[3]; /* pt[0]=local/delta X, pt[2]=local/delta Z; pt[1] never read */

        if (node->flags & COLLISION_NODE_FLAG_ROTATED) {
            AlignedMtx44 mtx;
            BuildNodeWorldToLocalMtx(mtx.m, node);
            TransformPoint(pt, o + 4, mtx.m);
        } else {
            register f32 *a = (f32 *) (o + 4);
            register f32 *b = &node->pos.x;
            register f32 *dst = pt;
            ASM {
                psq_l f3, 0x0(a), 0, 0
                psq_l f1, 0x0(b), 0, 0
                psq_l f2, 0x8(a), 1, 0
                psq_l f0, 0x8(b), 1, 0
                ps_sub f3, f3, f1
                ps_sub f2, f2, f0
                psq_st f3, 0x0(dst), 0, 0
                psq_st f2, 0x8(dst), 1, 0
            }
        }

        if (node->extentMin.x <= pt[0] && node->extentMax.x >= pt[0] &&
            node->extentMin.z <= pt[2] && node->extentMax.z >= pt[2]) {
            ShapeRecord *shape = *(ShapeRecord **) ((u8 *) g_scene->shapeTable + (node->shapeIndex + 1) * 8);

            if (shape->flags & SHAPE_RECORD_DISABLED) {
                Vec *vertices = shape->faceMesh.vertices;
                Vec *faceNormal = vertices + shape->faceMesh.vertexCount;
                u16 *poly = (u16 *) (faceNormal + shape->faceMesh.normalCount);
                s32 numFaces = shape->faceMesh.faceCount;
                s32 faceIdx;

                for (faceIdx = 0; faceIdx < numFaces; faceIdx++) {
                    u16 count = poly[0];
                    u16 *idxList = poly + 1;
                    f32 scratch[kMaxFaceVerts][3];
                    s32 bestIdx = 0;
                    f32 bestDistSq = 3.4028235e+38f;
                    s32 aborted = 0;

                    if ((s32) count > 0) {
                        u16 lastIdx = idxList[count - 1];
                        s32 k;

                        *(u32 *) &scratch[count - 1][0] = *(u32 *) &vertices[lastIdx].x;
                        *(u32 *) &scratch[count - 1][1] = *(u32 *) &vertices[lastIdx].y;
                        *(u32 *) &scratch[count - 1][2] = *(u32 *) &vertices[lastIdx].z;

                        for (k = 0; k < (s32) count; k++) {
                            f32 *prev = scratch[(k == 0) ? (count - 1) : (k - 1)];
                            f32 *cur = scratch[k];
                            f32 dPX, dPZ, edgeX, edgeZ, cross, distSq;
                            u16 curIdx = idxList[k];

                            *(u32 *) &cur[0] = *(u32 *) &vertices[curIdx].x;
                            *(u32 *) &cur[1] = *(u32 *) &vertices[curIdx].y;
                            *(u32 *) &cur[2] = *(u32 *) &vertices[curIdx].z;

                            {
                                register f32 *pTest = pt;
                                register f32 *pPrev = prev;
                                register f32 *pCur = cur;
                                register f32 rDPX, rDPZ, rEdgeX, rEdgeZ;
                                ASM {
                                    psq_l f6, 0x8(pTest), 1, 0
                                    psq_l f7, 0x0(pTest), 1, 0
                                    psq_l f1, 0x0(pPrev), 1, 0
                                    psq_l f2, 0x0(pCur), 1, 0
                                    psq_l f0, 0x8(pPrev), 1, 0
                                    ps_sub f7, f7, f1
                                    psq_l f3, 0x8(pCur), 1, 0
                                    ps_sub f2, f2, f1
                                    ps_sub f6, f6, f0
                                    ps_sub f3, f3, f0
                                    fmr rDPX, f7
                                    fmr rEdgeX, f2
                                    fmr rDPZ, f6
                                    fmr rEdgeZ, f3
                                }
                                dPX = rDPX;
                                dPZ = rDPZ;
                                edgeX = rEdgeX;
                                edgeZ = rEdgeZ;
                            }

                            cross = edgeX * dPZ - edgeZ * dPX;
                            if (cross > 0.0f) {
                                aborted = 1;
                                break;
                            }

                            distSq = dPX * dPX + dPZ * dPZ;
                            if (distSq < bestDistSq) {
                                bestDistSq = distSq;
                                bestIdx = k;
                            }
                        }
                    }

                    if (!aborted) {
                        f32 *anchor = scratch[bestIdx];
                        f32 nx = faceNormal->x;
                        f32 ny = faceNormal->y;
                        f32 nz = faceNormal->z;
                        f32 h = anchor[1] - (nx * (pt[0] - anchor[0]) + nz * (pt[2] - anchor[2])) / ny;
                        f32 hitLocal[3];
                        f32 worldY;

                        /* Confirmed verbatim: the face's own plane-normal
                         * Vec3, NOT a hit position - see this file's own
                         * top comment. */
                        *(u32 *) (o + 0x34) = *(u32 *) &faceNormal->x;
                        *(u32 *) (o + 0x38) = *(u32 *) &faceNormal->y;
                        *(u32 *) (o + 0x3c) = *(u32 *) &faceNormal->z;

                        hitLocal[0] = pt[0];
                        hitLocal[1] = h;
                        hitLocal[2] = pt[2];

                        if (node->flags & COLLISION_NODE_FLAG_ROTATED) {
                            AlignedMtx44 mtx2;
                            BuildNodeLocalToWorldMtx(mtx2.m, node);
                            TransformPoint(hitLocal, hitLocal, mtx2.m);
                        } else {
                            register f32 *a = hitLocal;
                            register f32 *b = &node->pos.x;
                            register f32 *dst = hitLocal;
                            ASM {
                                psq_l f3, 0x0(a), 0, 0
                                psq_l f1, 0x0(b), 0, 0
                                psq_l f2, 0x8(a), 1, 0
                                psq_l f0, 0x8(b), 1, 0
                                ps_add f3, f3, f1
                                ps_add f2, f2, f0
                                psq_st f3, 0x0(dst), 0, 0
                                psq_st f2, 0x8(dst), 1, 0
                            }
                        }

                        worldY = hitLocal[1];
                        if (worldY <= *(f32 *) (o + 8)) {
                            if (worldY > -3.4028235e+38f) {
                                floorHeight = worldY;
                            }
                        } else {
                            if (worldY < 3.4028235e+38f) {
                                ceilHeight = worldY;
                            }
                        }

                        *(void **) (o + 0x30) = node;
                        goto found;
                    }

                    poly += count + 1;
                    faceNormal++;
                }
            }
        }
    }

found:
    result = 0;
    *(f32 *) (o + 0x24) = floorHeight;
    if (floorHeight > -3.4028235e+38f) {
        result |= 1;
    }
    *(f32 *) (o + 0x1c) = ceilHeight;
    if (ceilHeight < 3.4028235e+38f) {
        result |= 2;
    }
    return result;
}

/**
 * @note Address: 0x800B0384
 * @note Size: 0x504
 *
 * Finds the surfaces above and below `probe->pos` across both of g_scene's
 * detached collision-node lists (field0x18, then field0x14). For each node
 * whose XZ footprint contains the node-local query point, it tests the
 * point against each face of the node's collision mesh, and the first face
 * hit gives a height. Flag-0x800 nodes feed the platform tracker (nearest
 * above, else nearest below), flag-0x400 nodes and plain nodes feed the
 * floor and ceiling trackers. Returns bit 0 for a floor, bit 1 for a
 * ceiling and bit 2 for a platform, writing each height into `probe`.
 *
 * NonMatching: register numbering only (inside ProjectOntoFace).
 */
s32 fn_800B0384(GroundProbe *probe) {
    f32 hitY;
    f32 floorY;
    f32 ceilY;
    f32 platformBelowY;
    f32 platformAboveY;
    CollisionNode *node;
    s32 listPhase;
    s32 bits;

    platformBelowY = -3.4028235e+38f;
    platformAboveY = 3.4028235e+38f;
    floorY = platformBelowY;
    ceilY = platformAboveY;
    listPhase = 0;
    node = g_scene->field0x18;

    for (;;) {
        while (node != NULL) {
            Vec hitPt;
            Vec local;
            AlignedMtx44 mtx;

            if (node->flags & COLLISION_NODE_FLAG_ROTATED) {
                BuildNodeWorldToLocalMtx(mtx.m, node);
                TransformPoint(&local, &probe->pos, mtx.m);
            } else {
                SubVec(&local, &probe->pos, &node->pos);
            }

            if (!(node->extentMin.x > local.x || node->extentMax.x < local.x ||
                  node->extentMin.z > local.z || node->extentMax.z < local.z)) {
                ShapeRecord *shape = g_scene->shapeTable->entries[node->shapeIndex].shape;

                if (shape->flags & SHAPE_RECORD_DISABLED) {
                    u16 *faceStream;
                    s32 fi;
                    Vec *vtxTable;
                    Vec *planeTable;

                    vtxTable = shape->faceMesh.vertices;
                    planeTable = vtxTable + shape->faceMesh.vertexCount;
                    faceStream = (u16 *) (planeTable + shape->faceMesh.normalCount);

                    for (fi = 0; fi < shape->faceMesh.faceCount;
                         fi++, planeTable++, faceStream += faceStream[0] + 1) {
                        if (ProjectOntoFace(&local, vtxTable, planeTable, faceStream, &hitY)) {
                            probe->normal = *planeTable;
                            hitPt.x = local.x;
                            hitPt.y = hitY;
                            hitPt.z = local.z;

                            if (node->flags & COLLISION_NODE_FLAG_ROTATED) {
                                BuildNodeLocalToWorldMtx(mtx.m, node);
                                TransformPoint(&hitPt, &hitPt, mtx.m);
                            } else {
                                AddVecInPlace(&hitPt, &node->pos);
                            }

                            if (node->flags & 0x800) {
                                if (hitPt.y <= probe->pos.y) {
                                    if (platformBelowY < hitPt.y) {
                                        platformBelowY = hitPt.y;
                                        probe->platformNode = node;
                                    }
                                } else if (platformAboveY > hitPt.y) {
                                    platformAboveY = hitPt.y;
                                    probe->platformNode = node;
                                }
                            } else if (node->flags & 0x400) {
                                if (hitPt.y > probe->pos.y) {
                                    if (ceilY > hitPt.y) {
                                        ceilY = hitPt.y;
                                        probe->ceilNode = node;
                                    }
                                } else if (floorY > hitPt.y) {
                                    floorY = hitPt.y;
                                    probe->floorNode = node;
                                } else if (ceilY < 3.4028235e+38f) {
                                    ceilY = 3.4028235e+38f;
                                    floorY = hitPt.y;
                                    probe->floorNode = node;
                                } else if (floorY == -3.4028235e+38f) {
                                    floorY = hitPt.y;
                                    probe->floorNode = node;
                                }
                            } else {
                                if (hitPt.y <= probe->pos.y) {
                                    if (floorY < hitPt.y) {
                                        floorY = hitPt.y;
                                        probe->floorNode = node;
                                    }
                                } else if (ceilY > hitPt.y) {
                                    ceilY = hitPt.y;
                                    probe->ceilNode = node;
                                }
                            }
                            break;
                        }
                    }
                }
            }

            node = node->next;
        }

        if (listPhase == 0) {
            listPhase = 1;
            node = g_scene->field0x14;
            if (node != NULL) {
                continue;
            }
        }
        break;
    }

    bits = 0;
    probe->floorY = floorY;
    if (floorY > -3.4028235e+38f) {
        bits |= 1;
    }
    probe->ceilY = ceilY;
    if (ceilY < 3.4028235e+38f) {
        bits |= 2;
    }
    if (platformAboveY < 3.4028235e+38f) {
        probe->platformY = platformAboveY;
        return bits | 4;
    }
    if (platformBelowY > -3.4028235e+38f) {
        probe->platformY = platformBelowY;
        return bits | 4;
    }
    probe->platformY = -3.4028235e+38f;
    return bits;
}

/**
 * @note Address: 0x800B0888
 * @note Size: 0x60
 *
 * The texture binding of the `index`-th primitive of `node`'s shape, or -1
 * if the node has no shape or the shape has fewer primitives. The world hub
 * uses it to find which texture a placed hub object's primitive shows.
 */
s32 GetNodePrimitiveTextureId(CollisionNode *node, s32 index) {
    ShapeRecord *shape = g_scene->shapeTable->entries[node->shapeIndex].shape;

    if (shape != NULL) {
        ShapePrimitive *prim = &shape->firstPrimitive;
        s32 i;

        for (i = 0; i < shape->primitiveCount; i++) {
            if (i == index) {
                return prim->textureId;
            }
            prim = NextShapePrimitive(prim);
        }
    }
    return -1;
}
