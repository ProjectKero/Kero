#ifndef GAME_TEXTURECATALOG_H
#define GAME_TEXTURECATALOG_H

#include <dolphin/types.h>

/* A loaded .cat texture catalogue (g_commTexCatPath, g_saveTexCatPath, ...):
 * `count` images, image i at `offsets[i]` bytes from the start of the
 * catalogue; `offsets[count]` marks the end of the last one, so image i is
 * `offsets[i + 1] - offsets[i]` bytes. */
typedef struct TextureCatalog {
    s32 count;
    s32 offsets[1]; /* `count` + 1 entries */
} TextureCatalog;

/* Image `i` of `catalog`. */
static inline void *TextureCatalogImage(TextureCatalog *catalog, s32 i) {
    return (u8 *) catalog + catalog->offsets[i];
}

/* The size in bytes of image `i` of `catalog`. */
static inline s32 TextureCatalogImageSize(TextureCatalog *catalog, s32 i) {
    return catalog->offsets[i + 1] - catalog->offsets[i];
}

#endif
