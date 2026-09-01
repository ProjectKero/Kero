#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/* Real backing storage for a 0x19BC-byte .bss region (0x8026B898-
 * 0x8026D254), previously an unclaimed auto blob despite all 3 real
 * objects already being declared (as extern) elsewhere: gTRKBigEndian
 * (nubinit.c), gTRKMsgBufs/gTRKInputPendingPtr (trk.h). Claiming the range
 * here doesn't change any behavior, just gives dtk a real owner for the
 * storage - .bss is zero-initialized so this is byte-exact by
 * construction as long as sizes are correct. */
BOOL gTRKBigEndian;
static u8 gap_06_8026B89C_bss[0x4];
MessageBuffer gTRKMsgBufs[3];
void *gTRKInputPendingPtr;
