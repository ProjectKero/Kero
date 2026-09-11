#include <dolphin/types.h>

/* Real backing storage for the unclaimed .sbss sub-range 0x8029C21C-0x8029C220,
 * between dolphin/os/OSArena.c's __OSArenaHi claim and dolphin/os/OSFont.c's
 * FontData/SheetImage/WidthTable/CharsInSheet claim (graduated out of this
 * gap file once OSLoadFont identified them) - see game/OSInternalStateGap1a.c's
 * own top comment for why this SDK-rich region is split this way. */

static u8 gap1_9_8029C21C_bss[0x4];
