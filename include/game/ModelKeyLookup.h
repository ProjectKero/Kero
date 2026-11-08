#ifndef GAME_MODELKEYLOOKUP_H
#define GAME_MODELKEYLOOKUP_H

#include <dolphin/types.h>
#include "game/AnimSkeleton.h"
#include "game/ModelKeyTable.h"
#include "game/AttachPoint.h"
#include "game/ShapeRecord.h"
#include "dolphin/mtx.h"

AnimSkeleton *LookupModelKeyRecordSlow(ModelKeyTable *table, const char *key, void **outData);

struct ParsedBlobHeader *LookupModelKeyRecordFast(ModelKeyTable *table, const char *key, Vec *outVecA, Vec *outVecB);

/* A model resource as loaded; ParseResourceBlobAndComputeBounds copies it
 * right after its ParsedBlobHeader. The offsets are from the resource's
 * start. */
typedef struct ResourceBlob {
    u32 texCount;         /* 0x00: textures (TexImageDesc + image, packed) */
    u32 texOffset;        /* 0x04 */
    u8 pad08[4];
    u32 bindingCount;     /* 0x0C: texture bindings (DrawItemListDesc, packed) */
    u32 bindingOffset;    /* 0x10 */
    u8 pad14[4];
    s32 shapeCount;       /* 0x18: shape records */
    u32 shapeTableOffset; /* 0x1C: their offsets, fixed up to pointers in place */
    u8 pad20[8];
    u32 attachPointCount; /* 0x28: AttachPoints, packed after the shape table */
} ResourceBlob;

/* The 0x60-byte header ParseResourceBlobAndComputeBounds builds and returns
 * as the whole handle (unlike InsertModelKeyRecordSlow's/
 * InsertModelKeyRecordFast's separate bump-pool-node + heap-copy
 * split): the caller's raw `data` blob is copied in immediately after this
 * header, in the SAME Z_Malloc allocation - the returned pointer IS both the
 * header and (at +0x60) the copied blob. */
typedef struct ParsedBlobHeader {
    u8 flags;             /* 0x00 - bit 0 set if any record below (pass 3) was flagged 1 */
    u8 type;                /* 0x01 - always 3 */
    u16 recordCount;          /* 0x02 - copy of the raw blob's own record count (blob+0x18) */
    ShapeRecord **recordTable; /* 0x04 - the raw blob's own record-offset table (blob+0x1C's target), fixed up in place to hold absolute pointers instead of blob-relative offsets (pass 3) */
    s32 attachPointCount;        /* 0x08 - copy of the raw blob's own attach point count (blob+0x28) */
    AttachPoint *attachPoints;     /* 0x0C - recordTable + recordCount, only set if attachPointCount != 0 */
    AnimSkeleton skeletons[2];      /* 0x10 - [0] is the key table's skeleton, copied by
                                     * AllocActorFromKey; SwitchAnimChannel picks [1]
                                     * for channel indices >= 0x8000 */
    void *skeletonData[2];          /* 0x50 - the data skeletons[i] points into;
                                     * [1] is heap-owned (PoolNodeReleaseHook frees it) */
    u16 firstTexIndex;               /* 0x58 - texObjCache index of this blob's first texture */
    u16 firstTexBindingIndex;        /* 0x5A - texBindingCache index of its first binding */
    u8 pad5C[4];
} ParsedBlobHeader; /* size 0x60; the resource (ResourceBlob) follows */

ParsedBlobHeader *ParseResourceBlobAndComputeBounds(void *data, s32 dataSize, Vec *outVecA, Vec *outVecB);

#endif
