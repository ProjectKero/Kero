#ifndef _GAME_LOADDVDASSETENTRY
#define _GAME_LOADDVDASSETENTRY

#include <dolphin/types.h>

/* Real generic "load one DVD asset-table entry, LZ-decompress it if
 * compressed, return the decompressed buffer" loader (was `fn_800A1044`).
 * See game/LoadDvdAssetEntry.c for the full disasm-confirmed writeup.
 * `tableEntry` is the ADDRESS of a `char*` format-string slot inside one
 * of the game's DVD asset-descriptor tables (e.g. g_levelAssetTable /
 * g_titleCatPath) - forwarded verbatim to fn_8012E70C, never dereferenced
 * by this function itself. `sizeOut` is both an input (fn_8012E70C writes
 * the raw loaded byte count there before this function reads it back to
 * compute the compressed payload length) and an output (the final
 * decompressed size, written back on success). Returns NULL if the DVD
 * load failed, if the loaded blob isn't "LZ"-magic-tagged, or if the
 * allocation/decompression failed.
 */
void *LoadDvdAssetEntry(void *tableEntry, s32 *sizeOut);

#endif
