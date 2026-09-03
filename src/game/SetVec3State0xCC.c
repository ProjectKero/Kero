#include <dolphin/types.h>

extern u8 lbl_80263C74[0xDC];

/**
 * @note Address: 0x80060B94
 * @note Size: 0x18
 *
 * Real logic confirmed via ground-truth disasm; struct/field name
 * unconfirmed - lbl_80263C74 is treated as an opaque byte blob elsewhere
 * (game/DolphinRuntimeState.c). Stores a 3-float vector into it at
 * offset 0xCC. Only known caller (MaybeForwardThreeFloats1) reads its 3 floats from
 * 0xC bytes before another pointer, consistent with caching the tail
 * Vec3 of some other struct.
 */
void MaybeSetVec3State0xCC(f32 x, f32 y, f32 z) {
    *(f32 *) (lbl_80263C74 + 0xCC) = x;
    *(f32 *) (lbl_80263C74 + 0xD0) = y;
    *(f32 *) (lbl_80263C74 + 0xD4) = z;
}
