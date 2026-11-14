#ifndef GAME_COURSEMESHNODE_H
#define GAME_COURSEMESHNODE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/gx/GXStruct.h>
#include "game/PlaneOutcode.h"

/* A unit normal quantized to s16 with 14 fractional bits (the scale GQR6
 * and the decal drawer's GX vertex format use). */
typedef struct CourseMeshNormal {
    s16 x, y, z;
    s16 pad;
} CourseMeshNormal;

/* A texture coordinate pair, copied as one word. */
typedef struct CourseMeshTexCoord {
    s16 u, v;
} CourseMeshTexCoord;

/* A mesh vertex: the build's gathered vertices, and a render node's vertex
 * pool, which DrawCourseMeshNodeSlot hands to GX as indexed
 * position, normal, color and texture coordinate arrays. */
typedef struct CourseMeshVertex {
    /* +0x00 */ Vec pos;
    /* +0x0C */ CourseMeshNormal normal;
    /* +0x14 */ GXColor color;
    /* +0x18 */ CourseMeshTexCoord texCoords[3];
} CourseMeshVertex;

/* A vertex as the course mesh's vertex stream packs it (g_courseMeshVertexDecoders):
 * the position and normal, a color for the formats that have one, then as
 * many texture coordinate pairs as the format has (only those are present). */
typedef struct CourseMeshPackedColorVertex {
    /* +0x00 */ Vec pos;
    /* +0x0C */ CourseMeshNormal normal;
    /* +0x14 */ GXColor color;
    /* +0x18 */ CourseMeshTexCoord texCoords[3];
} CourseMeshPackedColorVertex;

typedef struct CourseMeshPackedVertex {
    /* +0x00 */ Vec pos;
    /* +0x0C */ CourseMeshNormal normal;
    /* +0x14 */ CourseMeshTexCoord texCoords[3];
} CourseMeshPackedVertex;

/* A vertex as the decal clip carries it. */
typedef struct ClipVertex {
    Vec pos;
    CourseMeshNormal normal;
} ClipVertex;

/* CourseMeshFace.quadFallbackFlags */
#define COURSE_MESH_FACE_QUAD_FALLBACK 1  /* a quad retries as its two triangles */

/* A triangle or quad face of a leaf's mesh: vertex indices into the leaf's
 * vertex pool (a triangle uses the first 3) and the face's plane. */
typedef struct CourseMeshFace {
    /* +0x00 */ u8 vtxIndex[4];
    /* +0x04 */ u16 kind; /* copied to FoundNodeResult.kind by the ground probes */
    /* +0x06 */ u16 quadFallbackFlags; /* bit 0: a quad retries as its two
                                        * sub-triangles when the quad test fails */
    /* +0x10 */ Plane plane;
} CourseMeshFace;

/* A triangle of the mesh AddShapeToCourseMesh gathers for the build. */
typedef struct CourseMeshBuildTri {
    /* +0x00 */ u16 vtxIndex[3]; /* into the root's buildVertices */
    /* +0x06 */ u8 pad06[6];
    /* +0x0C */ u16 slot;        /* draw slot: its texture is slotTextureIds[slot] */
    /* +0x0E */ u16 octant;      /* the child it falls in while a node is split */
    /* +0x10 */ Vec center;
    /* +0x1C */ u16 kind;        /* becomes CourseMeshFace.kind */
} CourseMeshBuildTri;

/* A quad of the mesh AddShapeToCourseMesh gathers for the build. */
typedef struct CourseMeshBuildQuad {
    /* +0x00 */ u16 vtxIndex[4]; /* into the root's buildVertices */
    /* +0x08 */ u8 pad08[8];
    /* +0x10 */ u16 slot;        /* draw slot: its texture is slotTextureIds[slot] */
    /* +0x12 */ u16 octant;      /* the child it falls in while a node is split */
    /* +0x14 */ Vec center;
    /* +0x20 */ u16 kind;        /* becomes CourseMeshFace.kind */
} CourseMeshBuildQuad;

/* The box of octant `i` of a node, as fractions of the node's extent. The
 * octant's bit 0 selects the upper half in x, bit 1 in z and bit 2 in y,
 * and each corner is stored in that axis order. */
typedef struct OctantBounds {
    f32 minX, minZ, minY;
    f32 maxX, maxZ, maxY;
} OctantBounds;

extern OctantBounds g_octantBounds[8];

/**
 * A node of the course mesh's octree: the collision mesh whose root
 * g_scene->courseMesh points to, and the render mesh BuildCourseMesh builds (drawn by
 * DrawCourseMesh). A branch uses `children`. A render node (isRenderLeaf)
 * owns a vertex pool and per-draw-slot face lists for its whole subtree; a
 * collision leaf (isLeaf) holds the faces inside its box. Leaves the walks
 * collect are linked through `next`. Nodes other than the root come from
 * the root's nodePool, which holds just this struct.
 */
typedef struct CourseMeshNode {
    /* +0x000 */ union {
        struct CourseMeshNode *node; /* only valid when !isLeaf */
        s32 index;                   /* loaded and built nodes first hold a
                                      * 1-based nodePool index (0: none) */
    } children[8];
    /* +0x020 */ Vec min;
    /* +0x02C */ Vec max;
    /* +0x038 */ u64 slotMask; /* bit n: the subtree draws faces of slot n */
    /* +0x040 */ struct CourseMeshNode *next;
    /* +0x044 */ u16 isRenderLeaf; /* a render node: its vertex pool's vertex count */
    /* +0x046 */ u16 isLeaf;       /* a collision leaf: its face count */
    /* +0x048 */ u16 triCount;
    /* +0x04A */ u16 quadCount;
    /* +0x04C */ union {
        CourseMeshFace *tris;
        u32 trisIndex;  /* until linked: the first tri's facePool index */
    };
    /* +0x050 */ union {
        CourseMeshFace *quads;
        u32 quadsIndex; /* until linked: the first quad's facePool index */
    };
    /* +0x054 */ u8 slotTriCount[64]; /* per draw slot (DrawCourseMeshNodeSlot) */
    /* +0x094 */ union {
        CourseMeshFace *faces;
        u32 index;      /* until linked: the first face's slotTriPool index */
    } slotTris[64];
    /* +0x194 */ u8 slotQuadCount[64];
    /* +0x1D4 */ union {
        CourseMeshFace *faces;
        u32 index;      /* until linked: the first face's slotQuadPool index */
    } slotQuads[64];
    /* +0x2D4 */ union {
        CourseMeshVertex *vertices;
        u32 verticesIndex; /* until linked: the first vertex's vertexPool index */
    };
} CourseMeshNode;

/* A projected decal on the mesh, drawn by DrawCourseMeshDecal while `node`'s box
 * is in view. */
typedef struct CourseMeshDecal {
    /* +0x00 */ Vec pos;
    /* +0x0C */ f32 radius;
    /* +0x10 */ struct Actor *node;
    /* +0x14 */ u16 textureId;
    /* +0x18 */ struct IndexedElementArray *vertices;
} CourseMeshDecal;

/* The course mesh: the root of its octree (AllocCourseMesh, 0xAA0 bytes). It
 * caches the last ground plane a probe selected in `cachedPlane` and
 * `cachedKind`, and owns the pools the nodes' faces and vertices live in. */
typedef struct CourseMesh {
    /* +0x000 */ CourseMeshNode node;
    /* +0x2D8 */ struct ShapeTable *shapeTable; /* the shapes AddShapeToCourseMesh reads */
    /* +0x2DC */ u16 slotTextureIds[64]; /* the texture each draw slot binds */
    /* +0x35C */ s32 slotCount;
    /* +0x360 */ Plane cachedPlane;
    /* +0x370 */ u16 cachedKind;
    /* +0x374 */ struct IndexedElementArray *nodePool; /* CourseMeshNode */
    /* +0x378 */ u32 vertexRemapCount;
    /* +0x37C */ u32 *vertexRemap; /* scratch while building, vertexRemapCount entries */
    /* The mesh gathered for the build (AddShapeToCourseMesh), freed once built. */
    /* +0x380 */ struct IndexedElementArray *buildVertices; /* CourseMeshVertex */
    /* +0x384 */ struct IndexedElementArray *buildTris;     /* CourseMeshBuildTri */
    /* +0x388 */ struct IndexedElementArray *buildQuads;    /* CourseMeshBuildQuad */
    /* +0x38C */ struct IndexedElementArray *slotTriPool;
    /* +0x390 */ struct IndexedElementArray *slotQuadPool;
    /* +0x394 */ struct IndexedElementArray *vertexPool;
    /* +0x398 */ struct IndexedElementArray *facePool;
    /* +0x39C */ s32 decalCount;
    /* +0x3A0 */ CourseMeshDecal decals[64];
} CourseMesh;

/* Leaf tests used by the octree walks. */
#define COURSE_MESH_IS_LEAF(node) (((node)->isLeaf != 0) > 0)
#define COURSE_MESH_IS_RENDER_LEAF(node) (((node)->isRenderLeaf != 0) > 0)

#endif
