#include <dolphin/types.h>
#include <string.h>
#include <float.h>

#include "game/CourseMesh.h"
#include "game/ActorPool.h"
#include "game/CollectLeafNodesRecursive.h"
#include "game/RenderPipeline.h"
#include "game/DecalDraws.h"
#include "game/DrawCourseMeshNodeSlot.h"
#include "game/IndexedElementArray.h"
#include "game/KeroAssert.h"
#include "game/SceneCamera.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/Vec3Math.h"
#include "doom/z_zone.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/DrawItemList.h"
#include "game/CourseMeshNode.h"
#include "game/SplatVec.h"
#include "game/MathConstants.h"
#include "game/PortHooks.h"

/* Classifies the 8 box corners against the view's 6 planes: 1 if all are
 * inside, -1 if all are outside one plane, else 0. */
/* The vertex decoders AddShapeToCourseMesh reads shape primitives with. */
CourseMeshVertexDecoder g_courseMeshVertexDecoders[8] = {
    DecodeCourseMeshVertexUv0, DecodeCourseMeshVertexUv1, DecodeCourseMeshVertexUv2, DecodeCourseMeshVertexUv3, DecodeCourseMeshVertexColorUv0, DecodeCourseMeshVertexColorUv1, DecodeCourseMeshVertexColorUv2, DecodeCourseMeshVertexColorUv3,
};

OctantBounds g_octantBounds[8] = {
    {0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f},
    {0.5f, 0.0f, 0.0f, 1.0f, 0.5f, 0.5f},
    {0.0f, 0.5f, 0.0f, 0.5f, 1.0f, 0.5f},
    {0.5f, 0.5f, 0.0f, 1.0f, 1.0f, 0.5f},
    {0.0f, 0.0f, 0.5f, 0.5f, 0.5f, 1.0f},
    {0.5f, 0.0f, 0.5f, 1.0f, 0.5f, 1.0f},
    {0.0f, 0.5f, 0.5f, 0.5f, 1.0f, 1.0f},
    {0.5f, 0.5f, 0.5f, 1.0f, 1.0f, 1.0f},
};

static inline s32 ClassifyCornersInFrustum(SceneView *view, Vec *corners) {
    s32 i;
    s32 anyOutside;
    s32 allOutside;

    anyOutside = 0;
    allOutside = 0x3F;
    for (i = 0; i < 8; i++) {
        s32 code = ComputePointPlaneOutcode(&corners[i].x, 6, view->planes);

        allOutside &= code;
        anyOutside |= code;
    }
    if (anyOutside == 0) {
        return 1;
    } else if (allOutside != 0) {
        return -1;
    }
    return 0;
}

/* The plane through `v0` with the face's normal. */
static inline void SetFacePlaneDistance(CourseMeshFace *face, CourseMeshVertex *v0) {
    face->plane.d = -DotVec(&face->plane.normal, &v0->pos);
}

/**
 * @note Address: 0x800AA7CC
 * @note Size: 0x64
 *
 * Allocates an empty course mesh: zeroed, with an inside-out box
 * (min at FLT_MAX, max at -FLT_MAX) for the mesh to grow it. Returns NULL
 * when the heap is out of memory.
 */
CourseMesh *AllocCourseMesh(void) {
    CourseMesh *root = Z_Malloc(sizeof(CourseMesh));

    if (root != NULL) {
        memset(root, 0, sizeof(CourseMesh));
        SplatVec(&root->node.min, FLT_MAX);
        SplatVec(&root->node.max, -FLT_MAX);
    }
    return root;
}

/* Frees the vertex arrays of the root's decals. */
static inline void FreeCourseMeshDecals(CourseMesh *root) {
    s32 i;

    for (i = 0; i < root->decalCount; i++) {
        if (root->decals[i].vertices != NULL) {
            FreeIndexedElementArray(root->decals[i].vertices);
        }
    }
}

/**
 * @note Address: 0x800AA6A8
 * @note Size: 0x124
 *
 * Frees a course mesh (an ACTOR_TYPE_COURSE_MESH scene node's extra data) with every
 * pool it owns, including the decals' vertex arrays. The root is cleared
 * back to AllocCourseMesh's empty state before it is freed.
 */
void FreeCourseMesh(CourseMesh *root) {

    if (root != NULL) {
        if (root->nodePool != NULL) {
            FreeIndexedElementArray(root->nodePool);
        }
        if (root->buildVertices != NULL) {
            FreeIndexedElementArray(root->buildVertices);
        }
        if (root->buildTris != NULL) {
            FreeIndexedElementArray(root->buildTris);
        }
        if (root->buildQuads != NULL) {
            FreeIndexedElementArray(root->buildQuads);
        }
        if (root->slotTriPool != NULL) {
            FreeIndexedElementArray(root->slotTriPool);
        }
        if (root->slotQuadPool != NULL) {
            FreeIndexedElementArray(root->slotQuadPool);
        }
        if (root->vertexPool != NULL) {
            FreeIndexedElementArray(root->vertexPool);
        }
        if (root->facePool != NULL) {
            FreeIndexedElementArray(root->facePool);
        }

        FreeCourseMeshDecals(root);

        memset(root, 0, sizeof(CourseMesh));
        {
            f32 negMax = -FLT_MAX;
            f32 max = FLT_MAX;

            root->node.min.x = max;
            root->node.min.y = max;
            root->node.min.z = max;
            root->node.max.x = negMax;
            root->node.max.y = negMax;
            root->node.max.z = negMax;
        }
        Z_Free(root);
    }
}

/* A vertex with one set of texture coordinates: the other two are zero. */
static inline void ClearExtraTexCoords(CourseMeshVertex *d) {
    d->texCoords[2].v = 0;
    d->texCoords[2].u = 0;
    d->texCoords[1].v = 0;
    d->texCoords[1].u = 0;
}

/**
 * @note Address: 0x800AA65C
 * @note Size: 0x4C
 *
 * Sibling of DecodeCourseMeshVertexColorUv3 (see that function's own comment for the shared
 * dispatch-table context). Copies
 * 5 leading words (+0x0..+0x10) - `src`
 * is never read past +0x10, so `dest`'s own +0x14 stays unwritten same
 * as DecodeCourseMeshVertexUv3/DecodeCourseMeshVertexUv2/DecodeCourseMeshVertexUv1 above, just without the shift
 * since there's no trailing field left to shift down. Zero-fills
 * `dest`'s own trailing +0x18..+0x22 halfwords, and returns `src`
 * advanced past the consumed bytes.
 */
void *DecodeCourseMeshVertexUv0(void *dest, void *src) {
    CourseMeshVertex *d = dest;
    CourseMeshPackedVertex *s = src;

    d->pos = s->pos;
    d->normal = s->normal;
    ClearExtraTexCoords(d);
    d->texCoords[0].v = 0;
    d->texCoords[0].u = 0;

    return &s->texCoords[0];
}

/**
 * @note Address: 0x800AA610
 * @note Size: 0x4C
 *
 * Sibling of DecodeCourseMeshVertexColorUv3 (see that function's own comment for the shared
 * dispatch-table context). Copies
 * 5 leading words straight through
 * (+0x0..+0x10), then 1 more word shifted 4 bytes forward in `dest`
 * (`src`'s own +0x14 lands at `dest`'s own +0x18, leaving `dest`'s own
 * +0x14 unwritten like DecodeCourseMeshVertexUv3 above), zero-fills `dest`'s own
 * trailing +0x1c..+0x22 halfwords, and returns `src` advanced past the
 * consumed bytes.
 */
void *DecodeCourseMeshVertexUv1(void *dest, void *src) {
    CourseMeshVertex *d = dest;
    CourseMeshPackedVertex *s = src;

    d->pos = s->pos;
    d->normal = s->normal;
    d->texCoords[0] = s->texCoords[0];
    ClearExtraTexCoords(d);

    return &s->texCoords[1];
}

/**
 * @note Address: 0x800AA5C4
 * @note Size: 0x4C
 *
 * Sibling of DecodeCourseMeshVertexColorUv3 (see that function's own comment for the shared
 * dispatch-table context). Copies
 * 5 leading words straight through
 * (+0x0..+0x10), then 2 more words shifted 4 bytes forward in `dest`
 * (`src`'s own +0x14/+0x18 land at `dest`'s own +0x18/+0x1c, leaving
 * `dest`'s own +0x14 unwritten like DecodeCourseMeshVertexUv3 above), zero-fills
 * `dest`'s own trailing +0x20/+0x22 halfwords, and returns `src`
 * advanced past the consumed bytes.
 */
void *DecodeCourseMeshVertexUv2(void *dest, void *src) {
    CourseMeshVertex *d = dest;
    CourseMeshPackedVertex *s = src;

    d->pos = s->pos;
    d->normal = s->normal;
    d->texCoords[0] = s->texCoords[0];
    d->texCoords[1] = s->texCoords[1];
    d->texCoords[2].v = 0;
    d->texCoords[2].u = 0;

    return &s->texCoords[2];
}

/**
 * @note Address: 0x800AA57C
 * @note Size: 0x48
 *
 * Sibling of DecodeCourseMeshVertexColorUv3 (see that function's own comment for the shared
 * dispatch-table context). Copies
 * 5 leading words straight through
 * (+0x0..+0x10), then 3 more words shifted 4 bytes forward in `dest`
 * (`src`'s own +0x14/+0x18/+0x1c land at `dest`'s own +0x18/+0x1c/+0x20)
 * - `dest`'s own +0x14 is a genuine gap, never written by this handler.
 * Returns `src` advanced past the consumed bytes.
 */
void *DecodeCourseMeshVertexUv3(void *dest, void *src) {
    CourseMeshVertex *d = dest;
    CourseMeshPackedVertex *s = src;

    d->pos = s->pos;
    d->normal = s->normal;
    d->texCoords[0] = s->texCoords[0];
    d->texCoords[1] = s->texCoords[1];
    d->texCoords[2] = s->texCoords[2];

    return s + 1;
}

/**
 * @note Address: 0x800AA528
 * @note Size: 0x54
 *
 * Sibling of DecodeCourseMeshVertexColorUv3 (see that function's own comment for the shared
 * dispatch-table context). Copies
 * 6 leading words (0x18 bytes) from `src` into `dest`, zero-fills
 * `dest`'s own trailing +0x18..+0x22 halfwords, and returns `src`
 * advanced past the consumed bytes.
 */
void *DecodeCourseMeshVertexColorUv0(void *dest, void *src) {
    CourseMeshVertex *d = dest;
    CourseMeshPackedColorVertex *s = src;

    d->pos = s->pos;
    d->normal = s->normal;
    d->color = s->color;
    ClearExtraTexCoords(d);
    d->texCoords[0].v = 0;
    d->texCoords[0].u = 0;

    return &s->texCoords[0];
}

/**
 * @note Address: 0x800AA4D4
 * @note Size: 0x54
 *
 * Sibling of DecodeCourseMeshVertexColorUv3 (see that function's own comment for the shared
 * dispatch-table context). Copies
 * 7 leading words (0x1c bytes) from `src` into `dest`, zero-fills
 * `dest`'s own trailing +0x1c/+0x1e/+0x20/+0x22 halfwords, and returns
 * `src` advanced past the consumed bytes.
 */
void *DecodeCourseMeshVertexColorUv1(void *dest, void *src) {
    CourseMeshVertex *d = dest;
    CourseMeshPackedColorVertex *s = src;

    d->pos = s->pos;
    d->normal = s->normal;
    d->color = s->color;
    d->texCoords[0] = s->texCoords[0];
    ClearExtraTexCoords(d);

    return &s->texCoords[1];
}

/**
 * @note Address: 0x800AA480
 * @note Size: 0x54
 *
 * Sibling of DecodeCourseMeshVertexColorUv3 (see that function's own comment for the shared
 * dispatch-table context). Copies
 * 8 leading words (0x20 bytes) from `src` into `dest`, zero-fills
 * `dest`'s own trailing +0x20/+0x22 halfwords, and returns `src`
 * advanced past the consumed bytes.
 */
void *DecodeCourseMeshVertexColorUv2(void *dest, void *src) {
    CourseMeshVertex *d = dest;
    CourseMeshPackedColorVertex *s = src;

    d->pos = s->pos;
    d->normal = s->normal;
    d->color = s->color;
    d->texCoords[0] = s->texCoords[0];
    d->texCoords[1] = s->texCoords[1];
    d->texCoords[2].v = 0;
    d->texCoords[2].u = 0;

    return &s->texCoords[2];
}

/**
 * @note Address: 0x800AA430
 * @note Size: 0x50
 *
 * One of the 8 per-record-shape vertex decoders in the
 * `g_courseMeshVertexDecoders` table. Copies 9 leading words (0x24 bytes) from
 * `src` into `dest`, then returns `src` advanced past them.
 */
void *DecodeCourseMeshVertexColorUv3(void *dest, void *src) {
    CourseMeshVertex *d = dest;
    CourseMeshPackedColorVertex *s = src;

    d->pos = s->pos;
    d->normal = s->normal;
    d->color = s->color;
    d->texCoords[0] = s->texCoords[0];
    d->texCoords[1] = s->texCoords[1];
    d->texCoords[2] = s->texCoords[2];

    return s + 1;
}

/* Appends the triangle (i0, i1, i2) of the primitive whose vertices start at
 * `firstVertex` to the root's buildTris, with its slot, kind and center. */
static inline void AddBuildTri(CourseMesh *root, s32 slot, u32 firstVertex, u16 i0, u16 i1, u16 i2, u16 kind) {
    CourseMeshBuildTri *tri = PushIndexedElement(root->buildTris);
    CourseMeshVertex *v0;
    CourseMeshVertex *v1;
    CourseMeshVertex *v2;

    tri->slot = slot;
    tri->vtxIndex[0] = i0 + firstVertex;
    tri->vtxIndex[1] = i1 + firstVertex;
    tri->vtxIndex[2] = i2 + firstVertex;
    tri->kind = kind;
    v0 = GetIndexedElement(root->buildVertices, tri->vtxIndex[0]);
    v1 = GetIndexedElement(root->buildVertices, tri->vtxIndex[1]);
    v2 = GetIndexedElement(root->buildVertices, tri->vtxIndex[2]);
    AddVec(&tri->center, &v0->pos, &v1->pos);
    AddVecInPlace(&tri->center, &v2->pos);
    ScaleVec(&tri->center, &tri->center, 0.33333334f);
}

/* AddBuildTri for the quad (i0, i1, i2, i3), into buildQuads. */
static inline void AddBuildQuad(CourseMesh *root, s32 slot, u32 firstVertex, u16 i0, u16 i1, u16 i2, u16 i3, u16 kind) {
    CourseMeshBuildQuad *quad = PushIndexedElement(root->buildQuads);
    CourseMeshVertex *v0;
    CourseMeshVertex *v1;
    CourseMeshVertex *v2;
    CourseMeshVertex *v3;

    quad->slot = slot;
    quad->vtxIndex[0] = i0 + firstVertex;
    quad->vtxIndex[1] = i1 + firstVertex;
    quad->vtxIndex[2] = i2 + firstVertex;
    quad->vtxIndex[3] = i3 + firstVertex;
    quad->kind = kind;
    v0 = GetIndexedElement(root->buildVertices, quad->vtxIndex[0]);
    v1 = GetIndexedElement(root->buildVertices, quad->vtxIndex[1]);
    v2 = GetIndexedElement(root->buildVertices, quad->vtxIndex[2]);
    v3 = GetIndexedElement(root->buildVertices, quad->vtxIndex[3]);
    AverageVec4(&quad->center, &v0->pos, &v1->pos, &v2->pos, &v3->pos);
}

/* The triangle and quad counts at the head of a primitive's face list. */
static inline u16 FaceListTriCount(u16 *faces) {
    s32 count = faces[0];

    return count;
}

static inline u16 FaceListQuadCount(u16 *faces) {
    s32 count = faces[1];

    return count;
}

/**
 * @note Address: 0x800A9E1C
 * @note Size: 0x614
 *
 * Adds the mesh of `node`'s shape to the one `root` gathers for
 * BuildCourseMesh, creating the build pools on first use. Each primitive's
 * texture gets a draw slot (a new one the first time it is seen), its
 * vertices are decoded into buildVertices (growing the root's box), and
 * its triangles and quads are appended with their slot, kind and center.
 * Returns TRUE.
 */
BOOL AddShapeToCourseMesh(CourseMesh *root, Actor *node) {
    ShapeRecord *shape = root->shapeTable->entries[node->shapeIndex].shape;
    ShapePrimitive *prim;
    s32 i;
    u32 firstVertex;
    s32 quadCount;
    s32 triCount;
    u16 *faces;
    s32 slot;
    s32 j;
    s32 k;
    CourseMeshVertexDecoder decode;
    CourseMeshVertex *vertex;

    if (root->nodePool == NULL) {
        root->nodePool = CreateIndexedElementArray(sizeof(CourseMeshNode), 0x1000, 0x100);
    }
    if (root->buildVertices == NULL) {
        root->buildVertices = CreateIndexedElementArray(sizeof(CourseMeshVertex), 0x1000, 0x400);
    }
    if (root->buildTris == NULL) {
        root->buildTris = CreateIndexedElementArray(sizeof(CourseMeshBuildTri), 0x1000, 0x400);
    }
    if (root->buildQuads == NULL) {
        root->buildQuads = CreateIndexedElementArray(sizeof(CourseMeshBuildQuad), 0x1000, 0x400);
    }

    for (i = 0, prim = &shape->firstPrimitive; i < shape->primitiveCount; i++, prim = NextShapePrimitive(prim)) {
        void *src = prim->vertices;

        slot = -1;
        for (j = 0; j < root->slotCount; j++) {
            if (root->slotTextureIds[j] == prim->textureId) {
                slot = j;
                break;
            }
        }
        if (slot < 0) {
            slot = root->slotCount++;
            root->slotTextureIds[slot] = prim->textureId;
        }

        firstVertex = root->buildVertices->count;
        GrowIndexedElementArray(root->buildVertices, root->buildVertices->count + prim->vertexCount);
        decode = g_courseMeshVertexDecoders[prim->uvSetCount + ((prim->flags & SHAPE_PRIMITIVE_HAS_COLOR) ? 4 : 0)];
        vertex = GetIndexedElement(root->buildVertices, firstVertex);
        for (k = 0; k < prim->vertexCount; k++) {
            src = decode(vertex, src);
            GrowBoxToPoint(&root->node.min, &root->node.max, &vertex->pos);
            vertex++;
        }

        faces = src;
        triCount = FaceListTriCount(faces);
        quadCount = FaceListQuadCount(faces);
        faces += 2;
        if (prim->flags & SHAPE_PRIMITIVE_FACE_KINDS) {
            for (j = 0; j < triCount; faces += 4, j++) {
                AddBuildTri(root, slot, firstVertex, faces[0], faces[1], faces[2], faces[3]);
            }
            for (j = 0; j < quadCount; faces += 5, j++) {
                AddBuildQuad(root, slot, firstVertex, faces[0], faces[1], faces[2], faces[3], faces[4]);
            }
        } else {
            for (j = 0; j < triCount; j++, faces += 3) {
                AddBuildTri(root, slot, firstVertex, faces[0], faces[1], faces[2], 0);
            }
            for (j = 0; j < quadCount; faces += 4, j++) {
                AddBuildQuad(root, slot, firstVertex, faces[0], faces[1], faces[2], faces[3], 0);
            }
        }
    }
    return TRUE;
}

/**
 * @note Address: 0x800A9B48
 * @note Size: 0x2D4
 *
 * Turns a loaded octree node's element indices into pointers into
 * `root`'s pools, recursively. A leaf takes `vertices` as its vertex pool
 * and gets its face planes computed; a quad's normal is the average of its
 * two triangles', and a quad whose average is too short (a folded quad)
 * gets quadFallbackFlags bit 0. A render node resolves its vertex pool and
 * per-slot face lists, then hands the pool to its children. Child indices
 * are 1-based, 0 meaning none.
 */
void LinkCourseMeshNode(CourseMesh *root, CourseMeshNode *node, CourseMeshVertex *vertices) {
    s32 i;
    CourseMeshFace *face;

    if (node->isLeaf) {
        node->vertices = vertices;
        if (node->triCount != 0) {
            node->tris = GetIndexedElement(root->facePool, node->trisIndex);
            for (i = 0, face = node->tris; i < node->triCount; i++, face++) {
                CourseMeshVertex *v0;

                ComputeTriangleNormal(&face->plane.normal, &(v0 = &vertices[face->vtxIndex[0]])->pos,
                                      &vertices[face->vtxIndex[1]].pos, &vertices[face->vtxIndex[2]].pos);
                SetFacePlaneDistance(face, v0);
            }
        }
        if (node->quadCount != 0) {
            f32 minLength;

            node->quads = GetIndexedElement(root->facePool, node->quadsIndex);
            minLength = COS_5_DEG;
            for (i = 0, face = node->quads; i < node->quadCount; i++, face++) {
                CourseMeshVertex *v0 = &vertices[face->vtxIndex[0]];
                CourseMeshVertex *v1 = &vertices[face->vtxIndex[1]];
                CourseMeshVertex *v2 = &vertices[face->vtxIndex[2]];
                CourseMeshVertex *v3 = &vertices[face->vtxIndex[3]];
                Vec normal0;
                Vec normal1;

                ComputeTriangleNormal(&normal0, &v3->pos, &v0->pos, &v1->pos);
                ComputeTriangleNormal(&normal1, &v1->pos, &v2->pos, &v3->pos);
                MidpointVec(&face->plane.normal, &normal0, &normal1);
                if (NormalizeVec3(&face->plane.normal) < minLength) {
                    face->quadFallbackFlags = COURSE_MESH_FACE_QUAD_FALLBACK;
                }
                SetFacePlaneDistance(face, v1);
            }
        }
        return;
    }

    if (node->isRenderLeaf) {
        node->vertices = GetIndexedElement(root->vertexPool, node->verticesIndex);
        for (i = 0; i < 64; i++) {
            if (node->slotTriCount[i] != 0) {
                node->slotTris[i].faces = GetIndexedElement(root->slotTriPool, node->slotTris[i].index);
                if (node->tris == NULL) {
                    node->tris = node->slotTris[i].faces;
                }
            } else {
                node->slotTris[i].faces = NULL;
            }
            if (node->slotQuadCount[i] != 0) {
                node->slotQuads[i].faces = GetIndexedElement(root->slotQuadPool, node->slotQuads[i].index);
                if (node->quads == NULL) {
                    node->quads = node->slotQuads[i].faces;
                }
            } else {
                node->slotQuads[i].faces = NULL;
            }
        }
        vertices = node->vertices;
    }
    for (i = 0; i < 8; i++) {
        if (node->children[i].index > 0) {
            node->children[i].node = GetIndexedElement(root->nodePool, node->children[i].index - 1);
            LinkCourseMeshNode(root, node->children[i].node, vertices);
        }
    }
}

/**
 * @note Address: 0x800A9A04
 * @note Size: 0x144
 *
 * Builds the octree under `root` from the mesh AddShapeToCourseMesh
 * gathered, frees that mesh, shrinks the pools to fit and links the nodes.
 * Returns TRUE.
 */
BOOL BuildCourseMesh(CourseMesh *root) {
    root->vertexRemapCount = root->buildVertices->count;
    root->vertexRemap = Z_Malloc(root->vertexRemapCount * 4);
    root->slotTriPool = CreateIndexedElementArray(4, 0x1000, 0x400);
    root->slotQuadPool = CreateIndexedElementArray(4, 0x1000, 0x400);
    root->vertexPool = CreateIndexedElementArray(sizeof(CourseMeshVertex), 0x1000, 0x400);
    root->facePool = CreateIndexedElementArray(sizeof(CourseMeshFace), 0x1000, 0x400);
    BuildCourseMeshNode(root, &root->node, root->buildTris->count, GetIndexedElementData(root->buildTris),
                    root->buildQuads->count, GetIndexedElementData(root->buildQuads));
    Z_Free(root->vertexRemap);
    if (root->buildVertices != NULL) {
        FreeIndexedElementArray(root->buildVertices);
        root->buildVertices = NULL;
    }
    if (root->buildTris != NULL) {
        FreeIndexedElementArray(root->buildTris);
        root->buildTris = NULL;
    }
    if (root->buildQuads != NULL) {
        FreeIndexedElementArray(root->buildQuads);
        root->buildQuads = NULL;
    }
    ShrinkIndexedElementArray(root->nodePool);
    ShrinkIndexedElementArray(root->slotTriPool);
    ShrinkIndexedElementArray(root->slotQuadPool);
    ShrinkIndexedElementArray(root->vertexPool);
    ShrinkIndexedElementArray(root->facePool);
    LinkCourseMeshNode(root, &root->node, NULL);
    return TRUE;
}

/**
 * @note Address: 0x800A94BC
 * @note Size: 0x548
 *
 * Makes `node` a collision leaf over the given faces: appends a CourseMeshFace
 * per face to the root's facePool (vertex indices remapped into the render
 * node's vertex pool, kind copied, plane left for LinkCourseMeshNode) and fits
 * the node's box to the faces' vertices. The face lists hold facePool
 * indices until LinkCourseMeshNode resolves them.
 */
void BuildCourseMeshCollisionLeaf(CourseMesh *root, CourseMeshNode *node, s32 triCount, CourseMeshBuildTri *tris, s32 quadCount,
                              CourseMeshBuildQuad *quads, CourseMeshVertex *vertices) {
    CourseMeshFace *face;
    CourseMeshBuildQuad *quad;
    s32 j;
    s32 i;
    CourseMeshBuildTri *tri;
    u32 *remap = root->vertexRemap;

    node->isLeaf = triCount + quadCount;
    node->min.x = FLT_MAX;
    node->min.y = FLT_MAX;
    node->min.z = FLT_MAX;
    node->max.x = -FLT_MAX;
    node->max.y = -FLT_MAX;
    node->max.z = -FLT_MAX;
    if (triCount > 0) {
        node->trisIndex = root->facePool->count;
        for (tri = tris, i = 0; i < triCount; tri++, i++) {
            face = PushIndexedElement(root->facePool);
            face->vtxIndex[0] = (u8) remap[tri->vtxIndex[0]] - 1;
            face->vtxIndex[1] = (u8) remap[tri->vtxIndex[1]] - 1;
            face->vtxIndex[2] = (u8) remap[tri->vtxIndex[2]] - 1;
            face->vtxIndex[3] = 0xFF;
            face->kind = tri->kind;
            face->quadFallbackFlags = 0;
            GrowBoxToPoint(&node->min, &node->max, &vertices[tri->vtxIndex[0]].pos);
            GrowBoxToPoint(&node->min, &node->max, &vertices[tri->vtxIndex[1]].pos);
            GrowBoxToPoint(&node->min, &node->max, &vertices[tri->vtxIndex[2]].pos);
        }
        node->triCount = triCount;
    }
    if (quadCount > 0) {
        node->quadsIndex = root->facePool->count;
        for (quad = quads, j = 0; j < quadCount; quad++, j++) {
            face = PushIndexedElement(root->facePool);
            face->vtxIndex[0] = (u8) remap[quad->vtxIndex[0]] - 1;
            face->vtxIndex[1] = (u8) remap[quad->vtxIndex[1]] - 1;
            face->vtxIndex[2] = (u8) remap[quad->vtxIndex[2]] - 1;
            face->vtxIndex[3] = (u8) remap[quad->vtxIndex[3]] - 1;
            face->kind = quad->kind;
            face->quadFallbackFlags = 0;
            GrowBoxToPoint(&node->min, &node->max, &vertices[quad->vtxIndex[0]].pos);
            GrowBoxToPoint(&node->min, &node->max, &vertices[quad->vtxIndex[1]].pos);
            GrowBoxToPoint(&node->min, &node->max, &vertices[quad->vtxIndex[2]].pos);
            GrowBoxToPoint(&node->min, &node->max, &vertices[quad->vtxIndex[3]].pos);
        }
        node->quadCount = quadCount;
    }
}

/* Octant bits: set for the side at or above the node's center on each axis. */
#define OCTANT_POS_X 1
#define OCTANT_POS_Z 2
#define OCTANT_POS_Y 4

/* Which of the eight octants around `center` the point `p` is in. */
static inline s32 OctantOf(Vec *p, Vec *center) {
    s32 octant = 0;

    if (p->x >= center->x) {
        octant |= OCTANT_POS_X;
    }
    if (p->z >= center->z) {
        octant |= OCTANT_POS_Z;
    }
    if (p->y >= center->y) {
        octant |= OCTANT_POS_Y;
    }
    return octant;
}

/* Reorders `tris` so the triangles of each octant are together, in octant
 * order, given how many fall in each (`triCounts`). */
static inline void SortTrisByOctant(CourseMeshBuildTri *tris, s32 triCount, u32 *triCounts) {
    CourseMeshBuildTri *tri = tris;
    CourseMeshBuildTri *search;
    CourseMeshBuildTri *end = tris + triCount;
    s32 octant;
    u32 j;

    for (octant = 0; octant < 7; octant++, triCounts++) {
        search = tri + *triCounts;
        for (j = 0; j < *triCounts; tri++, j++) {
            if (tri->octant != octant) {
                for (; search < end; search++) {
                    if (search->octant == octant) {
                        CourseMeshBuildTri swap;

                        swap = *tri;
                        *tri = *search;
                        *search = swap;
                        break;
                    }
                }
            }
        }
    }
}

/* SortTrisByOctant for quads. */
static inline void SortQuadsByOctant(CourseMeshBuildQuad *quads, s32 quadCount, u32 *quadCounts) {
    CourseMeshBuildQuad *quad = quads;
    CourseMeshBuildQuad *search;
    CourseMeshBuildQuad *end = quads + quadCount;
    s32 octant;
    u32 j;

    for (octant = 0; octant < 7; octant++, quadCounts++) {
        search = quad + *quadCounts;
        for (j = 0; j < *quadCounts; quad++, j++) {
            if (quad->octant != octant) {
                for (; search < end; search++) {
                    if (search->octant == octant) {
                        CourseMeshBuildQuad swap;

                        swap = *quad;
                        *quad = *search;
                        *search = swap;
                        break;
                    }
                }
            }
        }
    }
}

/**
 * @note Address: 0x800A8E64
 * @note Size: 0x658
 *
 * Builds the collision level of the octree below `node` over `triCount`
 * triangles and `quadCount` quads whose vertices are in `vertices`. A node
 * below a render node with fewer than 16 faces becomes a collision leaf.
 * Otherwise the faces are sorted by the octant their center falls in, each
 * non-empty octant gets a child node from the root's nodePool built
 * recursively, and the node's box shrinks to its children's. Returns FALSE
 * when the pool runs out.
 */
BOOL BuildCourseMeshCollisionNode(CourseMesh *root, CourseMeshNode *node, s32 triCount, CourseMeshBuildTri *tris, s32 quadCount,
                              CourseMeshBuildQuad *quads, CourseMeshVertex *vertices) {
    u32 triCounts[8];
    u32 quadCounts[8];
    Vec center;
    Vec min;
    Vec max;
    CourseMeshBuildTri *tri;
    CourseMeshBuildQuad *quad;
    s32 octant;
    s32 i;

    MidpointVec(&center, &node->max, &node->min);
    if (node->isRenderLeaf == 0 && triCount + quadCount < 16) {
        BuildCourseMeshCollisionLeaf(root, node, triCount, tris, quadCount, quads, vertices);
        return TRUE;
    }

    for (i = 7; i >= 0; i--) {
        triCounts[i] = 0;
    }
    for (i = 0, tri = tris; i < triCount; i++, tri++) {
        octant = OctantOf(&tri->center, &center);
        tri->octant = octant;
        triCounts[octant]++;
    }
    for (i = 7; i >= 0; i--) {
        quadCounts[i] = 0;
    }
    for (i = 0, quad = quads; i < quadCount; i++, quad++) {
        octant = OctantOf(&quad->center, &center);
        quad->octant = octant;
        quadCounts[octant]++;
    }

    SortTrisByOctant(tris, triCount, triCounts);
    SortQuadsByOctant(quads, quadCount, quadCounts);

    min.x = FLT_MAX;
    min.y = FLT_MAX;
    min.z = FLT_MAX;
    max.x = -FLT_MAX;
    max.y = -FLT_MAX;
    max.z = -FLT_MAX;
    tri = tris;
    quad = quads;
    for (i = 0; i < 8; i++) {
        if (triCounts[i] != 0 || quadCounts[i] != 0) {
            CourseMeshNode *child;
            child = PushIndexedElement(root->nodePool);
            if (child == NULL) {
                return FALSE;
            }
            memset(child, 0, sizeof(CourseMeshNode));
            node->children[i].index = GetIndexedElementIndex(root->nodePool, child) + 1;
            child->min.x = LerpF32(node->min.x, node->max.x, g_octantBounds[i].minX);
            child->min.y = LerpF32(node->min.y, node->max.y, g_octantBounds[i].minY);
            child->min.z = LerpF32(node->min.z, node->max.z, g_octantBounds[i].minZ);
            child->max.x = LerpF32(node->min.x, node->max.x, g_octantBounds[i].maxX);
            child->max.y = LerpF32(node->min.y, node->max.y, g_octantBounds[i].maxY);
            child->max.z = LerpF32(node->min.z, node->max.z, g_octantBounds[i].maxZ);
            if (!BuildCourseMeshCollisionNode(root, child, triCounts[i], tri, quadCounts[i], quad, vertices)) {
                return FALSE;
            }
            if (min.x > child->min.x) {
                min.x = child->min.x;
            }
            if (min.y > child->min.y) {
                min.y = child->min.y;
            }
            if (min.z > child->min.z) {
                min.z = child->min.z;
            }
            if (max.x < child->max.x) {
                max.x = child->max.x;
            }
            if (max.y < child->max.y) {
                max.y = child->max.y;
            }
            if (max.z < child->max.z) {
                max.z = child->max.z;
            }
            tri += triCounts[i];
            quad += quadCounts[i];
        }
    }
    node->min = min;
    node->max = max;
    return TRUE;
}

/* The root's vertex remap table. */
static inline u32 *CourseMeshVertexRemap(CourseMesh *root) {
    return root->vertexRemap;
}

/* Clears `remap` and counts each build vertex's uses by the faces into `remap` and returns
 * the mask of the draw slots the faces use. */
static inline u64 CountFaceVertexUses(CourseMesh *root, u32 *remap, s32 triCount, CourseMeshBuildTri *tri,
                                      s32 quadCount, CourseMeshBuildQuad *quad) {
    u64 slotMask;
    s32 i;

    memset(remap, 0, root->vertexRemapCount * 4);
    slotMask = 0;
    for (i = 0; i < triCount; i++) {
        remap[tri->vtxIndex[0]]++;
        remap[tri->vtxIndex[1]]++;
        remap[tri->vtxIndex[2]]++;
        slotMask |= (u64) 1 << tri->slot;
        tri++;
    }
    for (i = 0; i < quadCount; i++) {
        remap[quad->vtxIndex[0]]++;
        remap[quad->vtxIndex[1]]++;
        remap[quad->vtxIndex[2]]++;
        remap[quad->vtxIndex[3]]++;
        slotMask |= (u64) 1 << quad->slot;
        quad++;
    }
    return slotMask;
}

/**
 * @note Address: 0x800A8390
 * @note Size: 0xAD4
 *
 * Tries to make `node` a render node over the given faces: its vertex pool
 * is the build vertices they use (in the root's vertexPool, remapped to
 * 1-based indices through vertexRemap), its box fits those vertices, and
 * each draw slot the faces use gets a face list (in slotTriPool and
 * slotQuadPool) of pool-local vertex indices. The collision level below it
 * is then built by BuildCourseMeshCollisionNode. Returns FALSE, leaving `node`
 * for its caller to split, when more than 255 vertices are used.
 *
 * Every face index is zero-extended before the 1 is subtracted
 * (`(u8) vertexRemap[...] - 1`).
 */
BOOL BuildCourseMeshRenderNode(CourseMesh *root, CourseMeshNode *node, s32 triCount, CourseMeshBuildTri *tris, s32 quadCount,
                                CourseMeshBuildQuad *quads) {
    s32 faceCount;
    u32 *remap = CourseMeshVertexRemap(root);
    CourseMeshVertex *vertices;
    u64 slotMask;
    s32 vertexCount;
    s32 j;
    s32 i;
    s32 k;

    slotMask = CountFaceVertexUses(root, remap, triCount, tris, quadCount, quads);

    for (i = 0, vertexCount = 0; i < root->vertexRemapCount; i++) {
        if (remap[i] != 0) {
            remap[i] = ++vertexCount;
        }
    }
    node->slotMask = slotMask;
    if (vertexCount > 0xFF) {
        return FALSE;
    }

    node->min.x = FLT_MAX;
    node->min.y = FLT_MAX;
    node->min.z = FLT_MAX;
    node->max.x = -FLT_MAX;
    node->max.y = -FLT_MAX;
    node->max.z = -FLT_MAX;
    node->verticesIndex = root->vertexPool->count;
    vertices = GetIndexedElementData(root->buildVertices);
    for (k = j = 0; k < root->vertexRemapCount; k++) {
        if (root->vertexRemap[k] != 0) {
            CourseMeshVertex *dst = PushIndexedElement(root->vertexPool);

            *dst = vertices[k];
            GrowBoxToPoint(&node->min, &node->max, &dst->pos);
            j++;
        }
    }
    KERO_ASSERT(j == vertexCount);

    for (i = 0; i < 64; i++) {
        if (node->slotMask & ((u64) 1 << i)) {
            node->slotTris[i].index = root->slotTriPool->count;
            for (faceCount = j = 0; j < triCount; j++) {
                if (i == tris[j].slot) {
                    u8 *face = PushIndexedElement(root->slotTriPool);

                    faceCount++;
                    face[0] = (u8) root->vertexRemap[tris[j].vtxIndex[0]] - 1;
                    face[1] = (u8) root->vertexRemap[tris[j].vtxIndex[1]] - 1;
                    face[2] = (u8) root->vertexRemap[tris[j].vtxIndex[2]] - 1;
                }
            }
            node->slotTriCount[i] = faceCount;

            node->slotQuads[i].index = root->slotQuadPool->count;
            for (faceCount = j = 0; j < quadCount; j++) {
                if (i == quads[j].slot) {
                    u8 *face = PushIndexedElement(root->slotQuadPool);

                    faceCount++;
                    face[0] = (u8) root->vertexRemap[quads[j].vtxIndex[0]] - 1;
                    face[1] = (u8) root->vertexRemap[quads[j].vtxIndex[1]] - 1;
                    face[2] = (u8) root->vertexRemap[quads[j].vtxIndex[2]] - 1;
                    face[3] = (u8) root->vertexRemap[quads[j].vtxIndex[3]] - 1;
                }
            }
            node->slotQuadCount[i] = faceCount;
        }
    }

    node->isRenderLeaf = vertexCount;
    node->triCount = triCount;
    node->quadCount = quadCount;
    return BuildCourseMeshCollisionNode(root, node, triCount, tris, quadCount, quads, vertices);
}

/**
 * @note Address: 0x800A7CF8
 * @note Size: 0x698
 *
 * Builds the render level of the octree below `node` over `triCount`
 * triangles and `quadCount` quads. A node (other than the root) with fewer
 * than 256 faces becomes a render node if BuildCourseMeshRenderNode can
 * fit its vertices. Otherwise the faces are sorted by the octant their
 * center falls in, each non-empty octant gets a child node from the root's
 * nodePool built recursively, and the node's box shrinks to its children's
 * and its slotMask gathers theirs. Returns FALSE when the pool runs out.
 */
BOOL BuildCourseMeshNode(CourseMesh *root, CourseMeshNode *node, s32 triCount, CourseMeshBuildTri *tris, s32 quadCount,
                     CourseMeshBuildQuad *quads) {
    u32 triCounts[8];
    u32 quadCounts[8];
    Vec center;
    Vec min;
    Vec max;
    CourseMeshBuildTri *tri;
    s32 octant;
    CourseMeshBuildQuad *quad;
    CourseMeshNode *child;
    s32 i;

    MidpointVec(&center, &node->max, &node->min);
    node->slotMask = 0;
    if (triCount + quadCount < 0x100) {
        if (&root->node == node) {
            return TRUE;
        }
        if (BuildCourseMeshRenderNode(root, node, triCount, tris, quadCount, quads)) {
            return TRUE;
        }
    }

    for (i = 7; i >= 0; i--) {
        triCounts[i] = 0;
    }
    for (i = 0, tri = tris; i < triCount; i++, tri++) {
        octant = OctantOf(&tri->center, &center);
        tri->octant = octant;
        triCounts[octant]++;
    }
    for (i = 7; i >= 0; i--) {
        quadCounts[i] = 0;
    }
    for (i = 0, quad = quads; i < quadCount; i++, quad++) {
        octant = OctantOf(&quad->center, &center);
        quad->octant = octant;
        quadCounts[octant]++;
    }

    SortTrisByOctant(tris, triCount, triCounts);
    SortQuadsByOctant(quads, quadCount, quadCounts);

    min.x = FLT_MAX;
    min.y = FLT_MAX;
    min.z = FLT_MAX;
    max.x = -FLT_MAX;
    max.y = -FLT_MAX;
    max.z = -FLT_MAX;
    tri = tris;
    quad = quads;
    for (i = 0; i < 8; i++) {
        if (triCounts[i] != 0 || quadCounts[i] != 0) {
            child = PushIndexedElement(root->nodePool);
            if (child == NULL) {
                return FALSE;
            }
            memset(child, 0, sizeof(CourseMeshNode));
            node->children[i].index = GetIndexedElementIndex(root->nodePool, child) + 1;
            child->min.x = LerpF32(node->min.x, node->max.x, g_octantBounds[i].minX);
            child->min.y = LerpF32(node->min.y, node->max.y, g_octantBounds[i].minY);
            child->min.z = LerpF32(node->min.z, node->max.z, g_octantBounds[i].minZ);
            child->max.x = LerpF32(node->min.x, node->max.x, g_octantBounds[i].maxX);
            child->max.y = LerpF32(node->min.y, node->max.y, g_octantBounds[i].maxY);
            child->max.z = LerpF32(node->min.z, node->max.z, g_octantBounds[i].maxZ);
            if (!BuildCourseMeshNode(root, child, triCounts[i], tri, quadCounts[i], quad)) {
                return FALSE;
            }
            node->slotMask |= child->slotMask;
            if (min.x > child->min.x) {
                min.x = child->min.x;
            }
            if (min.y > child->min.y) {
                min.y = child->min.y;
            }
            if (min.z > child->min.z) {
                min.z = child->min.z;
            }
            if (max.x < child->max.x) {
                max.x = child->max.x;
            }
            if (max.y < child->max.y) {
                max.y = child->max.y;
            }
            if (max.z < child->max.z) {
                max.z = child->max.z;
            }
            tri += triCounts[i];
            quad += quadCounts[i];
        }
    }
    node->min = min;
    node->max = max;
    return TRUE;
}

/**
 * @note Address: 0x800A7970
 * @note Size: 0x388
 *
 * Draws the static scene mesh under `root`: collects the render nodes in
 * view, then for each draw slot any of them uses binds the slot's texture,
 * sets up the vertex format (vertex colors when the bound draw list takes
 * them, one texture coordinate set per texgen) and draws every collected
 * node's faces of that slot. Then draws the decals whose node is in view.
 */
void DrawCourseMesh(CourseMesh *root, SceneView *view) {
    CourseMeshNode *leaves;
    s32 slot;
    s32 texGenCount;
    BOOL needFlush;
    u64 bit;
    u64 slotMask;
    s32 newTexGenCount;
    s32 i;

    if (root->node.slotMask != 0) {
        leaves = NULL;
        slotMask = 0;
        if (root->node.children[0].node != NULL) {
            slotMask |= CollectCourseMeshLeavesInFrustum(view, root->node.children[0].node, &leaves);
        }
        if (root->node.children[1].node != NULL) {
            slotMask |= CollectCourseMeshLeavesInFrustum(view, root->node.children[1].node, &leaves);
        }
        if (root->node.children[2].node != NULL) {
            slotMask |= CollectCourseMeshLeavesInFrustum(view, root->node.children[2].node, &leaves);
        }
        if (root->node.children[3].node != NULL) {
            slotMask |= CollectCourseMeshLeavesInFrustum(view, root->node.children[3].node, &leaves);
        }
        if (root->node.children[4].node != NULL) {
            slotMask |= CollectCourseMeshLeavesInFrustum(view, root->node.children[4].node, &leaves);
        }
        if (root->node.children[5].node != NULL) {
            slotMask |= CollectCourseMeshLeavesInFrustum(view, root->node.children[5].node, &leaves);
        }
        if (root->node.children[6].node != NULL) {
            slotMask |= CollectCourseMeshLeavesInFrustum(view, root->node.children[6].node, &leaves);
        }
        if (root->node.children[7].node != NULL) {
            slotMask |= CollectCourseMeshLeavesInFrustum(view, root->node.children[7].node, &leaves);
        }
        if (leaves != NULL) {
            ClearVtxDesc(GX_VTXFMT0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX8, GX_POS_XYZ, GX_F32, 0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX8, GX_NRM_XYZ, GX_S16, 0);
            texGenCount = -1;
            for (bit = 1, slot = 0; slot < 64 && slotMask != 0; slot++, bit <<= 1) {
                if (slotMask & bit) {
                    s32 hasColor;
                    CourseMeshNode *leaf;

                    BindTexture(root->slotTextureIds[slot]);
                    needFlush = TRUE;
                    hasColor = (g_renderState.drawItemList->flags >> 11) & 1;
                    if (hasColor) {
                        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_INDEX8, GX_CLR_RGBA, GX_RGBA8, 0);
                    } else {
                        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_NONE, GX_CLR_RGBA, GX_RGBA8, 0);
                    }
                    newTexGenCount = g_renderState.drawListNumTexGens;
                    if (texGenCount != newTexGenCount) {
                        for (i = 0; i < newTexGenCount; i++) {
                            SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX8, GX_TEX_ST, GX_S16, 10);
                        }
                        for (; i < texGenCount; i++) {
                            SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_NONE, GX_TEX_ST, GX_S16, 10);
                        }
                        texGenCount = newTexGenCount;
                    }
                    for (leaf = leaves; leaf != NULL; leaf = leaf->next) {
                        if (leaf->slotMask & bit) {
                            if (needFlush) {
                                FlushChannelState();
                                needFlush = FALSE;
                            }
                            DrawCourseMeshNodeSlot(leaf, slot, texGenCount, hasColor);
                        }
                    }
                    slotMask &= ~bit;
                }
            }
            for (i = 0; i < root->decalCount; i++) {
                if (ClassifyNodeWorldAabbCorners(view, root->decals[i].node, 6, view->planes) != -1 ||
                    PortDecalInView(view, &root->decals[i])) {
                    DrawCourseMeshDecal(&root->decals[i]);
                }
            }
        }
    }
}

/**
 * @note Address: 0x800A76FC
 * @note Size: 0x274
 *
 * Tests `node`'s box against the view's six planes. Fully inside: collects
 * every leaf below it. Partly inside: a leaf is collected directly, a branch
 * recurses into its children. Outside: nothing. Returns the OR of the
 * collected leaves' masks.
 */
u64 CollectCourseMeshLeavesInFrustum(SceneView *view, CourseMeshNode *node, CourseMeshNode **listHead) {
    Vec corners[8];
    u64 mask;

    corners[0].x = node->min.x;
    corners[0].y = node->max.y;
    corners[0].z = node->max.z;
    corners[1].x = node->max.x;
    corners[1].y = node->max.y;
    corners[1].z = node->max.z;
    corners[2].x = node->max.x;
    corners[2].y = node->max.y;
    corners[2].z = node->min.z;
    corners[3].x = node->min.x;
    corners[3].y = node->max.y;
    corners[3].z = node->min.z;
    corners[4].x = node->min.x;
    corners[4].y = node->min.y;
    corners[4].z = node->max.z;
    corners[5].x = node->max.x;
    corners[5].y = node->min.y;
    corners[5].z = node->max.z;
    corners[6].x = node->max.x;
    corners[6].y = node->min.y;
    corners[6].z = node->min.z;
    corners[7].x = node->min.x;
    corners[7].y = node->min.y;
    corners[7].z = node->min.z;
    switch (ClassifyCornersInFrustum(view, corners)) {
    case 1:
        return CollectLeafNodesRecursive(node, listHead);
    case 0:
        if (COURSE_MESH_IS_RENDER_LEAF(node)) {
            node->next = *listHead;
            *listHead = node;
            return node->slotMask;
        }
        mask = 0;
        if (node->children[0].node != NULL) {
            mask |= CollectCourseMeshLeavesInFrustum(view, node->children[0].node, listHead);
        }
        if (node->children[1].node != NULL) {
            mask |= CollectCourseMeshLeavesInFrustum(view, node->children[1].node, listHead);
        }
        if (node->children[2].node != NULL) {
            mask |= CollectCourseMeshLeavesInFrustum(view, node->children[2].node, listHead);
        }
        if (node->children[3].node != NULL) {
            mask |= CollectCourseMeshLeavesInFrustum(view, node->children[3].node, listHead);
        }
        if (node->children[4].node != NULL) {
            mask |= CollectCourseMeshLeavesInFrustum(view, node->children[4].node, listHead);
        }
        if (node->children[5].node != NULL) {
            mask |= CollectCourseMeshLeavesInFrustum(view, node->children[5].node, listHead);
        }
        if (node->children[6].node != NULL) {
            mask |= CollectCourseMeshLeavesInFrustum(view, node->children[6].node, listHead);
        }
        if (node->children[7].node != NULL) {
            mask |= CollectCourseMeshLeavesInFrustum(view, node->children[7].node, listHead);
        }
        return mask;
    default:
        return 0;
    }
}
