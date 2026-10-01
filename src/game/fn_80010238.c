#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <string.h>
#include "doom/z_zone.h"
#include "game/DvdAssetPaths.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/TextureCacheEntry.h"
#include "game/UpdateTexBindingCacheFade.h"
#include "game/fn_800063B4.h"
#include "game/fn_80010238.h"

extern void *lbl_80167534[5]; /* one catalog path per variant */
extern const f32 lbl_8029C9AC;
extern const f32 lbl_8029CA20;

/* Texture entry k of the level context (0xC bytes each from +0x488). */
#define LEVEL_TEX(k) ((TextureCacheEntry *) (level + 0x488 + (k) * sizeof(TextureCacheEntry)))

/* Copies the variant's slice `index` (its offset word and the next) over the
 * default slice: the bytes go where the default slice starts, and the
 * default slice's end offset follows them. Returns the slice's length. */
static inline s32 CopyVariantSlice(u32 *catalog, u32 *variantSlice, s32 index) {
    s32 length = variantSlice[index + 1] - variantSlice[index];

    memcpy((u8 *) catalog + catalog[index], (u8 *) catalog + variantSlice[index], length);
    catalog[index + 1] = catalog[index] + length;
    return length;
}

/**
 * @note Address: 0x80010238
 * @note Size: 0x2B0
 * @note Match: 91.87% (fuzzy)
 *
 * Loads the in-level texture sets for `ctx`. The game texture catalog is a
 * table of offsets (words i and i + 1 bound image i). For a variant above 0
 * (fn_800063B4) that variant's own slice, whose offsets sit at +0x6C + 8 *
 * variant, is copied over the default one at +0x6C. The catalog is then
 * shrunk to fit and kept at +0x5E4, and its images become the level's
 * texture entries (+0x488, 0xC bytes each): entry 2 from the first image,
 * entries 3-11 from the next nine, 12 from the next, 13-27 from fifteen
 * more, and entries 0 and 1 from the trimmed slices. The variant's own
 * catalog (kept at +0x5E8) gives entry 28. Finally the fade values (+0x470
 * to +0x47F) are reset.
 *
 * NonMatching, and not just register numbering: retail's prologue saves five
 * registers (stmw r27) where this compile saves four, so retail keeps one
 * more value live across a call. Not found yet; keeping the two trimmed slice
 * lengths apart, holding the running total in a register and an inline slice
 * copy did not change the count.
 */
void fn_80010238(void *ctx) {
    u8 *level = ctx;
    s32 size;
    s32 variant = fn_800063B4();
    u32 *catalog = LoadDvdAssetEntry(&g_gameTexCatPath, &size);
    u32 *variantSlice;
    void *variantCatalog;
    s32 keepFirst;
    s32 keepSecond;
    u32 *cursor;
    s32 i;

    if (catalog != NULL) {
        if (variant > 0) {
            variantSlice = catalog + variant * 2;
            keepFirst = CopyVariantSlice(catalog, variantSlice, 0x6C / 4);
            size = catalog[0x6C / 4] + keepFirst;
            keepSecond = CopyVariantSlice(catalog, variantSlice, 0x70 / 4);
            size += keepSecond;
        } else {
            size = catalog[0x74 / 4];
        }
        catalog = Z_Realloc(catalog, size);
        UpdateTexBindingCacheFade(LEVEL_TEX(2), (u8 *) catalog + catalog[1], catalog[2] - catalog[1], 1, 0x520, 0, 0, lbl_8029CA20);
        cursor = catalog;
        for (i = 0; i < 9; i++, cursor++) {
            UpdateTexBindingCacheFade(LEVEL_TEX(3 + i), (u8 *) catalog + cursor[2], cursor[3] - cursor[2], 1, 0x520, 0, 0, lbl_8029CA20);
        }
        UpdateTexBindingCacheFade(LEVEL_TEX(12), (u8 *) catalog + catalog[0x2C / 4], catalog[0x30 / 4] - catalog[0x2C / 4], 1, 0x530, 0, 0, lbl_8029CA1C);
        cursor = catalog;
        for (i = 0; i < 15; i++, cursor++) {
            UpdateTexBindingCacheFade(LEVEL_TEX(13 + i), (u8 *) catalog + cursor[0x30 / 4], cursor[0x34 / 4] - cursor[0x30 / 4], 1, 0x530, 0, 0, lbl_8029CA20);
        }
        UpdateTexBindingCacheFade(LEVEL_TEX(0), (u8 *) catalog + catalog[0x6C / 4], catalog[0x70 / 4] - catalog[0x6C / 4], 1, 0x520, 0, 0, lbl_8029CA20);
        UpdateTexBindingCacheFade(LEVEL_TEX(1), (u8 *) catalog + catalog[0x70 / 4], catalog[0x74 / 4] - catalog[0x70 / 4], 1, 0x520, 0, 0, lbl_8029CA20);
    }
    *(void **) (level + 0x5E4) = catalog;
    variantCatalog = LoadDvdAssetEntry((char **) &lbl_80167534[fn_800063B4()], &size);
    if (variantCatalog != NULL) {
        u32 *words = variantCatalog;
        UpdateTexBindingCacheFade(LEVEL_TEX(28), (u8 *) variantCatalog + words[1], words[2] - words[1], 1, 0x520, 0, 0, lbl_8029CA20);
    }
    *(void **) (level + 0x5E8) = variantCatalog;
    *(f32 *) (level + 0x474) = lbl_8029CA20;
    *(u8 *) (level + 0x47D) = 0;
    *(u8 *) (level + 0x47F) = 0xFF;
    *(u8 *) (level + 0x47E) = 0xFF;
    *(f32 *) (level + 0x478) = lbl_8029CA20;
    *(f32 *) (level + 0x470) = lbl_8029C9AC;
}
