#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <float.h>
#include <stddef.h>

#include "game/OctreeCollision.h"
#include "game/OctreeNode.h"
#include "game/PlaneOutcode.h"
#include "game/SceneCamera.h"
#include "game/IndexedElementArray.h"
#include "game/Vec3Math.h"
#include "game/PsVec.h"
#include "game/fabsf.h"
#include "game/Actor.h"
#include "game/AsmQualifier.h"

Plane g_octreeHitPlane;

/* The two axes a face is projected onto when its normal's largest
 * component is along axis i: sAxisPairs[i]. A face whose normal points
 * down that axis uses the pair swapped, keeping the winding. */
static u8 sAxisPairs[3][2] = {{2, 1}, {0, 2}, {1, 0}};

typedef struct Point2 {
    f32 x, y;
} Point2;

/* A visible face as AppendVisibleMeshFaces appends it to its output
 * array: the vertex count (3 or 4), then the vertices. */
typedef struct MeshFaceRecord {
    s32 vertexCount;
    ClipVertex verts[4];
} MeshFaceRecord;

/* Barycentric coordinates of `p` along the triangle edges `e1` and `e2`,
 * all three relative to the triangle's first vertex. */
static inline void GetBarycentric(Vec *p, Vec *e1, Vec *e2, f32 *u, f32 *v) {
    f32 d12 = DotVec(e1, e2);
    f32 d22 = DotVec(e2, e2);
    f32 d11 = DotVec(e1, e1);
    f32 dp2 = DotVec(p, e2);
    f32 dp1 = DotVec(p, e1);
    *u = (1.0f / (d12 * d12 - d11 * d22)) * (d12 * dp2 - d22 * dp1);
    *v = (1.0f / (d12 * d12 - d11 * d22)) * (d12 * dp1 - d11 * dp2);
}

/* Copies `src`'s position and normal into the clip vertex `dst`. */
static inline void SetClipVertex(ClipVertex *dst, OctreeVertex *src) {
    dst->pos = src->pos;
    dst->normal = src->normal;
}

/* Whether `p` lies inside the convex polygon `verts` (`count` vertices),
 * both projected onto the two axes along which the polygon's `normal` is
 * smallest (the 2D cross product of every edge with `p` must not exceed
 * 1e-7). */
static inline BOOL IsInsidePolygon(Vec *normal, Vec *p, Vec **verts, s32 count) {
    f32 ax = fabsf(normal->x);
    f32 ay = fabsf(normal->y);
    f32 az = fabsf(normal->z);
    f32 *coords;
    s32 axis, a, b;
    s32 k;
    Point2 pt, prev, cur;

    if (ax > ay) {
        axis = (ax > az) ? 0 : 2;
    } else {
        axis = (ay > az) ? 1 : 2;
    }
    if (((f32 *) normal)[axis] > 0.0f) {
        a = sAxisPairs[axis][0];
        b = sAxisPairs[axis][1];
    } else {
        a = sAxisPairs[axis][1];
        b = sAxisPairs[axis][0];
    }

    coords = &verts[count - 1]->x;
    cur.x = coords[a];
    cur.y = coords[b];
    pt.x = (&p->x)[a];
    pt.y = (&p->x)[b];
    for (k = 0; k < count; k++) {
        prev = cur;
        coords = &verts[k]->x;
        cur.x = coords[a];
        cur.y = coords[b];
        if ((cur.x - prev.x) * (pt.y - prev.y) - (cur.y - prev.y) * (pt.x - prev.x) > 1e-7f) {
            return FALSE;
        }
    }
    return TRUE;
}

/**
 * @note Address: 0x800CA1DC
 * @note Size: 0x70
 * @note Match: 100%
 *
 * AABB overlap test: `box` is a {min, max} pair. Used by
 * CollectGroundProbeLeavesInBox.
 */
inline BOOL CheckAabbOverlap(Vec *box, Vec *otherMin, Vec *otherMax) {
    if (box[0].x > otherMax->x || box[0].y > otherMax->y || box[0].z > otherMax->z || box[1].x < otherMin->x ||
        box[1].y < otherMin->y || box[1].z < otherMin->z) {
        return FALSE;
    }
    return TRUE;
}

/* Cross product of `b - a` and `pt - a` in the XZ plane: positive when
 * `pt` lies outside the edge `a`->`b`. */
static inline f32 EdgeCrossXZ(Vec *pt, Vec *a, Vec *b) {
    return (pt->z - a->z) * (b->x - a->x) - (pt->x - a->x) * (b->z - a->z);
}

/**
 * @note Address: 0x800CB8D8
 * @note Size: 0x98
 * @note Match: 100%
 *
 * Finds the ground plane under `point` (FindNearestOctreeNode). On
 * success, stores its height at `point` in `*outDist`, caches the plane
 * and kind in `root` and returns 1; returns 0 on failure.
 */
s32 FindNearestNodeAndStoreResult(OctreeRoot *root, void *point, f32 *outDist) {
    FoundNodeResult out;

    out.dist = -FLT_MAX;

    if (FindNearestOctreeNode(&root->node, point, &out) != 0) {
        *outDist = out.dist;
        root->cachedPlane.normal.x = out.found->normal.x;
        root->cachedPlane.normal.y = out.found->normal.y;
        root->cachedPlane.normal.z = out.found->normal.z;
        root->cachedPlane.d = out.found->d;
        root->cachedKind = out.kind;
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x800CB860
 * @note Size: 0x78
 * @note Match: 100%
 *
 * Finds the ground plane under `point` (FindNearestOctreeNode). On
 * success, copies it into the shared `g_octreeHitPlane` plane, caches its kind
 * in `root` and returns that plane; returns NULL on failure.
 */
Plane *FindNearestNodeAndCacheResult(OctreeRoot *root, void *point) {
    FoundNodeResult out;

    out.dist = -FLT_MAX;

    if (FindNearestOctreeNode(&root->node, point, &out) != 0) {
        Plane *found = out.found;

        g_octreeHitPlane.normal.x = found->normal.x;
        g_octreeHitPlane.normal.y = found->normal.y;
        g_octreeHitPlane.normal.z = found->normal.z;
        g_octreeHitPlane.d = found->d;
        root->cachedKind = out.kind;
        return &g_octreeHitPlane;
    }
    return NULL;
}

/**
 * @note Address: 0x800CB750
 * @note Size: 0x110
 * @note Match: 100%
 *
 * Finds, among the leaves listed from `leaves`, the ground plane whose
 * height at `ptA` (FindLeafGroundHeight) is closest to `ptA->y`. On
 * success, stores that height in `*outVal`, caches the plane and kind in
 * `root` and returns 1; otherwise returns 0.
 */
s32 FindClosestGroundPlane(OctreeRoot *root, OctreeNode *leaves, Vec *ptA, f32 *outVal) {
    OctreeNode *node = leaves;
    FoundNodeResult winner;
    s32 found = 0;

    winner.dist = -FLT_MAX;

    while (node != NULL) {
        FoundNodeResult scratch;

        if (FindLeafGroundHeight(node, ptA, &scratch) != 0) {
            if (fabsf(scratch.dist - ptA->y) < fabsf(winner.dist - ptA->y)) {
                found = 1;
                winner = scratch;
            }
        }

        node = node->next;
    }

    if (found) {
        *outVal = winner.dist;
        root->cachedPlane.normal.x = winner.found->normal.x;
        root->cachedPlane.normal.y = winner.found->normal.y;
        root->cachedPlane.normal.z = winner.found->normal.z;
        root->cachedPlane.d = winner.found->d;
        root->cachedKind = winner.kind;
        return 1;
    }

    return 0;
}

/**
 * @note Address: 0x800CB3FC
 * @note Size: 0x354
 * @note Match: 100%
 *
 * Ground height under `point` within octree leaf `leaf`: finds the first
 * upward-facing triangle (then quad) of the leaf whose XZ projection
 * contains the point, and stores its kind, its plane and the height of
 * that plane at the point in `out`. Returns 1 if one was found. A quad's
 * height uses the flat sub-triangle on the point's side of its v1-v3
 * diagonal (ComputeTriangleNormal), not the quad's averaged normal.
 */
s32 FindLeafGroundHeight(OctreeNode *leaf, Vec *point, FoundNodeResult *out) {
    OctreeVertex *vertices;
    OctreeFace *rec;
    s32 i, count;

    count = leaf->triCount;
    rec = leaf->tris;
    for (i = 0; i < count; i++, rec++) {
        Vec *v0, *v1, *v2;

        if (rec->plane.normal.y <= 0.0f) {
            continue;
        }

        vertices = leaf->vertices;
        v0 = &vertices[rec->vtxIndex[0]].pos;
        v1 = &vertices[rec->vtxIndex[1]].pos;
        v2 = &vertices[rec->vtxIndex[2]].pos;

        if (EdgeCrossXZ(point, v0, v1) > 1e-7f) {
            continue;
        }
        if (EdgeCrossXZ(point, v1, v2) > 1e-7f) {
            continue;
        }
        if (EdgeCrossXZ(point, v2, v0) > 1e-7f) {
            continue;
        }

        out->kind = rec->kind;
        out->dist = point->y - (rec->plane.d + DotVec(&rec->plane.normal, point)) / rec->plane.normal.y;
        out->found = &rec->plane;
        return 1;
    }

    count = leaf->quadCount;
    rec = leaf->quads;
    for (i = 0; i < count; i++, rec++) {
        Vec *v0, *v1, *v2, *v3;

        if (rec->plane.normal.y <= 0.0f) {
            continue;
        }

        vertices = leaf->vertices;
        v0 = &vertices[rec->vtxIndex[0]].pos;
        v1 = &vertices[rec->vtxIndex[1]].pos;
        v2 = &vertices[rec->vtxIndex[2]].pos;
        v3 = &vertices[rec->vtxIndex[3]].pos;

        if (EdgeCrossXZ(point, v0, v1) > 1e-7f) {
            continue;
        }
        if (EdgeCrossXZ(point, v1, v2) > 1e-7f) {
            continue;
        }
        if (EdgeCrossXZ(point, v2, v3) > 1e-7f) {
            continue;
        }
        if (EdgeCrossXZ(point, v3, v0) > 1e-7f) {
            continue;
        }

        {
            Vec normal;

            if (EdgeCrossXZ(point, v1, v3) < 0.0f) {
                ComputeTriangleNormal(&normal, v0, v1, v3);
            } else {
                ComputeTriangleNormal(&normal, v1, v2, v3);
            }

            out->dist = point->y - (-DotVec(&normal, v1) + DotVec(&normal, point)) / normal.y;
            out->kind = rec->kind;
            out->found = &rec->plane;
            return 1;
        }
    }

    return 0;
}

/**
 * @note Address: 0x800CAFAC
 * @note Size: 0x448
 * @note Match: 100%
 *
 * Finds the leaf node below `node` (via FindLeafGroundHeight) whose result is
 * closest in height to `point`, testing only children whose XZ extent
 * contains `point`. Returns whether one was found; `out` holds it.
 */
s32 FindNearestOctreeNode(OctreeNode *node, Vec *point, FoundNodeResult *out) {
    FoundNodeResult tmp;
    s32 found;
    s32 i;

    if (OCTREE_IS_LEAF(node)) {
        return FindLeafGroundHeight(node, point, out);
    }
    found = 0;
    tmp.dist = out->dist;
    for (i = 0; i < 8; i++) {
        OctreeNode *child = node->children[i];

        if (child != NULL && point->x >= child->min.x && point->x <= child->max.x &&
            point->z >= child->min.z && point->z <= child->max.z &&
            FindNearestOctreeNode(child, point, &tmp) && fabsf(tmp.dist - point->y) < fabsf(out->dist - point->y)) {
            found = 1;
            *out = tmp;
        }
    }
    return found;
}

/**
 * @note Address: 0x800CAEE0
 * @note Size: 0xCC
 * @note Match: 100%
 *
 * Returns 1 if the segment `ptA`->`ptB` hits a face in one of the leaves
 * listed from `leaves` (FindSegmentFaceHitInLeaf, first hit wins), caching that face's
 * plane and kind in `root` and storing the hit point in `*outHit`;
 * otherwise 0.
 */
s32 SegmentHitsLeafFaces(OctreeRoot *root, OctreeNode *leaves, Vec *ptA, Vec *ptB, Vec *outHit) {
    OctreeNode *node = leaves;
    Vec delta;

    SubVec(&delta, ptB, ptA);

    while (node != NULL) {
        OctreeFace *found = FindSegmentFaceHitInLeaf(node, ptA, &delta, outHit);

        if (found != NULL) {
            root->cachedPlane.normal.x = found->plane.normal.x;
            root->cachedPlane.normal.y = found->plane.normal.y;
            root->cachedPlane.normal.z = found->plane.normal.z;
            root->cachedPlane.d = found->plane.d;
            root->cachedKind = found->kind;
            return 1;
        }

        node = node->next;
    }

    return 0;
}

/* Points `verts` at the positions of `face`'s three vertices. */
static inline void GetFaceVertexPositions(Vec * *verts, OctreeVertex *vertices, OctreeFace *face) {
    verts[0] = &vertices[face->vtxIndex[0]].pos;
    verts[1] = &vertices[face->vtxIndex[1]].pos;
    verts[2] = &vertices[face->vtxIndex[2]].pos;
}

/**
 * @note Address: 0x800CA310
 * @note Size: 0xBD0
 * @note Match: 100%
 *
 * Returns the first face of `leaf` (triangles, then quads) that the
 * segment from `ptA` along `delta` crosses from the front, storing the
 * crossing point in `*outHit`; NULL if none. Near-parallel faces
 * (|dot(normal, delta)| < 1e-7) and crossings outside t in [0, 1] (with
 * 1e-7 slack) are skipped. A quad with `quadFallbackFlags` bit 0 that
 * fails the quad test retries as its sub-triangles (v1,v2,v3) and
 * (v3,v0,v1), each against its own ComputeTriangleNormal plane.
 */
OctreeFace *FindSegmentFaceHitInLeaf(OctreeNode *leaf, Vec *ptA, Vec *delta, Vec *outHit) {
    OctreeFace *face;
    OctreeVertex *vertices;
    Vec *verts[4];
    Vec hit;
    s32 i;

    face = leaf->tris;
    for (i = 0; i < leaf->triCount; i++, face++) {
        f32 dnd = DotVec(delta, &face->plane.normal);
        f32 t;

        if (fabsf(dnd) < 1e-7f) {
            continue;
        }
        if (dnd > 0.0f) {
            continue;
        }
        t = -(face->plane.d + DotVec(ptA, &face->plane.normal)) / dnd;
        if (t < -1e-7f) {
            continue;
        }
        if (t > 1.0000001f) {
            continue;
        }
        ScaleAddVec(&hit, delta, t, ptA);
        vertices = leaf->vertices;
        GetFaceVertexPositions(verts, vertices, face);
        if (IsInsidePolygon(&face->plane.normal, &hit, verts, 3)) {
            *outHit = hit;
            return face;
        }
    }

    face = leaf->quads;
    for (i = 0; i < leaf->quadCount; i++, face++) {
        f32 dnd = DotVec(delta, &face->plane.normal);
        f32 t;

        if (fabsf(dnd) < 1e-7f) {
            continue;
        }
        if (dnd > 0.0f) {
            continue;
        }
        t = -(face->plane.d + DotVec(ptA, &face->plane.normal)) / dnd;
        if (t < -1e-7f) {
            continue;
        }
        if (t > 1.0000001f) {
            continue;
        }
        ScaleAddVec(&hit, delta, t, ptA);
        vertices = leaf->vertices;
        GetFaceVertexPositions(verts, vertices, face);
        verts[3] = &vertices[face->vtxIndex[3]].pos;
        if (IsInsidePolygon(&face->plane.normal, &hit, verts, 4)) {
            *outHit = hit;
            return face;
        }

        if (face->quadFallbackFlags & OCTREE_FACE_QUAD_FALLBACK) {
            Vec normal;
            Vec **firstTri = &verts[1];

            ComputeTriangleNormal(&normal, verts[1], verts[2], verts[3]);
            dnd = DotVec(delta, &normal);
            if (fabsf(dnd) >= 1e-7f && dnd <= 0.0f) {
                t = -(-DotVec(&normal, verts[1]) + DotVec(ptA, &normal)) / dnd;
                if (t >= -1e-7f && t <= 1.0000001f) {
                    ScaleAddVec(&hit, delta, t, ptA);
                    if (IsInsidePolygon(&normal, &hit, firstTri, 3)) {
                        *outHit = hit;
                        return face;
                    }
                }
            }

            ComputeTriangleNormal(&normal, verts[3], verts[0], verts[1]);
            dnd = DotVec(delta, &normal);
            if (fabsf(dnd) >= 1e-7f && dnd <= 0.0f) {
                t = -(-DotVec(&normal, verts[0]) + DotVec(ptA, &normal)) / dnd;
                if (t >= -1e-7f && t <= 1.0000001f) {
                    ScaleAddVec(&hit, delta, t, ptA);
                    verts[2] = verts[3];
                    if (IsInsidePolygon(&normal, &hit, verts, 3)) {
                        *outHit = hit;
                        return face;
                    }
                }
            }
        }
    }

    return NULL;
}

/**
 * @note Address: 0x800CA24C
 * @note Size: 0xC4
 * @note Match: 100%
 *
 * Returns the list of leaves below `root` overlapping the box spanned by
 * the two points `ptA` and `ptB`, in either order.
 */
OctreeNode *CollectLeavesInBox(OctreeRoot *root, Vec *ptA, Vec *ptB) {
    Vec box[2];
    Vec *min = &box[0];
    Vec *max = &box[1];
    OctreeNode *list = NULL;

    *min = *ptA;
    *max = *ptB;
    if (min->x > max->x) {
        min->x = ptB->x;
        max->x = ptA->x;
    }
    if (min->y > max->y) {
        min->y = ptB->y;
        max->y = ptA->y;
    }
    if (min->z > max->z) {
        min->z = ptB->z;
        max->z = ptA->z;
    }
    CollectGroundProbeLeavesInBox(&root->node, box, &list);
    return list;
}

/**
 * @note Address: 0x800C9F34
 * @note Size: 0x2A8
 * @note Match: 100%
 *
 * Pushes every leaf below `node` whose box overlaps `box` onto `*listHead`
 * (linked through `next`).
 */
void CollectGroundProbeLeavesInBox(OctreeNode *node, Vec *box, OctreeNode **listHead) {
    OctreeNode *child;
    s32 i;

    for (i = 0; i < 8; i++) {
        child = node->children[i];
        if (child != NULL && CheckAabbOverlap(box, &child->min, &child->max)) {
            if (child->isLeaf != 0) {
                child->next = *listHead;
                *listHead = child;
            } else {
                CollectGroundProbeLeavesInBox(child, box, listHead);
            }
        }
    }
}

/**
 * @note Address: 0x800C99F0
 * @note Size: 0x544
 * @note Match: 100%
 *
 * Returns the face of `leaf` (triangles, then quads) nearest to `point`
 * whose plane distance beats |*outDist| and whose projection of `point`
 * onto its plane lies inside it, storing that signed distance in
 * `*outDist`. Returns NULL if none does.
 */
OctreeFace *FindNearestFaceInLeaf(OctreeNode *leaf, Vec *point, f32 *outDist) {
    f32 best = fabsf(*outDist);
    OctreeFace *found = NULL;
    Vec *verts[4];
    Vec proj;
    s32 i;
    OctreeFace *face;

    face = leaf->tris;
    for (i = 0; i < leaf->triCount; i++, face++) {
        f32 dist = face->plane.d + DotVec(&face->plane.normal, point);

        if (fabsf(dist) < best) {
            OctreeVertex *vertices = leaf->vertices;

            ScaleAddVec(&proj, &face->plane.normal, -dist, point);
            GetFaceVertexPositions(verts, vertices, face);
            if (IsInsidePolygon(&face->plane.normal, &proj, verts, 3)) {
                best = fabsf(dist);
                *outDist = dist;
                found = face;
            }
        }
    }

    face = leaf->quads;
    for (i = 0; i < leaf->quadCount; i++, face++) {
        f32 dist = face->plane.d + DotVec(&face->plane.normal, point);

        if (fabsf(dist) < best) {
            OctreeVertex *vertices = leaf->vertices;

            ScaleAddVec(&proj, &face->plane.normal, -dist, point);
            GetFaceVertexPositions(verts, vertices, face);
            verts[3] = &vertices[face->vtxIndex[3]].pos;
            if (IsInsidePolygon(&face->plane.normal, &proj, verts, 4)) {
                best = fabsf(dist);
                *outDist = dist;
                found = face;
            }
        }
    }

    return found;
}

/**
 * @note Address: 0x800C98EC
 * @note Size: 0x104
 * @note Match: 100%
 *
 * Finds the face nearest to `point` among the leaves listed from `leaves`
 * (FindNearestFaceInLeaf per leaf, smallest |distance| wins). Caches the winner's
 * plane and kind in `root` and returns the cached plane, or NULL if no
 * face qualified; `*outDist`, if given, receives the signed distance.
 */
Plane *FindNearestFaceInLeaves(OctreeRoot *root, OctreeNode *leaves, void *point, f32 *outDist) {
    OctreeNode *node = leaves;
    f32 best = FLT_MAX;

    while (node != NULL) {
        f32 dist = best;
        OctreeFace *found = FindNearestFaceInLeaf(node, point, &dist);

        if (found != NULL && fabsf(best) > fabsf(dist)) {
            best = dist;
            root->cachedPlane.normal.x = found->plane.normal.x;
            root->cachedPlane.normal.y = found->plane.normal.y;
            root->cachedPlane.normal.z = found->plane.normal.z;
            root->cachedPlane.d = found->plane.d;
            root->cachedKind = found->kind;
        }

        node = node->next;
    }

    if (best < FLT_MAX) {
        if (outDist != NULL) {
            *outDist = best;
        }
        return &root->cachedPlane;
    }
    return NULL;
}

/**
 * @note Address: 0x800C98C0
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Sets GQR6, then culls the octree.
 *
 * Asm: it writes a GQR (GQR6), a special-purpose register that C cannot
 * reach.
 */
void SetGqr6AndCullOctree(OctreeRoot *root, s32 planeCount, Plane *planes, IndexedElementArray *out) {
#ifdef __MWERKS__ // clang-format off
    asm {
        lis r7, 0x0e07
        addi r0, r7, 0x0e07
        mtspr GQR6, r0
    }
#else // clang-format on
    /* No quantization registers here: the C versions of the GQR6 loads and
     * stores (s16, scale 2^14) apply the scale themselves. */
#endif
    CullOctreeMeshFaces(&root->node, planeCount, planes, out);
}

/* The 8 corners of `node`'s box: the top face (max y) then the bottom face. */
static inline void GetNodeBoxCorners(OctreeNode *node, f32 corners[8][3]) {
    corners[0][0] = node->min.x;
    corners[0][1] = node->max.y;
    corners[0][2] = node->max.z;
    corners[1][0] = node->max.x;
    corners[1][1] = node->max.y;
    corners[1][2] = node->max.z;
    corners[2][0] = node->max.x;
    corners[2][1] = node->max.y;
    corners[2][2] = node->min.z;
    corners[3][0] = node->min.x;
    corners[3][1] = node->max.y;
    corners[3][2] = node->min.z;
    corners[4][0] = node->min.x;
    corners[4][1] = node->min.y;
    corners[4][2] = node->max.z;
    corners[5][0] = node->max.x;
    corners[5][1] = node->min.y;
    corners[5][2] = node->max.z;
    corners[6][0] = node->max.x;
    corners[6][1] = node->min.y;
    corners[6][2] = node->min.z;
    corners[7][0] = node->min.x;
    corners[7][1] = node->min.y;
    corners[7][2] = node->min.z;
}

/**
 * @note Address: 0x800C97C8
 * @note Size: 0xF8
 * @note Match: 100%
 *
 * Classifies `node`'s box against `planeCount` clip planes by outcode-
 * testing its 8 corners: 1 if every corner is inside every plane, -1 if
 * all corners are outside a common plane, 0 if the box straddles. The
 * "outside" fold is seeded with 0xF, so only planes 0-3 can produce -1.
 * Used by CullOctreeMeshFaces.
 */
s32 ClassifyBoxVsPlanes(OctreeNode *node, s32 planeCount, Plane *planes) {
    f32 corners[8][3];
    s32 i;
    s32 anyOutside;
    s32 allOutside;

    GetNodeBoxCorners(node, corners);
    allOutside = 0xF;
    anyOutside = 0;
    for (i = 0; i < 8; i++) {
        s32 code = ComputePointPlaneOutcode(corners[i], planeCount, planes);

        allOutside &= code;
        anyOutside |= code;
    }
    if (anyOutside == 0) {
        return 1;
    }
    if (allOutside != 0) {
        return -1;
    }
    return 0;
}

/* out = a + (b - a) * t with t = num / den, for both the position and the
 * GQR6-quantized s16 normal. */
static inline void LerpClipVertex(register ClipVertex *dst, register ClipVertex *a, register ClipVertex *b, f32 num, f32 den) {
#ifdef __MWERKS__ // clang-format off
    register f32 bz;
    register f32 bxy;
    register f32 t = num / den;
    register f32 az;
    register f32 axy;

    asm {
        psq_l     axy, 0(a), 0, 0
        psq_l     bxy, 0(b), 0, 0
        psq_l     az, 8(a), 1, 0
        psq_l     bz, 8(b), 1, 0
        ps_sub    bxy, bxy, axy
        ps_sub    bz, bz, az
        ps_madds0 bxy, bxy, t, axy
        ps_madds0 bz, bz, t, az
        psq_st    bxy, 0(dst), 0, 0
        psq_st    bz, 8(dst), 1, 0
        psq_l     axy, 12(a), 0, 6
        psq_l     az, 16(a), 1, 6
        psq_l     bxy, 12(b), 0, 6
        psq_l     bz, 16(b), 1, 6
        ps_sub    bxy, bxy, axy
        ps_sub    bz, bz, az
        ps_madds0 bxy, bxy, t, axy
        ps_madds0 bz, bz, t, az
        psq_st    bxy, 12(dst), 0, 6
        psq_st    bz, 16(dst), 1, 6
    }
#else // clang-format on
    f32 t = num / den;

    LerpVec(&dst->pos, &a->pos, &b->pos, t);
    LerpS16VecGQR6(&dst->normal.x, &a->normal.x, &b->normal.x, t);
#endif
}

#pragma dont_inline on
/**
 * @note Address: 0x800C9674
 * @note Size: 0x154
 * @note Match: 100%
 *
 * Sutherland-Hodgman clip of the `count`-vertex polygon `in` against one
 * plane, keeping the side where dot(pos, normal) + d >= 0. Crossing edges
 * emit a vertex lerped in position and in its s16 normal (quantized
 * through GQR6, which SetGqr6AndCullOctree sets up). Returns the vertex count
 * written to `out`.
 */
s32 ClipPolygonAgainstPlane(s32 count, ClipVertex *in, Plane *plane, ClipVertex *out) {
    s32 outCount;
    BOOL insidePrev;
    BOOL inside;
    ClipVertex *prev;
    ClipVertex *cur;
    f32 dist;
    f32 distPrev;
    s32 i;

    cur = &in[count - 1];
    /* Artificial: self-assignment, kept for register allocation. */
    plane->d = plane->d;
    dist = DotVec(&cur->pos, &plane->normal);
    distPrev = dist;
    insidePrev = plane->d + dist >= 0.0f;
    outCount = 0;

    for (i = 0; i < count; i++, in++) {
        prev = cur;
        cur = in;
        dist = DotVec(&cur->pos, &plane->normal);
        inside = plane->d + dist >= 0.0f;

        if (insidePrev) {
            *out++ = *prev;
            outCount++;
        }
        if (insidePrev != inside) {
            LerpClipVertex(out, prev, in, plane->d + distPrev, distPrev - dist);
            out++;
            outCount++;
        }
        distPrev = dist;
        insidePrev = inside;
    }
    return outCount;
}
#pragma dont_inline reset

/**
 * @note Address: 0x800C91EC
 * @note Size: 0x488
 * @note Match: 100%
 *
 * Appends every face of leaf `node` that is at least partly inside all
 * `planeCount` planes to `out`, as a vertex count followed by the face's
 * original (unclipped) vertices; stops if `out` is full. The
 * Sutherland-Hodgman clip only decides visibility. With 6 planes, a face
 * whose normal is less than 0.5 along `planes[5]`'s normal is culled
 * first; otherwise a face must face up. A face clipped below 3 vertices
 * goes straight to the next face.
 */
void AppendVisibleMeshFaces(OctreeNode *node, s32 planeCount, Plane *planes, IndexedElementArray *out) {
    ClipVertex bufB[16];
    ClipVertex bufA[16];
    MeshFaceRecord *rec;

    {
        Plane *plane;
        ClipVertex *backBuffer;
        ClipVertex *tmp;
        OctreeVertex *v0, *v1, *v2;
        s32 i, n, p;
        s32 count;
        OctreeVertex *vertices;
        OctreeFace *face;
        ClipVertex *cur, *next;

        count = node->triCount;
        if (count > 0) {
            backBuffer = bufB;
            face = node->tris;
            for (i = 0; i < count; i++, face++) {
                vertices = node->vertices;
                v0 = &vertices[face->vtxIndex[0]];
                v1 = &vertices[face->vtxIndex[1]];
                v2 = &vertices[face->vtxIndex[2]];
                if (planeCount == 6) {
                    if (DotVec(&planes[5].normal, &face->plane.normal) < 0.5f) {
                        continue;
                    }
                } else if (face->plane.normal.y <= 0.0f) {
                    continue;
                }

                cur = bufA;
                next = backBuffer;
                SetClipVertex(&cur[0], v0);
                SetClipVertex(&cur[1], v1);
                SetClipVertex(&cur[2], v2);
                n = 3;
                for (p = 0, plane = planes; p < planeCount; plane++, p++) {
                    n = ClipPolygonAgainstPlane(n, cur, plane, next);
                    if (n < 3) {
                        goto next_tri;
                    }
                    tmp = next;
                    next = cur;
                    cur = tmp;
                }
                if (n < 3) {
                    continue;
                }

                rec = AppendIndexedElementArray(out, 0x10);
                if (rec == NULL) {
                    return;
                }
                rec->vertexCount = 3;
                SetClipVertex(&rec->verts[0], v0);
                SetClipVertex(&rec->verts[1], v1);
                SetClipVertex(&rec->verts[2], v2);
            next_tri:;
            }
        }
    }

    {
        Plane *plane;
        ClipVertex *backBuffer;
        ClipVertex *tmp;
        s32 count;
        s32 i;
        OctreeVertex *v0, *v1, *v2;
        s32 n, p;
        OctreeVertex *v3;
        OctreeVertex *vertices;
        OctreeFace *face;
        ClipVertex *cur, *next;

        count = node->quadCount;
        if (count > 0) {
            backBuffer = bufB;
            face = node->quads;
            for (i = 0; i < count; i++, face++) {
                vertices = node->vertices;
                v0 = &vertices[face->vtxIndex[0]];
                v1 = &vertices[face->vtxIndex[1]];
                v2 = &vertices[face->vtxIndex[2]];
                v3 = &vertices[face->vtxIndex[3]];
                if (planeCount == 6) {
                    if (DotVec(&planes[5].normal, &face->plane.normal) < 0.5f) {
                        continue;
                    }
                } else if (face->plane.normal.y <= 0.0f) {
                    continue;
                }

                cur = bufA;
                next = backBuffer;
                SetClipVertex(&cur[0], v0);
                SetClipVertex(&cur[1], v1);
                SetClipVertex(&cur[2], v2);
                SetClipVertex(&cur[3], v3);
                n = 4;
                for (p = 0, plane = planes; p < planeCount; plane++, p++) {
                    n = ClipPolygonAgainstPlane(n, cur, plane, next);
                    if (n < 3) {
                        goto next_quad;
                    }
                    tmp = next;
                    next = cur;
                    cur = tmp;
                }
                if (n < 3) {
                    continue;
                }

                rec = AppendIndexedElementArray(out, 0x15);
                if (rec == NULL) {
                    return;
                }
                rec->vertexCount = 4;
                SetClipVertex(&rec->verts[0], v0);
                SetClipVertex(&rec->verts[1], v1);
                SetClipVertex(&rec->verts[2], v2);
                SetClipVertex(&rec->verts[3], v3);
            next_quad:;
            }
        }
    }
}

/**
 * @note Address: 0x800C7AFC
 * @note Size: 0x16F0
 * @note Match: 100%
 *
 * Appends the visible faces of every leaf below `node` whose box is not
 * fully outside the planes.
 */
void CullOctreeMeshFaces(OctreeNode *node, s32 planeCount, Plane *planes, IndexedElementArray *out) {
    OctreeNode *child;

    if (OCTREE_IS_LEAF(node)) {
        AppendVisibleMeshFaces(node, planeCount, planes, out);
        return;
    }
    if ((child = node->children[0]) != NULL && ClassifyBoxVsPlanes(child, planeCount, planes) >= 0) {
        CullOctreeMeshFaces(child, planeCount, planes, out);
    }
    if ((child = node->children[1]) != NULL && ClassifyBoxVsPlanes(child, planeCount, planes) >= 0) {
        CullOctreeMeshFaces(child, planeCount, planes, out);
    }
    if ((child = node->children[2]) != NULL && ClassifyBoxVsPlanes(child, planeCount, planes) >= 0) {
        CullOctreeMeshFaces(child, planeCount, planes, out);
    }
    if ((child = node->children[3]) != NULL && ClassifyBoxVsPlanes(child, planeCount, planes) >= 0) {
        CullOctreeMeshFaces(child, planeCount, planes, out);
    }
    if ((child = node->children[4]) != NULL && ClassifyBoxVsPlanes(child, planeCount, planes) >= 0) {
        CullOctreeMeshFaces(child, planeCount, planes, out);
    }
    if ((child = node->children[5]) != NULL && ClassifyBoxVsPlanes(child, planeCount, planes) >= 0) {
        CullOctreeMeshFaces(child, planeCount, planes, out);
    }
    if ((child = node->children[6]) != NULL && ClassifyBoxVsPlanes(child, planeCount, planes) >= 0) {
        CullOctreeMeshFaces(child, planeCount, planes, out);
    }
    if ((child = node->children[7]) != NULL && ClassifyBoxVsPlanes(child, planeCount, planes) >= 0) {
        CullOctreeMeshFaces(child, planeCount, planes, out);
    }
}

/**
 * @note Address: 0x800C7A3C
 * @note Size: 0xC0
 * @note Match: 100%
 *
 * Moves a sphere of `radius` from `pos` by `move` through the octree below
 * `root`. If it ends up penetrating any faces, stores the summed push out
 * of them in `push` and returns TRUE.
 */
BOOL PushSphereOutOfOctree(OctreeRoot *root, Vec *pos, Vec *move, Vec *push, f32 radius) {
    SphereSweep query;

    query.start = *pos;
    query.move = *move;
    AddVec(&query.end, pos, move);
    query.push.x = query.push.y = query.push.z = 0.0f;
    query.radius = radius;
    if (PushSphereOutOfOctreeNode(&root->node, &query)) {
        *push = query.push;
        return TRUE;
    }
    return FALSE;
}

/* Moves the face frame (point `p`, edges `e1`, `e2`) from corner `v0` to
 * corner `v2`, for the quad's other triangle. */
static inline void RebaseQuadFrame(Vec *p, Vec *e1, Vec *e2, Vec *v0, Vec *v1, Vec *v2, Vec *v3) {
    SubVec(e1, v1, v2);
    SubVec(e2, v3, v2);
    SubAddVec(p, v0, v2, p);
}

/**
 * @note Address: 0x800C74C8
 * @note Size: 0x574
 * @note Match: 100%
 *
 * For every face of leaf `node` the query's sphere moves toward and ends
 * up penetrating (its end point within `radius` of the face's plane, and
 * projecting inside the face), adds the push back out along the face
 * normal to `query->push`. A quad is tested as triangles (v0,v1,v3) and
 * (v2,v1,v3). Returns the number of faces hit.
 */
s32 PushSphereOutOfLeafFaces(OctreeNode *node, SphereSweep *query) {
    OctreeFace *tri;
    Vec *v0, *v1, *v2, *v3;
    s32 hits = 0;
    s32 count;
    s32 i;
    OctreeFace *quad;

    count = node->triCount;
    if (count > 0) {
        tri = node->tris;
        for (i = 0; i < count; i++, tri++) {
            f32 approach = DotVec(&tri->plane.normal, &query->move);
            f32 dist;
            f32 u, v, w;
            Vec e1, e2, p;

            if (approach > 0.0f) {
                continue;
            }
            dist = tri->plane.d + DotVec(&tri->plane.normal, &query->start);
            if (dist < 0.0f) {
                continue;
            }
            if (!(approach + dist < query->radius)) {
                continue;
            }
            dist += approach;
            v0 = &node->vertices[tri->vtxIndex[0]].pos;
            v1 = &node->vertices[tri->vtxIndex[1]].pos;
            v2 = &node->vertices[tri->vtxIndex[2]].pos;
            SubVec(&p, &query->end, v0);
            SubVec(&e1, v1, v0);
            SubVec(&e2, v2, v0);
            ScaleAddVec(&p, &tri->plane.normal, -dist, &p);
            GetBarycentric(&p, &e1, &e2, &u, &v);
            if (u < 0.0f || u > 1.0f || v < 0.0f || v > 1.0f) {
                continue;
            }
            w = 1.0f - (u + v);
            if (w < 0.0f || w > 1.0f) {
                continue;
            }
            hits++;
            ScaleAddVec(&query->push, &tri->plane.normal, query->radius - dist, &query->push);
        }
    }

    count = node->quadCount;
    if (count > 0) {
        quad = node->quads;
        for (i = 0; i < count; i++, quad++) {
            f32 approach = DotVec(&quad->plane.normal, &query->move);
            f32 dist;
            f32 u, v, w;
            Vec e1, e2, p;

            if (approach > 0.0f) {
                continue;
            }
            dist = quad->plane.d + DotVec(&quad->plane.normal, &query->start);
            if (dist < 0.0f) {
                continue;
            }
            if (!(approach + dist < query->radius)) {
                continue;
            }
            dist += approach;
            v0 = &node->vertices[quad->vtxIndex[0]].pos;
            v1 = &node->vertices[quad->vtxIndex[1]].pos;
            v2 = &node->vertices[quad->vtxIndex[2]].pos;
            v3 = &node->vertices[quad->vtxIndex[3]].pos;
            SubVec(&p, &query->end, v0);
            SubVec(&e1, v1, v0);
            SubVec(&e2, v3, v0);
            ScaleAddVec(&p, &quad->plane.normal, -dist, &p);
            GetBarycentric(&p, &e1, &e2, &u, &v);
            w = 1.0f - (u + v);
            if (u < 0.0f || u > 1.0f || v < 0.0f || v > 1.0f || w < 0.0f || w > 1.0f) {
                RebaseQuadFrame(&p, &e1, &e2, v0, v1, v2, v3);
                GetBarycentric(&p, &e1, &e2, &u, &v);
                if (u < 0.0f || u > 1.0f || v < 0.0f || v > 1.0f) {
                    continue;
                }
                w = 1.0f - (u + v);
                if (w < 0.0f || w > 1.0f) {
                    continue;
                }
            }
            hits++;
            ScaleAddVec(&query->push, &quad->plane.normal, query->radius - dist, &query->push);
        }
    }
    return hits;
}

/**
 * @note Address: 0x800C711C
 * @note Size: 0x3AC
 * @note Match: 100%
 *
 * Returns the OR of PushSphereOutOfLeafFaces over every leaf below `node`
 * whose box overlaps the sphere at the query's end point.
 */
s32 PushSphereOutOfOctreeNode(OctreeNode *node, SphereSweep *query) {
    s32 result;
    s32 i;
    f32 radius;

    if (node->isLeaf != 0) {
        return PushSphereOutOfLeafFaces(node, query);
    }
    radius = query->radius;
    result = 0;
    for (i = 0; i < 8; i++) {
        OctreeNode *child = node->children[i];

        if (child != NULL && query->end.x + radius >= child->min.x &&
            query->end.x - radius <= child->max.x &&
            query->end.y + radius >= child->min.y &&
            query->end.y - radius <= child->max.y &&
            query->end.z + radius >= child->min.z &&
            query->end.z - radius <= child->max.z) {
            result |= PushSphereOutOfOctreeNode(child, query);
        }
    }
    return result;
}

/* The five clip planes of a marker decal (x, y, z normal and distance, filled in per decal). */
f32 g_markerDecalCorners[20] = {
    0.0f, 0.0f, -1.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, -1.0f, 0.0f, 0.0f,
};

/**
 * @note Address: 0x800C6F68
 * @note Size: 0x1B4
 * @note Match: 100%
 *
 * Appends a new decal to the octree root `octree`'s fixed-capacity (64)
 * `decals` array - a NO-OP if already full. Looks up the actor `actor`'s
 * `shapeIndex` in the root's shapeTable, and the shape's first primitive's
 * textureId seeds the new decal's textureId. Allocates an
 * IndexedElementArray via CreateIndexedElementArray(4, 0x200, 0x100) -
 * same allocator/args as FlushActorMarkerQueue's own
 * `trail` local - into the decal's `vertices`.
 *
 * If that allocation succeeds, fills in the decal's 5 clip planes in
 * the shared `g_markerDecalCorners` buffer: for each fixed plane normal
 * (four sides and the floor), dots the normal against the actor's `pos`
 * and stores `radius - dot` as the plane's distance. Hands that buffer to SetGqr6AndCullOctree (4 arguments) along
 * with the slot's own vertex-record list
 * (`vertices`, freshly allocated above).
 *
 * If that produced any vertex-record words (`vertices->count > 0`), commits
 * the new decal: caches the actor's position, a back-pointer to it and
 * `radius` (as `radius`), marks the actor's flags bit 0x40 (a "marker already spawned" latch,
 * plausibly), increments the slot count, and returns 1. Otherwise frees
 * the just-allocated (but empty) list via FreeIndexedElementArray
 * and returns 0 (also the return value whenever the slot array is
 * already full).
 *
 * The paired-single dot-product math (ps_mul/ps_madd/ps_sum0) is a
 * straight-line, branch-free asm block.
 */
s32 ProjectActorDecal(OctreeRoot *octree, Actor *actor, f32 radius) {
    s32 count = octree->decalCount;

    if (count < 0x40) {
        ShapeTable *table = octree->shapeTable;
        u16 idx = actor->shapeIndex;
        ShapeRecord *entry = table->entries[idx].shape;
        OctreeDecal *ctx = &octree->decals[count];

        ctx->textureId = entry->firstPrimitive.textureId;
        ctx->vertices = CreateIndexedElementArray(4, 0x200, 0x100);

        if (ctx->vertices != NULL) {
            f32 dot0, dot1, dot2, dot3, dot4;

            {
                register f32 *corners = g_markerDecalCorners;
                register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9, ps_10, ps_11;
                register f32 *pQuery = (f32 *) actor;
#ifdef __MWERKS__ // clang-format off
                ASM {
                    psq_l   ps_1, 0x38(pQuery), 0, 0
                    psq_l   ps_0, 0x40(pQuery), 1, 0
                    psq_l   ps_3, 0x0(corners), 0, 0
                    psq_l   ps_5, 0x10(corners), 0, 0
                    ps_mul  ps_3, ps_3, ps_1
                    psq_l   ps_7, 0x20(corners), 0, 0
                    psq_l   ps_9, 0x30(corners), 0, 0
                    ps_mul  ps_5, ps_5, ps_1
                    psq_l   ps_11, 0x40(corners), 0, 0
                    ps_mul  ps_7, ps_7, ps_1
                    psq_l   ps_2, 0x8(corners), 1, 0
                    ps_mul  ps_9, ps_9, ps_1
                    psq_l   ps_4, 0x18(corners), 1, 0
                    ps_mul  ps_11, ps_11, ps_1
                    ps_madd ps_2, ps_2, ps_0, ps_3
                    psq_l   ps_6, 0x28(corners), 1, 0
                    psq_l   ps_8, 0x38(corners), 1, 0
                    psq_l   ps_10, 0x48(corners), 1, 0
                    ps_madd ps_4, ps_4, ps_0, ps_5
                    ps_madd ps_6, ps_6, ps_0, ps_7
                    ps_madd ps_8, ps_8, ps_0, ps_9
                    ps_madd ps_10, ps_10, ps_0, ps_11
                    ps_sum0 ps_3, ps_2, ps_3, ps_3
                    ps_sum0 ps_7, ps_6, ps_7, ps_7
                    ps_sum0 ps_9, ps_8, ps_9, ps_9
                    ps_sum0 ps_5, ps_4, ps_5, ps_5
                    ps_sum0 ps_11, ps_10, ps_11, ps_11
                }
#else // clang-format on
                ps_3 = (corners[2] * actor->pos.z + corners[0] * actor->pos.x) + corners[1] * actor->pos.y;
                ps_5 = (corners[6] * actor->pos.z + corners[4] * actor->pos.x) + corners[5] * actor->pos.y;
                ps_7 = (corners[10] * actor->pos.z + corners[8] * actor->pos.x) + corners[9] * actor->pos.y;
                ps_9 = (corners[14] * actor->pos.z + corners[12] * actor->pos.x) + corners[13] * actor->pos.y;
                ps_11 = (corners[18] * actor->pos.z + corners[16] * actor->pos.x) + corners[17] * actor->pos.y;
#endif
                dot0 = ps_3;
                dot1 = ps_5;
                dot2 = ps_7;
                dot3 = ps_9;
                dot4 = ps_11;
            }

            g_markerDecalCorners[3] = radius - dot0;
            g_markerDecalCorners[7] = radius - dot1;
            g_markerDecalCorners[11] = radius - dot2;
            g_markerDecalCorners[15] = radius - dot3;
            g_markerDecalCorners[19] = radius - dot4;

            SetGqr6AndCullOctree(octree, 5, (Plane *) g_markerDecalCorners, ctx->vertices);

            if ((s32) ctx->vertices->count > 0) {
                SealIndexedElementArray(ctx->vertices, TRUE);
                ctx->pos.x = actor->pos.x;
                ctx->pos.y = actor->pos.y;
                ctx->pos.z = actor->pos.z;
                ctx->node = actor;
                ctx->radius = radius;
                actor->flags |= ACTOR_FLAG_HIDDEN;
                octree->decalCount++;
                return 1;
            }

            FreeIndexedElementArray(ctx->vertices);
            ctx->vertices = NULL;
        }
    }

    return 0;
}
