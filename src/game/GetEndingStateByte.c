#include <dolphin/types.h>
#include "game/Message.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawQuad.h"

extern void *lbl_8029C170;

typedef struct TexturedRect {
    s16 x0, y0, x1, y1;
    s16 u0, v0, u1, v1;
} TexturedRect;

extern TexturedRect lbl_80173380;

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

/**
 * @note Address: 0x800A029C
 * @note Size: 0x7C
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Binds the texture ID stored 8 bytes into a nested struct at ctx+0x5EC,
 * sets up 2 Tev stages (attrs 9 and 0xD, both comp-type 3), flushes the
 * channel state, and draws a fixed quad (lbl_80173380) at depth 1. Only
 * one direct `bl` caller found (0x8000C9C0), reached from a per-substate
 * dispatch (a byte at ctx+0 compared against 8/9/... selecting between
 * several draw paths) inside an unidentified larger function - `ctx`'s
 * real type is unconfirmed, but MaybeInitEndingState (0x800A0044) sits
 * immediately before this in the binary, suggesting an ending-screen
 * context. Real struct/field names unconfirmed.
 */
void MaybeDrawBoundTextureQuad(void *ctx) {
    void *sub = *(void **) ((u8 *) ctx + 0x5EC);

    BindTextTexture(*(s32 *) ((u8 *) sub + 8));
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeFlushChannelState();
    DrawQuad(&lbl_80173380, 1);
}
