#include <dolphin/types.h>
#include <dolphin/card.h>
#include <dolphin/dvd.h>
#include <string.h>

/* Real SDK global `__CARDDiskNone` (include/dolphin/card.h already
 * declares this one without an AT_ADDRESS pin, exactly like that same
 * header's own __CARDBlock - a real data-claim/rename is out of this
 * claim's own scope). Real .bss slot confirmed by this file's own
 * __CARDAccess/__CARDIsWritable relocations, sitting directly after
 * __CARDBlock's own 2*0x110 bytes (0x8026B000 + 0x220 = 0x8026B220). */
extern const DVDDiskID lbl_8026B220;

/* Real SDK global `__CARDPermMask` (card.h, same no-AT_ADDRESS-pin
 * situation as __CARDDiskNone above). Real .sdata slot confirmed by
 * this file's own __CARDIsWritable relocation. Real definition (0x1C = 28,
 * byte-for-byte match) now landed in dolphin/card/CARDMount.c instead of
 * here - dtk's own split-alignment rule hard-rejects a splits.txt boundary
 * at 0x8029BEDA (not 4-byte aligned, since it's a 1-byte field sitting
 * right after __CARDVendorID's 2-byte field), so this word can only be
 * claimed as part of a WIDER, aligned range; CARDMount.c's own claim
 * already extends through here for the same "no separate CARDNet.c file"
 * reason as __CARDVendorID (see that global's own comment). Kept as a
 * plain extern matching include/dolphin/card.h exactly. */
extern u8 __CARDPermMask;

/**
 * @note Address: 0x800E788C
 * @note Size: 0x68
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100.00% (fuzzy)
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
        perm = (u8) (entry->permission & __CARDPermMask);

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
 * @note Match: 100.00% (fuzzy)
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
