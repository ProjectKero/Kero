#include <dolphin/types.h>
#include <string.h>
#include "game/ResetPadTriggerRecordManager.h"
#include "game/GameHeap.h"

extern void *lbl_8029C190; /* the shared pad-trigger/popup-handle record manager - see game/OSInternalStateGap1a.c's own comment and game/fn_800BC168.c/ReleasePadTriggerPopupRecord.c/UpdateActivePadTriggerPopupRecords.c's own shared record-layout writeup. A 4-byte header (active-slot bitmask byte at +1) followed by `count` fixed-stride (0x104-byte) records, each starting at manager+4+i*0x104. */

/**
 * @note Address: 0x800BCA38
 * @note Size: 0x10C
 * @note Match: 97.537315% (fuzzy)
 *
 * Releases the previous `lbl_8029C190` manager (if any) - for each
 * active record (its own manager active-slot bitmask bit set), clears
 * that bit and runs the exact same per-record release sequence game/
 * ReleasePadTriggerPopupRecord.c's own ReleasePadTriggerPopupRecord does explicitly (optional "destroy"
 * callback from the record's own +0x30 field, called as `(*cb)(record,
 * 1, 0)`, gated on flag bit 0x4 of +0x2A; optional GameHeapFree of the
 * record's own +0x2C child pointer, gated on flag bit 0x1 of +0x2A;
 * always clearing +0x2A/+0x2C afterward) - inlined here rather than
 * calling ReleasePadTriggerPopupRecord itself, matching retail's own real bytes. Then
 * frees the manager itself and allocates a fresh one sized for `count`
 * records (`count*0x104+4` bytes, zeroed), stores `count` at +0 and
 * installs it as the new `lbl_8029C190`. Real callers (game/GameBoot.c,
 * game/OptionsLanguageSetting.c) both pass a fixed literal count (8) -
 * the same "reload after a language change" reset
 * game/ResetResourceRecordManager.c's own sibling performs for its own
 * cluster.
 *
 * NonMatching (97.54% fuzzy, pure register-swap residual): retail's
 * real disasm shows the same triple `mgr != NULL` guard-branch chain
 * already documented in game/ResetResourceRecordManager.c's own
 * comment (2 of the 3 sharing one target) - reproduced here as 3
 * nested identical `if (mgr != NULL)` checks. Every remaining byte
 * diff is r27/r29 vs r28/r30 register-role swaps, not a logic gap.
 */
void *ResetPadTriggerRecordManager(s32 count) {
    void *mgr = lbl_8029C190;
    void *result;
    s32 size;

    if (mgr != NULL) {
        if (mgr != NULL) {
            if (mgr != NULL) {
                u8 *cursor = (u8 *) mgr;
                s32 i = 0;

                while (i < *(u8 *) mgr) {
                    if (*((u8 *) mgr + 1) & (1 << i)) {
                        u8 *record = cursor + 4;

                        *((u8 *) mgr + 1) &= ~(1 << i);

                        if (*(void **) (record + 0x2C) != NULL) {
                            if (*(u16 *) (record + 0x2A) & 4) {
                                (*(s32 (**)(void *, s32, s32)) (record + 0x30))(record, 1, 0);
                            }
                            if (*(u16 *) (record + 0x2A) & 1) {
                                GameHeapFree(*(void **) (record + 0x2C));
                            }
                            *(u16 *) (record + 0x2A) = 0;
                            *(void **) (record + 0x2C) = NULL;
                        }
                    }
                    cursor += 0x104;
                    i++;
                }
            }
        }

        GameHeapFree(mgr);
        lbl_8029C190 = NULL;
    }

    size = count * 0x104 + 4;
    result = GameHeapAlloc(size);
    if (result != NULL) {
        memset(result, 0, size);
        *(u8 *) result = (u8) count;
        lbl_8029C190 = result;
    }

    return result;
}
