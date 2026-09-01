#include <dolphin/types.h>

/* Real backing storage for the unclaimed .sbss sub-range 0x8029C21C-0x8029C230,
 * between dolphin/os/OSArena.c's __OSArenaHi claim and dolphin/os/OSInterrupt.c's
 * InterruptHandlerTable claim - see game/OSInternalStateGap1a.c's own top
 * comment for why this SDK-rich region is split this way. Still-unconfirmed
 * fields, kept as address-based placeholder names. */

static u8 gap1_9_8029C21C_bss[0x4];
u8 lbl_8029C220[0x4];
u8 lbl_8029C224[0x4];
u8 lbl_8029C228[0x4];
u8 lbl_8029C22C[0x4];
