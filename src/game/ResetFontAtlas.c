#include <dolphin/types.h>
#include <string.h>

#include "game/Font.h"
#include "game/ResetFontAtlas.h"
#include "game/RenderPipelineState.h"
#include "game/TexBindingCache.h"
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"

/**
 * @note Address: 0x80137D8C
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Clears `atlas` and sets it up for the font texture `image` (`size`
 * bytes) with `cellWidth` x `cellHeight` glyph cells; sizingMode gets bit
 * 0x2000. With an image, also records the texture's size and how many
 * cells fit in a row. Returns whether there was an image.
 */
BOOL InitFontAtlas(FontAtlasContext *atlas, TexImageDesc *image, s32 size, s32 cellWidth, s32 cellHeight, s32 sizingMode) {
    memset(atlas, 0, sizeof(FontAtlasContext));

    atlas->measureCellWidth = cellWidth;
    atlas->measureCellHeight = cellHeight;
    atlas->sizingMode = (u16) sizingMode | 0x2000;
    atlas->imageSize = size;
    atlas->image = image;

    if (atlas->image != NULL) {
        atlas->textureWidth = atlas->image->width;
        atlas->textureHeight = atlas->image->height;
        atlas->cellsPerRow = atlas->textureWidth / cellWidth;
    }

    return atlas->image != NULL;
}

/**
 * @note Address: 0x80137D7C
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Sets `atlas`'s glyph table and the two words after it.
 */
void SetFontAtlasGlyphTable(FontAtlasContext *atlas, GlyphTableEntry *glyphTable, u16 *sjisGlyphs, u16 *sjisExtGlyphs) {
    atlas->glyphTable = glyphTable;
    atlas->sjisGlyphs = sjisGlyphs;
    atlas->sjisExtGlyphs = sjisExtGlyphs;
}

/**
 * @note Address: 0x80137C70
 * @note Size: 0x10C
 * @note Match: 100%
 *
 * Loads a font atlas's texture into the texture cache, binds it as a
 * one-item draw list, and recomputes the atlas's cell UV scales. Returns
 * whether the texture fit in the cache.
 */
BOOL ResetFontAtlas(FontAtlasContext *atlas) {
    RenderState *renderState = &g_renderState;
    DrawItemListDesc desc;

    memset(&desc, 0, sizeof(DrawItemListDesc));
    desc.flags |= DRAW_ITEM_LIST_FLAG_ALPHA_SOURCE | DRAW_ITEM_LIST_FLAG_UNUSED_40 | DRAW_ITEM_LIST_FLAG_ALPHA_TEST | DRAW_ITEM_LIST_FLAG_BLEND | DRAW_ITEM_LIST_FLAG_UNUSED_02;
    desc.defaultChanColor.packed = 0xFFFFFFFF;

    atlas->fontTexIndex = AddTexObjCacheEntry(renderState->texObjCache, atlas->image + 1, atlas->image);

    desc.itemCount = 1;
    InitDrawItemRecord(&desc.item);
    desc.item.texIndex = atlas->fontTexIndex;
    desc.item.type = 3;
    desc.item.colorRemapPrev = 1;

    atlas->textureId = AppendTextureCacheEntryIndex(renderState->texBindingCache, &desc);

    if (!(atlas->sizingMode & FONT_SIZING_FIXED_CELL_WIDTH)) {
        atlas->atlasCellWidth = ((atlas->measureCellWidth << 14) / atlas->textureWidth);
    } else {
        atlas->atlasCellWidth = (0x4000 / atlas->textureWidth);
    }

    atlas->atlasRowHeight = ((atlas->measureCellHeight << 14) / atlas->textureHeight);
    atlas->atlasCellHeight = (0x4000 / atlas->textureHeight);

    return atlas->fontTexIndex >= 0;
}
