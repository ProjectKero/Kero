#include <dolphin/types.h>
#include "doom/z_zone.h"
#include "m2c_macros.h"
#include "game/FreeActorVertexBuffer.h"

/**
 * @note Address: 0x8012C3E0
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * arg0+0x74 is a nested struct pointer whose own +0xD0 is always
 * cleared; its +0xDC is a "maybe absent" heap pointer - freed via
 * Z_Free and cleared if non-NULL.
 */
void FreeActorVertexBuffer(void *arg0) {
    void *temp_r31;

    temp_r31 = M2C_FIELD(arg0, void **, 0x74);
    M2C_FIELD(temp_r31, s32 *, 0xD0) = 0;
    if (M2C_FIELD(temp_r31, u32 *, 0xDC) != 0U) {
        Z_Free((void *) M2C_FIELD(temp_r31, u32 *, 0xDC));
        M2C_FIELD(temp_r31, u32 *, 0xDC) = 0U;
    }
}
