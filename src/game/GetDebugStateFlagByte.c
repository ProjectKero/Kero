#include <dolphin/types.h>

extern u8 lbl_80269A00[0x480];

/**
 * @note Address: 0x800CDE24
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Pure getter (no argument used) for lbl_80269A00's own +0xC9 byte
 * field. Sole bl caller at 0x800CD010 (itself a trivial no-arg
 * thunk), not yet identified. Real struct/field names unconfirmed.
 */
u8 MaybeGetDebugStateFlagByte(void) {
    return lbl_80269A00[0xC9];
}
