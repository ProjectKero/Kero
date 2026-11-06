#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <float.h>
#include <stddef.h>

#include "game/GroundHeightProbes.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/ModelNodeDraw.h"
#include "game/Mtx44.h"
#include "game/AlignedMtx44.h"
#include "game/PsVec.h"
#include "game/GroundProbe.h"
#include "game/ShapeRecord.h"
#include "game/ActorShape.h"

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
    f32 minDistSq = FLT_MAX;
    Vec scratch[32];
    f32 ez;
    f32 d;
    f32 dz;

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
        ez = edge.z;
        ez = -ez;
        dz = v.z;
        if (ez * (d = v.x) + edge.x * dz > 0.0f) {
            return FALSE;
        }
        distSq = dz * dz + d * d;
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
 * @note Address: 0x800B0888
 * @note Size: 0x60
 * @note Match: 100%
 *
 * The texture binding of the `index`-th primitive of `node`'s shape, or -1
 * if the node has no shape or the shape has fewer primitives. The world hub
 * uses it to find which texture a placed hub object's primitive shows.
 */
s32 GetNodePrimitiveTextureId(Actor *node, s32 index) {
    ShapeRecord *shape = GetActorShape(node);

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

/**
 * @note Address: 0x800B0384
 * @note Size: 0x504
 * @note Match: 100%
 *
 * Finds the surfaces above and below `probe->pos` across both of g_scene's
 * detached collision-node lists (detachedTableNodes, then detachedLiquids). For each node
 * whose XZ footprint contains the node-local query point, it tests the
 * point against each face of the node's collision mesh, and the first face
 * hit gives a height. Flag-0x800 nodes feed the platform tracker (nearest
 * above, else nearest below), flag-0x400 nodes and plain nodes feed the
 * floor and ceiling trackers. Returns bit 0 for a floor, bit 1 for a
 * ceiling and bit 2 for a platform, writing each height into `probe`.
 */
s32 FindSurfacesAboveAndBelow(GroundProbe *probe) {
    f32 hitY;
    f32 floorY;
    f32 ceilY;
    f32 platformBelowY;
    f32 platformAboveY;
    Actor *node;
    s32 listPhase;
    s32 bits;

    platformBelowY = -FLT_MAX;
    platformAboveY = FLT_MAX;
    floorY = platformBelowY;
    ceilY = platformAboveY;
    listPhase = 0;
    node = g_scene->detachedTableNodes;

    for (;;) {
        while (node != NULL) {
            Vec hitPt;
            Vec local;
            AlignedMtx44 mtx;

            if (node->flags & ACTOR_FLAG_ROTATED) {
                BuildNodeWorldToLocalMtx(mtx.m, node);
                TransformPoint(&local, &probe->pos, mtx.m);
            } else {
                SubVec(&local, &probe->pos, &node->pos);
            }

            if (!(node->extentMin.x > local.x || node->extentMax.x < local.x ||
                  node->extentMin.z > local.z || node->extentMax.z < local.z)) {
                s32 fi;
                u16 *faceStream;
                ShapeRecord *shape = g_scene->shapeTable->entries[node->shapeIndex].shape;

                if (shape->flags & SHAPE_RECORD_COLLISION_MESH) {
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

                            if (node->flags & ACTOR_FLAG_ROTATED) {
                                BuildNodeLocalToWorldMtx(mtx.m, node);
                                TransformPoint(&hitPt, &hitPt, mtx.m);
                            } else {
                                AddVecInPlace(&hitPt, &node->pos);
                            }

                            if (node->flags & ACTOR_FLAG_LIQUID) {
                                if (hitPt.y <= probe->pos.y) {
                                    if (platformBelowY < hitPt.y) {
                                        platformBelowY = hitPt.y;
                                        probe->liquidNode = node;
                                    }
                                } else if (platformAboveY > hitPt.y) {
                                    platformAboveY = hitPt.y;
                                    probe->liquidNode = node;
                                }
                            } else if (node->flags & ACTOR_FLAG_CEILING_ONLY) {
                                if (hitPt.y > probe->pos.y) {
                                    if (ceilY > hitPt.y) {
                                        ceilY = hitPt.y;
                                        probe->ceilNode = node;
                                    }
                                } else if (floorY > hitPt.y) {
                                    floorY = hitPt.y;
                                    probe->floorNode = node;
                                } else if (ceilY < FLT_MAX) {
                                    ceilY = FLT_MAX;
                                    floorY = hitPt.y;
                                    probe->floorNode = node;
                                } else if (floorY == -FLT_MAX) {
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
            node = g_scene->detachedLiquids;
            if (node != NULL) {
                continue;
            }
        }
        break;
    }

    bits = 0;
    probe->floorY = floorY;
    if (floorY > -FLT_MAX) {
        bits |= GROUND_PROBE_FLOOR;
    }
    probe->ceilY = ceilY;
    if (ceilY < FLT_MAX) {
        bits |= GROUND_PROBE_CEILING;
    }
    if (platformAboveY < FLT_MAX) {
        probe->liquidY = platformAboveY;
        return bits | GROUND_PROBE_LIQUID;
    }
    if (platformBelowY > -FLT_MAX) {
        probe->liquidY = platformBelowY;
        return bits | GROUND_PROBE_LIQUID;
    }
    probe->liquidY = -FLT_MAX;
    return bits;
}

/**
 * @note Address: 0x800AFFB4
 * @note Size: 0x3D0
 * @note Match: 100%
 *
 * Finds the liquid surface at `pos`: the one-hit variant of
 * FindSurfacesAboveAndBelow over g_scene's detachedLiquids list only. The
 * first liquid face found under or over `pos` ends the search. Its height goes
 * to the probe's floor (bit 0 of the result) when at or below `pos`, else to
 * its ceiling (bit 1: `pos` is under the surface), and the node to
 * `liquidNode`.
 */
s32 FindLiquidSurface(GroundProbe *probe) {
    f32 hitY;
    f32 floorY;
    f32 ceilY;
    Actor *node;
    s32 bits;

    floorY = -FLT_MAX;
    node = g_scene->detachedLiquids;
    ceilY = FLT_MAX;

    for (; node != NULL; node = node->next) {
        Vec hitPt;
        Vec local;
        AlignedMtx44 mtx;

        if (node->flags & ACTOR_FLAG_ROTATED) {
            BuildNodeWorldToLocalMtx(mtx.m, node);
            TransformPoint(&local, &probe->pos, mtx.m);
        } else {
            SubVec(&local, &probe->pos, &node->pos);
        }

        if (!(node->extentMin.x > local.x || node->extentMax.x < local.x ||
              node->extentMin.z > local.z || node->extentMax.z < local.z)) {
            s32 fi;
            u16 *faceStream;
            ShapeRecord *shape = g_scene->shapeTable->entries[node->shapeIndex].shape;

            if (shape->flags & SHAPE_RECORD_COLLISION_MESH) {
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

                        if (node->flags & ACTOR_FLAG_ROTATED) {
                            BuildNodeLocalToWorldMtx(mtx.m, node);
                            TransformPoint(&hitPt, &hitPt, mtx.m);
                        } else {
                            AddVecInPlace(&hitPt, &node->pos);
                        }

                        if (hitPt.y <= probe->pos.y) {
                            if (-FLT_MAX < hitPt.y) {
                                floorY = hitPt.y;
                            }
                        } else if (FLT_MAX > hitPt.y) {
                            ceilY = hitPt.y;
                        }

                        probe->liquidNode = node;
                        goto found;
                    }
                }
            }
        }
    }

found:
    bits = 0;
    probe->floorY = floorY;
    if (floorY > -FLT_MAX) {
        bits |= GROUND_PROBE_FLOOR;
    }
    probe->ceilY = ceilY;
    if (ceilY < FLT_MAX) {
        bits |= GROUND_PROBE_CEILING;
    }
    return bits;
}

/**
 * @note Address: 0x800AFC50
 * @note Size: 0x364
 * @note Match: 100%
 *
 * Probes one collision node (`probe->node`) straight down/up through
 * `probe->pos`. Converts the point to node-local space into `probe->local`,
 * rejects it outside the node's XZ footprint, then tests it against each
 * face of the node's collision mesh. The first face hit stores its normal
 * and index; its height, back in world space, goes to `probe->floorY` and
 * returns GROUND_PROBE_FLOOR when at or below the point, else to `probe->ceilY`
 * and returns GROUND_PROBE_CEILING. Returns 0 when nothing is hit.
 */
s32 ProbeNodeGroundHeight(GroundProbe *probe) {
    Actor *node = probe->node;
    AlignedMtx44 mtx;
    ShapeRecord *shape;
    Vec *planeTable;
    u16 *faceStream;
    s32 fi;
    Vec *vtxTable;

    if (node->flags & ACTOR_FLAG_ROTATED) {
        BuildNodeWorldToLocalMtx(mtx.m, node);
        TransformPoint(&probe->local, &probe->pos, mtx.m);
    } else {
        SubVec(&probe->local, &probe->pos, &node->pos);
    }

    if (node->extentMin.x > probe->local.x || node->extentMax.x < probe->local.x ||
        node->extentMin.z > probe->local.z || node->extentMax.z < probe->local.z) {
        return 0;
    }

    shape = GetActorShape(node);
    if (shape->flags & SHAPE_RECORD_COLLISION_MESH) {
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

                if (node->flags & ACTOR_FLAG_ROTATED) {
                    BuildNodeLocalToWorldMtx(mtx.m, node);
                    TransformPoint(&hitPt, &hitPt, mtx.m);
                } else {
                    AddVecInPlace(&hitPt, &node->pos);
                }

                if (hitPt.y <= probe->pos.y) {
                    probe->floorY = hitPt.y;
                    return GROUND_PROBE_FLOOR;
                }
                probe->ceilY = hitPt.y;
                return GROUND_PROBE_CEILING;
            }
        }
    }

    return 0;
}
