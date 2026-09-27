#include <dolphin/types.h>
#include "game/PadTriggerPopupManager.h"
#include "game/UpdatePadTriggerPopupRecord.h"
#include "game/TextureCacheEntry.h"

/* The popup draw functions, indexed by a record's +0xF kind byte:
 * fn_800BB8B8 and Nop_800BB8B4. */
extern void (*lbl_8029BDC0[2])(void *record, s32 value, f32 alpha);

/**
 * @note Address: 0x800BC8B8
 * @note Size: 0xE0
 *
 * Draws every active record: first activating its +0x40 sub-object if
 * that hasn't been done yet, then calling the kind's draw function unless
 * the record has flag 0x10 set and its own +0x30 callback handles the draw
 * (returns nonzero). Retail reads the sub-object's +8 value even when the
 * sub-object is NULL.
 *
 * NonMatching: the mask and bit swap registers (and the loaded value
 * reuses bit's), like the sibling below.
 */
void DrawActivePadTriggerPopupRecords(void) {
    u8 *base = (u8 *) g_padTriggerPopupManager;

    if (base != NULL) {
        s32 localMask = *(base + 1);
        u8 *cursor = base;
        s32 i = 0;

        while (localMask != 0) {
            s32 bit = 1 << i;

            if (localMask & bit) {
                u8 *sub = *(u8 **) (cursor + 0x44);
                s32 value;

                if (sub != NULL && *(s32 *) (sub + 4) == -1) {
                    LoadTextureCacheEntry(sub, 1, 0x430);
                }
                localMask &= ~bit;
                value = *(s32 *) (sub + 8);
                if (!(*(u16 *) (cursor + 0x2E) & 0x10) ||
                    (*(s32 (**)(void *, s32, s32)) (cursor + 0x34))(cursor + 4, 3, value) == 0) {
                    lbl_8029BDC0[cursor[0x13]](cursor + 4, value, *(f32 *) (cursor + 0x24));
                }
            }
            cursor += 0x104;
            i++;
        }
    }
}

/**
 * @note Address: 0x800BC998
 * @note Size: 0xA0
 * @note Match: 97.75% (fuzzy)
 *
 * Runs one frame of every active popup and retires each one that has
 * finished closing (flags bit 0x10).
 *
 * NonMatching: the mask, bit and record pointers land in different
 * callee-saved registers than retail's.
 */
void UpdateActivePadTriggerPopupRecords(s32 buttons, f32 dt) {
    PadTriggerPopupManager *mgr = g_padTriggerPopupManager;

    if (mgr != NULL) {
        s32 mask = mgr->activeMask;
        s32 i;

        for (i = 0; mask != 0; i++) {
            s32 bit = 1 << i;

            if (mask & bit) {
                mask &= ~bit;
                UpdatePadTriggerPopupRecord(&mgr->records[i], buttons, dt);
                if (mgr->records[i].flags & 0x10) {
                    mgr->activeMask &= ~bit;
                }
            }
        }
    }
}
