#include <dolphin/types.h>
#include <string.h>
#include "game/ResetResourceRecordManager.h"
#include "game/GameHeap.h"

extern void *lbl_8029C188; /* the shared resource-load-record manager: a `u8 count` header (own +0) followed by `count` 0xD0-byte records, nominally starting at +0x10 for a FRESH allocation (see this function's own allocation phase below). +1 is a bitset of which records are currently active/allocated; each record's own +0x25 byte holds its own bit index into that bitset. +4 caches a pointer to lbl_8029C17C slot 0 (fn_800B9B10(0)), reset back to "unloaded" via ResetResourceSlotToUnloaded whenever this manager is released. NOTE: this function's own RELEASE loop below walks records starting at `mgr` itself (0-based, not +0x10) - confirmed via ground-truth disasm cross-check against game/fn_800BB594.c and game/fn_800BB260.c, which use the exact same 0-based framing for the exact same manager/field offsets (+0x25/+0x34/+0x7C/+0x80). */
extern void ResetResourceSlotToUnloaded(s32 *slot); /* resets a lbl_8029C17C-style resource slot's own +4/+8 fields back to the -1 "not yet loaded" sentinel - see game/fn_8012D754.c */
extern s32 fn_800B9B10(s32 index);

/**
 * @note Address: 0x800BB788
 * @note Size: 0x12C
 * @note Match: 85.39%
 *
 * Releases the previous `lbl_8029C188` manager (if any) - walking its
 * own active-record bitset, freeing each active record's own +0x34
 * pointer (if set) and its own +0x80 pointer (if set AND its own +0x7C
 * bit 0 is set), then calling ResetResourceSlotToUnloaded(mgr's own +4 field) and
 * freeing the manager itself - then allocates a fresh manager sized for
 * `count` records (`count*0xD0+0x10` bytes, zeroed), stores `count` at
 * +0, `fn_800B9B10(0)` at +4, and installs it as the new
 * `lbl_8029C188`. Real callers (game/GameBoot.c, game/
 * OptionsLanguageSetting.c) both pass a fixed literal count (4 or 8) -
 * a real "reload the resource-record table for N slots" reset,
 * consistent with the language just having changed.
 *
 * FIXED a real logic bug (not just a register tie-break): the release
 * loop's own `record` base was off by +0x10 - ground-truth disasm
 * confirms retail's release walk starts each record at `mgr` itself, not
 * `mgr + 0x10` (that +0x10 only applies to a FRESH allocation's own
 * record0). Cross-confirmed against game/fn_800BB594.c and
 * game/fn_800BB260.c, both of which walk the exact same manager with the
 * same 0-based framing. This fix alone took fuzzy match from 80.9% to
 * 85.39% with byte length still exactly 300/300 - the remaining gap is a
 * real register/scheduling tie-break (which of r28/r29/r30/r31 holds
 * `mgr` vs. the record-walk pointer vs. the loop index doesn't land the
 * same way retail's does); several declaration/loop-shape variants tried
 * (plain `while`, `if`-guarded `do`/`while`, re-reading `lbl_8029C188`
 * instead of the cached `mgr` local, an extra redundant `if (mgr != NULL)`
 * guard around the `ResetResourceSlotToUnloaded` call - regressed to
 * 82.72%, reverted); not chased further.
 */
void *ResetResourceRecordManager(s32 count) {
    void *mgr = lbl_8029C188;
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
        lbl_8029C188 = NULL;
    }

    size = count * 0xD0 + 0x10;
    result = GameHeapAlloc(size);
    if (result != NULL) {
        memset(result, 0, size);
        *(u8 *) result = (u8) count;
        *(s32 *) ((u8 *) result + 4) = fn_800B9B10(0);
        lbl_8029C188 = result;
    }

    return result;
}
