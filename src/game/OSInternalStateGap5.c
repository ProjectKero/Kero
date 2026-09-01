#include <dolphin/types.h>

/* Real backing storage for the unclaimed .sbss gap 0x8029C4F0-0x8029C510,
 * between dolphin/gx/GXFifo.c and Runtime.PPCEABI.H/global_destructor_chain.c.
 * See game/OSInternalStateGap1.c's own top comment for why this is one
 * file per gap (not merged, not a single "OSInternalState.c") and why the
 * declarations stay static. */

u8 lbl_8029C4F0[0x8];
u8 lbl_8029C4F8[0x4];
u8 lbl_8029C4FC[0x4];
u8 DrawDone[0x1];  /* was lbl_8029C500 */
static u8 gap5_0_8029C501_bss[0x3];
u8 DrawDoneQueue[0xC];  /* was lbl_8029C504 */
