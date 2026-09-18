#ifndef _GAME_SKINNEDMESHENTRY
#define _GAME_SKINNEDMESHENTRY

#include <dolphin/types.h>
#include <dolphin/vec.h>

/* The shared per-record mesh-entry sub-object (`record+0x20`) that
 * game/BlendVertexSkinningWeights.c/game/TestSweepVsSkinnedMeshEntry.c/
 * game/TestSweepVsStaticMeshEntry.c all operate on - cross-confirmed
 * field-by-field across all 3 files (see each function's own doc
 * comment for the full derivation). A flexible-length struct: `positions`
 * is really `Vec[vertexCount]`, followed immediately (at
 * `+0x10 + vertexCount*sizeof(Vec)`) by either a variable-length
 * blend-weight stream (`blendStreamByteLen` bytes, when skinned) or a
 * second `unk2`-count `Vec`-stride array (when not), and then a
 * u16-length-prefixed face-index array (`cur` in each consuming
 * function) - kept as raw offset casts past the fixed header since a C
 * struct can't express that trailing shape directly. */
typedef struct SkinnedMeshEntry {
    u16 vertexCount;         /* 0x00 - N, rest-pose vertex count (Vec[N] at +0x10) */
    u16 unk2;                  /* 0x02 - only read on the unskinned path (blendStreamByteLen == 0), multiplied by sizeof(Vec) like a second array's own count */
    u16 faceCount;                /* 0x04 - outer per-record loop bound (number of face sub-records to test), read the same way on both paths */
    u16 blendStreamByteLen;          /* 0x08 - nonzero selects the skinned path; the trailing blend-weight stream's own byte length */
    u8 unkA[6];
    Vec positions[1];                   /* 0x10 - flexible array, real length is vertexCount */
} SkinnedMeshEntry;

#endif
