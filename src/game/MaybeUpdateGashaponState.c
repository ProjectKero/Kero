#include <dolphin/types.h>
#include "game/MaybeUpdateGashaponState.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/RenderPipelineState.h"
#include "game/SetTevPresetA.h"
#include "game/Message.h"
#include "game/DrawGradientQuad.h"
#include "game/ForwardSimpleEvent1.h"
#include "game/LanguageStringTables.h"
#include "game/fn_800ACD78.h"
#include "game/fn_8013F0F0.h"
#include "game/MaybeDrawScreenFadeOverlay.h"

extern void *lbl_8029C0E0; /* Gashapon-state blob pointer, see game/MaybeExitGashaponState.c's own extern comment */
extern s32 g_frameUpdateSuspended; /* real, project-wide "suppress this frame's own draw" gate - purpose beyond that unconfirmed */
extern void *g_actorManager;
extern s32 lbl_80262AD8[]; /* real .bss render-slot-handle array (640 s32 entries), see game/DrawHolePreviewModeSelector.c's own extern comment */
extern TexturedRect lbl_8016C688[0x27]; /* .data, real 39-entry TexturedRect atlas (0x270/sizeof(TexturedRect)==0x27), see game/sweep_data/sweep_data_8016A5F8.c's own storage definition */
extern TexturedRect lbl_8016C8F8; /* .data, a single real TexturedRect, see game/sweep_data/sweep_data_8016A5F8.c's own storage definition */
extern u8 g_screenFadeOverlay[0xA0]; /* shared screen-fade overlay, see game/CharacterSelectState.c's own extern comment */
extern u8 g_fadeState[0x40]; /* shared fade-state struct, see game/CharacterSelectState.c's own extern comment */
extern f32 lbl_8029E020;
extern f32 lbl_8029E024;
extern VsSetupStringTable *g_activeVsSetupStringTable; /* real shape CONFIRMED via game/DrawHolePreviewModeSelector.c/include/game/LanguageStringTables.h */

/* Real 2-arg still-unclaimed sibling, address-contiguous right after this
 * function (0x80071E98, size 0x7F8) - forwards `state`/this function's own
 * `arg` unchanged. Very likely the Gashapon screen's own substate machine
 * (drives the +0x10 result-code field this function's own 2 switches
 * dispatch on below) - not independently decompiled yet. */
extern void fn_80071E98(void *state, s32 arg);
/* Both still-unclaimed 1-arg siblings, called only with `state` from the
 * 2 switches below - real bodies not independently decompiled yet. */
extern void fn_80072690(void *state);
extern void fn_80072974(void *state);

/**
 * @note Address: 0x80071B94
 * @note Size: 0x304
 *
 * GAME_STATE_GASHAPON (8)'s real `update` handler - see game/GameStates.c's
 * own dispatch-table entry. First forwards (state, arg) to the still-
 * unclaimed fn_80071E98 (very likely the screen's own substate machine,
 * see that extern's own comment), unconditionally. The remaining per-
 * frame DRAW only runs when g_frameUpdateSuspended is zero - same "hide/
 * suppress this frame's own draw" gate every other GAME_STATE_*'s own
 * `update` checks (see game/ShopStateUpdate.c's own comment).
 *
 * The draw itself: resets/binds text render state, paints a solid
 * fullscreen overlay quad, rebinds the active player's own render-slot
 * portrait texture (lbl_80262AD8[4], the SAME slot/idiom game/
 * DrawHolePreviewModeSelector.c's own `Thunk_800A52D8`/`BindTextTexture`
 * pair uses) and a 10-row x 6-column scrolling tiled background (60
 * quads from a single source tile, lbl_8016C688[0x12], offset by a
 * running per-tile position derived from `state`'s own +0x38 float
 * field - the same field MaybeInitGashaponState's own conditional block
 * initializes, see that file's own comment).
 *
 * Then 2 switches on `state`'s own +0x10 byte (a real, but still
 * unconfirmed beyond this usage, "purchase result" code - starts at 1
 * per MaybeInitGashaponState, later driven to other values by the still-
 * unclaimed fn_80071E98 substate machine): the first (cases 3/5, empty
 * case 4) only forwards to fn_80072690; the second draws a real "Need
 * more C's"/"inventory full" message box (`g_activeVsSetupStringTable`'s
 * own `needMoreCoinsMsg`/`inventoryFullMsg` fields - real per-field
 * names/content confirmed via include/game/LanguageStringTables.h,
 * strongly suggesting +0x10 == 3 is an insufficient-funds result and
 * ==4 is an inventory-full result) for case 3, and both that box AND a
 * fn_80072974(state) call for case 4 (case 11 only calls fn_80072974).
 * Finishes with the same shared "flush the screen-fade overlay/fade-state
 * struct, then finish the frame" tail every other GAME_STATE_*'s own `update` uses
 * verbatim (see game/ShopStateUpdate.c's own comment for the identical
 * sequence).
 *
 * NonMatching, 85% match (29/194 real instruction mismatches per
 * objdiff-cli, raw_bytes_match confirms - build/GKREB2/asm/
 * auto_01_80071B94_text.s). 2 real m2c call-site misattributions found
 * and fixed by hand, both already-documented classes project-wide:
 * `Thunk_800A52D8` guessed a bogus 2-arg call (real signature is 0-arg,
 * TRUE 100% elsewhere - see game/SetTevPresetA.c/game/
 * DrawHolePreviewModeSelector.c's own comment, the 2 registers m2c
 * grabbed only compute BindTextTexture's own real argument);
 * `DrawQuadOffsetXY` guessed 2 bogus trailing float args (real
 * signature is the established 4-arg (rect, depth, dx, dy) shape, TRUE
 * 100% elsewhere - see game/DrawOffsetQuad.c - f1/f2 at that call site
 * are dead leftover register contents, same class as the
 * Thunk_800A52D8 fix). Also fixed 2 real structural bugs found via
 * elfutil.py diff --full against ground-truth disasm: (1) the render-
 * slot texture lookup and the 4 draw calls preceding it were in the
 * WRONG order in the first hand-written pass (retail issues
 * MaybeResetTextWindows/MaybeSetTextRenderState/
 * MaybeDrawFullscreenGradientQuad/SetRenderOption BEFORE computing the
 * texture handle, not after); (2) retail duplicates the
 * `fn_80072690(state)` call into 2 SEPARATE case bodies (case 5 AND
 * case 3) rather than a shared `case 5: case 3:` fallthrough - same
 * branch-duplication class this project has already confirmed
 * elsewhere (see [[kero_branch_duplication_pattern]] memory). The
 * render-slot lookup itself needed the same real `table[idx+1].a`
 * array-indexed addressing game/fn_800C3E7C.c's own GetRenderSlotIcon
 * uses (not raw `entry+8` pointer arithmetic) to fold the constant into
 * the load's own displacement. Remaining 29-instruction gap is a
 * genuine compiler switch-lowering-shape tie-break (retail's compare
 * chain for the case{3,4,5} switch includes an extra `cmpwi r0,0` mid-
 * chain bounds check no equivalent-behavior C rewrite reproduced -
 * tried reordering cases and adding an explicit `case 0`, neither
 * closed it, the latter made the compiler switch to a worse per-case
 * `beq` chain instead of the real `bge` range-check shape - reverted)
 * plus the usual float-register-numbering/magic-double-constant-pool
 * tie-break class documented throughout this project. The `state->0x10`
 * switch's own real per-value meaning and fn_80071E98/fn_80072690/
 * fn_80072974's own bodies remain unconfirmed - reasonable next targets
 * for this cluster.
 */
void MaybeUpdateGashaponState(s32 arg) {
    void *state = lbl_8029C0E0;

    fn_80071E98(state, arg);

    if (g_frameUpdateSuspended == 0) {
        void *sub;
        f32 pitchX, pitchY;
        f32 rowStart, colOffset;
        s32 row, col;
        u8 resultCode;

        MaybeResetTextWindows();
        MaybeSetTextRenderState();
        MaybeDrawFullscreenGradientQuad(0x95EA33FF, 0x6BE927FF);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);

        {
            /* Real per-render-slot handle lookup - same shape as game/
             * fn_800C3E7C.c's own GetRenderSlotIcon (`table[slot+1].a`,
             * NOT raw `entry+8` pointer arithmetic - confirmed via
             * elfutil.py diff --full to fold the constant into the
             * load's own displacement instead of pre-adding it into the
             * index register, exactly like that file's own comment
             * documents). */
            struct { s32 a, b; } *table = *(void **) ((u8 *) g_actorManager + 0x4C);
            void *slotRec = (void *) lbl_80262AD8[4];
            u16 idx = *(u16 *) ((u8 *) slotRec + 0x14);
            sub = (void *) table[idx + 1].a;
        }

        Thunk_800A52D8();
        BindTextTexture(*(u16 *) ((u8 *) sub + 0x2E));
        MaybeSetTevPresetB(1);

        {
            TexturedRect *rect = &lbl_8016C688[0x12];

            pitchX = lbl_8029E024;
            pitchY = lbl_8029E020;
            row = 0;
            do {
                col = 0;
                do {
                    colOffset = pitchX * *(f32 *) ((u8 *) state + 0x38);
                    rowStart = (pitchX * (f32) col) + colOffset;
                    DrawQuadOffsetXY(rect, 1,
                                      (s32) (rowStart - pitchX),
                                      (s32) ((pitchY * (f32) row) - colOffset));
                    col += 1;
                } while (col < 6);
                row += 1;
            } while (row < 0xA);
        }

        /* Retail duplicates the fn_80072690(state) call into 2 separate
         * case bodies (case 5 AND case 3, NOT a shared fallthrough) -
         * confirmed via elfutil.py diff --full (2 distinct `bl
         * fn_80072690` sites in the real compare chain). Same
         * branch-duplication class this project has already confirmed
         * elsewhere (see [[kero_branch_duplication_pattern]] memory) - a
         * "cleaner" shared `case 5: case 3:` fallthrough compiles to a
         * genuinely different (single-site) dispatch chain shape. */
        resultCode = *(u8 *) ((u8 *) state + 0x10);
        switch (resultCode) {
        case 4:
            break;
        case 5:
            fn_80072690(state);
            break;
        case 3:
            fn_80072690(state);
            break;
        }

        MaybeRestoreRenderState();
        fn_800ACD78((s32) g_actorManager);
        MaybeSetTextRenderState();

        resultCode = *(u8 *) ((u8 *) state + 0x10);
        switch (resultCode) {
        case 3:
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
            MaybeSetTexturedBlendState();
            MaybeSetTevPresetA(1);
            DrawColoredQuad(&lbl_8016C8F8, 1, 0x7F);
            SetFontAtlas(0);
            MaybeForwardSimpleEvent1(0xEB, 0x13D, 0x12, 0x18, 0,
                                      (void *) g_activeVsSetupStringTable->needMoreCoinsMsg, -1);
            break;
        case 11:
            fn_80072974(state);
            break;
        case 4:
            fn_80072974(state);
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
            MaybeSetTexturedBlendState();
            MaybeSetTevPresetA(1);
            DrawColoredQuad(&lbl_8016C8F8, 1, 0x7F);
            SetFontAtlas(0);
            MaybeForwardSimpleEvent1(0x9E, 0x13D, 0x12, 0x18, 1,
                                      (void *) g_activeVsSetupStringTable->inventoryFullMsg, -1);
            break;
        }

        SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1U);
        MaybeSetTextRenderState();
        if (g_screenFadeOverlay[0] != 0) {
            MaybeDrawScreenFadeOverlay(g_screenFadeOverlay);
        }
        if (g_fadeState[0] != 0) {
            fn_8013F0F0();
        }
        MaybeRestoreRenderState();
        MaybeFinishFrameCopy();
    }
}
