#ifndef _GAME_PARSERESOURCEBLOBANDCOMPUTEBOUNDS
#define _GAME_PARSERESOURCEBLOBANDCOMPUTEBOUNDS

#include <dolphin/types.h>

/* This function's own 0x60-byte header, built fresh in ParseResourceBlobAndComputeBounds
 * and returned directly as the whole handle (unlike game/InsertRenderSlotKeyRecordSlow.c's/
 * game/InsertRenderSlotKeyRecordFast.c's separate bump-pool-node + heap-copy split): the
 * caller's raw `data` blob is copied in immediately after this header, in
 * the SAME GameHeapAlloc allocation - the returned pointer IS both the
 * header and (at +0x60) the copied blob. Field names beyond the confirmed
 * offsets/roles below are unconfirmed; no real struct name found anywhere
 * else in this project. */
typedef struct ParsedBlobHeader {
    u8 flags;             /* 0x00 - bit 0 set if any record below (pass 3) was flagged 1 */
    u8 type;                /* 0x01 - always 3 */
    u16 recordCount;          /* 0x02 - copy of the raw blob's own record count (blob+0x18) */
    void **recordTable;        /* 0x04 - the raw blob's own record-offset table (blob+0x1C's target), fixed up in place to hold absolute pointers instead of blob-relative offsets (pass 3) */
    u32 extraCount;              /* 0x08 - copy of the raw blob's own trailing-table count (blob+0x28) */
    void **extraTable;             /* 0x0C - recordTable + recordCount, only set if extraCount != 0 */
    u8 unk10[0x48];
    u16 texCacheGeneration;          /* 0x58 - RenderState.texCacheBase array's own +4 word, truncated to u16 (see below) */
    u16 messageTexCacheGeneration;     /* 0x5A - RenderState.messageTexCacheBase array's own +4 word, truncated to u16 */
} ParsedBlobHeader; /* size 0x60 */

ParsedBlobHeader *ParseResourceBlobAndComputeBounds(void *data, s32 dataSize, void *outVecA, void *outVecB);

#endif
