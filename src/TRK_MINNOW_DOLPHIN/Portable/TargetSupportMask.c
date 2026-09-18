#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/**
 * @note Address: 0x800F5ED0
 * @note Size: 0xA4
 * @note Match: 100% (fuzzy)
 *
 * RENAMED 2026-09-04 from the misleading guess "MaybeInitDefaultSaveRecord":
 * this is the real TRKTargetSupportMask - the sole `bl` caller is
 * TRK_MINNOW_DOLPHIN/Portable/msghndlr.c's TRKDoCPUType-neighbor
 * TRKDoSupportMask (fn_800F3DC8), which passes a 32-byte stack buffer here
 * then appends it verbatim to the reply message (see ac-decomp/pikmin2's
 * real TRKDoSupportMask, both port a `u8 mask[32]` the exact same way).
 * Fills the 32-byte real MetroTRK command-support bitmask with fixed
 * per-byte values reflecting exactly which DSMSG_* commands this build's
 * dispatch table (dispatch.c's lbl_8025A448) actually implements. True
 * 100% (needed a plain u8* rather than s8* for the mask pointer - an
 * explicit (s8) cast on the 0x80 literal at +0x1F made MWCC load it as the
 * sign-extended `li r0, -0x80` instead of retail's unsigned `li r0, 0x80`).
 */
DSError TRKTargetSupportMask(u8 *mask) {
    u8 *r = mask;

    r[0x00] = 0x7A;
    r[0x01] = 0;
    r[0x02] = 0x4F;
    r[0x03] = 7;
    r[0x04] = 0;
    r[0x05] = 0;
    r[0x06] = 0;
    r[0x07] = 0;
    r[0x08] = 0;
    r[0x09] = 0;
    r[0x0A] = 0;
    r[0x0B] = 0;
    r[0x0C] = 0;
    r[0x0D] = 0;
    r[0x0E] = 0;
    r[0x0F] = 0;
    r[0x10] = 1;
    r[0x11] = 0;
    r[0x12] = 3;
    r[0x13] = 0;
    r[0x14] = 0;
    r[0x15] = 0;
    r[0x16] = 0;
    r[0x17] = 0;
    r[0x18] = 0;
    r[0x19] = 0;
    r[0x1A] = 3;
    r[0x1B] = 0;
    r[0x1C] = 0;
    r[0x1D] = 0;
    r[0x1E] = 0;
    r[0x1F] = 0x80;
    return DS_NoError;
}
