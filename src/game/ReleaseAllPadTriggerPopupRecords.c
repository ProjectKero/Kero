#include <dolphin/types.h>
#include "game/GameHeap.h"

/* Shared manager blob pointer - see game/OSInternalStateGap1a.c's own
 * comment. A 4-byte header (record count byte at +0, active-slot bitmask
 * byte at +1) followed by up to 8 fixed-stride (0x104-byte) records - see
 * game/fn_800BC168.c's own top comment for the full record layout and
 * game/PadTriggerPopupRecord.c's ReleasePadTriggerPopupRecord for the
 * single-record teardown this function's own per-record tail duplicates. */
extern void *lbl_8029C190;

/**
 * @note Address: 0x800BC7EC
 * @note Size: 0xCC
 * @note Match: 100% (fuzzy)
 *
 * Bulk teardown for every currently-active record in the shared
 * pad-trigger/popup-handle manager at lbl_8029C190 - the "free everything"
 * counterpart to game/PadTriggerPopupRecord.c's own single-record
 * ReleasePadTriggerPopupRecord, always called paired with
 * FreeAllWidgetRecords at every level/state exit (~20 real call sites
 * project-wide, all 0-arg).
 *
 * For each record index whose bit is still set in the manager's own
 * active-slot bitmask (+1), unconditionally clears that bit (no
 * already-released check - unlike ReleasePadTriggerPopupRecord, which
 * gates on the record's own +0x28 flags bit 0x2), then - if the record
 * owns a non-NULL child pointer at +0x2C - inlines the exact same
 * cleanup tail ReleasePadTriggerPopupRecord uses: optionally invokes a
 * "destroy"-style callback from +0x30 as `(*cb)(record, 1, 0)` (gated on
 * +0x2A flag bit 0x4), optionally frees the child pointer via
 * GameHeapFree (gated on +0x2A flag bit 0x1), then always clears +0x2A
 * and +0x2C back to 0. Does nothing if the manager hasn't been allocated
 * yet (NULL pointer).
 */
void ReleaseAllPadTriggerPopupRecords(void) {
    u8 *base = (u8 *) lbl_8029C190;
    s32 i;

    if (base == NULL) {
        return;
    }

    for (i = 0; i < *(u8 *) base; i++) {
        u8 *cursor = base + i * 0x104;
        u32 bit = 1 << i;

        if (*(base + 1) & bit) {
            *(base + 1) &= ~bit;

            if (*(void **) (cursor + 0x30) != NULL) {
                if (*(u16 *) (cursor + 0x2E) & 4) {
                    (*(s32 (**)(void *, s32, s32)) (cursor + 0x34))(cursor + 4, 1, 0);
                }
                if (*(u16 *) (cursor + 0x2E) & 1) {
                    GameHeapFree(*(void **) (cursor + 0x30));
                }
                *(u16 *) (cursor + 0x2E) = 0;
                *(void **) (cursor + 0x30) = 0;
            }
        }
    }
}
