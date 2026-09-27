#include <dolphin/types.h>
#include "game/PadTriggerPopupManager.h"
#include <game/fn_800BC168.h>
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
 * @note Match: 97.62% (fuzzy)
 *
 * Per-frame driver for every currently-active record reachable via the
 * shared manager blob at g_padTriggerPopupManager (see game/fn_800BC168.c's own top
 * comment for the record layout). Does nothing if the manager hasn't been
 * allocated yet (NULL pointer).
 *
 * Otherwise, for each bit set in the manager's own active-slot bitmask
 * byte (+1), calls fn_800BC168 on the corresponding record (base index i,
 * record stride 0x104, callee gets `record + 4`) with the caller's own
 * `flags`/`dt`; if that call leaves the record's own +0x28 flags word
 * (read as +0x2C from the record's un-offset base, i.e. before the same
 * +4 fn_800BC168 itself applies) with bit 0x10 set - fn_800BC168's own
 * "fully closed" signal - clears that record's bit back out of the
 * shared active-slot mask, retiring it.
 *
 * NonMatching, 14/40 insns (raw_bytes_match): retail allocates
 * notBit/localMask as r29/r26 and cursor/base as r30/r28, this compile
 * gets r26/r29 and r28/r30 (fully swapped pairs). Tried inlining
 * `~bit` at both use sites (dropping the `notBit` local: regressed to
 * 17/40) and reordering `cursor`/`localMask` declaration (regressed to
 * 15/40) - both reverted. Confirmed register-alloc tiebreak, not
 * reachable via source reordering.
 */
void UpdateActivePadTriggerPopupRecords(s32 flags, f32 dt) {
    u8 *base = (u8 *) g_padTriggerPopupManager;

    if (base != NULL) {
        s32 localMask = *(base + 1);
        u8 *cursor = base;
        s32 i = 0;

        while (localMask != 0) {
            s32 bit = 1 << i;
            if (localMask & bit) {
                s32 notBit = ~bit;
                localMask = localMask & notBit;
                fn_800BC168(cursor + 4, flags, dt);
                if (*(u16 *) (cursor + 0x2C) & 0x10) {
                    *(base + 1) &= notBit;
                }
            }
            cursor += 0x104;
            i++;
        }
    }
}
