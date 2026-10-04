#ifndef _GAME_RENDERSLOTKEYTABLE
#define _GAME_RENDERSLOTKEYTABLE

#include <dolphin/types.h>
#include "game/AnimSkeleton.h"

/* Three raw words copied as one unit (retail loads and stores them in
 * pairs, which per-field copies don't reproduce). */
typedef struct RawWords3 {
    u32 w[3];
} RawWords3;

/* One key's entry. Type 1 (the link chains) holds a parsed resource and
 * the bounds ParseResourceBlobAndComputeBounds computed; type 2 (the
 * record chains) holds a heap copy of skeleton data and the skeleton
 * BuildAnimSkeleton built from it. */
typedef struct RenderSlotKeyNode {
    struct RenderSlotKeyNode *next; /* 0x00 */
    u8 type;                        /* 0x04 */
    u8 bucketIndex;                 /* 0x05 */
    u16 pad06;
    void *data;                     /* 0x08 - heap-owned */
    const char *key;                /* 0x0C */
    union {
        struct {
            RawWords3 vecA;
            RawWords3 vecB;
        } bounds;                   /* type 1 */
        AnimSkeleton skeleton;      /* type 2 */
    } body;                         /* 0x10 */
} RenderSlotKeyNode;

/* The scene's key -> resource lookup table (Scene.renderSlotLookupTable):
 * two 16-bucket hash chains over one bump-allocated node pool. */
typedef struct RenderSlotKeyTable {
    s32 capacity;                       /* 0x00 */
    s32 count;                          /* 0x04 */
    RenderSlotKeyNode *linkBuckets[16];   /* 0x08 - type 1 */
    RenderSlotKeyNode *recordBuckets[16]; /* 0x48 - type 2 */
    RenderSlotKeyNode nodes[1];           /* 0x88 - really `capacity` nodes */
} RenderSlotKeyTable;

/* A key's bucket: sums of its first four characters. */
#define RENDER_SLOT_KEY_HASH(key) (0xD + ((key)[0] << 1) + ((key)[1] >> 1) + (key)[2] + (key)[3])

void ResetRenderSlotLookupTable(RenderSlotKeyTable *table);
struct ParsedBlobHeader *LookupRenderSlotKeyRecordFast(RenderSlotKeyTable *table, const char *key, void *outVecA, void *outVecB);
AnimSkeleton *LookupRenderSlotKeyRecordSlow(RenderSlotKeyTable *table, const char *key, void **outData);
struct ParsedBlobHeader *InsertRenderSlotKeyRecordFast(RenderSlotKeyTable *table, const char *key, void *data, s32 dataSize, void *outVecA, void *outVecB);
AnimSkeleton *InsertRenderSlotKeyRecordSlow(RenderSlotKeyTable *table, const char *key, void *data, s32 dataSize, void **outData);

#endif
