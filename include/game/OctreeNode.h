#ifndef GAME_OCTREENODE_H
#define GAME_OCTREENODE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/PlaneOutcode.h"

/* A unit normal quantized to s16 with 14 fractional bits (the scale GQR6
 * and the decal drawer's GX vertex format use). */
typedef struct OctreeNormal {
    s16 x, y, z;
    s16 pad;
} OctreeNormal;

/* A mesh vertex in a leaf's vertex pool. */
typedef struct OctreeVertex {
    /* +0x00 */ Vec pos;
    /* +0x0C */ OctreeNormal normal;
    /* +0x14 */ u8 unk14[0x10];
} OctreeVertex;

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

/**
 * A node of the collision mesh octree whose root g_scene->field0x1C points
 * to (AllocAndInitAabbObject, 0xAA0 bytes). A branch uses `children`; a
 * leaf holds the mesh faces inside its box. Leaves the ground probes
 * collect are linked through `next`. The root caches the last ground plane
 * a probe selected in `cachedPlane`/`cachedKind`.
 */
typedef struct OctreeNode {
    /* +0x000 */ struct OctreeNode *children[8]; /* only valid when !isLeaf */
    /* +0x020 */ f32 extentMin[3];
    /* +0x02C */ f32 extentMax[3];
    /* +0x038 */ u8 unk38[8];
    /* +0x040 */ struct OctreeNode *next;
    /* +0x044 */ u16 unk44;
    /* +0x046 */ u16 isLeaf;
    /* +0x048 */ u16 triCount;
    /* +0x04A */ u16 quadCount;
    /* +0x04C */ OctreeFace *tris;
    /* +0x050 */ OctreeFace *quads;
    /* +0x054 */ u8 unk54[0x2D4 - 0x54];
    /* +0x2D4 */ OctreeVertex *vertices;
    /* +0x2D8 */ u8 unk2D8[0x360 - 0x2D8];
    /* +0x360 */ Plane cachedPlane;
    /* +0x370 */ u16 cachedKind;
} OctreeNode;

/* Leaf test used by the octree walks (for OctreeNode and RenderOctreeNode).
 * Retail materializes the flag as 0/1 and tests that value > 0, which is
 * the shape of a macro like this one. */
#define OCTREE_IS_LEAF(node) (((node)->isLeaf != 0) > 0)

#endif
