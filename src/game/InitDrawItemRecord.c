#include <dolphin/types.h>
#include <string.h>
#include "game/InitDrawItemRecord.h"
#include "game/DrawItemListSetup.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"

/**
 * @note Address: 0x8012D4F8
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Sets up a draw item with default sampling: clamped, linear filtering.
 */
void InitDrawItemRecord(DrawItemRecord *record) {
    memset(record, 0, sizeof(DrawItemRecord));
    record->wrapT = GX_CLAMP;
    record->wrapS = GX_CLAMP;
    record->magFilt = GX_LINEAR;
    record->minFilt = GX_LINEAR;
    record->unk11 = 1;
    record->maxAniso = GX_ANISO_2;
}

/**
 * @note Address: 0x8012D54C
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Tiny slot-pointer helper: returns `base + index*0x24 + 0x14` - same
 * shape as game/GetTexCacheEntryPtr.c's own 0x40-byte-stride/+8-offset
 * helper, but a different array (0x24-byte stride, +0x14 field
 * offset) - the message texture cache indexed via
 * `&g_renderState+0x1168` (see game/MessageTextureCache.c/
 * BindTextRenderState.c/FlushMessageTextureCacheEntry.c, all of which
 * previously called this as an opaque extern). Confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_8012D4A0_text.s) and
 * byte-diffed IDENTICAL against retail (rawdiff, 2026-09-22).
 */
DrawItemList *GetTextureCacheSlot(TexBindingCache *cache, s32 index) {
    return &cache->entries[index];
}
