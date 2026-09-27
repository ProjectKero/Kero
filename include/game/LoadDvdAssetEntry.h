#ifndef _GAME_LOADDVDASSETENTRY
#define _GAME_LOADDVDASSETENTRY

#include <dolphin/types.h>

/* Real generic "load one DVD asset-table entry, LZ-decompress it if
 * compressed, return the decompressed buffer" loader (was `fn_800A1044`).
 * See game/LoadDvdAssetEntry.c for the full disasm-confirmed writeup.
 * `tableEntry` is the ADDRESS of a `char*` format-string slot inside one
 * of the game's DVD asset-descriptor tables (e.g. g_stateAssetTable /
 * g_titleCatPath) - forwarded verbatim to OpenAndReadDvdAudioStream, never dereferenced
 * by this function itself. `sizeOut` is both an input (OpenAndReadDvdAudioStream writes
 * the raw loaded byte count there before this function reads it back to
 * compute the compressed payload length) and an output (the final
 * decompressed size, written back on success). Returns NULL if the DVD
 * load failed, if the loaded blob isn't "LZ"-magic-tagged, or if the
 * allocation/decompression failed.
 */
void *LoadDvdAssetEntry(char **path, s32 *sizeOut);

/* Decompresses an "LZ"-tagged buffer into a new heap buffer; NULL if it
 * isn't compressed or decompression fails. */
void *DecompressLzBuffer(void *src, s32 srcSize, s32 *sizeOut);

#endif
