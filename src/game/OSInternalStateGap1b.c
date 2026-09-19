#include <dolphin/types.h>

/* Real backing storage for the unclaimed .sbss sub-range 0x8029C208-0x8029C218,
 * between dolphin/os/OSAlarm.c's AlarmQueue claim and dolphin/os/OSArena.c's
 * __OSArenaHi claim - see game/OSInternalStateGap1a.c's own top comment for
 * why this SDK-rich region is split this way. Still-unconfirmed fields,
 * kept as address-based placeholder names. */

u8 lbl_8029C214[0x4];
u8 lbl_8029C210[0x4];
u8 lbl_8029C20C[0x4];
u8 lbl_8029C208[0x4];
