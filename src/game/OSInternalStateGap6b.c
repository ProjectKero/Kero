#include <dolphin/types.h>

/* Real backing storage for the unclaimed .sbss sub-range 0x8029C55C-0x8029C560,
 * right after dolphin/exi/EXIBios.c's own IDSerialPort1 claim - see
 * game/OSInternalStateGap1a.c's own top comment for why this SDK-rich
 * region is split into one file per contiguous run of not-already-owned
 * bytes. */

static u8 gap6_3_8029C55C_bss[0x4];
