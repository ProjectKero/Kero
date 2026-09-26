#include <dolphin/types.h>
#include <string.h>
#include "game/ResetResourceRecordManager.h"
#include "game/GameHeap.h"
#include "game/ResetResourceSlotToUnloaded.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/AllocWidgetRecord.h"

/**
 * @note Address: 0x800BB788
 * @note Size: 0x12C
 * @note Match: 85.39% (fuzzy)
 *
 * Releases the previous `g_widgetRecordManager` manager (if any) - walking its
 * own active-record bitset, freeing each active record's own +0x34
 * pointer (if set) and its own +0x80 pointer (if set AND its own +0x7C
 * bit 0 is set), then calling ResetResourceSlotToUnloaded(mgr's own +4 field) and
 * freeing the manager itself - then allocates a fresh manager sized for
 * `count` records (`count*0xD0+0x10` bytes, zeroed), stores `count` at
 * +0, `fn_800B9B10(0)` at +4, and installs it as the new
 * `g_widgetRecordManager`. Real callers (game/GameBoot.c, game/
 * OptionsLanguageSetting.c) both pass a fixed literal count (4 or 8) -
 * a real "reload the resource-record table for N slots" reset,
 * consistent with the language just having changed.
 *
 * FIXED a real logic bug (not just a register tie-break): the release
 * loop's own `record` base was off by +0x10 - ground-truth disasm
 * confirms retail's release walk starts each record at `mgr` itself, not
 * `mgr + 0x10` (that +0x10 only applies to a FRESH allocation's own
 * record0). Cross-confirmed against game/fn_800BB594.c and
 * game/FreeAllWidgetRecords.c, both of which walk the exact same manager with the
 * same 0-based framing. This fix alone took fuzzy match from 80.9% to
 * 85.39% with byte length still exactly 300/300 - the remaining gap is a
 * real register/scheduling tie-break (which of r28/r29/r30/r31 holds
 * `mgr` vs. the record-walk pointer vs. the loop index doesn't land the
 * same way retail's does); several declaration/loop-shape variants tried
 * (plain `while`, `if`-guarded `do`/`while`, re-reading `g_widgetRecordManager`
 * instead of the cached `mgr` local, an extra redundant `if (mgr != NULL)`
 * guard around the `ResetResourceSlotToUnloaded` call - regressed to
 * 82.72%, reverted); not chased further.
 */
void *ResetResourceRecordManager(s32 count) {
    void *mgr = g_widgetRecordManager;
    void *result;
    s32 size;

    if (mgr != NULL) {
        if (mgr != NULL) {
            u8 *record = (u8 *) mgr;
            s32 i = 0;

            if (*((u8 *) mgr + 1) != 0) {
                do {
                    if (*((u8 *) mgr + 1) & (1 << i)) {
                        *((u8 *) mgr + 1) &= ~(1 << *(record + 0x25));

                        if (*(void **) (record + 0x34) != NULL) {
                            GameHeapFree(*(void **) (record + 0x34));
                            *(void **) (record + 0x34) = NULL;
                        }

                        if (*(void **) (record + 0x80) != NULL) {
                            if (*(s32 *) (record + 0x7C) & 1) {
                                GameHeapFree(*(void **) (record + 0x80));
                            }
                            *(void **) (record + 0x80) = NULL;
                        }
                    }
                    record += 0xD0;
                    i++;
                } while (*((u8 *) mgr + 1) != 0);
            }
        }

        ResetResourceSlotToUnloaded(*(s32 **) ((u8 *) mgr + 4));
        GameHeapFree(mgr);
        g_widgetRecordManager = NULL;
    }

    size = count * 0xD0 + 0x10;
    result = GameHeapAlloc(size);
    if (result != NULL) {
        memset(result, 0, size);
        *(u8 *) result = (u8) count;
        *(s32 *) ((u8 *) result + 4) = (s32) fn_800B9B10(0);
        g_widgetRecordManager = result;
    }

    return result;
}
