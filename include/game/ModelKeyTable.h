#ifndef _GAME_MODELKEYTABLE
#define _GAME_MODELKEYTABLE

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AnimSkeleton.h"

/* One key's entry. Type 1 (the link chains) holds a parsed resource and
 * the bounds ParseResourceBlobAndComputeBounds computed; type 2 (the
 * record chains) holds a heap copy of skeleton data and the skeleton
 * BuildAnimSkeleton built from it. */
typedef struct ModelKeyNode {
    struct ModelKeyNode *next; /* 0x00 */
    u8 type;                        /* 0x04 */
    u8 bucketIndex;                 /* 0x05 */
    struct ParsedBlobHeader *data;                     /* 0x08 - heap-owned */
    const char *key;                /* 0x0C */
    union {
        struct {
            Vec vecA;
            Vec vecB;
        } bounds;                   /* type 1 */
        AnimSkeleton skeleton;      /* type 2 */
    } body;                         /* 0x10 */
} ModelKeyNode;

/* The scene's key -> resource lookup table (Scene.modelKeyTable):
 * two 16-bucket hash chains over one bump-allocated node pool. */
typedef struct ModelKeyTable {
    s32 capacity;                       /* 0x00 */
    s32 count;                          /* 0x04 */
    ModelKeyNode *linkBuckets[16];   /* 0x08 - type 1 */
    ModelKeyNode *recordBuckets[16]; /* 0x48 - type 2 */
    ModelKeyNode nodes[1];           /* 0x88 - really `capacity` nodes */
} ModelKeyTable;

/* A key's bucket: sums of its first four characters. */
#define MODEL_KEY_HASH(key) (0xD + ((key)[0] << 1) + ((key)[1] >> 1) + (key)[2] + (key)[3])

void ResetModelKeyTable(ModelKeyTable *table);

AnimSkeleton *InsertModelKeyRecordSlow(ModelKeyTable *table, const char *key, void *data, s32 dataSize, void **outData);

struct ParsedBlobHeader *InsertModelKeyRecordFast(ModelKeyTable *table, const char *key, void *data, s32 dataSize, Vec *outVecA, Vec *outVecB);

struct ModelKeyTable *AllocModelKeyTable(s32 count);

#endif
