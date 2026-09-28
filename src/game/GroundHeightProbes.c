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

/**
 * @note Address: 0x800AFFB4
 * @note Size: 0x3D0
 *
 * The one-hit variant of fn_800B0384 over g_scene's field0x14 list only:
 * the first face hit under or over `pos` ends the search. Its height goes
 * to the probe's floor (bit 0 of the result) when at or below `pos`, else
 * to its ceiling (bit 1), and the node to `platformNode`.
 *
 * `out` is a GroundProbe. `unused` and `x` are never read (r4 is
 * overwritten before any use); some callers still load both registers.
 *
 * NonMatching: register numbering only (inside ProjectOntoFace).
 */
s32 fn_800AFFB4(void *out, s32 unused, s32 x) {
    GroundProbe *probe = out;
    f32 hitY;
    f32 floorY;
    f32 ceilY;
    CollisionNode *node;
    s32 bits;

    floorY = -3.4028235e+38f;
    node = g_scene->field0x14;
    ceilY = 3.4028235e+38f;

    for (; node != NULL; node = node->next) {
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

                        if (hitPt.y <= probe->pos.y) {
                            if (-3.4028235e+38f < hitPt.y) {
                                floorY = hitPt.y;
                            }
                        } else if (3.4028235e+38f > hitPt.y) {
                            ceilY = hitPt.y;
                        }

                        probe->platformNode = node;
                        goto found;
                    }
                }
            }
        }
    }

found:
    bits = 0;
    probe->floorY = floorY;
    if (floorY > -3.4028235e+38f) {
        bits |= 1;
    }
    probe->ceilY = ceilY;
    if (ceilY < 3.4028235e+38f) {
        bits |= 2;
    }
    return bits;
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
