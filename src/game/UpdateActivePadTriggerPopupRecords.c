#include <dolphin/types.h>
#include <game/fn_800BC168.h>

/* Shared manager blob pointer - see game/OSInternalStateGap1a.c's own
 * comment. A 4-byte header (active-slot bitmask byte at +1) followed by
 * up to 8 fixed-stride (0x104-byte) records. */
extern void *lbl_8029C190;

/**
 * @note Address: 0x800BC998
 * @note Size: 0xA0
 * @note Match: 97.62% (fuzzy)
 *
 * Per-frame driver for every currently-active record reachable via the
 * shared manager blob at lbl_8029C190 (see game/fn_800BC168.c's own top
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
    u8 *base = (u8 *) lbl_8029C190;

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
