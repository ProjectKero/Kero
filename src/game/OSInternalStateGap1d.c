#include <dolphin/types.h>

/* Real backing storage for the unclaimed .sbss sub-range 0x8029C234-0x8029C248,
 * right after dolphin/os/OSInterrupt.c's InterruptHandlerTable claim - see
 * game/OSInternalStateGap1a.c's own top comment for why this SDK-rich
 * region is split this way. All real, confirmed OS interrupt-timing
 * globals (scope:global, so safe as plain non-static definitions here). */

u8 __OSLastInterruptSrr0[0x4];  /* was lbl_8029C234 */
u8 __OSLastInterrupt[0x2];  /* was lbl_8029C238 */
static u8 gap1_10_8029C23A_bss[0x6];
u8 __OSLastInterruptTime[0x8];  /* was lbl_8029C240 */
