#include <dolphin/types.h>

extern u8 *lbl_8029C038;

/**
 * @note Address: 0x8002A984
 * @note Size: 0x18
 *
 * NonMatching: real logic 100% correct (confirmed via ground-truth
 * disasm) - same lwzx/stbx-vs-immediate-offset optimizer-choice
 * residual as MaybeGetArrayElementField0xC (see
 * [[kero_indexed_load_store_plateau]] memory), not chased. Real first
 * arg (r3) is dead - sets `*(lbl_8029C038 + end[-4])`'s own +9 byte to
 * the constant 3. Same lbl_8029C038 global as
 * game/GetSoundEngineField.c/ApplyUnlockMask.c, but indexed
 * dynamically here rather than at a fixed offset. Part of a pair with
 * MaybeSetUnlockRecordFlag1 (game/SetUnlockRecordFlag1.c). No direct
 * bl callers found - likely function-pointer-table referenced. Real
 * struct/field names unconfirmed.
 */
void MaybeSetUnlockRecordFlag3(s32 unused, u8 *end) {
    *(u8 *) (lbl_8029C038 + *(s32 *) (end - 4) + 9) = 3;
}
