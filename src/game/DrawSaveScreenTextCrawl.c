#include <dolphin/types.h>
#include "game/GameSettings.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/DrawQuad.h"
#include "game/DrawEngineFlush.h"
#include "game/BindTextRenderState.h"
#include "game/DrawText.h"

extern void *lbl_8029C168; /* the Save-screen state's own private blob pointer, see game/MaybeExitSaveScreenState.c's
                             * own extern comment - re-fetched directly here instead of going through this
                             * function's own `state` argument, matching retail's real codegen. */
extern u8 lbl_80172BFC[0xD0]; /* real .data object, size 0xD0 - a table of pre-built TexturedRect-shaped
                                * quad records (and other small fields) this function reads by raw offset;
                                * real struct not decoded, each offset used here confirmed via disasm only. */
extern u8 lbl_8016A028[0x30]; /* real .data object, size 0x30 = 6 languages * 8 bytes - a per-language table
                                * of 2 text pointers each (indexed by g_gameSettings.language * 8), same
                                * per-language-table convention as this cluster's other lbl_801696EC/
                                * lbl_80169B4C tables. */

/* Shared sda2 float-constant-pool entries (confirmed via direct DOL byte read: 1.0f/564.0f/349.0f/1.5f/
 * 384.0f respectively) - game/WaitAndFadeSaveScreenTransition.c's own extern comment already references 2 nearby siblings
 * (lbl_8029EB38/lbl_8029EB4C) for an unrelated purpose there; these are generic reused pool constants, not
 * given use-specific names. */
extern f32 lbl_8029EB38;
extern f32 lbl_8029EB3C;
extern f32 lbl_8029EB40;
extern f32 lbl_8029EB44;
extern f32 lbl_8029EB48;

/**
 * @note Address: 0x8009DBB0
 * @note Size: 0x2C4
 * @note Match: 89.6% (fuzzy)
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own per-frame UI/text-crawl draw helper -
 * called directly (NOT through the `g_saveScreenStateHandlers` dispatch table)
 * from MaybeUpdateSaveScreenState (game/MaybeUpdateSaveScreenState.c) once per elapsed
 * tick as `DrawSaveScreenTextCrawl(state)` - see that file's own extern comment.
 *
 * Sets up the text render state (SetFontAtlas/BindTextTexture/
 * SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0,1)/MaybeResetTevStage/
 * 2x MaybeSetTevStageParam/MaybeFlushChannelState - the same Tev-stage prep
 * shape game/BindTextRenderState.c's own MaybeBindTextRenderState uses, just
 * different literal Tev values), then draws a fixed sequence of quads from
 * `lbl_80172BFC`'s own raw offsets. `BindTextTexture` here is bound from
 * `lbl_8029C168`'s own dereferenced `+0x28` field (re-fetched directly from
 * the global rather than through this function's own `state` argument -
 * confirmed via disasm, not a mistake).
 *
 * `state->unk0 == 0` gates 6 extra quads, 2 of which are built from a local
 * copy of a `lbl_80172BFC` record with its own `x1` field shifted by
 * +0x1D0/+0x1E0 respectively (confirmed via disasm - NOT `x0` as first
 * guessed; a real horizontal-offset "second copy of the same template
 * quad" pattern - exact visual purpose unconfirmed).
 * `state->unk4` bit 1 (0x2) gates 1 more quad; bit 0 (0x1) gates 2 more
 * quads, and (bit 0 again) gates the whole trailing text block: calls
 * `MaybeBindTextRenderState()` (confirmed via disasm to be the real 0-arg
 * function game/BindTextRenderState.c documents, NOT `g_gameSettings`-
 * argument as m2c's own raw guess mis-attributed), then draws 2 lines of
 * text from `lbl_8016A028[g_gameSettings.language]`'s own 2-pointer record,
 * with the draw scale (1.0f vs 1.5f) for each line SWAPPED depending on
 * `state->unk3` - a real "the currently-selected line draws larger" effect
 * for what is very likely a 2-option confirm/cancel prompt.
 *
 * NonMatching: real logic 100% confirmed instruction-for-instruction
 * (every quad offset, field write, and call argument cross-checked against
 * ground-truth disasm - the whole function matches byte-for-byte except
 * one small residual, see below). m2c's raw guess mis-attributed
 * `MaybeBindTextRenderState`'s call as taking a `&g_gameSettings` argument
 * (its real signature is 0-arg, confirmed via game/BindTextRenderState.c's
 * own header) and modeled 2 of the `DrawQuad` calls as taking 6 scalar
 * args instead of 1 `TexturedRect *` (DrawQuad's real 2-arg signature,
 * include/game/DrawQuad.h) built from a local struct copy - both re-derived
 * from ground-truth disasm. Remaining 44/183 real word diffs are ALL one
 * single confirmed register/instruction-selection tie repeated twice (once
 * per `state->unk3` branch): the FIRST of each branch's 2 `DrawText` calls
 * fetches `lbl_8016A028[language*8]` via a plain indexed `lwzx` in retail,
 * but ours materializes `lbl_8016A028+language*8` into its own register
 * first, then does an immediate-offset `lwz` - same class of tie already
 * documented in game/ValidateSaveRecordMagicChecksum.c/game/fn_8009E0C4.c, resistant to the
 * same rephrasing techniques tried there; not chased further.
 */
void DrawSaveScreenTextCrawl(void *state) {
    TexturedRect rect;

    SetFontAtlas(0);
    BindTextTexture(*(s32 *) ((u8 *) lbl_8029C168 + 0x28));
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeFlushChannelState();

    DrawQuad((TexturedRect *) (lbl_80172BFC + 0x00), 1);
    DrawQuad((TexturedRect *) (lbl_80172BFC + 0x10), 1);
    DrawQuad((TexturedRect *) (lbl_80172BFC + 0x20), 1);

    if (*(u8 *) state == 0) {
        DrawQuad((TexturedRect *) (lbl_80172BFC + 0x60), 1);

        rect = *(TexturedRect *) (lbl_80172BFC + 0x70);
        rect.x1 += 0x1D0;
        DrawQuad(&rect, 1);

        DrawQuad((TexturedRect *) (lbl_80172BFC + 0x80), 1);
        DrawQuad((TexturedRect *) (lbl_80172BFC + 0x30), 1);

        rect = *(TexturedRect *) (lbl_80172BFC + 0x40);
        rect.x1 += 0x1E0;
        DrawQuad(&rect, 1);

        DrawQuad((TexturedRect *) (lbl_80172BFC + 0x50), 1);
    }

    if (*(u32 *) ((u8 *) state + 4) & 2) {
        DrawQuad((TexturedRect *) (lbl_80172BFC + 0x90), 1);
    }

    if (*(u32 *) ((u8 *) state + 4) & 1) {
        DrawQuad((TexturedRect *) (lbl_80172BFC + 0xB0), 1);
        DrawQuad((TexturedRect *) (lbl_80172BFC + 0xA0), 1);
    }

    if (*(u32 *) ((u8 *) state + 4) & 1) {
        s32 language = g_gameSettings.language;

        MaybeBindTextRenderState();

        if (*(u8 *) ((u8 *) state + 3) != 0) {
            DrawText((u8 *) *(u32 *) (lbl_8016A028 + language * 8), 0xFFFF, lbl_8016A028,
                     lbl_8029EB38, lbl_8029EB3C, lbl_8029EB40);
            DrawText((u8 *) *(u32 *) (lbl_8016A028 + language * 8 + 4), 0xFFFF, lbl_8016A028 + language * 8,
                     lbl_8029EB44, lbl_8029EB3C, lbl_8029EB48);
        } else {
            DrawText((u8 *) *(u32 *) (lbl_8016A028 + language * 8), 0xFFFF, lbl_8016A028,
                     lbl_8029EB44, lbl_8029EB3C, lbl_8029EB40);
            DrawText((u8 *) *(u32 *) (lbl_8016A028 + language * 8 + 4), 0xFFFF, lbl_8016A028 + language * 8,
                     lbl_8029EB38, lbl_8029EB3C, lbl_8029EB48);
        }
    }
}
