#ifndef _GAME_SKINNEDMESHENTRY
#define _GAME_SKINNEDMESHENTRY

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* The body of a model's collision mesh (ShapeRecord.skinnedMesh): the
 * `vertexCount` rest-pose positions are followed by the blend-weight
 * stream (`blendStreamByteLen` bytes) when the mesh is skinned, else by
 * `normalCount` face normals, and then by `faceCount` faces, each a u16
 * index count and that many u16 vertex indices (the face normals are
 * recomputed from the vertices: TestSweepVsFaceWithComputedNormal). */
typedef struct SkinnedMeshEntry {
    u16 vertexCount;         /* 0x00 */
    u16 normalCount;         /* 0x02: only when not skinned */
    u16 faceCount;           /* 0x04 */
    u16 pad06;
    u16 blendStreamByteLen;  /* 0x08: nonzero when skinned (BlendVertexSkinningWeights) */
    u8 pad0A[6];
    Vec positions[1];        /* 0x10: really `vertexCount` */
} SkinnedMeshEntry;

#endif
