#include <dolphin/types.h>

/* Real .sdata2 float constant, value 9.0f - threshold unconfirmed. */
extern f32 lbl_8029E2A8;

/**
 * @note Address: 0x800785E4
 * @note Size: 0x28
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly,
 * including the real `fcmpo`+`cror` unordered-safe `<=` comparison).
 * Reaches into a nested struct at ctx+0x74 (same offset pattern as
 * MaybeSetSlotVec3Field, game/SetSlotVec3Field.c - likely the same
 * "slot" struct family) and returns 1 if its float field at +0x2C is
 * <= 9.0f, else 2. Only one direct `bl` caller found (0x8002D800),
 * itself not yet identified. Real struct/field meaning and the 9.0f
 * threshold's significance are unconfirmed.
 */
s32 MaybeClassifySlotHeight(void *ctx) {
    void *slot = *(void **) ((u8 *) ctx + 0x74);

    if (*(f32 *) ((u8 *) slot + 0x2C) <= lbl_8029E2A8) {
        return 1;
    }
    return 2;
}
