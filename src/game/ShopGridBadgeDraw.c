#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ShopGridBadgeDraw.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/Message.h"
#include "game/SoundEngineState.h"

/**
 * @note Address: 0x8006631C
 * @note Size: 0x1CC
 *
 * The Shop screen's (game state 5) third per-frame draw helper - called
 * from MaybeUpdateShopState (game/ShopStateUpdate.c) as
 * `MaybeDrawShopGridBadges(ctx)` right after fn_80065680 (game/
 * fn_80065680.c). Was a completely unclaimed 0x1CC-byte gap before this
 * pass. Real structure confirmed via direct disasm
 * (build/GKREB2/asm/auto_01_80065680_text.s, tail end) plus m2c:
 *
 *  1. Binds the currently-selected item's texture - the SAME
 *     `lbl_80262AD8[4]->0x14`-count-indexed `g_actorManager->0x4C` lookup
 *     game/fn_80065680.c's own "bind #1/#3" and MaybeUpdateShopState's own
 *     draw path all already use (real mechanism confirmed identical, not
 *     guessed), then draws one quad at `lbl_8016B75C[ctx->0xA4 + 0x23]`,
 *     positioned at `(ctx->0x9C, ctx->0xA0)` - likely a "current tab"
 *     indicator, since `ctx->0xA4` mirrors game/ShopStateUpdate.c's own
 *     `ctx->0xA5` field (same `+0x23` atlas-index pattern, used there for
 *     the rotating background quad's own tab lookup).
 *  2. Loops 3 times over `g_soundEngineState[0x1E..0x20]` (the SAME 3
 *     per-category "items collected" counters game/fn_80065680.c's own
 *     second HUD readout draws as 2-digit numbers - see that file's own
 *     comment and include/game/SoundEngineState.h for the confirmed
 *     writer/reader mechanism - here used purely as nonzero boolean
 *     gates instead), drawing a small marker quad from
 *     `lbl_8016B75C[i+0x23]` at a position taken from 2 parallel
 *     `f32[3]` arrays inside `ctx` (`+0x70`/`+0x90`) if the flag is set.
 *     Reads as "3 tab notification badges" (you have >=1 of this
 *     category) given the shop context, real-world category label still
 *     not confirmed.
 *  3. Loops 5 times over `g_soundEngineState[0x19..0x1D]` (5 more bytes,
 *     distinct from step 2's range), drawing a marker quad from
 *     `lbl_8016B75C[badge+0x22]` (the byte VALUE selects which icon
 *     variant, not just a boolean - so this isn't a plain flag) at a
 *     position from 2 more parallel `f32[5]` arrays inside `ctx`
 *     (`+0x5C`/`+0x7C`). Reads as "5 grid-item notification badges", same
 *     caveat as step 2.
 *
 * NonMatching, first-cut: control flow/field-offsets/call-args cross-
 * checked against direct disasm and m2c; the int-to-float loop-counter
 * conversions (retail uses a stack-spill "magic double" trick) are
 * reproduced as plain `(f32)` casts, same accepted class as game/
 * fn_80065680.c's own comment.
 */
void MaybeDrawShopGridBadges(void *ctx) {
    extern void *g_actorManager;
    extern s32 lbl_80262AD8[];
    extern TexturedRect lbl_8016B75C[0x35];
    extern void Thunk_800A52D8(void); /* real 0-arg signature, TRUE 100% - see game/SetTevPresetA.c */
    extern void MaybeSetTevPresetB(s32 flush);
    extern f32 lbl_8029DD64, lbl_8029DDB8;

    u8 tab;
    s32 i;

    {
        void *countHolder = (void *) lbl_80262AD8[4];
        u16 count = M2C_FIELD(countHolder, u16 *, 0x14);
        void *item = (u8 *) M2C_FIELD(g_actorManager, u8 **, 0x4C) + count * 8;
        void *itemField8 = M2C_FIELD(item, void **, 8);
        Thunk_800A52D8();
        BindTextTexture((s32) M2C_FIELD(itemField8, u16 *, 0x2E));
    }
    MaybeSetTevPresetB(1);

    tab = M2C_FIELD(ctx, u8 *, 0xA4);
    DrawQuadOffsetXY(&lbl_8016B75C[tab + 0x23], 1,
                      (s32) M2C_FIELD(ctx, f32 *, 0x9C),
                      (s32) M2C_FIELD(ctx, f32 *, 0xA0));

    for (i = 0; i < 3; i++) {
        if (((u8 *) g_soundEngineState)[0x1E + i] != 0) {
            f32 yBaseline = (f32) (0x4C + i * 0x61);
            f32 itemX = ((f32 *) ((u8 *) ctx + 0x70))[i];
            f32 itemY = ((f32 *) ((u8 *) ctx + 0x90))[i];
            DrawQuadOffsetXY(&lbl_8016B75C[i + 0x23], 1,
                              (s32) (itemX + yBaseline),
                              (s32) (lbl_8029DD64 + itemY));
        }
    }

    for (i = 0; i < 5; i++) {
        u8 badge = ((u8 *) g_soundEngineState)[0x19 + i];
        if (badge != 0) {
            f32 yBaseline = (f32) (0x42 + i * 0x3D);
            f32 itemX = ((f32 *) ((u8 *) ctx + 0x5C))[i];
            f32 itemY = ((f32 *) ((u8 *) ctx + 0x7C))[i];
            DrawQuadOffsetXY(&lbl_8016B75C[badge + 0x22], 1,
                              (s32) (itemX + yBaseline),
                              (s32) (lbl_8029DDB8 + itemY));
        }
    }
}
