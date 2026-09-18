#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/RenderPipelineState.h"
#include "game/Message.h"
#include "game/MaybeDrawVsSetupWizard.h"
#include "game/fn_8013F0F0.h"
#include "game/DrawVsSetupWizardItemTrackPanel.h"


/* Real 640-entry render-slot-handle array, see game/LevelStateUpdateAttractMode.c's
 * own comment ("the SAME 640-entry render-slot-handle array Champion's own
 * code and game/ShopMenuGrid.c already use"). Each element is itself a
 * pointer to some actor/slot record, cast to s32 like every other user of
 * this array in the project. */
extern s32 g_renderSlotHandleTable[640];

/* Shared screen-fade overlay/fade-state pair drawn at the tail of many state
 * draw functions (game/ResultsStateUpdate.c/game/ScorecardStateUpdate.c/
 * game/LevelStateUpdate.c all share this exact idiom - see those files'
 * own comments). */
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"


/* Real ground-truth-disasm-confirmed sibling of this function, living right
 * after it in the same still-unclaimed auto blob (0x8007E94C, size 0xBF8) -
 * not decompiled here, out of this function's own scope. Its own real
 * signature (a single pointer-shaped arg, same wizard record as this
 * function's own `a`) is confirmed by this function's own call site. */

/* Real opaque widget-layout blob (u8[0x5C]) immediately followed in .data by
 * lbl_8016CFEC (a real {u16 x, y}[0x59] on-screen slot-position grid) and
 * lbl_8016D150 (a real TexturedRect[0x51] atlas-rect table) - see
 * game/sweep_data/sweep_data_8016A5F8.c's own comments on all 3 objects.
 * This function reaches both of those neighboring tables through raw byte
 * offsets off `lbl_8016CF90`'s own address (0x5C and 0x1C0 respectively) -
 * confirmed via address arithmetic (0x8016CF90+0x5C == 0x8016CFEC's own
 * address, 0x8016CF90+0x1C0 == 0x8016D150's own address), so they're
 * declared here directly by their own real names/types instead of as
 * further offsets off lbl_8016CF90. */
extern u8 lbl_8016CF90[0x5C];
extern struct {
    u16 x, y;
} lbl_8016CFEC[0x59];
extern TexturedRect lbl_8016D150[0x51];

extern f32 lbl_8029E3C8;
extern f32 lbl_8029E3CC;
extern f32 lbl_8029E3D0;
extern f32 lbl_8029E3D4;
extern f32 lbl_8029E3D8;
extern f32 lbl_8029E3DC;
extern f32 lbl_8029E3E0;
extern f32 lbl_8029E3E4;
extern f32 lbl_8029E3E8;
extern f32 lbl_8029E3EC;
extern f32 lbl_8029E3F0;
extern f32 lbl_8029E3F4;
extern f32 lbl_8029E3F8;
extern f32 lbl_8029E3FC;
extern f32 lbl_8029E400;
extern f32 lbl_8029E404;
extern f32 lbl_8029E408;
extern f32 lbl_8029E40C;
extern f32 lbl_8029E410;
extern f32 lbl_8029E414;
extern f32 lbl_8029E418;
extern f32 lbl_8029E41C;
extern f32 lbl_8029E420;
extern f32 lbl_8029E424;
extern f32 lbl_8029E428;
extern f32 lbl_8029E42C;
extern f32 lbl_8029E430;
extern f32 lbl_8029E434;
extern f32 lbl_8029E438;
extern f32 lbl_8029E43C;
extern f32 lbl_8029E440;
extern f32 lbl_8029E444;
extern f32 lbl_8029E448;
extern f32 lbl_8029E44C;
extern f32 lbl_8029E450;
extern f32 lbl_8029E454;

/* 8-byte-stride table at g_actorManager->unk4c; reading `+8` off a given
 * index actually lands on the NEXT slot's own first field - same
 * struct-array-subscript trick used throughout this project (e.g.
 * game/TestPointWithinScaledRadiusOfAabb.c's own identically-named/shaped TableEntry8). */
typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/* Same "resolve a render-slot handle's own message/font texture id, then
 * BindTextTexture it" idiom as game/fn_80006AA4.c's own documented
 * `BindTextTexture(*(u16*)(sub+0x2E))` - `slotIndex` here is always a
 * literal small constant (4 or 6) into g_renderSlotHandleTable's 640-entry array,
 * real per-index meaning not confirmed. */
static void BindSlotMessageTexture(s32 slotIndex) {
    u8 *slot = (u8 *) g_renderSlotHandleTable[slotIndex];
    u16 idx = *(u16 *) (slot + 0x14);
    TableEntry8 *table = (TableEntry8 *) g_actorManager->shapeTable;
    u8 *entry = (u8 *) (void *) (s32) table[idx + 1].field0;

    BindTextTexture(*(u16 *) (entry + 0x2e));
}

/**
 * @note Address: 0x8007D718
 * @note Size: 0x1234
 * @note Match: 59.38%
 *
 * The real "drawing half" of GAME_STATE_VS_SETUP's wizard - see
 * game/VsSetupState.c's own top comment for the full trace confirming this,
 * and include/game/MaybeUpdateVsSetupWizard.h for the sibling "update half"
 * whose own struct this function shares (same `a` value, forwarded by
 * game/VsSetupState.c's UpdateVsSetupState with the PRE-update state
 * id, though this function's own body never actually reads that state id
 * argument - dead-code-only, confirmed via disasm. Kept as a parameter only
 * to match the real ABI/call site).
 *
 * Unlike a simple per-state switch, this function independently gates each
 * of its ~8 screen panels behind its own fade-in/crossfade-transition timer
 * float, all read off the same shared wizard record (`a`, still untyped
 * pending a future full decompile of MaybeUpdateVsSetupWizard itself - see
 * that function's own header comment): +0x984 (a repeating 9x6 tiled
 * background grid, phase-scrolled by a per-frame byte at +0xB18 - same
 * shape as game/DrawTiledScrollBackground.c), +0x994 (the "VS SETTINGS"
 * ruleset picker's own 4-way hole-count choice UI, switched on the 2nd
 * counter at +0x34 documented in MaybeUpdateVsSetupWizard.h), +0x9A4
 * (defers entirely to the sibling DrawVsSetupWizardItemTrackPanel, out of this function's own
 * scope), +0x9B4 (the ASSIGN PLAYERS screen's 4 per-player join icons, plus
 * a real-but-observably-dead trailing count loop over +0xB19/+0x34 - kept
 * verbatim from disasm despite having no visible effect), and +0x9C4/
 * +0x9D4/+0x9E4/+0x9F4 (4 near-identical GET READY item-shop panels, one
 * per player slot, each drawing up to 0x11 (17) owned-item icons from a
 * per-slot id array at +0x48 positioned via the shared lbl_8016CFEC grid -
 * 17 matching VsArenaSetupState's own sibling `stockedItemCounts[0x11]`).
 * Ends with the same shared ScreenFadeOverlay setup/draw tail idiom already
 * confirmed in game/ResultsStateUpdate.c and others.
 *
 * NonMatching, 59.3% fuzzy - honest partial landing given this function's
 * size (0x1234 bytes, ~1165 instructions) and the amount of still-unnamed
 * wizard-record state it touches; real control flow/call targets fully
 * confirmed via disasm (BindTextTexture's real single-arg signature and
 * DrawQuadAtCorners/fn_800A4FA8's real 6-arg signature, and DrawQuadOffsetXY's
 * real 4-arg signature, all needed fixing from m2c's own raw output, which
 * mis-rendered extra live-but-unused register args on each - same known
 * class of m2c bug already documented in game/LevelStateUpdateAttractMode.c's
 * own comment). Compiled size (0x1244) lands within 16 bytes of retail's real
 * 0x1234 once the 4 GET READY panels are written fully unrolled (confirmed
 * via disasm to be straight-line, not a compiled loop) rather than as a
 * shared loop/helper.
 *
 * REAL BUG found and fixed 2026-09-10 (the "not a logic gap" claim above
 * had never actually been rawdiff-verified): every one of this
 * function's 9 per-panel fade/crossfade gates was written as `value >
 * lbl_8029E3C8 && value < lbl_8029E3CC`. `lbl_8029E3C8` is 640.0f and
 * `lbl_8029E3CC` is -640.0f (confirmed via a raw `.sdata2` byte read off
 * `orig/GKREB2/sys/main.dol`) - meaning that condition as written can
 * NEVER be true (nothing is both `> 640` and `< -640`), while retail's
 * own disasm shows the opposite comparison directions at all 9 sites
 * (`bge`/`ble` pattern, not `ble`/`bge`) - the real, sane condition is
 * `value < lbl_8029E3C8 && value > lbl_8029E3CC`, i.e. "inside
 * [-640, 640]", a normal screen-space bounds check. Fixed all 9
 * occurrences (swap `>`/`<`, same operand order). Confirmed via fresh
 * rawdiff: every one of the 9 gate branches' own `bge`/`ble` pair now
 * matches retail byte-for-byte. Barely moved fuzzy_match_percent
 * (59.30% -> 59.38%) because a large, separate, genuine register-
 * allocation/stack-frame-size gap dominates the diff count (retail
 * keeps far more registers - f23-f31/r19-r31 - resident across panels
 * than this compile does, the same accepted residual class documented
 * throughout this project's register-tiebreak playbook) - but this was
 * a real, confirmed dead-code/inverted-logic bug independent of that
 * gap, not just a tie-break, and is now fixed regardless of its small
 * effect on the byte-diff count.
 */
void MaybeDrawVsSetupWizard(s32 a) {
    u8 *w = (u8 *) a;
    s32 col, row;

    MaybeResetTextWindows();
    SetTextRenderState();
    BindSlotMessageTexture(4);

    /* Repeating 9x6 tiled background grid, phase-scrolled by +0xB18. */
    for (col = 0; col < 9; col++) {
        s32 scrollByte = *(u8 *) (w + 0xb18);
        s32 lo6 = scrollByte & 0x3f;
        s32 lo7 = scrollByte & 0x7f;

        for (row = 0; row < 6; row++) {
            DrawQuadAtCorners(&lbl_8016D150[0], 1,
                               lo7 + ((row - 1) << 7), (col << 6) - lo6,
                               lo7 + (row << 7), ((col + 1) << 6) - lo6);
        }
    }

    /* "VS SETTINGS" ruleset picker: hole-count choice (4-way). */
    if (*(f32 *) (w + 0x984) < lbl_8029E3C8 && *(f32 *) (w + 0x984) > lbl_8029E3CC) {
        f32 base = *(f32 *) (w + 0x984);

        DrawQuadOffsetXY(&lbl_8016D150[1], 1, (s32) (lbl_8029E3D0 + base), 0x45);
        {
            f32 dy = lbl_8029E3D8 + base;
            s32 dx = (s32) (lbl_8029E3D4 * *(f32 *) (w + 0xa04));

            DrawQuadAtCorners(&lbl_8016D150[2], 1, (s32) dy, 0xb9 - dx,
                               (s32) (dy + (f32) (s32) (lbl_8029E3DC * *(f32 *) (w + 0xa04))), dx + 0xb9);
        }
        {
            f32 dy = lbl_8029E3E0 + base;
            s32 dx = (s32) (lbl_8029E3D4 * *(f32 *) (w + 0xa24));

            DrawQuadAtCorners(&lbl_8016D150[3], 1, (s32) dy, 0xfc - dx,
                               (s32) (dy + (f32) (s32) (lbl_8029E3E4 * *(f32 *) (w + 0xa24))), dx + 0xfc);
        }
        {
            f32 dy = lbl_8029E3E8 + base;
            s32 dxA = (s32) (lbl_8029E3D4 * *(f32 *) (w + 0xa04));
            s32 dxB = (s32) (lbl_8029E3D4 * *(f32 *) (w + 0xa24));
            s32 x = (s32) dy;

            DrawQuadAtCorners(&lbl_8016D150[4], 1, x, 0xb5 - dxA,
                               (s32) (dy + (f32) (s32) (lbl_8029E3EC * *(f32 *) (w + 0xa04))), dxA + 0xb5);
            DrawQuadAtCorners(&lbl_8016D150[5], 1, x, 0xf7 - dxB,
                               (s32) (dy + (f32) (s32) (lbl_8029E3F0 * *(f32 *) (w + 0xa24))), dxB + 0xf7);
        }
        {
            s32 left = (s32) (lbl_8029E3F4 + base);
            s32 right = (s32) (lbl_8029E3F8 + base);
            s32 mid = (s32) (lbl_8029E3FC + base);
            s32 mid2 = (s32) (lbl_8029E400 + base);

            DrawQuadAtCorners(&lbl_8016D150[6], 1, left, 0x150, right, 0x190);
            DrawQuadAtCorners(&lbl_8016D150[7], 1, left, 0x130, right, 0x150);
            DrawQuadAtCorners(&lbl_8016D150[8], 1, right, 0x130, mid, 0x150);
            DrawQuadAtCorners(&lbl_8016D150[9], 1, right, 0x150, mid, 0x190);
            DrawQuadAtCorners(&lbl_8016D150[10], 1, right, 0x190, mid, 0x1b0);
            DrawQuadAtCorners(&lbl_8016D150[11], 1, left, 0x190, right, 0x1b0);
            DrawQuadAtCorners(&lbl_8016D150[12], 1, mid2, 0x190, left, 0x1b0);
            DrawQuadAtCorners(&lbl_8016D150[13], 1, mid2, 0x150, left, 0x190);
            DrawQuadAtCorners(&lbl_8016D150[14], 1, mid2, 0x130, left, 0x150);
        }
    }

    /* "VS SETTINGS" ruleset picker page 2. */
    if (*(f32 *) (w + 0x994) < lbl_8029E3C8 && *(f32 *) (w + 0x994) > lbl_8029E3CC) {
        f32 base = *(f32 *) (w + 0x994);
        f32 titleY = lbl_8029E408 + base;
        s32 titleX = (s32) titleY;
        s32 col2X = (s32) (lbl_8029E414 + base);
        s32 i;
        f32 iconBaseY = lbl_8029E418 + base;
        u8 counter; /* real but observably-dead loop counter, see below */

        DrawQuadOffsetXY(&lbl_8016D150[0x11], 1, (s32) (lbl_8029E404 + base), 0x1d);
        DrawQuadAtCorners(&lbl_8016D150[2], 1, titleX, 0x11, (s32) (lbl_8029E40C + titleY), 0x39);
        DrawQuadAtCorners(&lbl_8016D150[4], 1, titleX, 0x11, (s32) (lbl_8029E410 + titleY), 0x39);
        DrawQuadOffsetXY(&lbl_8016D150[0x12], 1, col2X, 0x86);
        DrawQuadOffsetXY(&lbl_8016D150[0x13], 1, col2X, 0xd6);
        DrawQuadOffsetXY(&lbl_8016D150[0x14], 1, col2X, 0x126);
        DrawQuadOffsetXY(&lbl_8016D150[0x15], 1, col2X, 0x176);

        for (i = 0; i < 4; i++) {
            f32 scale = *(f32 *) (w + 0xa44 + i * 0x10);
            s32 dx = (s32) (lbl_8029E41C * scale);
            s32 dy = (s32) (lbl_8029E3D4 * scale);
            s32 y = 0x94 + i * 0x50;

            DrawQuadAtCorners(&lbl_8016D150[0x16 + i], 1, (s32) (iconBaseY - (f32) dx), y - dy,
                               (s32) (iconBaseY + (f32) dx), dy + y);
        }

        /* Real but observably-dead: recomputes a caller-garbage local
         * (`counter`, an uninitialized callee-saved register in retail's
         * own compiled code - confirmed via disasm, r29 is never written
         * anywhere earlier in this function) through 4 self-referencing
         * loops. No store ever escapes this block. Reproduced verbatim
         * from ground-truth disasm rather than omitted, since it's real
         * compiled retail behavior (just not an observable one). */
        {
            s32 step;
            s32 i2;

            for (step = 2; ; step += 2) {
                for (i2 = 0; i2 < (counter >> 1); i2++) {
                    counter = (u8) step;
                }
                if (step >= 8) {
                    break;
                }
            }
        }
    }

    /* Deferred entirely to the sibling draw function. */
    if (*(f32 *) (w + 0x9a4) < lbl_8029E3C8 && *(f32 *) (w + 0x9a4) > lbl_8029E3CC) {
        DrawVsSetupWizardItemTrackPanel(a);
    }

    /* ASSIGN PLAYERS: 4 per-player join icons. */
    if (*(f32 *) (w + 0x9b4) < lbl_8029E3C8 && *(f32 *) (w + 0x9b4) > lbl_8029E3CC) {
        f32 base = *(f32 *) (w + 0x9b4);
        s32 i;

        DrawQuadOffsetXY(&lbl_8016D150[0x28], 1, (s32) (lbl_8029E420 + base), 0x29);
        for (i = 0; i < *(u8 *) (w + 0x34) + 1; i++) {
            u8 pageChoice = *(u8 *) (w + 0x3c + i);
            f32 panelY;

            switch (i) {
            case 0:
                panelY = lbl_8029E424 + base;
                DrawQuadOffsetXY(&lbl_8016D150[0x21], 1,
                                  (s32) (panelY + (f32) *(u16 *) (lbl_8016CF90 + 0x3c + ((pageChoice * 8) & 0x7f8))), 0x67);
                break;
            case 1:
                panelY = lbl_8029E428 + base;
                DrawQuadOffsetXY(&lbl_8016D150[0x22], 1,
                                  (s32) (panelY + (f32) *(u16 *) (lbl_8016CF90 + 0x3c + ((pageChoice * 8) & 0x7f8))), 0x67);
                break;
            case 2:
                panelY = lbl_8029E42C + base;
                DrawQuadOffsetXY(&lbl_8016D150[0x23], 1,
                                  (s32) (panelY + (f32) *(u16 *) (lbl_8016CF90 + 0x3c + ((pageChoice * 8) & 0x7f8))), 0x67);
                break;
            default:
                panelY = lbl_8029E430 + base;
                DrawQuadOffsetXY(&lbl_8016D150[0x24], 1,
                                  (s32) (panelY + (f32) *(u16 *) (lbl_8016CF90 + 0x3c + ((pageChoice * 8) & 0x7f8))), 0x67);
                break;
            }

            {
                f32 rowY = (lbl_8029E434 + base) + (f32) (i * 0x98);
                u16 slotOff = *(u16 *) (lbl_8016CF90 + 0x3c + (*(u8 *) (w + 0x34) * 8) + i * 2);

                DrawQuadOffsetXY(&lbl_8016D150[0x29], 1, (s32) (rowY + (f32) slotOff), 0x9d);
                rowY = (lbl_8029E438 + base) + (f32) (i * 0x98);
                DrawQuadOffsetXY(&lbl_8016D150[0x2a], 1, (s32) (rowY + (f32) slotOff), 0x98);
            }

            {
                s32 fixedWidth = ((s32) *(u8 *) (w + 0x3c + i) > 3) ? 0x50 : 0x40;
                f32 panelX = (lbl_8029E43C + base) + (f32) (i * 0x98) +
                             (f32) *(u16 *) (lbl_8016CF90 + 0x3c + (*(u8 *) (w + 0x34) * 8) + i * 2);

                DrawQuadAtCorners(&lbl_8016D150[0x2b + *(u8 *) (w + 0x3c + i)], 1, (s32) panelX, 0x5a,
                                   (s32) ((f32) (s32) (lbl_8029E440 * (f32) fixedWidth) + panelX), 0x8d);
            }
        }
    }

    /* GET READY item shop: 4 fully unrolled near-identical panels, one per
     * player slot (confirmed via disasm - NOT a compiled loop, each panel
     * is its own straight-line block, unlike the shared 17-item inner loop
     * each one contains). */
    if (*(f32 *) (w + 0x9c4) < lbl_8029E3C8 && *(f32 *) (w + 0x9c4) > lbl_8029E3CC) {
        f32 base = *(f32 *) (w + 0x9c4);
        s32 i;

        DrawQuadOffsetXY(&lbl_8016D150[0x30], 1, (s32) (lbl_8029E444 + base), 0x31);
        DrawQuadOffsetXY(&lbl_8016D150[0x31], 1, (s32) (lbl_8029E404 + base), 0x54);
        {
            s32 x = (s32) (lbl_8029E448 + base);

            DrawQuadOffsetXY(&lbl_8016D150[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&lbl_8016D150[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&lbl_8016D150[0x21], 1, (s32) (lbl_8029E44C + base), 0x30);
        DrawQuadOffsetXY(&lbl_8016D150[0x34], 1, (s32) (lbl_8029E450 + base), 0x1a4);

        for (i = 0; i < 0x11; i++) {
            u8 itemId = *(u8 *) (w + 0x48 + i);

            if (itemId != 0) {
                u16 gx = lbl_8016CFEC[i].x;
                u16 gy = lbl_8016CFEC[i].y;

                DrawQuadOffsetXY(&lbl_8016D150[0x35 + itemId], 1,
                                  (s32) (lbl_8029E454 + (base + (f32) (gx + 0x20))), gy - 4);
            }
        }
    }
    if (*(f32 *) (w + 0x9d4) < lbl_8029E3C8 && *(f32 *) (w + 0x9d4) > lbl_8029E3CC) {
        f32 base = *(f32 *) (w + 0x9d4);
        s32 i;

        DrawQuadOffsetXY(&lbl_8016D150[0x30], 1, (s32) (lbl_8029E444 + base), 0x31);
        DrawQuadOffsetXY(&lbl_8016D150[0x31], 1, (s32) (lbl_8029E404 + base), 0x54);
        {
            s32 x = (s32) (lbl_8029E448 + base);

            DrawQuadOffsetXY(&lbl_8016D150[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&lbl_8016D150[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&lbl_8016D150[0x22], 1, (s32) (lbl_8029E44C + base), 0x30);
        DrawQuadOffsetXY(&lbl_8016D150[0x34], 1, (s32) (lbl_8029E450 + base), 0x1a4);

        for (i = 0; i < 0x11; i++) {
            u8 itemId = *(u8 *) (w + 0x48 + i);

            if (itemId != 0) {
                u16 gx = lbl_8016CFEC[i].x;
                u16 gy = lbl_8016CFEC[i].y;

                DrawQuadOffsetXY(&lbl_8016D150[0x35 + itemId], 1,
                                  (s32) (lbl_8029E454 + (base + (f32) (gx + 0x20))), gy - 4);
            }
        }
    }
    if (*(f32 *) (w + 0x9e4) < lbl_8029E3C8 && *(f32 *) (w + 0x9e4) > lbl_8029E3CC) {
        f32 base = *(f32 *) (w + 0x9e4);
        s32 i;

        DrawQuadOffsetXY(&lbl_8016D150[0x30], 1, (s32) (lbl_8029E444 + base), 0x31);
        DrawQuadOffsetXY(&lbl_8016D150[0x31], 1, (s32) (lbl_8029E404 + base), 0x54);
        {
            s32 x = (s32) (lbl_8029E448 + base);

            DrawQuadOffsetXY(&lbl_8016D150[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&lbl_8016D150[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&lbl_8016D150[0x23], 1, (s32) (lbl_8029E44C + base), 0x30);
        DrawQuadOffsetXY(&lbl_8016D150[0x34], 1, (s32) (lbl_8029E450 + base), 0x1a4);

        for (i = 0; i < 0x11; i++) {
            u8 itemId = *(u8 *) (w + 0x48 + i);

            if (itemId != 0) {
                u16 gx = lbl_8016CFEC[i].x;
                u16 gy = lbl_8016CFEC[i].y;

                DrawQuadOffsetXY(&lbl_8016D150[0x35 + itemId], 1,
                                  (s32) (lbl_8029E454 + (base + (f32) (gx + 0x20))), gy - 4);
            }
        }
    }
    if (*(f32 *) (w + 0x9f4) < lbl_8029E3C8 && *(f32 *) (w + 0x9f4) > lbl_8029E3CC) {
        f32 base = *(f32 *) (w + 0x9f4);
        s32 i;

        DrawQuadOffsetXY(&lbl_8016D150[0x30], 1, (s32) (lbl_8029E444 + base), 0x31);
        DrawQuadOffsetXY(&lbl_8016D150[0x31], 1, (s32) (lbl_8029E404 + base), 0x54);
        {
            s32 x = (s32) (lbl_8029E448 + base);

            DrawQuadOffsetXY(&lbl_8016D150[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&lbl_8016D150[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&lbl_8016D150[0x24], 1, (s32) (lbl_8029E44C + base), 0x30);
        DrawQuadOffsetXY(&lbl_8016D150[0x34], 1, (s32) (lbl_8029E450 + base), 0x1a4);

        for (i = 0; i < 0x11; i++) {
            u8 itemId = *(u8 *) (w + 0x48 + i);

            if (itemId != 0) {
                u16 gx = lbl_8016CFEC[i].x;
                u16 gy = lbl_8016CFEC[i].y;

                DrawQuadOffsetXY(&lbl_8016D150[0x35 + itemId], 1,
                                  (s32) (lbl_8029E454 + (base + (f32) (gx + 0x20))), gy - 4);
            }
        }
    }

    BindSlotMessageTexture(6);

    /* Real but observably-dead: same "count while <= +0x34" pattern as the
     * +0x994 block's own dead loop above - re-checks +0x9b4 fresh (same
     * field the ASSIGN PLAYERS block above already gated on) and, if still
     * in range, counts using +0xb19 with no store ever escaping the block.
     * Reproduced verbatim from ground-truth disasm. */
    if (*(f32 *) (w + 0x9b4) < lbl_8029E3C8 && *(f32 *) (w + 0x9b4) > lbl_8029E3CC) {
        u8 counter2 = *(u8 *) (w + 0xb19);
        s32 ctr = counter2 + 1;
        s32 i2 = 0;

        if ((s32) counter2 >= 0) {
            while (i2 <= (s32) *(u8 *) (w + 0x34)) {
                i2++;
                ctr--;
                if (ctr == 0) {
                    break;
                }
            }
        }
    }

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }
    if (g_fadeState.phase != 0) {
        fn_8013F0F0(&g_fadeState);
    }

    RestoreRenderState();
    FinishFrameCopy();
}
