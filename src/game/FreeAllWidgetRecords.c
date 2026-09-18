#include <dolphin/types.h>
#include "game/GameHeap.h"
#include "game/ResetResourceSlotToUnloaded.h"

/* The shared resource-load-record manager - see
 * game/ResetResourceRecordManager.c's own extern comment for the full
 * allocation-time layout (`u8 count` header at +0, an active-record
 * bitset byte at +1, a cached resource-slot pointer at +4, `count`
 * fixed-stride 0xD0-byte records starting at +0x10). This function walks
 * it with the exact same 0-based framing as ResetResourceRecordManager.c's
 * own (bug-fixed) release loop - `record` starts at `mgr` itself, so its
 * own +0x25/+0x34/+0x7C/+0x80 field offsets are each +0x10 above the
 * "real", AllocWidgetRecord.c-numbered record-relative offsets (+0x15
 * bit index, +0x24 buffer pointer, +0x6C flags, +0x70 second buffer
 * pointer - the exact same fields game/FreeRecordHeapBuffers.c releases
 * for one record). */
extern u8 *lbl_8029C188;

/**
 * @note Address: 0x800BB260
 * @note Size: 0xCC
 * @note Match: 98.63% (fuzzy)
 *
 * Tears down every currently-active record in the shared
 * `lbl_8029C188` widget/text-box resource-load-record manager, without
 * freeing the manager object itself (unlike game/
 * ResetResourceRecordManager.c, which additionally frees and reallocates
 * the whole manager). For each active record (same walk/idiom as
 * ResetResourceRecordManager.c's own release loop): clears its bit in the
 * manager's own bitset (index from the record's own +0x25 byte), frees
 * its own +0x34 buffer if set, and frees its own +0x80 buffer if set AND
 * its own +0x7C flags word has bit 0 set - the exact same per-record
 * teardown as game/FreeRecordHeapBuffers.c, just inlined here across
 * every active record instead of a single caller-supplied one. Finally
 * resets the manager's own cached resource slot (+4) back to "unloaded"
 * via ResetResourceSlotToUnloaded.
 *
 * Called with zero arguments from many state init/teardown handlers
 * project-wide (game/CharacterSelectState.c, game/LevelStateExit.c,
 * game/SaveSlotSelectState.c, game/CourseSelectStateExit.c/Init.c, game/
 * LevelStateExitAttractMode.c, game/LevelStateExitStrokePlay.c, game/
 * MaybeExitSaveScreenState.c/MaybeInitSaveScreenState.c, game/
 * MaybeExitSlideshowState.c/MaybeInitSlideshowState.c, game/
 * MaybeInitLoadingScreenState.c, game/ResultsStateExit.c, and several
 * others) - a real "release every UI widget/text box ever allocated"
 * cleanup, called on both entering and leaving a state, leaving the
 * manager itself alive and ready for the next state's own
 * AllocWidgetRecord calls.
 *
 * NonMatching: raw_bytes_match confirms every instruction/operand matches
 * retail except which of r30/r31 holds `mgr` vs. `record` - a pure
 * register-allocation swap (retail: mgr=r30/record=r31; ours: reversed),
 * 12 words differ, byte length identical (204/204). Real logic 100%
 * confirmed (same instruction sequence, same branch targets, same
 * relocations). Tried: declaration-order swap of `mgr`/`record`/`i`
 * (regressed to 15 diffs), hoisting `record`'s declaration to function
 * scope (no change), a `for` loop instead of `while` (no change), and a
 * decomp-permuter run (7400+ iterations, genetic mode, plateaued at
 * score 45-70, no exact match) - not chased further.
 */
void FreeAllWidgetRecords(void) {
    u8 *mgr = lbl_8029C188;

    if (mgr != NULL) {
        u8 *record = mgr;
        s32 i = 0;

        while (mgr[1] != 0) {
            if (mgr[1] & (1 << i)) {
                lbl_8029C188[1] &= ~(1 << record[0x25]);

                if (*(u32 *) (record + 0x34) != 0) {
                    GameHeapFree(*(void **) (record + 0x34));
                    *(u32 *) (record + 0x34) = 0;
                }

                if (*(u32 *) (record + 0x80) != 0) {
                    if (*(s32 *) (record + 0x7C) & 1) {
                        GameHeapFree(*(void **) (record + 0x80));
                    }
                    *(u32 *) (record + 0x80) = 0;
                }
            }
            record += 0xD0;
            i++;
        }

        ResetResourceSlotToUnloaded(*(s32 **) (mgr + 4));
    }
}
