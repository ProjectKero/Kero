#include <dolphin/types.h>
#include <dolphin/card.h>

/* Real Dolphin SDK function `__CARDGetFontEncode` (dolphin/card/CARDBios.c,
 * already prototyped in include/dolphin/card.h) - returns the file-static
 * __CARDEncode cached by CARDInit (still unclaimed .sbss word). Own file
 * rather than dolphin/card/CARDBios.c because it isn't byte-contiguous with
 * that claim's own range (CARDInit itself, in between, is still unclaimed -
 * see CARDBios.c's own top-of-file comment). Previously landed generically
 * via tools/m2c_sweep.py as game/sweep/sweep_800E36FC.c; real identity
 * confirmed by this same investigation. TRUE 100%.
 */
u16 __CARDGetFontEncode(void) {
    extern u16 lbl_8029C4A8;

    return lbl_8029C4A8;
}
