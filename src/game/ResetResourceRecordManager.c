#include <dolphin/types.h>
#include <string.h>
#include "game/ResetResourceRecordManager.h"
#include "game/GameHeap.h"

extern void *lbl_8029C188; /* the shared resource-load-record manager: a `u8 count` header (own +0) followed by `count` 0xD0-byte records, starting at +0x10. +1 is a bitset of which records are currently active/allocated; each record's own +0x25 byte holds its own bit index into that bitset. +4 caches a pointer to lbl_8029C17C slot 0 (fn_800B9B10(0)), reset back to "unloaded" via ResetResourceSlotToUnloaded whenever this manager is released. */
extern void ResetResourceSlotToUnloaded(s32 *slot); /* resets a lbl_8029C17C-style resource slot's own +4/+8 fields back to the -1 "not yet loaded" sentinel - see game/fn_8012D754.c */
extern s32 fn_800B9B10(s32 index);

/**
 * @note Address: 0x800BB788
 * @note Size: 0x12C
 * @note Match: 80.90667%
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
 * NonMatching (300/300 bytes, 41/81 instructions differ - a real
 * register/scheduling gap, not a logic gap): retail's real disasm
 * shows the same 3-way guard-branch chain (all 3 conditioned on `mgr !=
 * NULL`, 2 of the 3 sharing one target) reproduced here as 2 nested
 * `if (mgr != NULL)` checks plus the loop's own zero-trip guard, but
 * the exact register roles (which of r28/r29/r30/r31 holds `mgr` vs.
 * the record-walk pointer vs. the loop index) don't land the same way
 * retail's does. Several declaration/loop-shape variants tried
 * (plain `while`, `if`-guarded `do`/`while`, re-reading `lbl_8029C188`
 * instead of the cached `mgr` local); this shape scored best.
 */
void *ResetResourceRecordManager(s32 count) {
    void *mgr = lbl_8029C188;
    void *result;
    s32 size;

    if (mgr != NULL) {
        if (mgr != NULL) {
            u8 *record = (u8 *) mgr + 0x10;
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
