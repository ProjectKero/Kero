#ifndef _GAME_FN_8013EF9C
#define _GAME_FN_8013EF9C

#include <dolphin/types.h>

/* Still-undecompiled generic "decompress one LZ-compressed buffer" step
 * (real address 0x8013EF9C, size 0xD0). Confirmed via direct disasm of its
 * sole 2 known callers' own call-argument shape (game/LoadDvdAssetEntry.c,
 * and the still-unclaimed fn_8006E930 auto-blob, which calls this same
 * entry point 8 times in a row over 8 different sub-blobs of one larger
 * streamed-DVD-read buffer - a strong lead that this is a real, reusable
 * primitive shared by both the single-asset g_levelAssetTable pipeline and
 * a separate multi-sub-resource archive loader, not private to either
 * caller). Internally forwards to a small init/step/close triple
 * (fn_8013C9AC/fn_8013C3DC/fn_8013CB84, all still undecompiled) seeded
 * from a fixed 0x38-byte table at lbl_8029FF00 - looks like a generic
 * bitstream/dictionary decoder object, not chased further.
 *
 * Signature inferred from game/LoadDvdAssetEntry.c's own call:
 * `dst` is the pre-allocated destination buffer, `sizeInOut` is the
 * expected/actual decompressed size (read as an input by the callee in
 * some capacity, since retail unconditionally re-reads it into `*sizeOut`
 * afterward regardless of success/failure), `src`/`srcLen` are the
 * compressed payload (right after the 6-byte "LZ"+size header) and its
 * length. Returns 0 on success, nonzero on failure (confirmed via the
 * `cmpwi r3,0`/`beq` shape at both call sites).
 */
s32 fn_8013EF9C(void *dst, s32 *sizeInOut, const void *src, s32 srcLen);

#endif
