#ifndef GAME_REBASEDRAWITEMTEXTURES_H
#define GAME_REBASEDRAWITEMTEXTURES_H

#include <dolphin/types.h>
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"

/* Adds `bias` to the texture index of every item of `list` that has one
 * (non-negative); used when a resource's bindings are appended after the
 * textures already in the cache. */
static inline void RebaseDrawItemTextures(DrawItemList *list, s32 bias) {
    if (list->itemCount != 0) {
        s32 j;

        for (j = 0; j < list->itemCount; j++) {
            if (list->items[j].texIndex >= 0) {
                list->items[j].texIndex += bias;
            }
        }
    }
}

#endif
