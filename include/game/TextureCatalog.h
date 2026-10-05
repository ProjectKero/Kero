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

#endif
