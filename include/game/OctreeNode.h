#ifndef GAME_OCTREENODE_H
#define GAME_OCTREENODE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/gx/GXStruct.h>
#include "game/PlaneOutcode.h"
#include "game/SceneCamera.h"

/* A unit normal quantized to s16 with 14 fractional bits (the scale GQR6
 * and the decal drawer's GX vertex format use). */
typedef struct OctreeNormal {
    s16 x, y, z;
    s16 pad;
} OctreeNormal;

/* A texture coordinate pair, copied as one word. */
typedef struct OctreeTexCoord {
    s16 u, v;
} OctreeTexCoord;

/* A mesh vertex: the build's gathered vertices, and a render node's vertex
 * pool, which DrawOctreeNodeSlot hands to GX as indexed
 * position, normal, color and texture coordinate arrays. */
typedef struct OctreeVertex {
    /* +0x00 */ Vec pos;
    /* +0x0C */ OctreeNormal normal;
    /* +0x14 */ GXColor color;
    /* +0x18 */ OctreeTexCoord texCoords[3];
} OctreeVertex;

/* A vertex as the octree's vertex stream packs it (g_octreeVertexDecoders):
 * the position and normal, a color for the formats that have one, then as
 * many texture coordinate pairs as the format has (only those are present). */
typedef struct OctreePackedColorVertex {
    /* +0x00 */ Vec pos;
    /* +0x0C */ OctreeNormal normal;
    /* +0x14 */ GXColor color;
    /* +0x18 */ OctreeTexCoord texCoords[3];
} OctreePackedColorVertex;

typedef struct OctreePackedVertex {
    /* +0x00 */ Vec pos;
    /* +0x0C */ OctreeNormal normal;
    /* +0x14 */ OctreeTexCoord texCoords[3];
} OctreePackedVertex;

/* A vertex as the decal clip carries it. */
typedef struct ClipVertex {
    Vec pos;
    OctreeNormal normal;
} ClipVertex;

/* A triangle or quad face of a leaf's mesh: vertex indices into the leaf's
 * vertex pool (a triangle uses the first 3) and the face's plane. */
typedef struct OctreeFace {
    /* +0x00 */ u8 vtxIndex[4];
    /* +0x04 */ u16 kind; /* copied to FoundNodeResult.kind by the ground probes */
    /* +0x06 */ u16 quadFallbackFlags; /* bit 0: a quad retries as its two
                                        * sub-triangles when the quad test fails */
    /* +0x08 */ u8 unk08[8];
    /* +0x10 */ Plane plane;
} OctreeFace;

/* A triangle of the mesh AddShapeToOctreeMesh gathers for the build. */
typedef struct OctreeBuildTri {
    /* +0x00 */ u16 vtxIndex[3]; /* into the root's buildVertices */
    /* +0x06 */ u8 unk06[6];
    /* +0x0C */ u16 slot;        /* draw slot: its texture is slotTextureIds[slot] */
    /* +0x0E */ u16 octant;      /* the child it falls in while a node is split */
    /* +0x10 */ Vec center;
    /* +0x1C */ u16 kind;        /* becomes OctreeFace.kind */
    /* +0x1E */ u16 pad1E;
} OctreeBuildTri;

/* A quad of the mesh AddShapeToOctreeMesh gathers for the build. */
typedef struct OctreeBuildQuad {
    /* +0x00 */ u16 vtxIndex[4]; /* into the root's buildVertices */
    /* +0x08 */ u8 unk08[8];
    /* +0x10 */ u16 slot;        /* draw slot: its texture is slotTextureIds[slot] */
    /* +0x12 */ u16 octant;      /* the child it falls in while a node is split */
    /* +0x14 */ Vec center;
    /* +0x20 */ u16 kind;        /* becomes OctreeFace.kind */
    /* +0x22 */ u16 pad22;
} OctreeBuildQuad;

/* The box of octant `i` of a node, as fractions of the node's extent. The
 * octant's bit 0 selects the upper half in x, bit 1 in z and bit 2 in y,
 * and each corner is stored in that axis order. */
typedef struct OctantBounds {
    f32 minX, minZ, minY;
    f32 maxX, maxZ, maxY;
} OctantBounds;

extern OctantBounds g_octantBounds[8];

/**
 * A node of a mesh octree: the collision mesh whose root g_scene->octree
 * points to, and the static scene mesh BuildOctree builds (drawn by
 * DrawCourseMesh). A branch uses `children`. A render node (isRenderLeaf)
 * owns a vertex pool and per-draw-slot face lists for its whole subtree; a
 * collision leaf (isLeaf) holds the faces inside its box. Leaves the walks
 * collect are linked through `next`. Nodes other than the root come from
 * the root's nodePool, which holds just this struct.
 */
typedef struct OctreeNode {
    /* +0x000 */ struct OctreeNode *children[8]; /* only valid when !isLeaf; loaded and
                                                  * built nodes first hold 1-based
                                                  * nodePool indices (0: none) */
    /* +0x020 */ Vec min;
    /* +0x02C */ Vec max;
    /* +0x038 */ u64 slotMask; /* bit n: the subtree draws faces of slot n */
    /* +0x040 */ struct OctreeNode *next;
    /* +0x044 */ u16 isRenderLeaf; /* a render node: its vertex pool's vertex count */
    /* +0x046 */ u16 isLeaf;       /* a collision leaf: its face count */
    /* +0x048 */ u16 triCount;
    /* +0x04A */ u16 quadCount;
    /* +0x04C */ OctreeFace *tris;
    /* +0x050 */ OctreeFace *quads;
    /* +0x054 */ u8 slotTriCount[64]; /* per draw slot (DrawOctreeNodeSlot) */
    /* +0x094 */ OctreeFace *slotTris[64];
    /* +0x194 */ u8 slotQuadCount[64];
    /* +0x1D4 */ OctreeFace *slotQuads[64];
    /* +0x2D4 */ OctreeVertex *vertices;
} OctreeNode;

/* A projected decal on the mesh, drawn by DrawOctreeDecal while `node`'s box
 * is in view. */
typedef struct OctreeDecal {
    /* +0x00 */ Vec pos;
    /* +0x0C */ f32 radius;
    /* +0x10 */ struct Actor *node;
    /* +0x14 */ u16 textureId;
    /* +0x16 */ u16 pad16;
    /* +0x18 */ struct IndexedElementArray *vertices;
} OctreeDecal;

/* The root of a mesh octree (AllocOctreeRoot, 0xAA0 bytes). It
 * caches the last ground plane a probe selected in `cachedPlane` and
 * `cachedKind`, and owns the pools the nodes' faces and vertices live in. */
typedef struct OctreeRoot {
    /* +0x000 */ OctreeNode node;
    /* +0x2D8 */ struct ShapeTable *shapeTable; /* the shapes AddShapeToOctreeMesh reads */
    /* +0x2DC */ u16 slotTextureIds[64]; /* the texture each draw slot binds */
    /* +0x35C */ s32 slotCount;
    /* +0x360 */ Plane cachedPlane;
    /* +0x370 */ u16 cachedKind;
    /* +0x372 */ u8 unk372[2];
    /* +0x374 */ struct IndexedElementArray *nodePool; /* OctreeNode */
    /* +0x378 */ u32 vertexRemapCount;
    /* +0x37C */ u32 *vertexRemap; /* scratch while building, vertexRemapCount entries */
    /* The mesh gathered for the build (AddShapeToOctreeMesh), freed once built. */
    /* +0x380 */ struct IndexedElementArray *buildVertices; /* OctreeVertex */
    /* +0x384 */ struct IndexedElementArray *buildTris;     /* OctreeBuildTri */
    /* +0x388 */ struct IndexedElementArray *buildQuads;    /* OctreeBuildQuad */
    /* +0x38C */ struct IndexedElementArray *slotTriPool;
    /* +0x390 */ struct IndexedElementArray *slotQuadPool;
    /* +0x394 */ struct IndexedElementArray *vertexPool;
    /* +0x398 */ struct IndexedElementArray *facePool;
    /* +0x39C */ s32 decalCount;
    /* +0x3A0 */ OctreeDecal decals[64];
} OctreeRoot;

/* Leaf tests used by the octree walks. Retail materializes the flag as 0/1
 * and tests that value > 0, which is the shape of a macro like these. */
#define OCTREE_IS_LEAF(node) (((node)->isLeaf != 0) > 0)
#define OCTREE_IS_RENDER_LEAF(node) (((node)->isRenderLeaf != 0) > 0)

#endif
