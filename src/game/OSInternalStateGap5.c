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
/* DrawDone is declared as one 4-byte object (only byte 0 is the real flag;
 * bytes 1-3 are the unclaimed 0x8029C501-0x8029C503) - splitting that into
 * a 1-byte DrawDone plus a separate 3-byte gap symbol makes MWCC 4-align the
 * second symbol and pad the .sbss to 0x24 instead of retail's tightly-packed
 * 0x20. */
u8 DrawDone[0x4];  /* was lbl_8029C500 */
u8 DrawDoneCB[0x4];  /* was lbl_8029C4FC */
u8 TokenCB[0x4];  /* was lbl_8029C4F8 */
u32 __GXCurrentBP;
u32 __GXOverflowCount;
