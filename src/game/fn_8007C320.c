#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSCache.h>
#include <dolphin/ai.h>
#include "game/fn_8007C320.h"
#include "game/GameHeap.h"

extern u8 lbl_8029C0F8[0x8];

/**
 * @note Address: 0x8007C320
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * If `a` is NULL, does nothing. Otherwise: disables the locked cache
 * (LCDisable) and interrupts (OSDisableInterrupts), unregisters `a`'s
 * own +0x1A4 AI DMA callback if set (AIRegisterDMACallback), restores
 * interrupts (OSRestoreInterrupts), frees `a` (GameHeapFree), and
 * clears the shared `lbl_8029C0F8` global's own leading word. Was
 * previously unclaimed; sole real caller at 0x800bf01c, itself still
 * fully unclaimed.
 */
void fn_8007C320(void *a) {
    if (a != NULL) {
        BOOL prevState;

        LCDisable();
        prevState = OSDisableInterrupts();

        if (*(AIDCallback *) ((u8 *) a + 0x1A4) != NULL) {
            AIRegisterDMACallback(*(AIDCallback *) ((u8 *) a + 0x1A4));
        }

        OSRestoreInterrupts(prevState);
        GameHeapFree(a);

        *(s32 *) lbl_8029C0F8 = 0;
    }
}
