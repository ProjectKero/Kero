#include <dolphin/types.h>
#include "game/fn_800ABF8C.h"

/**
 * @note Address: 0x800ABF8C
 * @note Size: 0x54 (84 bytes)
 *
 * Scales `index` by 0x3A0 into an entry (`entry = base + index*0x3A0`),
 * sets that entry's own +0x362 u16 field to 0xFFFF (a real, confirmed
 * value via ground-truth disasm - NOT 0 as a previous version of this
 * file wrongly assumed from an `lis r3,1 / addi r0,r3,-1` load pattern,
 * which actually computes 0x10000-1 = 0xFFFF, not a 0-clear idiom),
 * calls fn_800CBD38(entry), then stores `entry+0x70` into base's own
 * +0xC field. ~32 call sites.
 *
 * NonMatching: retail keeps `base`/`scaled` alive across the
 * fn_800CBD38 call in callee-saved r30/r31 (immediately saved right
 * after the prologue); a genuine -O4 register-allocation tie, not
 * chased further.
 */
void *fn_800ABF8C(void *pool, s32 index) {
    extern void fn_800CBD38(void *arg);
    s32 scaled = index * 0x3A0;
    void *entry = (u8 *) pool + scaled;
    void *result = (u8 *) entry + 0x70;

    *(u16 *) ((u8 *) entry + 0x362) = 0xFFFF;

    fn_800CBD38(entry);

    *(void **) ((u8 *) pool + 0xC) = result;
    return result;
}
