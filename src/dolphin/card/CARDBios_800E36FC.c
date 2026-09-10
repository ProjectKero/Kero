#include <dolphin/types.h>
#include <dolphin/card.h>

/* Real Dolphin SDK function `__CARDGetFontEncode` (dolphin/card/CARDBios.c,
 * already prototyped in include/dolphin/card.h) - returns the real
 * __CARDEncode cached by CARDInit (dolphin/card/CARDBios.c; storage now
 * claimed/retyped in game/OSInternalStateGap4b.c). Own file rather than
 * dolphin/card/CARDBios.c because it isn't byte-contiguous with that
 * claim's own range (dolphin/card/CARDBios_800E3704.c's own
 * __CARDSetDiskID sits right after it instead). Previously landed
 * generically via tools/m2c_sweep.py as game/sweep/sweep_800E36FC.c; real
 * identity confirmed by this same investigation. TRUE 100%.
 */
u16 __CARDGetFontEncode(void) {
    extern u16 __CARDEncode;

    return __CARDEncode;
}
