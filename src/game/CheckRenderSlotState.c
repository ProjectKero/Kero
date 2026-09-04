#include <dolphin/types.h>

/**
 * @note Address: 0x800B09FC
 * @note Size: 0x30
 *
 * Confirmed via ground-truth disasm. If `*list` is non-NULL and its own
 * state byte (+0x16) is 2 or 9, sets flag bit 0x01000000 on its +0x10
 * field.
 *
 * TRUE 100%. retail's `lbz`+`cmpwi` never sign-extends before comparing
 * (previously tried u8, s8 local, inline (s8) cast, s8* pointer - all
 * either kept an `extsb` (signed reads) or used `cmplwi` instead of
 * `cmpwi` (comparing the u8* array element directly, unpromoted)). The
 * fix: read the byte through a `u8 *` (zero-extending `lbz`, no
 * `extsb`) into a plain `s32 state` LOCAL first - the assignment
 * promotes it to `int` the same way C's usual arithmetic conversions
 * would, so the two `== ` comparisons against `state` compile as signed
 * `cmpwi` while the load itself stays a zero-extending `lbz`, matching
 * retail exactly (both comparisons only ever see values 0-127 in
 * practice, so signed vs unsigned never changes behavior - it's a pure
 * codegen-shape fix).
 */
void MaybeCheckRenderSlotState(void **list) {
    u8 *node = (u8 *) *list;

    if (node != NULL) {
        s32 state = node[0x16];
        if (state == 2 || state == 9) {
            *(s32 *) (node + 0x10) |= 0x01000000;
        }
    }
}
