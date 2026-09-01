#include <dolphin/types.h>

/**
 * @note Address: 0x800B09FC
 * @note Size: 0x30
 *
 * Confirmed via ground-truth disasm. If `*list` is non-NULL and its own
 * state byte (+0x16) is 2 or 9, sets flag bit 0x01000000 on its +0x10
 * field. 91.67% - retail's `lbz`+`cmpwi` never sign-extends before
 * comparing; every typing approach tried here (u8, s8 local, inline (s8)
 * cast, s8* pointer) makes MWCC insert an extra `extsb` first. Not
 * resolved - likely a specific source shape not yet found, not a logic
 * difference (both comparisons only ever see values 0-127 in practice).
 */
void MaybeCheckRenderSlotState(void **list) {
    s8 *node = (s8 *) *list;

    if (node != NULL) {
        if (node[0x16] == 2 || node[0x16] == 9) {
            *(s32 *) (node + 0x10) |= 0x01000000;
        }
    }
}
