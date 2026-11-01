#include <dolphin/types.h>
#include <string.h>
#include "game/RenderSlotKeyTable.h"
#include "game/LookupRenderSlotKeyRecordFast.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/LookupRenderSlotKeyRecordSlow.h"
#include "game/AnimSkeleton.h"

/**
 * @note Address: 0x8013B4D0
 * @note Size: 0xF4
 * @note Match: 100%
 *
 * Finds `key` in the table's 16 bounds buckets (RENDER_SLOT_KEY_HASH);
 * on a match copies the node's two bounds vectors to `outVecA`/`outVecB`
 * and returns its data, else returns NULL.
 */
ParsedBlobHeader *LookupRenderSlotKeyRecordFast(RenderSlotKeyTable *table, const char *key, RawWords3 *outVecA, void *outVecB) {
    s32 hash = RENDER_SLOT_KEY_HASH(key);
    RenderSlotKeyNode *node = table->linkBuckets[(hash >> 3) & 0xF];

    for (; node != NULL; node = node->next) {
        if (node->key != NULL && strcmp(node->key, key) == 0) {
            *(RawWords3 *) outVecA = node->body.bounds.vecA;
            *(RawWords3 *) outVecB = node->body.bounds.vecB;
            return node->data;
        }
    }
    return NULL;
}

/**
 * @note Address: 0x8013B410
 * @note Size: 0xC0
 * @note Match: 100%
 *
 * Finds `key` in the table's 16 value buckets (RENDER_SLOT_KEY_HASH); on
 * a match writes the node's value to `outData` and returns its record,
 * else returns NULL.
 */
AnimSkeleton *LookupRenderSlotKeyRecordSlow(RenderSlotKeyTable *table, const char *key, void **outData) {
    s32 hash = RENDER_SLOT_KEY_HASH(key);
    RenderSlotKeyNode *node = table->recordBuckets[(hash >> 3) & 0xF];

    for (; node != NULL; node = node->next) {
        if (node->key != NULL && strcmp(node->key, key) == 0) {
            *outData = node->data;
            return &node->body.skeleton;
        }
    }
    return NULL;
}
