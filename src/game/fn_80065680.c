#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_80065680.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/Message.h"
#include "game/SoundEngineState.h"

/* Opaque-white overlay color whose ALPHA channel encodes a per-slot
 * "cursor highlight easing" value (a raw byte 0-255, scaled by 2 shared
 * constants then truncated back to a byte) - the SAME ctx+0xE4.. field
 * family game/ShopMenuGrid.c's own MaybeUpdateShopMenuGrid comment already
 * documents as "per-item cursor-highlight easing, scaled by lbl_8029DD88".
 * Not a real retail function (retail repeats this computation inline at
 * every one of its 12 call sites below) - factored out here purely for
 * readability, same technique as kero_shared_pointer_helper_fixes_
 * register_swap memory. */
static u32 ShopHighlightGlowColor(u8 raw) {
    extern f32 lbl_8029DDA8, lbl_8029DD88;
    return ((u32) (u8) (s32) (lbl_8029DD88 * (lbl_8029DDA8 * (f32) raw))) | 0xFFFFFF00;
}

/**
 * @note Address: 0x80065680
 * @note Size: 0xC9C
 *
 * The Shop screen's (game state 5) second per-frame draw helper - called
 * from MaybeUpdateShopState (game/ShopStateUpdate.c) as `fn_80065680(ctx)`
 * right after the fullscreen gradient overlay and right before
 * fn_8006631C (game/ShopGridBadgeDraw.c), `ctx` being the same shop state
 * block (lbl_8029C0D0) used throughout this whole subsystem. Was a
 * completely unclaimed 0xC9C-byte gap before this pass. Real structure
 * confirmed via direct disasm (build/GKREB2/asm/auto_01_80065680_text.s)
 * plus m2c; left as `fn_80065680` rather than a single confident name
 * since it bundles several distinct-looking UI pieces, in order:
 *
 *  1. Binds the currently-selected item's texture (the exact same
 *     `lbl_80262AD8[4]->0x14`-count-indexed `g_actorManager->0x4C` lookup
 *     MaybeUpdateShopState's own draw path just did - real mechanism
 *     confirmed identical, not guessed) then draws a scrolling 10x6 grid
 *     of the SAME small atlas quad (`lbl_8016B75C[0]`), whose screen
 *     position depends on both the grid cell AND `ctx->0xB8` (a float
 *     that appears to be a continuously-accumulating scroll offset,
 *     sliding the whole grid sideways over time) - real background tile
 *     pattern vs. some other visual purpose not confirmed.
 *  2. Binds a SECOND, different render-slot handle (`lbl_80262AD8[5]`,
 *     same lookup mechanism but a different array slot than step 1/4) and
 *     draws a UI panel: 4 separate 3-piece bars (end-cap/stretched-middle/
 *     end-cap, the middle piece via game/DrawQuadAtCorners.c's own
 *     `DrawQuadAtCorners`) plus 2 standalone quads, all from
 *     `lbl_8016BAAC`'s own 18-entry atlas table, followed by 4
 *     `ShopHighlightGlowColor` overlays keyed to `ctx->0xE4..0xE7` - i.e.
 *     4 independent glow-highlighted UI elements (grid slots?
 *     stat rows? - exact real-world meaning not confirmed, but the
 *     highlight-easing MECHANISM is, per game/ShopMenuGrid.c's own
 *     comment on the same `ctx+0xE4..` field family).
 *  3. Re-binds the item texture from step 1 (SAME lookup, `lbl_80262AD8[4]`
 *     again) and draws a second, similar bar/panel arrangement from
 *     `lbl_8016B75C`'s own atlas table (a different sub-range of entries
 *     than step 1's background quad), followed by 8 more
 *     `ShopHighlightGlowColor` overlays spanning `ctx->0xE4` through
 *     `ctx->0xEE` (11 consecutive bytes total across both panels - a
 *     plausible "up to 11 visible grid slots" highlight-easing array).
 *  4. Renders `ctx->unk4` (an s32, clamped to 999999) as a right-aligned
 *     decimal number using per-digit icon quads from `lbl_8016B75C`
 *     (index `digit+0x19`) - almost certainly a money/price HUD readout,
 *     consistent with game/ShopMenuGrid.c's own confirmed
 *     `g_soundEngineState+0x70` "money/points total" and its
 *     `ctx->unk4`-vs-`price` clamp logic (that file's own comment).
 *  5. Renders 3 MORE two-digit numbers, read directly from
 *     `g_soundEngineState[0x1E..0x20]` (3 raw bytes, each an independent
 *     0-99 value, NOT part of the 0x70 money total) - confirmed (see
 *     include/game/SoundEngineState.h's own comment) to be the first 3
 *     of a base+1-indexed array of per-category "items collected"
 *     counters, incremented by the level-side actor-event handlers in
 *     game/ActorEventHandlerCluster_8002A9B4.c and read back via
 *     `fn_8006E3DC(state, categoryId-1)`; game/ShopState.c/
 *     game/ShopMenuGrid.c copy these same 3 bytes into identical
 *     "counter widget" records (mode+target+duration) right alongside
 *     the money total, confirming this is a matching animated count-up
 *     readout, not a coincidence. The same 3 byte offsets are also
 *     reused as plain boolean "category has >=1" gates (not 2-digit
 *     numbers) by game/ShopGridBadgeDraw.c's own MaybeDrawShopGridBadges
 *     - see that file's own comment. Real-world label for what a
 *     "category" represents (materials? collectible sets?) is still not
 *     confirmed; only the counter mechanism is.
 *
 * NonMatching, first-cut: control flow/field-offsets/call-args cross-
 * checked against direct disasm and m2c; the per-slot int-to-float
 * conversions (retail uses a stack-spill "magic double" trick for both
 * loop counters and highlight bytes) are reproduced as plain `(f32)` casts
 * - semantically equivalent, not proven byte-identical, same accepted
 * class as this subsystem's other files (see game/ShopMenuGrid.c's own
 * comment on its inline position blend).
 */
void fn_80065680(void *ctx) {
    extern void *g_actorManager;
    extern s32 lbl_80262AD8[];
    extern TexturedRect lbl_8016B75C[0x35];
    extern TexturedRect lbl_8016BAAC[0x12];
    extern void Thunk_800A52D8(void); /* real 0-arg signature, TRUE 100% - see game/SetTevPresetA.c */
    extern void MaybeSetTevPresetA(s32 flush);
    extern void MaybeSetTevPresetB(s32 flush);
    extern f32 lbl_8029DDA0, lbl_8029DDA4;

    f32 rowStep = lbl_8029DDA0;
    f32 colStep = lbl_8029DDA4;
    s32 row, col;
    void *item;
    void *itemField8;
    u32 colorEA;
    s32 amount;
    s32 digitCount;
    s32 xPos;
    s32 i;

    /* --- bind #1: the currently-selected item's texture (slot 4) --- */
    {
        void *countHolder = (void *) lbl_80262AD8[4];
        u16 count = M2C_FIELD(countHolder, u16 *, 0x14);
        item = (u8 *) M2C_FIELD(g_actorManager, u8 **, 0x4C) + count * 8;
    }
    itemField8 = M2C_FIELD(item, void **, 8);
    Thunk_800A52D8();
    BindTextTexture((s32) M2C_FIELD(itemField8, u16 *, 0x2E));
    MaybeSetTevPresetB(1);

    /* Scrolling 10x6 background grid, same small atlas quad every cell. */
    for (row = 0; row < 10; row++) {
        for (col = 0; col < 6; col++) {
            f32 colOffset = colStep * M2C_FIELD(ctx, f32 *, 0xB8);
            f32 colPos = colStep * (f32) col + colOffset;
            s32 dx = (s32) (colPos - colStep);
            s32 dy = (s32) (rowStep * (f32) row - colOffset);
            DrawQuadOffsetXY(&lbl_8016B75C[0], 1, dx, dy);
        }
    }

    /* --- bind #2: a second, different render-slot handle (slot 5) --- */
    {
        void *countHolder = (void *) lbl_80262AD8[5];
        u16 count = M2C_FIELD(countHolder, u16 *, 0x14);
        item = (u8 *) M2C_FIELD(g_actorManager, u8 **, 0x4C) + count * 8;
    }
    itemField8 = M2C_FIELD(item, void **, 8);
    Thunk_800A52D8();
    BindTextTexture((s32) M2C_FIELD(itemField8, u16 *, 0x2E));
    MaybeSetTevPresetB(1);

    /* First panel: 4 separate 3-piece bars + 2 standalone quads. */
    DrawQuadOffsetXY(&lbl_8016BAAC[0], 1, 0x12, 0x2B);
    DrawQuadAtCorners(&lbl_8016BAAC[1], 1, 0x32, 0x2B, 0xD2, 0x63);
    DrawQuadOffsetXY(&lbl_8016BAAC[2], 1, 0xD2, 0x2B);
    DrawQuadOffsetXY(&lbl_8016BAAC[0], 1, 0x12, 0x5B);
    DrawQuadAtCorners(&lbl_8016BAAC[1], 1, 0x32, 0x5B, 0xD2, 0x93);
    DrawQuadOffsetXY(&lbl_8016BAAC[2], 1, 0xD2, 0x5B);
    DrawQuadOffsetXY(&lbl_8016BAAC[3], 1, 0x10, 0xC4);
    DrawQuadAtCorners(&lbl_8016BAAC[4], 1, 0x30, 0xC4, 0x160, 0x114);
    DrawQuadOffsetXY(&lbl_8016BAAC[5], 1, 0x160, 0xC4);
    DrawQuadOffsetXY(&lbl_8016BAAC[3], 1, 0x10, 0x10D);
    DrawQuadAtCorners(&lbl_8016BAAC[4], 1, 0x30, 0x10D, 0x160, 0x15D);
    DrawQuadOffsetXY(&lbl_8016BAAC[5], 1, 0x160, 0x10D);
    DrawQuadOffsetXY(&lbl_8016BAAC[6], 1, 0x10, 0x160);
    DrawQuadAtCorners(&lbl_8016BAAC[7], 1, 0x30, 0x160, 0x160, 0x1C0);
    DrawQuadOffsetXY(&lbl_8016BAAC[8], 1, 0x160, 0x160);
    DrawQuadOffsetXY(&lbl_8016BAAC[9], 1, 0xF6, 0x2B);
    DrawQuadAtCorners(&lbl_8016BAAC[10], 1, 0x116, 0x2B, 0x15E, 0x83);
    DrawQuadOffsetXY(&lbl_8016BAAC[11], 1, 0x15E, 0x2B);
    DrawQuadOffsetXY(&lbl_8016BAAC[12], 1, 0x7A, 0x94);
    DrawQuadOffsetXY(&lbl_8016BAAC[13], 1, 0x11, 0x97);

    MaybeSetTevPresetA(1);

    DrawColoredQuadOffset(&lbl_8016BAAC[14], 1, ShopHighlightGlowColor(M2C_FIELD(ctx, u8 *, 0xE4)), 0x2F, 0x96);
    DrawColoredQuadOffset(&lbl_8016BAAC[15], 1, ShopHighlightGlowColor(M2C_FIELD(ctx, u8 *, 0xE5)), 0x2F, 0x96);
    DrawColoredQuadOffset(&lbl_8016BAAC[16], 1, ShopHighlightGlowColor(M2C_FIELD(ctx, u8 *, 0xE6)), 0x2F, 0x96);
    DrawColoredQuadOffset(&lbl_8016BAAC[17], 1, ShopHighlightGlowColor(M2C_FIELD(ctx, u8 *, 0xE7)), 0x2F, 0x96);

    /* --- bind #3: the item texture again (slot 4, same lookup as #1) --- */
    {
        void *countHolder = (void *) lbl_80262AD8[4];
        u16 count = M2C_FIELD(countHolder, u16 *, 0x14);
        item = (u8 *) M2C_FIELD(g_actorManager, u8 **, 0x4C) + count * 8;
    }
    itemField8 = M2C_FIELD(item, void **, 8);
    Thunk_800A52D8();
    BindTextTexture((s32) M2C_FIELD(itemField8, u16 *, 0x2E));
    MaybeSetTevPresetB(1);

    /* Second panel: another bar/frame arrangement, this time from
     * lbl_8016B75C's own atlas entries. */
    DrawQuadOffsetXY(&lbl_8016B75C[1], 1, 0x14, 0x2D);
    DrawQuadOffsetXY(&lbl_8016B75C[3], 1, 0x14, 0x5D);
    DrawQuadOffsetXY(&lbl_8016B75C[0x16], 1, 0x12, 0x162);
    DrawQuadAtCorners(&lbl_8016B75C[0x17], 1, 0x32, 0x162, 0x15A, 0x1BA);
    DrawQuadOffsetXY(&lbl_8016B75C[0x18], 1, 0x15A, 0x162);
    DrawQuadOffsetXY(&lbl_8016B75C[0xD], 1, 0x7C, 0x96);
    DrawQuadOffsetXY(&lbl_8016B75C[0xE], 1, 0x13, 0x99);
    DrawQuadOffsetXY(&lbl_8016B75C[0xF], 1, 0xF8, 0x2D);
    DrawQuadOffsetXY(&lbl_8016B75C[5], 1, 0x12, 0xC6);
    DrawQuadOffsetXY(&lbl_8016B75C[7], 1, 0x12, 0x10F);
    DrawQuadAtCorners(&lbl_8016B75C[8], 1, 0x52, 0x10F, 0x152, 0x157);
    DrawQuadOffsetXY(&lbl_8016B75C[9], 1, 0x152, 0x10F);

    MaybeSetTevPresetA(1);

    DrawColoredQuadOffset(&lbl_8016B75C[0x10], 1, ShopHighlightGlowColor(M2C_FIELD(ctx, u8 *, 0xE4)), 0x2F, 0x96);
    DrawColoredQuadOffset(&lbl_8016B75C[0x11], 1, ShopHighlightGlowColor(M2C_FIELD(ctx, u8 *, 0xE5)), 0x2F, 0x96);
    DrawColoredQuadOffset(&lbl_8016B75C[0x12], 1, ShopHighlightGlowColor(M2C_FIELD(ctx, u8 *, 0xE6)), 0x2F, 0x96);
    DrawColoredQuadOffset(&lbl_8016B75C[0x13], 1, ShopHighlightGlowColor(M2C_FIELD(ctx, u8 *, 0xE7)), 0x2F, 0x96);
    DrawColoredQuadOffset(&lbl_8016B75C[6], 1, ShopHighlightGlowColor(M2C_FIELD(ctx, u8 *, 0xE9)), 0x12, 0xC6);

    colorEA = ShopHighlightGlowColor(M2C_FIELD(ctx, u8 *, 0xEA));
    DrawColoredQuadOffset(&lbl_8016B75C[0xA], 1, colorEA, 0x12, 0x10F);
    DrawColoredQuadAtCorners(&lbl_8016B75C[0xB], 1, colorEA, 0x52, 0x10F, 0x152, 0x157);
    DrawColoredQuadOffset(&lbl_8016B75C[0xC], 1, colorEA, 0x152, 0x10F);

    DrawColoredQuadOffset(&lbl_8016B75C[0x14], 1, ShopHighlightGlowColor(M2C_FIELD(ctx, u8 *, 0xEB)), 0x14, 0x2D);
    DrawColoredQuadOffset(&lbl_8016B75C[0x15], 1, ShopHighlightGlowColor(M2C_FIELD(ctx, u8 *, 0xEC)), 0x14, 0x5D);
    DrawColoredQuadOffset(&lbl_8016B75C[2], 1, ShopHighlightGlowColor(M2C_FIELD(ctx, u8 *, 0xED)), 0x14, 0x2D);
    DrawColoredQuadOffset(&lbl_8016B75C[4], 1, ShopHighlightGlowColor(M2C_FIELD(ctx, u8 *, 0xEE)), 0x14, 0x5D);

    MaybeSetTevPresetB(1);

    /* Money/price HUD readout: ctx->unk4, clamped to 999999, drawn
     * right-to-left as decimal digit icons. */
    amount = M2C_FIELD(ctx, s32 *, 4);
    if (amount > 1000000) {
        amount = 999999;
    }
    if (amount < 10) {
        digitCount = 1;
    } else if (amount < 100) {
        digitCount = 2;
    } else if (amount < 1000) {
        digitCount = 3;
    } else if (amount < 10000) {
        digitCount = 4;
    } else if (amount < 100000) {
        digitCount = 5;
    } else {
        digitCount = 6;
    }

    xPos = 0x149;
    for (i = 0; i < digitCount; i++) {
        DrawQuadOffsetXY(&lbl_8016B75C[(amount % 10) + 0x19], 1, xPos, 0x57);
        xPos -= 0xC;
        amount /= 10;
    }

    /* Second HUD readout: 3 independent 2-digit numbers taken directly
     * from g_soundEngineState[0x1E..0x20] - confirmed to be the first 3
     * of a per-category "items collected" counter array (0-99 each,
     * capped via fn_8006E3DC), NOT part of the money total; same 3
     * bytes are also used as plain nonzero gates for the tab badges in
     * game/ShopGridBadgeDraw.c. See include/game/SoundEngineState.h for
     * the full disasm-verified writer/reader mechanism; the real-world
     * "category" label itself is still unconfirmed. */
    xPos = 0x79;
    for (i = 0; i < 3; i++) {
        u8 raw = ((u8 *) g_soundEngineState)[0x1E + i];
        s32 tens = raw / 10;
        s32 ones = raw % 10;
        if (tens != 0) {
            DrawQuadOffsetXY(&lbl_8016B75C[tens + 0x19], 1, xPos, 0x12B);
            DrawQuadOffsetXY(&lbl_8016B75C[ones + 0x19], 1, xPos + 0xC, 0x12B);
        } else if (ones != 0) {
            DrawQuadOffsetXY(&lbl_8016B75C[ones + 0x19], 1, xPos + 0xC, 0x12B);
        }
        xPos += 0x61;
    }
}
