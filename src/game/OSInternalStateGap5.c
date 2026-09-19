#include <dolphin/types.h>

/* Real backing storage for the unclaimed .sbss gap 0x8029C4F0-0x8029C510,
 * between dolphin/gx/GXFifo.c and Runtime.PPCEABI.H/global_destructor_chain.c.
 * See game/OSInternalStateGap1.c's own top comment for why this is one
 * file per gap (not merged, not a single "OSInternalState.c") and why the
 * declarations stay static. */

/* __GXOverflowCount/__GXCurrentBP: real dolphin/gx/GXFifo.c statics
 * (pikmin2's own GXFifo.c - __GXCurrentBP is a genuinely dead field there,
 * "unused and removed" per its own doc comment, but Kero's real SDK build
 * still reserves the slot) - referenced as extern from GXFifo.c's own real
 * GXOverflowHandler/GXCPInterruptHandler bodies. Kept declared in this
 * generic gap file rather than moved into GXFifo.c's own claim (would need
 * a physical file/address-range split, see kero_data_graduation_link_order_
 * constraint memory) since GXFifo.c doesn't otherwise own this address. */
u8 DrawDoneQueue[0xC];  /* was lbl_8029C504 */
static u8 gap5_0_8029C501_bss[0x3];
u8 DrawDone[0x1];  /* was lbl_8029C500 */
u8 lbl_8029C4FC[0x4];
u8 lbl_8029C4F8[0x4];
u32 __GXCurrentBP;
u32 __GXOverflowCount;
