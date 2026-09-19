#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/* Keep the unreferenced 4-byte gap (real storage, not alignment padding). */
#pragma force_active on

/* Real backing storage for a 0x19B8-byte .bss region (0x8026B898-
 * 0x8026D250), previously an unclaimed auto blob despite all real
 * objects already being declared (as extern) elsewhere: gTRKBigEndian
 * (nubinit.c), gTRKMsgBufs (trk.h). Claiming the range
 * here doesn't change any behavior, just gives dtk a real owner for the
 * storage - .bss is zero-initialized so this is byte-exact by
 * construction as long as sizes are correct. */
MessageBuffer gTRKMsgBufs[3];
static u8 gap_06_8026B89C_bss[0x4];
BOOL gTRKBigEndian;
