#include <dolphin/types.h>
#include <string.h>
#include "doom/z_zone.h"
#include "game/RenderSlotKeyTable.h"
#include "game/InsertRenderSlotKeyRecordFast.h"
#include "game/InsertRenderSlotKeyRecordSlow.h"
#include "game/LookupRenderSlotKeyRecordFast.h"
#include "game/LookupRenderSlotKeyRecordSlow.h"
#include "game/ResetRenderSlotLookupTable.h"

/**
 * @note Address: 0x8013BA7C
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * Teardown/reset counterpart of game/AllocRenderSlotKeyTable.c's own
 * `AllocRenderSlotKeyTable(count)` - that allocator builds a single
 * `count*0x30+0x88`-byte buffer: an 0x88-byte header (`count` at +0,
 * one other field at +4, two 16-entry bucket-head arrays at +8..+0x47
 * and +0x48..+0x87) followed by `count` 0x30-byte records at +0x88.
 * Sole confirmed caller: ResetScene, on
 * `g_scene->renderSlotLookupTable` (allocated via
 * `AllocRenderSlotKeyTable(0x80)` in InitScene) -
 * the same 16-bucket hash tables game/LookupRenderSlotKeyRecordFast.c/
 * game/LookupRenderSlotKeyRecordSlow.c/game/InsertRenderSlotKeyRecordFast.c/
 * game/InsertRenderSlotKeyRecordSlow.c walk (+8 array = the "fast" table,
 * +0x48 array = the "slow" table, matching those files' own documented
 * offsets).
 *
 * Clears `table`'s own +4 field, then for each of the 16 bucket indices:
 * walks the +8 (fast) bucket's singly-linked node chain (next pointer at
 * node+0), freeing each node's own +8 sub-object via Z_Free if
 * non-NULL, then nulls that bucket head; then walks the +0x48 (slow)
 * bucket's chain the same way, but ALSO calls
 * `FreeAnimSkeleton(&node->body.skeleton)` on every node
 * before freeing its own +8 sub-object, then nulls that bucket head too.
 * Note neither loop unlinks/frees the node structs themselves - only
 * their owned +8 sub-object and (slow-list only) the node's skeleton;
 * the nodes are presumably part
 * of the fixed `records[count]` array reclaimed below, not individually
 * heap-allocated.
 *
 * After all 16 buckets are processed, memsets the whole `records[count]`
 * area (`table+0x88`, `count*0x30` bytes, `count` read fresh from
 * `table+0`) back to 0, then redundantly clears `table`'s own +4 field a
 * second time (same address as the very first store - literal retail
 * shape, not a copy/paste mistake on this side).
 *
 * Raw offset casts throughout.
 */
void ResetRenderSlotLookupTable(RenderSlotKeyTable *table) {
    s32 i;
    RenderSlotKeyNode *node;

    table->count = 0;

    for (i = 0; i < 16; i++) {

        for (node = table->linkBuckets[i]; node != NULL; node = node->next) {
            if (node->data != NULL) {
                Z_Free(node->data);
            }
        }
        table->linkBuckets[i] = NULL;

        for (node = table->recordBuckets[i]; node != NULL; node = node->next) {
            FreeAnimSkeleton(&node->body.skeleton);
            if (node->data != NULL) {
                Z_Free(node->data);
            }
        }
        table->recordBuckets[i] = NULL;
    }

    memset(table->nodes, 0, table->capacity * sizeof(RenderSlotKeyNode));
    table->count = 0;
}
