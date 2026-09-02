#include <dolphin/types.h>
#include "game/GameHeap.h"
#include "game/FreeIndexedElementArray.h"

/**
 * @note Address: 0x8012F548
 * @note Size: 0x40
 *
 * Confirmed via ground-truth disasm. Destructor counterpart to
 * MaybeGetIndexedElementPtr (game/GetIndexedElementPtr.c, same struct
 * family): frees the base pointer at +0x14 if non-NULL, then frees the
 * struct itself. 26 direct `bl` callers found, scattered across many
 * unrelated address ranges - the same widely shared utility.
 */
void MaybeFreeIndexedElementArray(void *ctx) {
    void *base = *(void **) ((u8 *) ctx + 0x14);

    if (base != 0) {
        GameHeapFree(base);
    }
    GameHeapFree(ctx);
}
