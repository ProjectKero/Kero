#include <dolphin/types.h>
#include "game/RenderSlotKeyTable.h"
#include "game/InsertRenderSlotKeyRecordFast.h"
#include "game/InsertRenderSlotKeyRecordSlow.h"
#include "game/LookupRenderSlotKeyRecordFast.h"
#include "game/LookupRenderSlotKeyRecordSlow.h"
#include "game/ResetRenderSlotLookupTable.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include <string.h>

/**
 * @note Address: 0x8013B4D0
 * @note Size: 0xF4
 *
 * Finds `key` in the table's 16 bounds buckets (RENDER_SLOT_KEY_HASH);
 * on a match copies the node's two bounds vectors to `outVecA`/`outVecB`
 * and returns its data, else returns NULL.
 * @note Match: 100%
 */
ParsedBlobHeader *LookupRenderSlotKeyRecordFast(RenderSlotKeyTable *table, const char *key, void *outVecA, void *outVecB) {
    s32 hash = RENDER_SLOT_KEY_HASH(key);
    RenderSlotKeyNode *node = table->linkBuckets[((u32) hash >> 3) & 0xF];

    for (; node != NULL; node = node->next) {
        if (node->key != NULL && strcmp(node->key, key) == 0) {
            *(RawWords3 *) outVecA = node->body.bounds.vecA;
            *(RawWords3 *) outVecB = node->body.bounds.vecB;
            return node->data;
        }
    }
    return NULL;
}
