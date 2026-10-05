#ifndef GAME_TEXTURECATALOG_H
#define GAME_TEXTURECATALOG_H

#include <dolphin/types.h>

/* A loaded .cat texture catalogue (e.g. g_commTexCatPath): `count` images,
 * each at `offsets[i]` bytes from the start of the catalogue. */
typedef struct TextureCatalog {
    s32 count;
    s32 offsets[1]; /* `count` entries */
} TextureCatalog;

#endif
