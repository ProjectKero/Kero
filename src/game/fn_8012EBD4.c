#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "game/GetLanguage.h"
#include "game/MaybeFindStreamFileInfo.h"
#include "game/MaybeFormatLangSuffixedFilename.h"
#include "game/StreamBuffer.h"

extern u8 lbl_8029C870;          /* bitmask of the 4 in-use slots below, see game/GameSystem.c (zeroed there at boot) */
extern u8 lbl_802985C0[0x2180];  /* 4 StreamBuffer slots (0x860 each) - see game/PersistentGameState.c's own raw-byte declaration */

/**
 * @note Address: 0x8012EBD4
 * @note Size: 0xF0
 *
 * Opens a DVD audio stream exactly like game/fn_8012E70C.c's own slot-
 * finding/opening half (identical filename-format/free-slot-search/
 * MaybeFindStreamFileInfo/cache-reset/busy-bit-set logic - a real
 * separately-compiled duplicate in retail too, not a shared helper: this
 * function's own body has its own independent copy of the exact same
 * sequence), but returns the open slot pointer directly instead of also
 * reading the whole file into a fresh heap buffer. Presumably the
 * "streamed" (read-as-you-go) counterpart to fn_8012E70C.c's "load it
 * all up front" behavior, for a caller that wants to pull bytes
 * incrementally (see game/SeekStreamBufferSlot.c's own seek/game/fn_8012E88C.c's
 * own read, both operating on the same slot type).
 *
 * CORRECTED 2026-09-03: this file previously claimed "TRUE 100%" here -
 * verified FALSE (75/91 raw diffs via elfutil.py against the real
 * retail object). Logic below is NOT confirmed correct, needs
 * re-investigation. No confirmed caller yet.
 */
void *fn_8012EBD4(void *desc) {

    char filename[0x100];
    StreamBuffer *slots = (StreamBuffer *) lbl_802985C0;
    s32 slotIndex;
    StreamBuffer *slot;

    MaybeFormatLangSuffixedFilename(filename, *(const char **) desc);

    if (!(lbl_8029C870 & 1)) {
        slotIndex = 0;
    } else if (!(lbl_8029C870 & 2)) {
        slotIndex = 1;
    } else if (!(lbl_8029C870 & 4)) {
        slotIndex = 2;
    } else if (!(lbl_8029C870 & 8)) {
        slotIndex = 3;
    } else {
        slotIndex = 4;
    }

    if (slotIndex >= 4) {
        return NULL;
    }

    slot = &slots[slotIndex];
    if (MaybeFindStreamFileInfo(filename, slot) == NULL) {
        return NULL;
    }

    slot->writePos = 0;
    slot->cachedAvail = 0;
    slot->flag = 0;
    slot->cachedReadPtr = NULL;
    lbl_8029C870 |= 1 << slotIndex;

    return slot;
}
