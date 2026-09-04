#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ShopMenuGrid.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/DrawGradientQuad.h"
#include "game/DrawQuad.h"
#include "game/SinCosPoly.h"
#include "game/fn_800ACD78.h"
#include "game/fn_8013FD1C.h"
#include "game/fn_8013F0F0.h"
#include "game/fn_80065680.h"
#include "game/ShopGridBadgeDraw.h"

/**
 * @note Address: 0x80063D0C
 * @note Size: 0x278
 *
 * The Shop screen's (game state 5) real per-frame `update` entry point -
 * `g_gameStates[GAME_STATE_SHOP].update` (game/GameState.h). Was a
 * completely unclaimed gap (no splits.txt/configure.py entry at all)
 * before this pass; split into its own file (address non-contiguous with
 * MaybeInitShopState/MaybeExitShopState, game/ShopState.c) - same
 * convention as game/PicwickState_2.c's own MaybeUpdatePicwickState.
 *
 * `arg` is forwarded UNCHANGED to `MaybeUpdateShopMenuGrid(lbl_8029C0D0,
 * arg)` (game/ShopMenuGrid.c/game/ShopMenuGrid.h) - confirmed via direct
 * disasm (`mr r4, r3` happens before anything else touches r3/r4), the
 * exact "state-block + caller's own arg" forwarding convention
 * MaybeUpdatePicwickState already uses for `fn_8005B4A8`.
 *
 * After the grid update, if `lbl_8029C048` (a real, project-wide
 * "hide/suppress this frame's own draw" gate - purpose beyond that
 * unconfirmed) is zero, this function ALSO does the Shop screen's own
 * real per-frame DRAW: resets/binds text render state, paints a solid
 * fullscreen overlay quad (`MaybeDrawFullscreenGradientQuad` called with
 * the SAME color for both arguments, so not really a gradient here),
 * calls 2 further draw helpers, both taking just `ctx` - `fn_80065680`
 * (game/fn_80065680.c, a bundle of highlight-glow panels + 2 numeric HUD
 * readouts, left unnamed - see that file's own comment) and
 * `MaybeDrawShopGridBadges` (game/ShopGridBadgeDraw.c, per-tab/per-item
 * notification badges) - forwards 2 UI text/icon events
 * (`MaybeForwardSimpleEvent1`, whose own file - game/ForwardSimpleEvent1.c
 * - only types 1 of its real args since it's a raw-register `asm`
 * tail-forwarder; THIS call site is the first real evidence of its full
 * 7-register signature), rebinds a texture via `Thunk_800A52D8`/
 * `BindTextTexture`, and finally spawns a rotating background quad via
 * the still-unclaimed `fn_800A4DDC` (11-arg signature confirmed via this
 * call site, real per-arg meaning beyond "8 SinCosPoly-rotated corner
 * coordinates + a scale + 2 more floats" not chased - out of scope this
 * pass).
 *
 * NonMatching, honest first-cut: control flow/field-offsets/call-args
 * cross-checked against direct disasm
 * (build/GKREB2/asm/auto_01_80063A08_text.s); 2 real m2c call-site
 * misattributions found and fixed by hand: `SetFontAtlas` guessed a
 * bogus 2nd arg (real signature is 1-arg, `game/Message.h` - the 2nd
 * register m2c grabbed is just a leftover live value, never read by the
 * real function); `Thunk_800A52D8` guessed 2 bogus args (real signature
 * is 0-arg, TRUE 100% elsewhere - see game/SetTevPresetA.c - the 2
 * registers m2c grabbed are only used to compute `BindTextTexture`'s own
 * real argument, unrelated to this call). `fn_8012BF64`-class
 * ps_sub/ps_muls0/ps_add paired-single math is NOT present in this
 * function (SinCosPoly + fctiwz-based float-to-int here decode cleanly
 * via m2c, unlike game/ShopMenuGrid.c's inline blend).
 */
void MaybeUpdateShopState(s32 arg) {
    extern void *lbl_8029C0D0; /* shop state block, see game/ShopState.c */
    extern s32 lbl_8029C048;   /* real, project-wide "suppress this frame's draw" gate - purpose beyond that unconfirmed */
    extern void *g_actorManager;
    extern s32 lbl_80262AD8[]; /* real .bss render-slot-handle array (640 s32 entries) - see game/ShopMenuGrid.c's own comment, which re-typed this from a bogus single `void *` */
    extern void *lbl_8029BD20; /* purpose unconfirmed - pointer to an opaque table, indexed below by a per-item "tab" byte * 8 */
    extern TexturedRect lbl_8016B75C[0x35]; /* .data, a real 0x35-entry TexturedRect atlas table (0x10-byte stride == sizeof(TexturedRect) exactly) - confirmed while landing game/fn_80065680.c/game/ShopGridBadgeDraw.c, which both index this same table; per-entry real meaning still otherwise unconfirmed */

    extern void MaybeForwardSimpleEvent1(s32 eventId, s32 x, s32 y, s32 z, s32 flag, void *data, u32 color); /* real 7-arg signature - see this file's own comment; game/ForwardSimpleEvent1.c's own `asm` definition only types 1 of these (a raw-register tail-forwarder to fn_800A5F68) */
    extern void Thunk_800A52D8(void); /* real 0-arg signature, TRUE 100% - see game/SetTevPresetA.c */
    extern void MaybeSetTevPresetB(s32 flush);
    extern void fn_800A4DDC(void *entry, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, f32 scale, f32 dx, f32 dCenterY, f32 dRight); /* still-unclaimed (0xFC bytes) - real 11-arg signature confirmed via THIS call site, per-arg meaning unconfirmed - out of scope this pass */
    extern u8 lbl_80262520[0xA0]; /* shared progress-bar widget, see game/ShopMenuGrid.c's own comment */
    extern u8 lbl_802624E0;

    extern f32 lbl_8029DCD0, lbl_8029DCD4, lbl_8029DCD8, lbl_8029DCDC;

    void *ctx = lbl_8029C0D0;
    f32 angleScale;
    f32 sinScaled, cosScaled;
    f32 sumA, sumB;

    MaybeUpdateShopMenuGrid(ctx, arg);

    if (lbl_8029C048 == 0) {
        f32 sinRaw, cosRaw;
        u8 tab, itemTabByte;
        u8 *tableEntry;
        void *item;
        void *itemField8;

        MaybeResetTextWindows();
        MaybeSetTextRenderState();
        MaybeDrawFullscreenGradientQuad(0x5DA4FFFF, 0x5DA4FFFF);
        fn_80065680(ctx);
        MaybeDrawShopGridBadges(ctx);

        /* SetFontAtlas's own real signature is 1-arg (game/Message.h) -
         * `item` below is a real, but DEAD, 2nd argument at this call
         * site (confirmed via disasm: r4 is never read again after the
         * `bl`, and SetFontAtlas's own body never touches r4 either). */
        tab = M2C_FIELD(ctx, u8 *, 1);
        item = (u8 *) ctx + tab * 8;
        itemTabByte = M2C_FIELD(item, u8 *, 8);
        SetFontAtlas(0);

        tableEntry = (u8 *) lbl_8029BD20 + itemTabByte * 8;
        MaybeForwardSimpleEvent1(0x36, 0x170, 0x12, 0x14, 0,
                                  M2C_FIELD(tableEntry, void **, 0),
                                  0xE758A5FF);
        MaybeForwardSimpleEvent1(0x36, 0x185, 0x12, 0x15, 1,
                                  M2C_FIELD(tableEntry, void **, 4),
                                  0x5757FF);
        MaybeRestoreRenderState();
        fn_800ACD78((s32) g_actorManager);
        MaybeSetTextRenderState();

        /* Real access is a double indirection: lbl_80262AD8[4] (0x10/4 -
         * a render-slot handle) is itself a pointer, and ITS +0x14 field
         * (a u16 count) indexes g_actorManager's own +0x4C array. */
        {
            void *countHolder = (void *) lbl_80262AD8[4];
            u16 count = M2C_FIELD(countHolder, u16 *, 0x14);

            item = (u8 *) M2C_FIELD(g_actorManager, u8 **, 0x4C) + count * 8;
        }
        itemField8 = M2C_FIELD(item, void **, 8);
        Thunk_800A52D8();
        BindTextTexture((s32) M2C_FIELD(itemField8, u16 *, 0x2E));

        SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
        MaybeSetTevPresetB(1);

        angleScale = (M2C_FIELD(ctx, u8 *, 0) < 5) ? lbl_8029DCD0 : lbl_8029DCD4;
        SinCosPoly(&sinRaw, &cosRaw, M2C_FIELD(ctx, f32 *, 0xA8));
        sinScaled = sinRaw * lbl_8029DCD8;
        cosScaled = cosRaw * lbl_8029DCD8;
        sumA = lbl_8029DCDC + cosScaled; /* == cosScaled's "outer" corner */
        sumB = lbl_8029DCDC - cosScaled; /* == cosScaled's "inner" corner */
        {
            f32 tilt = M2C_FIELD(ctx, f32 *, 0xAC);
            f32 tiltMinus = tilt - sinScaled;
            f32 tiltPlus = tilt + sinScaled;
            void *entry = &lbl_8016B75C[M2C_FIELD(ctx, u8 *, 0xA5) + 0x23]; /* see this file's own comment on lbl_8016B75C */

            fn_800A4DDC(entry,
                        (s32) (sumB - sinScaled), (s32) (tiltPlus - cosScaled),
                        (s32) (sumA - sinScaled), (s32) (tiltMinus - cosScaled),
                        (s32) (sumB + sinScaled), (s32) (cosScaled + tiltPlus),
                        (s32) (sumA + sinScaled),
                        angleScale, sinScaled, sumA, tiltPlus);
        }

        if (lbl_80262520[0] != 0) {
            fn_8013FD1C(lbl_80262520);
        }
        if (lbl_802624E0 != 0) {
            fn_8013F0F0();
        }
        MaybeRestoreRenderState();
        MaybeFinishFrameCopy();
    }
}
