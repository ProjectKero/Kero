#include <dolphin/types.h>
#include "game/GameHeap.h"
#include "m2c_macros.h"

/**
 * @note Address: 0x8012C3E0
 * @note Size: 0x48
 *
 * TRUE 100%. arg0+0x74 is a nested struct pointer whose own +0xD0 is
 * always cleared; its +0xDC is a "maybe absent" heap pointer - freed
 * via GameHeapFree and cleared if non-NULL. m2c's naive K&R
 * `GameHeapFree()` prototype (no args declared) dropped the real
 * argument entirely; using the real 1-arg prototype from game/GameHeap.h
 * fixes it. Real struct/field names unconfirmed, no caller found yet.
 */
void fn_8012C3E0(void *arg0) {
    void *temp_r31;

    temp_r31 = M2C_FIELD(arg0, void **, 0x74);
    M2C_FIELD(temp_r31, s32 *, 0xD0) = 0;
    if (M2C_FIELD(temp_r31, u32 *, 0xDC) != 0U) {
        GameHeapFree((void *) M2C_FIELD(temp_r31, u32 *, 0xDC));
        M2C_FIELD(temp_r31, u32 *, 0xDC) = 0U;
    }
}
