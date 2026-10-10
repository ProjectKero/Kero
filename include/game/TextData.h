#ifndef GAME_TEXTDATA_H
#define GAME_TEXTDATA_H

#include <dolphin/types.h>

/* An "LZ" asset: the magic, the decompressed size (little-endian), then a
 * zlib stream. DecompressLzBuffer unpacks it. */
typedef struct {
    u8 magic[2];
    u8 decompSizeLE[4];
    u8 zlibStream[0x25BC - 6];
} LzAsset;

extern LzAsset g_textStringIndexBlob;

/* The compressed sizes of g_textStringBlob and g_textStringIndexBlob. */
extern s32 g_textStringBlobSize;
extern s32 g_textStringIndexBlobSize;

#endif
