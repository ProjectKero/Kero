#ifndef GAME_LOADSAVESCREENTEXTUREASSETS_H
#define GAME_LOADSAVESCREENTEXTUREASSETS_H

#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/TextureCatalog.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/TextureCacheFade.h"

/* Loads the texture catalogue at `path` into `ctx->textures` (one entry per
 * sub-asset) and keeps the loaded blob in `ctx->dvdAssetList`. Same body as
 * SaveSlotSelect's out-of-line LoadSaveSlotSelectTextureAssets. */
static inline void LoadSaveScreenTextureAssets(char **path, SaveSlotSelectState *ctx) {
    TextureCatalog *list;
    s32 i;
    s32 size;

    list = LoadDvdAssetEntry(path, &size);
    if (list != NULL) {
        s32 count = list->count;

        for (i = 0; i < count; i++) {
            s32 start = list->offsets[i];
            s32 end = list->offsets[i + 1];

            FlushTextureCacheEntry(&ctx->textures[i], (u8 *) list + start, end - start, 0x530);
        }
    }
    ctx->dvdAssetList = list;
}

#endif
