#include <dolphin/types.h>
#include <dolphin/card.h>
#include <dolphin/dvd.h>

/* Real SDK global `__CARDDiskNone` (include/dolphin/card.h already
 * declares this one without an AT_ADDRESS pin, exactly like that same
 * header's own __CARDBlock - a real data-claim/rename is out of this
 * claim's own scope). Real .bss slot confirmed by this file's own
 * __CARDAccess/__CARDIsWritable relocations, sitting directly after
 * lbl_8026B000's own 2*0x110 bytes (0x8026B000 + 0x220 = 0x8026B220). */
extern const DVDDiskID lbl_8026B220;

/* Real SDK global `__CARDPermMask` (card.h, same no-AT_ADDRESS-pin
 * situation as __CARDDiskNone above). Real .sdata slot confirmed by
 * this file's own __CARDIsWritable relocation. */
extern const u8 lbl_8029BEDA;

/* Real memcmp (MSL runtime library) - this project's own <string.h>
 * memcmp doesn't yet resolve to this exact address (a pre-existing,
 * unrelated MSL/mem.c gap: there's a genuine 0x4C-byte unclaimed range
 * at 0x800F9B30, immediately before that file's own current 0x800F9B7C
 * split boundary - out of this claim's own scope to fix). Called here
 * under its own disasm address instead so this file's own relocations
 * match retail exactly. Declared with plain `int`/`unsigned long` (not
 * this project's own s32/u32) deliberately - real memcmp's own ANSI
 * prototype, matching the `#define memcmp` substitution below; identical
 * types on this platform either way, not a real disagreement with
 * include/dolphin/dvd/dvdlow.h's own s32/u32 declaration of the same
 * address for its own (different) real caller. */
extern int fn_800F9B30(const void *lhs, const void *rhs, unsigned long count);
#define memcmp fn_800F9B30

/**
 * @note Address: 0x800E788C
 * @note Size: 0x68
 *
 * Real SDK function `__CARDCompareFileName` (Dolphin CARD library).
 * Ported directly from pikmin2's identically-built
 * src/Dolphin/card/CARDOpen.c.
 */
BOOL __CARDCompareFileName(CARDDir *entry, const char *fileName) {
    char *entName;
    char c1;
    char c2;
    int n;

    entName = (char *) entry->fileName;
    n = CARD_FILENAME_MAX;
    while (0 <= --n) {
        if ((c1 = *entName++) != (c2 = *fileName++)) {
            return FALSE;
        } else if (c2 == '\0') {
            return TRUE;
        }
    }

    if (*fileName == '\0') {
        return TRUE;
    }

    return FALSE;
}

/**
 * @note Address: 0x800E78F4
 * @note Size: 0x94
 *
 * Real SDK function `__CARDAccess` (Dolphin CARD library). Ported
 * directly from pikmin2's identically-built src/Dolphin/card/CARDOpen.c.
 */
s32 __CARDAccess(CARDControl *card, CARDDir *entry) {
    const DVDDiskID *diskID = card->diskID;
    if (entry->gameName[0] == 0xFF) {
        return CARD_RESULT_NOFILE;
    }

    if (diskID == &lbl_8026B220
        || (memcmp(entry->gameName, diskID->game_name, 4) == 0 && memcmp(entry->company, diskID->company, 2) == 0)) {
        return CARD_RESULT_READY;
    }

    return CARD_RESULT_NOPERM;
}

/**
 * @note Address: 0x800E7988
 * @note Size: 0x134
 *
 * Real SDK function `__CARDIsWritable` (Dolphin CARD library). Ported
 * directly from pikmin2's identically-built src/Dolphin/card/CARDOpen.c.
 */
s32 __CARDIsWritable(CARDControl *card, CARDDir *entry) {
    const DVDDiskID *diskID = card->diskID;
    s32 result;
    u8 perm;

    result = __CARDAccess(card, entry);
    if (result == CARD_RESULT_NOPERM) {
        perm = (u8) (entry->permission & lbl_8029BEDA);

        if ((perm & 0x20)
            && (memcmp(entry->gameName, lbl_8026B220.game_name, 4) == 0 && memcmp(entry->company, lbl_8026B220.company, 2) == 0)) {
            return CARD_RESULT_READY;
        }

        if ((perm & 0x40)
            && (memcmp(entry->gameName, lbl_8026B220.game_name, 4) == 0 && memcmp(entry->company, diskID->company, 2) == 0)) {
            return CARD_RESULT_READY;
        }
    }
    return result;
}

/**
 * @note Address: 0x800E7ABC
 * @note Size: 0xF4
 *
 * Real SDK function `__CARDIsReadable` (Dolphin CARD library). Ported
 * directly from pikmin2's identically-built src/Dolphin/card/CARDOpen.c.
 */
s32 __CARDIsReadable(CARDControl *card, CARDDir *entry) {
    s32 result = __CARDIsWritable(card, entry);

    if (result == CARD_RESULT_NOPERM && (entry->permission & 0x4)) {
        return CARD_RESULT_READY;
    }

    return result;
}

/* Real siblings CARDFastOpen/__CARDGetFileNo/CARDOpen/CARDClose/
 * __CARDIsOpened continue in dolphin/card/CARDOpen_800E7BB0.c - split
 * into a separate TU so __CARDIsWritable's own call from CARDFastOpen
 * can never get silently auto-inlined by -inline auto the way it does
 * when both live in the same file (see that file's own CARDFastOpen
 * comment for the full story). */
