#include <dolphin/types.h>
#include "game/fn_800B9AAC.h"
#include "game/fn_8012D7E0.h"

extern u8 *lbl_8029C17C; /* base of the 0xC-byte-stride array, see game/GetIndirectArrayField0x8.c's own extern */

/**
 * @note Address: 0x800B9AAC
 * @note Size: 0x40
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. The "kick
 * a resource load if not yet loaded" half of the
 * fn_800B9AEC(slot)/fn_800B9AAC(slot) pair already referenced by
 * game/DrawIndexedLevelBox.c's own comment and game/MaybeFlushActorMarkerQueue.c/
 * game/CourseSelectStateInit.c's own real callers: if the `slot`'th
 * array element's own +0x4 field is still the -1 sentinel (not yet
 * loaded), calls fn_8012D7E0(entry, 1, 0x430) to materialize it -
 * matching the exact `fn_8012D7E0(entry, 1, 0x430)` shape
 * game/DrawIndexedLevelBox.c's own call site already uses.
 */
void fn_800B9AAC(s32 slot) {
    void *entry = lbl_8029C17C + slot * 0xC;

    if (*(s32 *) ((u8 *) entry + 4) == -1) {
        fn_8012D7E0(entry, 1, 0x430);
    }
}
