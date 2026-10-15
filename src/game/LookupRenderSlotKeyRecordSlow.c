#include <dolphin/types.h>
#include "game/RenderSlotKeyTable.h"
#include "game/InsertRenderSlotKeyRecordFast.h"
#include "game/InsertRenderSlotKeyRecordSlow.h"
#include "game/LookupRenderSlotKeyRecordFast.h"
#include "game/LookupRenderSlotKeyRecordSlow.h"
#include "game/ResetRenderSlotLookupTable.h"
#include <string.h>

/**
 * @note Address: 0x8013B410
 * @note Size: 0xC0
 *
 * Finds `key` in the table's 16 value buckets (RENDER_SLOT_KEY_HASH); on
 * a match writes the node's value to `outData` and returns its record,
 * else returns NULL.
 * @note Match: 100%
 */
AnimSkeleton *LookupRenderSlotKeyRecordSlow(RenderSlotKeyTable *table, const char *key, void **outData) {
    s32 hash = RENDER_SLOT_KEY_HASH(key);
    RenderSlotKeyNode *node = table->recordBuckets[((u32) hash >> 3) & 0xF];

    for (; node != NULL; node = node->next) {
        if (node->key != NULL && strcmp(node->key, key) == 0) {
            *outData = node->data;
            return &node->body.skeleton;
        }
    }
    return NULL;
}
