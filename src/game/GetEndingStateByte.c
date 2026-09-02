#include <dolphin/types.h>

extern void *lbl_8029C170;

/**
 * @note Address: 0x800A0280
 * @note Size: 0x1C
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly;
 * byte-identical shape to MaybeGetLevelStateByte at a different
 * sbss slot). Returns lbl_8029C170's own +1 byte field if non-NULL,
 * else 0. Sole caller is at 0x8002A1F0. Real struct/field names
 * unconfirmed.
 */
u8 MaybeGetEndingStateByte(void) {
    if (lbl_8029C170 != NULL) {
        return *(u8 *) ((u8 *) lbl_8029C170 + 1);
    }
    return 0;
}
