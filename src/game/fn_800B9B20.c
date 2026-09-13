#include <dolphin/types.h>
#include "game/fn_800B9B20.h"

extern u8 *lbl_8029C17C; /* base of the 0xC-byte-stride array, see game/GetIndirectArrayField0x8.c's own extern */
extern s32 lbl_8029C180; /* cached slot count, see game/InitResourceSlotTable.c's own extern */
extern void fn_8012D7D0(s32 *slot); /* resets a lbl_8029C17C-style resource slot's own +4/+8 fields back to the -1 "not yet loaded" sentinel - see game/fn_8012D754.c/game/ResetResourceRecordManager.c's own extern */

/**
 * @note Address: 0x800B9B20
 * @note Size: 0x64
 *
 * First-time decompile of a previously fully-unclaimed gap. If the
 * lbl_8029C17C resource-slot table has been initialized (non-NULL),
 * resets every one of its `lbl_8029C180` slots via fn_8012D7D0 - the
 * same reset call game/ResetResourceRecordManager.c's own single-slot
 * cleanup uses, applied here to the WHOLE table at once. Re-reads both
 * `lbl_8029C17C` and `lbl_8029C180` fresh on every iteration (not
 * hoisted into locals) - matches retail's own real per-iteration
 * global reloads.
 */
void fn_800B9B20(void) {
    s32 i;

    if (lbl_8029C17C != NULL) {
        for (i = 0; i < lbl_8029C180; i++) {
            fn_8012D7D0((s32 *) (lbl_8029C17C + i * 0xC));
        }
    }
}
