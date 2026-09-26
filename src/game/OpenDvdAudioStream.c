#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "game/GetLanguage.h"
#include "game/MaybeFormatLangSuffixedFilename.h"
#include "game/StreamBuffer.h"

extern u8 lbl_8029C870;          /* bitmask of the 4 in-use slots below, see game/GameSystem.c (zeroed there at boot) */
extern u8 lbl_802985C0[0x2180];  /* 4 StreamBuffer slots (0x860 each) - see game/PersistentGameState.c's own raw-byte declaration */

/**
 * @note Address: 0x8012EBD4
 * @note Size: 0xF0
 * @note Match: 96.37% (fuzzy)
 *
 * Opens a DVD audio stream exactly like game/OpenAndReadDvdAudioStream.c's own slot-
 * finding/opening half (identical filename-format/free-slot-search/
 * DVDOpen/cache-reset/busy-bit-set logic - a real
 * separately-compiled duplicate in retail too, not a shared helper: this
 * function's own body has its own independent copy of the exact same
 * sequence), but returns the open slot pointer directly instead of also
 * reading the whole file into a fresh heap buffer. Presumably the
 * "streamed" (read-as-you-go) counterpart to OpenAndReadDvdAudioStream.c's "load it
 * all up front" behavior, for a caller that wants to pull bytes
 * incrementally (see game/SeekStreamBufferSlot.c's own seek/game/ServiceLargeStreamBuffer.c's
 * own read, both operating on the same slot type).
 *
 * CORRECTED 2026-09-03: this file previously claimed "TRUE 100%" here -
 * verified FALSE (75/91 raw diffs via elfutil.py against the real
 * retail object). No confirmed caller yet.
 *
 * RE-INVESTIGATED 2026-09-10: same real bugs as this file's own
 * OpenAndReadDvdAudioStream.c sibling - the if/else compile-time-bitmask chain rewritten
 * as the real runtime `for` loop, the premature `slots` pointer local
 * removed, and the 2 separate `return NULL;` paths merged via `goto
 * fail;`. Additionally found that simply reordering the `slot`/`slotIndex`
 * local declarations (`slot` before `slotIndex`) fixed a genuine r30/r31
 * register-choice swap - retail keeps `slotIndex` in r30/`slot` in r31,
 * our original declaration order picked the opposite pairing. Together
 * these closed 75/91 -> 34/60 real diffs and dropped the instruction
 * count from 62 to 60 (retail's own real count). Remaining gap is a
 * 16-byte stack-frame-size difference (retail's real frame is 0x120,
 * ours compiles to 0x110 - unexplained, possibly an extra dead local in
 * retail's own source not modeled here).
 *
 * UPDATED once DVDOpen's real signature was confirmed (see
 * dolphin/dvd/dvdfs_3.c): it returns real BOOL (TRUE/FALSE), not a
 * pointer - the previous `MaybeFindStreamFileInfo(...) == NULL` comparison
 * against the wrong void*-returning placeholder signature explained the
 * `cmpwi`-vs-`cmplwi` residual noted here previously. Re-verified via
 * objdiff-cli after the fix: real_diffs 11/60 instructions (96.4% match),
 * all still the same pre-existing 16-byte stack-frame-size gap (0x120 vs
 * 0x110) described above, none touching the DVDOpen call site.
 * Real logic 100% confirmed correct, not chased further.
 */
StreamBuffer *OpenDvdAudioStream(void *desc, char *mode) {

    char filename[0x100];
    StreamBuffer *slot;
    s32 slotIndex;

    MaybeFormatLangSuffixedFilename(filename, *(const char **) desc);

    for (slotIndex = 0; slotIndex < 4; slotIndex++) {
        if (!((1 << slotIndex) & lbl_8029C870)) {
            break;
        }
    }

    if (slotIndex >= 4) {
        goto fail;
    }

    slot = &((StreamBuffer *) lbl_802985C0)[slotIndex];
    if (DVDOpen(filename, (DVDFileInfo *) slot) == FALSE) {
        goto fail;
    }

    slot->writePos = 0;
    slot->cachedAvail = 0;
    slot->flag = 0;
    slot->cachedReadPtr = NULL;
    lbl_8029C870 |= 1 << slotIndex;

    return slot;

fail:
    return NULL;
}
