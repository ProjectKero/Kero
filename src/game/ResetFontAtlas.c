#include <dolphin/types.h>
#include <string.h>
#include "game/Message.h"
#include "game/ResetFontAtlas.h"
#include "game/RenderPipelineState.h"
#include "game/TexObjCache.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/DrawItemListSetup.h"


/**
 * @note Address: 0x80137C70
 * @note Size: 0x10C
 * @note Match: 100.00% (fuzzy)
 *
 * Loads a font atlas's texture into the texture cache, binds it as a
 * one-item draw list, and recomputes the atlas's cell UV scales. Returns
 * whether the texture fit in the cache.
 */
BOOL ResetFontAtlas(void *a) {
    FontAtlasContext *atlas = (FontAtlasContext *) a;
    RenderState *renderState = &g_renderState;
    DrawItemListDesc desc;

    memset(&desc, 0, sizeof(DrawItemListDesc));
    desc.flags |= 0x472;
    desc.defaultChanColor = 0xFFFFFFFF;

    atlas->fontTexIndex = AddTexObjCacheEntry(renderState->texObjCache, atlas->image + 1, atlas->image);

    desc.itemCount = 1;
    InitDrawItemRecord(&desc.item);
    desc.item.unk8 = atlas->fontTexIndex;
    desc.item.type = 3;
    desc.item.unk2 = 1;

    atlas->textureId = AppendTextureCacheEntryIndex(renderState->texBindingCache, &desc);

    if (!(atlas->sizingMode & 0x80)) {
        atlas->atlasCellWidth = (s16) (((s32) atlas->measureCellWidth << 14) / atlas->textureWidth);
    } else {
        atlas->atlasCellWidth = (s16) (0x4000 / atlas->textureWidth);
    }

    atlas->unk2A = (s16) (((s32) atlas->measureCellHeight << 14) / atlas->textureHeight);
    atlas->atlasCellHeight = (s16) (0x4000 / atlas->textureHeight);

    return atlas->fontTexIndex >= 0;
}
