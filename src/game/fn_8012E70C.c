#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "game/GetLanguage.h"
#include "game/GameHeap.h"
#include "game/MaybeFindStreamFileInfo.h"
#include "game/MaybeFormatLangSuffixedFilename.h"
#include "game/fn_800D8298.h"
#include "game/fn_8012E88C.h"
#include "game/StreamBuffer.h"

extern u8 lbl_8029C870;          /* bitmask of the 4 in-use slots below, see game/GameSystem.c (zeroed there at boot) */
extern u8 lbl_802985C0[0x2180];  /* 4 StreamBuffer slots (0x860 each) - see game/PersistentGameState.c's own raw-byte declaration */

/**
 * @note Address: 0x8012E70C
 * @note Size: 0x180
 *
 * Opens a new DVD audio stream and reads its entire contents up front
 * into a freshly heap-allocated buffer, using one of 4 fixed
 * `StreamBuffer` slots (`lbl_802985C0`, same struct game/fn_8012E88C.c
 * wraps) tracked busy/free via a bitmask (`lbl_8029C870`). Builds the
 * stream's filename via `MaybeFormatLangSuffixedFilename(filename,
 * *(char **) desc)` (`desc`'s own first field is a format-string pointer
 * - matches game/AmbientSoundChannel_2.c's own `track+1` argument, i.e.
 * `track`'s own layout has a filename-format pointer as its 2nd word),
 * finds a free slot bit (0-3, first fit), and opens the file into it via
 * the still-undecompiled `MaybeFindStreamFileInfo(filename, slot)` -
 * already named (via an earlier batch rename) but not yet independently
 * decompiled; presumably fills in the slot's own `block`/`limit` fields
 * on success. Resets the slot's cache bookkeeping and marks its bit
 * busy, then allocates a buffer sized to the whole file (`slot->limit`)
 * via GameHeapAlloc and reads the entire thing into it via
 * game/fn_8012E88C.c's own bigger-transfer read (`elemSize=1,
 * count=limit`), writing the actual bytes read to `*out`. Either way
 * (alloc failure or none), releases the slot afterward via the still-
 * undecompiled `fn_800D8298(slot)` (a real, always-called cleanup/close
 * step - the disasm's own slot-index recovery via `(slot -
 * lbl_802985C0) / sizeof(StreamBuffer)` naturally falls out of writing
 * plain pointer-difference division in C, no manual reciprocal-multiply
 * needed) and clearing its busy bit. Returns the allocated buffer
 * pointer (NULL if no slot was free, the file wasn't found, or the
 * allocation failed) - every known caller/extern currently mistypes this
 * as `u32`, harmless for codegen.
 *
 * CORRECTED 2026-09-03: this file previously claimed "TRUE 100%" here -
 * verified FALSE (72/107 raw diffs via elfutil.py against the real
 * retail object). Logic below is NOT confirmed correct, needs
 * re-investigation. Sole confirmed caller: game/AmbientSoundChannel_2.c
 * (as `fn_8012E70C`, not yet renamed there).
 */
void *fn_8012E70C(void *desc, s32 *out) {

    char filename[0x100];
    StreamBuffer *slots = (StreamBuffer *) lbl_802985C0;
    s32 slotIndex;
    StreamBuffer *slot;
    void *buf = NULL;

    *out = 0;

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

    if (slotIndex < 4) {
        slot = &slots[slotIndex];
        if (MaybeFindStreamFileInfo(filename, slot) != NULL) {
            slot->writePos = 0;
            slot->cachedAvail = 0;
            slot->flag = 0;
            slot->cachedReadPtr = NULL;
            lbl_8029C870 |= 1 << slotIndex;
        } else {
            slot = NULL;
        }
    } else {
        slot = NULL;
    }

    if (slot != NULL) {
        u32 limit = slot->limit;

        buf = GameHeapAlloc(limit);
        if (buf != NULL) {
            *out = fn_8012E88C(buf, 1, limit, slot);
        }
        fn_800D8298(slot);
        lbl_8029C870 &= ~(1 << (slot - slots));
    }

    return buf;
}
