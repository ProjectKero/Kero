#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

extern BOOL gTRKBigEndian;

/**
 * @note Address: 0x800F5E70
 * @note Size: 0x60
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Fills a 7-byte TRK target-descriptor struct: byte 0 = 0 (reserved),
 * byte 1 = fn_800F6EB0() (a constant 0x54, still auto-blob passthrough,
 * not independently landed - likely a CPU-family/platform ID), byte 2
 * = gTRKBigEndian, bytes 3/5 = 4, bytes 4/6 = 8 (int/double size pairs,
 * matching the standard TRK target-type descriptor shape). Always
 * returns 0. Only one direct `bl` caller found (0x800F3B3C), not yet
 * identified. Real struct/field names unconfirmed - part of the TRK
 * debugger-monitor protocol, not game-specific code.
 *
 * NonMatching: gTRKBigEndian is real .bss (not .sbss), so retail
 * computes its far address once and reuses it, while this compile
 * uses a 1-instr sda21-direct store - the same small-vs-far
 * addressing threshold class of gap already documented on
 * TRK_mainError/lc_base/gTRKInputPendingPtr elsewhere in this project
 * (see nubinit.c/mainloop.c's own comments), not chased further here
 * either.
 */
s32 MaybeInitTRKTargetInfo(void *out) {
    u8 *info = (u8 *) out;

    info[0] = 0;
    info[1] = fn_800F6EB0();
    info[2] = gTRKBigEndian;
    info[3] = 4;
    info[4] = 8;
    info[5] = 4;
    info[6] = 8;
    return 0;
}
