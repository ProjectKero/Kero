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

extern LzAsset g_bootImagesBlob;

/* The compressed sizes of g_fontAtlasBlob and g_bootImagesBlob. */
extern s32 g_fontAtlasBlobSize;
extern s32 g_bootImagesBlobSize;

#endif
