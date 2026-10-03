#include <dolphin/types.h>
#include "game/Message.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawQuad.h"
#include "game/GetEndingStateByte.h"


/* Where DrawBoundTextureQuad draws the bound texture (the whole texture). */
TexturedRect lbl_80173380 = { 64, 176, 576, 304, 0, 0, 16384, 16384 };

/**
 * @note Address: 0x800A0280
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Returns lbl_8029C170's own +1 byte field if non-NULL, else 0.
 */
s32 GetEndingStateByte(void) {
    if (lbl_8029C170 != NULL) {
        return *((u8 *) lbl_8029C170 + 1);
    }
    return 0;
}

/**
 * @note Address: 0x800A029C
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Binds the texture ID stored 8 bytes into a nested struct at ctx+0x5EC, sets
 * up 2 Tev stages (attrs 9 and 0xD, both comp-type 3), flushes the channel
 * state, and draws a fixed quad (lbl_80173380) at depth 1. Only one direct
 * `bl` caller found (0x8000C9C0), reached from a per-substate dispatch (a
 * byte at ctx+0 compared against 8/9/... selecting between several draw
 * paths) inside an unidentified larger function - `ctx`'s real type is
 * unconfirmed, but InitEndingState (0x800A0044) sits immediately before
 * this in the binary, suggesting an ending-screen context.
 */
void DrawBoundTextureQuad(void *ctx) {
    void *sub = *(void **) ((u8 *) ctx + 0x5EC);

    BindTextTexture(*(s32 *) ((u8 *) sub + 8));
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    DrawQuad(&lbl_80173380, 1);
}
