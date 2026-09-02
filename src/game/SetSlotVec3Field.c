#include <dolphin/types.h>

/**
 * @note Address: 0x8008DD60
 * @note Size: 0x54
 *
 * Confirmed via ground-truth disasm. Reaches into a nested struct at
 * ctx+0x74 and copies 3 floats (a Vec3) from `values` into one of 2
 * possible field slots depending on `mode`: mode==2 writes +0x74/+0x78/
 * +0x7C, mode==1 writes +0x80/+0x84/+0x88, any other mode is a no-op.
 * A plain `switch` here (case 2 before case 1, matching m2c's own guess)
 * reproduces retail's exact branch chain and case-body layout order -
 * an if/else chain compiles to a different (non-matching) layout for
 * this one, unlike some other 2-way dispatchers in this project. Only
 * one direct `bl` caller found: `MaybeForwardSlotGroundPosition`
 * (game/ForwardSlotGroundPosition.c, 0x8002EAF8), which calls this at
 * 0x8002EB2C.
 * Real struct/field names and which slot means "position" vs
 * "scale"/"rotation" unconfirmed.
 */
void MaybeSetSlotVec3Field(void *ctx, void *values, s32 mode) {
    u8 *dst = *(u8 **) ((u8 *) ctx + 0x74);
    f32 *src = (f32 *) values;

    switch (mode) {
    case 2:
        *(f32 *) (dst + 0x74) = src[0];
        *(f32 *) (dst + 0x78) = src[1];
        *(f32 *) (dst + 0x7C) = src[2];
        break;
    case 1:
        *(f32 *) (dst + 0x80) = src[0];
        *(f32 *) (dst + 0x84) = src[1];
        *(f32 *) (dst + 0x88) = src[2];
        break;
    }
}
