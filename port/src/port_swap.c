/* Converts the game's big-endian data files to native byte order after
 * they are loaded. Each function handles one file format, in place. */
#include <dolphin/types.h>

#include "game/Font.h"
#include "game/TexBindingCache.h"
#include "game/TextureCatalog.h"

static inline u16 Swap16(u16 v) { return __builtin_bswap16(v); }
static inline u32 Swap32(u32 v) { return __builtin_bswap32(v); }

#define SWAP16(field) ((field) = Swap16(field))
#define SWAP32(field) ((field) = Swap32(field))

void PortSwapTexImageDesc(TexImageDesc *image) {
    SWAP16(image->width);
    SWAP16(image->height);
    SWAP16(image->flags);
    SWAP32(image->size);
}

void PortSwapTexturePair(TexturePair *pair) {
    if (pair == NULL) {
        return;
    }
    SWAP32(pair->firstOffset);
    SWAP32(pair->secondOffset);
    SWAP32(pair->endOffset);
    PortSwapTexImageDesc(TexturePairFirst(pair));
    PortSwapTexImageDesc(TexturePairSecond(pair));
}

/* A .cat file: an image count, count + 1 offsets (the last one is the end
 * of the file) and the images, each a TexImageDesc and its pixels. Two
 * entries can share an image. */
void PortSwapTextureCatalog(TextureCatalog *catalog) {
    s32 count;
    s32 i;
    s32 j;

    if (catalog == NULL) {
        return;
    }
    SWAP32(catalog->count);
    count = catalog->count;
    for (i = 0; i <= count; i++) {
        SWAP32(catalog->offsets[i]);
    }
    for (i = 0; i < count; i++) {
        for (j = 0; j < i; j++) {
            if (catalog->offsets[j] == catalog->offsets[i]) {
                break;
            }
        }
        if (j == i && catalog->offsets[i] != catalog->offsets[i + 1]) {
            PortSwapTexImageDesc(TextureCatalogImage(catalog, i));
        }
    }
}
