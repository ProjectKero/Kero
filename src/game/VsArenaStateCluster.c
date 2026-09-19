#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/MaybeUpdateVsArenaState.h"
#include "game/UpdateVsArenaSetupState.h"
#include "game/RenderPipelineState.h"
#include "game/DrawGradientQuad.h"
#include "game/SetTevPresetA.h"
#include "game/Message.h"
#include "game/DrawOffsetQuad.h"
#include "game/ScreenFadeOverlay.h"
#include "game/fn_8013F0F0.h"
#include <string.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/PlayUISound.h"
#include "game/MTRandom.h"
#include "game/TickChampionActorManagerFrame.h"
#include "game/FadeUpPicwickOverlay.h"
#include "game/fn_80141044.h"
#include "m2c_macros.h"
#include "game/TickApproachIntegratorWidget.h"
#include "game/GetNextPadSlot.h"
#include "game/GetPrevPadSlot.h"
#include "game/GetConnectedPadSlot.h"


extern VsArenaSetupState *lbl_8029C198; /* see game/MaybeInitVsArenaState.c's own extern comment */
extern s32 g_frameUpdateSuspended; /* real, project-wide "suppress this frame's own draw" gate - see game/MaybeUpdateGashaponState.c's own comment */
extern s32 g_renderSlotHandleTable[]; /* real .bss render-slot-handle array (640 s32 entries), see game/DrawHolePreviewModeSelector.c's own extern comment */
#include "game/FadeState.h"
#include "game/DrawVsArenaItemShop.h"
extern TexturedRect lbl_802509C8[0x3B]; /* real backing storage: game/sweep_data/sweep_data_8024B138.c's own `u8 lbl_802509C8[0x3B0]` (0x3B0/sizeof(TexturedRect)==0x3B) - this function only ever reads index 0, the scrolling background's single source tile (same idiom as game/MaybeUpdateGashaponState.c's own lbl_8016C688[0x12]) */

/* All 4 still-unclaimed - real bodies not independently decompiled yet.
 * Gated on VsArenaSetupState.tabGlow[0..3].active respectively (see that
 * field's own comment, include/game/UpdateVsArenaSetupState.h) - i.e.
 * each is "tab N's own per-frame update", for tabs 0/1/2/{3,4,5} (ENTRY /
 * ASSIGN PLAYERS / SELECT A CHARACTER AND FROG's combined 3-state tab). */
extern void fn_800C2FC0(VsArenaSetupState *state);
extern void fn_800C3314(VsArenaSetupState *state);
extern void fn_800C3668(VsArenaSetupState *state);
extern void fn_800C3A08(VsArenaSetupState *state);

extern PadSlot *g_padStatus;

/* Real lookup tables for VS Mode's player-setup wizard: lbl_802502B0 (0x50
 * bytes) holds several small byte tables - a character->default-frog
 * lookup (offset 0, 20 bytes, used when a player confirms a character to
 * seed their frog cursor), a previous-character->next-default-character
 * lookup (offset 0x14, 20 bytes, used to seed the next player's character
 * cursor), and the GET READY screen's per-item-type STOCKED pickable
 * counts (offset 0x28, 0x11 bytes, see stockedItemCounts). The adjacent
 * object dtk names lbl_80250300 (a s16 {x,y} grid of on-screen icon
 * positions for the STOCKED grid and the 5-slot loadout row) is reached by
 * every real call site here as a byte offset FROM lbl_802502B0 (+0x50)
 * rather than by its own symbol - kept that way (via M2C_FIELD) to stay
 * faithful to the real relocation. */
extern u8 lbl_802502B0[0x50];

/* confirmed real .sdata2 float constants, see build/GKREB2/asm/
 * auto_09_8029C8A0_sdata2.s */
extern f32 lbl_8029EEB0; /* 1.0 */
extern f32 lbl_8029EEB4; /* 0.2 */
extern f32 lbl_8029EEB8; /* 1.2 */
extern f32 lbl_8029EEBC; /* 0.3 */
extern f32 lbl_8029EEC0; /* 1.1 */
extern f32 lbl_8029EEC4; /* 0.016666668, ~1/60: fixed per-catch-up-frame delta */
extern f32 lbl_8029EEC8; /* 0.0 */
extern f32 lbl_8029EECC; /* 12.0 */
extern f32 lbl_8029EED0; /* 20.0 */
extern f32 lbl_8029EED4; /* 4.0 */
extern f32 lbl_8029EED8; /* 3.0 */
extern f32 lbl_8029EEDC; /* -1.0 */
extern f32 lbl_8029EEE0; /* 0.5 */
extern f32 lbl_8029EEE4; /* 2.0 */
extern f32 lbl_8029EEE8; /* 30.0 */
extern f32 lbl_8029EEEC; /* 0.01 */
extern f32 lbl_8029EEF0; /* 210.0 */
extern f32 lbl_8029EEF4; /* 0.4 */
extern f32 lbl_8029EEF8; /* 150.0 */
extern f32 lbl_8029EEFC; /* 0.06666667, ~1/15 */
extern f32 lbl_8029EF00; /* 50.0 */
extern f32 lbl_8029EF04; /* 0.116666675, ~7/60 */

/**
 * @note Address: 0x800C07FC
 * @note Size: 0x1D0
 * @note Match: 94.96% (fuzzy)
 *
 * GAME_STATE_VS_ARENA (20)'s real `update` handler - see game/
 * GameStates.c's own dispatch-table entry. Forwards (state,
 * catchUpFrames) unchanged to UpdateVsArenaSetupState (the player-setup
 * wizard's own state-machine tick, see that function's own doc comment)
 * every call, unconditionally.
 *
 * The remaining per-frame DRAW only runs when g_frameUpdateSuspended is
 * zero - same "hide/suppress this frame's own draw" gate every other
 * GAME_STATE_*'s own `update` checks (see game/ShopStateUpdate.c's own
 * comment). Draws a solid fullscreen gradient overlay quad, rebinds the
 * active player's own render-slot portrait texture (g_renderSlotHandleTable[5], the
 * same table[idx+1].a addressing idiom as game/DrawVsArenaItemShop.c's own
 * GetRenderSlotIcon/game/MaybeUpdateGashaponState.c - here using slot
 * index 5, not Gashapon's 4), then a 9-row x 6-column scrolling tiled
 * background (54 quads from a single source tile, lbl_802509C8[0],
 * offset by a running per-tile position derived from `state`'s own
 * bgScrollCounter byte - real semantics confirmed via include/game/
 * UpdateVsArenaSetupState.h: "incremented once per catch-up-frame
 * iteration").
 *
 * Then, per the real per-tab `active` gate byte UpdateVsArenaSetupState.h's
 * own tabGlow[8] field documents (see that field's own comment - found
 * and named via THIS function's own disasm), conditionally calls each of
 * the 8 tabs' own per-frame update: tabs 0-3 forward to 4 still-unclaimed
 * 1-arg siblings (fn_800C2FC0/fn_800C3314/fn_800C3668/fn_800C3A08), tabs
 * 4-7 forward to DrawVsArenaItemShop(state, 0..3) - the real per-player GET READY
 * tab updater (DrawVsArenaItemShop's own signature already confirmed via game/
 * DrawVsArenaItemShop.c).
 *
 * Finishes with the same shared "flush the screen-fade overlay/fade-state
 * struct" tail game/MaybeUpdateGashaponState.c's own tail uses (g_screenFadeOverlay/
 * g_fadeState's own dirty-byte-gated DrawScreenFadeOverlay/fn_8013F0F0 calls),
 * though notably WITHOUT that function's own leading SetRenderOption(
 * Z_COMPARE_ENABLE)/SetTextRenderState() pair first - confirmed via
 * disasm, not an oversight (this function's own tab-update calls above
 * end directly into the fade checks with no such calls between them).
 *
 * NonMatching, 15/118 real word diffs (elfutil.py raw_bytes_match),
 * same compiled size as retail (464 bytes, 0x1D0). All 15 are a single
 * register-tiebreak class: retail assigns r30/r27/r28/r29 to
 * sub/dyAccum/col/row respectively, this compile assigns r29/r29/r27/r28
 * to the same 4 roles (with `sub` and the loop's dy-accumulator both
 * landing on r29, a real 2-way register reuse retail doesn't do) -
 * scoping the render-slot lookup into its own nested block (matching
 * game/MaybeUpdateGashaponState.c's own precedent) had zero effect.
 * Same documented "not reliably hand-fixable, permuter target" class as
 * this project's other small state-handler register residuals - not
 * chased further here.
 */
void MaybeUpdateVsArenaState(s32 catchUpFrames) {
    VsArenaSetupState *state = lbl_8029C198;

    UpdateVsArenaSetupState(state, catchUpFrames);

    if (g_frameUpdateSuspended == 0) {
        void *sub;
        s32 row, col;
        u8 b;
        s32 dx, dy;

        MaybeResetTextWindows();
        SetTextRenderState();
        MaybeDrawFullscreenGradientQuad(0xA1D8E1FF, 0x33A5CBFF);

        {
            struct { s32 a, b; } *table = g_actorManager->shapeTable;
            void *slotRec = (void *) g_renderSlotHandleTable[5];
            u16 idx = *(u16 *) ((u8 *) slotRec + 0x14);
            sub = (void *) table[idx + 1].a;
        }

        MaybeEnableBlendingB();
        BindTextTexture(*(u16 *) ((u8 *) sub + 0x2E));
        MaybeSetTevPresetB(1);

        row = 0;
        do {
            col = 0;
            do {
                b = state->bgScrollCounter;
                dx = (b & 0x7F) + (col - 1) * 128;
                dy = row * 0x40 - (b & 0x3F);
                DrawQuadOffsetXY(&lbl_802509C8[0], 1, dx, dy);
                col += 1;
            } while (col < 6);
            row += 1;
        } while (row < 9);

        if (state->tabGlow[0].active != 0) {
            fn_800C2FC0(state);
        }
        if (state->tabGlow[1].active != 0) {
            fn_800C3314(state);
        }
        if (state->tabGlow[2].active != 0) {
            fn_800C3668(state);
        }
        if (state->tabGlow[3].active != 0) {
            fn_800C3A08(state);
        }
        if (state->tabGlow[4].active != 0) {
            DrawVsArenaItemShop(state, 0);
        }
        if (state->tabGlow[5].active != 0) {
            DrawVsArenaItemShop(state, 1);
        }
        if (state->tabGlow[6].active != 0) {
            DrawVsArenaItemShop(state, 2);
        }
        if (state->tabGlow[7].active != 0) {
            DrawVsArenaItemShop(state, 3);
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
}

/* still-unclaimed neighbor functions living in the same auto blob as this
 * one - real confirmed call-site signatures only, not decompiled here per
 * this project's "don't rabbit-hole into the whole dependency tree" scope. */
/* cycles a player's assigned controller/COM port one way (ASSIGN PLAYERS) */
/* cycles a player's assigned controller/COM port the other way (ASSIGN PLAYERS) */
/* state's own cached PadSlot for playerIndex (NULL if playerIndex > 3) */
/* decrement-and-floor-clamp a fade counter, mirrors game/FadeUpPicwickOverlay.c */
/* confirmed real signature, see game/TickChannelApproachValues.c: nudges approach[0] toward approach[1] by approach[2] each tick until within approach[3] */

/**
 * @note Address: 0x800C09CC
 * @note Size: 0x24B4
 * @note Match: 76.64% (fuzzy)
 *
 * Real body behind GAME_STATE_VS_ARENA's MaybeUpdateVsArenaState (game/
 * GameStates.c, still undecompiled - presumably just forwards here with a
 * computed catch-up frame count). Runs VS Mode's player-setup wizard:
 * ENTRY -> ASSIGN PLAYERS -> SELECT A CHARACTER AND FROG -> GET READY (per
 * player) -> gameplay. See game/UpdateVsArenaSetupState.h for the full
 * description and the VsArenaSetupState/VsArenaWidget layout.
 *
 * RELATIONSHIP TO GAME_STATE_VS_SETUP (13) RESOLVED 2026-09-05 - see
 * include/game/MaybeUpdateVsSetupWizard.h's own comment for the full
 * evidence chain. Short version: these are sequential stages of one VS Mode
 * session, not duplicates. State 13's wizard (MaybeUpdateVsSetupWizard) is
 * the ONE-TIME initial ruleset+setup run from the main menu's SELECT MODE
 * screen; this function is the RECURRING per-hole re-setup, reached only via
 * GAME_STATE_HOLE_PREVIEW's own real update (fn_800C6080, called from
 * MaybeUpdateHolePreviewState at 0x800C5ABC - the ONLY place in the whole
 * retail binary that stores literal 20/GAME_STATE_VS_ARENA into
 * g_nextGameStateIndex). This function's own ENTRY case (below,
 * `g_nextGameStateIndex = GAME_STATE_HOLE_PREVIEW` on B-press) is the
 * confirmed reverse edge of that same 19<->20 link.
 *
 * MATCH-QUALITY NOTES (2026-09-05 pass): this function is still a large
 * genuine gap (~76% fuzzy, raw bytes still mostly diverging), but 2 real
 * confirmed structural bugs were found and fixed this pass, both instances
 * of this project's established "don't cache a field/value across
 * statements the way a human naturally would - retail's real -O4 output
 * either re-reads a pointer field fresh at each use, or reuses a
 * just-computed register directly instead of reloading from memory"
 * pattern (see memory kero_register_tiebreak_playbook):
 *   1. The per-player stick-tilt block used to cache `pad->prevStickX`/
 *      `prevStickY` into local `prevX`/`prevY` scalars and reuse them for
 *      both the deadzone comparison and the accumulator add. Retail
 *      re-reads `pad->prevStickX`/`prevStickY` fresh (a second `lbz`+
 *      `extsb`) at the accumulator-add site instead of reusing the
 *      comparison's already-sign-extended register - removing the locals
 *      and referencing `pad->prevStickX`/`prevStickY` directly at both
 *      sites matches this.
 *   2. Every `playerInput[playerIndex] |= BIT; anyInput |=
 *      playerInput[playerIndex];` pair (8 sites, stick-tilt synth + the
 *      +-500 wraparound clamp) used to redundantly reload the just-stored
 *      value back from the stack array before OR-ing it into anyInput;
 *      retail keeps the just-computed value live in its register and OR's
 *      it directly. Fixed by computing the new value into an explicit
 *      local once and reusing it for both the store-back and the
 *      `anyInput |=`.
 * Real remaining gap, NOT yet root-caused: near the very top of the
 * function, retail hoists a bare `lbl_802502B0` base pointer into a single
 * saved register (reused via small immediate displacements at every
 * M2C_FIELD access throughout the whole function), while this compile
 * instead hoists `lbl_802502B0 + 0x28` (folding in the STOCKED-counts
 * memcpy's own offset) into that same register slot - a real MWCC
 * loop-invariant-code-motion tie-break between 2 candidate invariants
 * inside the whole-function catch-up loop, not something fixed by
 * rewording the 2 `memcpy(..., lbl_802502B0 + 0x28, 0x11)` call sites
 * (tried `&lbl_802502B0[0x28]` at one site - MWCC's CSE operates on the
 * resulting address VALUE, not surface syntax, so it made no difference).
 * This one 4-byte hoisted-constant choice cascades into a large fraction
 * of the file's remaining raw-byte diff (every M2C_FIELD displacement
 * downstream differs by a constant 0x28) and is the highest-value next
 * lead - likely needs either a real permuter run scoped to just the
 * function's opening block, or finding what retail's source did
 * differently to keep the 2 memcpy sites from being seen as loop-invariant
 * alongside the bare base.
 *
 * TRIED 2026-09-10, REGRESSED (reverted, byte-identical to before): retail's
 * outer catch-up-frame loop also front-jumps to a bottom-of-loop condition
 * check (`b`-to-end, then `cmpw`/`blt` back to the top) instead of checking
 * at the top before the first iteration, the classic -O4 "loop rotation"
 * shape - unlike this file's own hand-written `catchUpIndex = 0; loop_316:
 * if (catchUpIndex < catchUpFrames) { ...; goto loop_316; }` guard-then-loop
 * form. Rewriting it as a real `for (catchUpIndex = 0; catchUpIndex <
 * catchUpFrames; catchUpIndex++) { ... }` DID make MWCC emit the same
 * rotated front-jump shape, but the `lbl_802502B0` vs `lbl_802502B0 + 0x28`
 * hoist choice was unaffected (still folds in +0x28), and overall raw word
 * diffs got WORSE (2145 -> 2298 real differences, `elfutil.py diff --full`,
 * raw_bytes_match-confirmed) from knock-on register-allocation changes
 * elsewhere - reverted. The loop-rotation shape and the base-pointer hoist
 * choice are confirmed INDEPENDENT MWCC decisions, not the same root cause. */
void UpdateVsArenaSetupState(VsArenaSetupState *state, s32 catchUpFrames) {
    u8 *base = (u8 *) state;
    s32 catchUpIndex;
    s32 playerIndex;
    s32 slotIndex;
    s32 readyCount;
    s32 remaining;
    u32 playerInput[5];
    u32 playerHeld[5];
    u32 anyHeld;
    u32 anyInput;
    PadSlot *pad;
    u32 randBit;
    u32 realPlayer;
    u32 curInput;
    s32 widgetIdx;
    f32 x0;
    f32 y0;

    state->unk40 = 0;
    catchUpIndex = 0;
loop_316:
    if (catchUpIndex < catchUpFrames) {
        if (catchUpIndex > 0) {
            state->pads[0] = UpdatePadSystem(0);
        } else {
            state->pads[0] = g_padStatus;
        }
        state->pads[1] = UpdatePadSystem(1);
        state->pads[2] = UpdatePadSystem(2);
        state->pads[3] = UpdatePadSystem(3);
        state->unk10 = 0;
        anyInput = 0;
        anyHeld = 0;
        for (playerIndex = 0; playerIndex < 5; playerIndex++) {
            playerInput[playerIndex] = 0;
            playerHeld[playerIndex] = 0;
            pad = GetConnectedPadSlot(state, (s8) playerIndex);
            if (pad != NULL) {
                playerHeld[playerIndex] = pad->held;
                playerInput[playerIndex] = pad->trg;
                anyHeld |= pad->held;
                anyInput |= pad->trg;
                if (pad->prevStickX < -0x1E) {
                    if (state->stickXAccum[playerIndex] == 0) {
                        u32 newInput = playerInput[playerIndex] | 1;
                        playerInput[playerIndex] = newInput;
                        anyInput |= newInput;
                    }
                    state->stickXAccum[playerIndex] = pad->prevStickX + state->stickXAccum[playerIndex] + 0x1E;
                } else if (pad->prevStickX > 0x1E) {
                    if (state->stickXAccum[playerIndex] == 0) {
                        u32 newInput = playerInput[playerIndex] | 2;
                        playerInput[playerIndex] = newInput;
                        anyInput |= newInput;
                    }
                    state->stickXAccum[playerIndex] = (pad->prevStickX + state->stickXAccum[playerIndex]) - 0x1E;
                } else {
                    state->stickXAccum[playerIndex] = 0;
                }
                if (pad->prevStickY < -0x1E) {
                    if (state->stickYAccum[playerIndex] == 0) {
                        u32 newInput = playerInput[playerIndex] | 4;
                        playerInput[playerIndex] = newInput;
                        anyInput |= newInput;
                    }
                    state->stickYAccum[playerIndex] = pad->prevStickY + state->stickYAccum[playerIndex] + 0x1E;
                } else if (pad->prevStickY > 0x1E) {
                    if (state->stickYAccum[playerIndex] == 0) {
                        u32 newInput = playerInput[playerIndex] | 8;
                        playerInput[playerIndex] = newInput;
                        anyInput |= newInput;
                    }
                    state->stickYAccum[playerIndex] = (pad->prevStickY + state->stickYAccum[playerIndex]) - 0x1E;
                } else {
                    state->stickYAccum[playerIndex] = 0;
                }
                if (state->stickXAccum[playerIndex] < -0x1F4) {
                    u32 newInput = playerInput[playerIndex] | 1;
                    state->stickXAccum[playerIndex] += 0xC8;
                    playerInput[playerIndex] = newInput;
                    anyInput |= newInput;
                } else if (state->stickXAccum[playerIndex] > 0x1F4) {
                    u32 newInput = playerInput[playerIndex] | 2;
                    state->stickXAccum[playerIndex] -= 0xC8;
                    playerInput[playerIndex] = newInput;
                    anyInput |= newInput;
                }
                if (state->stickYAccum[playerIndex] < -0x1F4) {
                    u32 newInput = playerInput[playerIndex] | 4;
                    state->stickYAccum[playerIndex] += 0xC8;
                    playerInput[playerIndex] = newInput;
                    anyInput |= newInput;
                } else if (state->stickYAccum[playerIndex] > 0x1F4) {
                    u32 newInput = playerInput[playerIndex] | 8;
                    state->stickYAccum[playerIndex] -= 0xC8;
                    playerInput[playerIndex] = newInput;
                    anyInput |= newInput;
                }
            }
        }

        switch (state->unk55) {
        case 0:
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x200) {
                    state->unk55 = 0xFF;
                    state->unk42 = 1;
                    g_nextGameStateIndex = GAME_STATE_HOLE_PREVIEW;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    MaybePlayUISound(0x17B);
                } else if (anyInput & 0x100) {
                    if (state->unk65 != 0) {
                        f32 offTarget = lbl_8029EEB0;
                        f32 offRate = lbl_8029EEB4;
                        f32 onTarget = lbl_8029EEB8;
                        f32 onRate = lbl_8029EEBC;
                        readyCount = 0;
                        slotIndex = 0;
                        state->widgets[state->joinedPlayerCount].target = offTarget;
                        state->widgets[state->joinedPlayerCount].rate = offRate;
                        state->widgets[state->joinedPlayerCount + 4].target = offTarget;
                        state->widgets[state->joinedPlayerCount + 4].rate = offRate;
                        state->joinedPlayerCount = 1;
                        state->widgets[state->joinedPlayerCount].target = onTarget;
                        state->widgets[state->joinedPlayerCount].rate = onRate;
                        state->widgets[state->joinedPlayerCount + 4].target = onTarget;
                        state->widgets[state->joinedPlayerCount + 4].rate = onRate;
                    loop_45:
                        if (slotIndex < 5) {
                            if (readyCount < 2) {
                                if (GetConnectedPadSlot(state, (s8) slotIndex) != NULL) {
                                    state->playerPadSlot[readyCount] = (u8) slotIndex;
                                    readyCount += 1;
                                }
                                slotIndex += 1;
                                goto loop_45;
                            }
                        }
                        for (; readyCount < 4; readyCount++) {
                            state->playerPadSlot[readyCount] = 5;
                            state->unk92[readyCount] = 0;
                        }
                        state->activePlayerCursor = 0;
                        state->unk92[state->activePlayerCursor] = 3;
                        state->widgets[8].target = lbl_8029EEC0;
                        state->widgets[8].current = lbl_8029EEC0;
                        state->widgets[9].target = lbl_8029EEB0;
                        state->widgets[9].current = lbl_8029EEB0;
                        state->widgets[10].target = lbl_8029EEB0;
                        state->widgets[10].current = lbl_8029EEB0;
                        state->widgets[11].target = lbl_8029EEB0;
                        state->widgets[11].current = lbl_8029EEB0;
                        state->unk55 = 2;
                        MaybePlayUISound(0x178);
                    } else {
                        state->unk55 = 1;
                        MaybePlayUISound(0x178);
                    }
                } else if (anyInput & 8) {
                    if (state->unk65 != 0) {
                        state->unk65 = 0;
                        MaybePlayUISound(0x177);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                } else if (anyInput & 4) {
                    if (state->unk65 == 0) {
                        state->unk65 = 1;
                        MaybePlayUISound(0x177);
                    } else {
                        MaybePlayUISound(0x17C);
                    }
                }
            }
            state->unk98 -= lbl_8029EEC4;
            if (state->unk98 < lbl_8029EEC8) {
                if (state->unk90 != 0) {
                    state->unk90 = 0;
                    state->unk98 = (lbl_8029EED0 * fn_80141044()) + lbl_8029EECC;
                } else {
                    randBit = MTRandomSmall() & 1;
                    state->unk90 = (u8) (randBit + 1);
                    state->unk98 = (lbl_8029EED8 * fn_80141044()) + lbl_8029EED4;
                }
            }
            break;
        case 1:
            slotIndex = 0;
            readyCount = 0;
        loop_71:
            if (slotIndex < 5) {
                if (readyCount < 4) {
                    if (GetConnectedPadSlot(state, (s8) slotIndex) != NULL) {
                        state->playerPadSlot[readyCount] = (u8) slotIndex;
                        readyCount += 1;
                    }
                    slotIndex += 1;
                    goto loop_71;
                }
            }
            for (; readyCount < 4; readyCount++) {
                state->playerPadSlot[readyCount] = 5;
            }
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x200) {
                    state->unk55 = 0;
                    MaybePlayUISound(0x17B);
                } else if (anyInput & 0x100) {
                    state->unk92[3] = 0;
                    state->unk92[2] = 0;
                    state->unk92[1] = 0;
                    state->unk92[0] = 0;
                    state->activePlayerCursor = 0;
                    state->unk92[state->activePlayerCursor] = 3;
                    state->widgets[8].target = lbl_8029EEC0;
                    state->widgets[8].current = lbl_8029EEC0;
                    state->widgets[9].target = lbl_8029EEB0;
                    state->widgets[9].current = lbl_8029EEB0;
                    state->widgets[10].target = lbl_8029EEB0;
                    state->widgets[10].current = lbl_8029EEB0;
                    state->widgets[11].target = lbl_8029EEB0;
                    state->widgets[11].current = lbl_8029EEB0;
                    state->unk55 = 2;
                    MaybePlayUISound(0x178);
                } else {
                    if (anyInput & 8) {
                        if (state->joinedPlayerCount != 0) {
                            f32 offTarget = lbl_8029EEB0;
                            f32 offRate = lbl_8029EEB4;
                            f32 onTarget = lbl_8029EEB8;
                            f32 onRate = lbl_8029EEBC;
                            state->widgets[state->joinedPlayerCount].target = offTarget;
                            state->widgets[state->joinedPlayerCount].rate = offRate;
                            state->widgets[state->joinedPlayerCount + 4].target = offTarget;
                            state->widgets[state->joinedPlayerCount + 4].rate = offRate;
                            state->joinedPlayerCount -= 1;
                            state->widgets[state->joinedPlayerCount].target = onTarget;
                            state->widgets[state->joinedPlayerCount].rate = onRate;
                            state->widgets[state->joinedPlayerCount + 4].target = onTarget;
                            state->widgets[state->joinedPlayerCount + 4].rate = onRate;
                            MaybePlayUISound(0x177);
                        } else {
                            MaybePlayUISound(0x17C);
                        }
                    }
                    if (anyInput & 4) {
                        if (state->joinedPlayerCount < 3) {
                            f32 offTarget = lbl_8029EEB0;
                            f32 offRate = lbl_8029EEB4;
                            f32 onTarget = lbl_8029EEB8;
                            f32 onRate = lbl_8029EEBC;
                            state->widgets[state->joinedPlayerCount].target = offTarget;
                            state->widgets[state->joinedPlayerCount].rate = offRate;
                            state->widgets[state->joinedPlayerCount + 4].target = offTarget;
                            state->widgets[state->joinedPlayerCount + 4].rate = offRate;
                            state->joinedPlayerCount += 1;
                            state->widgets[state->joinedPlayerCount].target = onTarget;
                            state->widgets[state->joinedPlayerCount].rate = onRate;
                            state->widgets[state->joinedPlayerCount + 4].target = onTarget;
                            state->widgets[state->joinedPlayerCount + 4].rate = onRate;
                            MaybePlayUISound(0x177);
                        } else {
                            MaybePlayUISound(0x17C);
                        }
                    }
                }
            }
            state->unk9C -= lbl_8029EEC4;
            if (state->unk9C < lbl_8029EEC8) {
                if (state->unk91 != 0) {
                    state->unk91 = 0;
                    state->unk9C = (lbl_8029EED0 * fn_80141044()) + lbl_8029EECC;
                } else {
                    state->unk91 = 1;
                    state->unk9C = (lbl_8029EED8 * fn_80141044()) + lbl_8029EED4;
                }
            }
            break;
        case 2:
            for (slotIndex = 0; slotIndex < 4; slotIndex++) {
                if (GetConnectedPadSlot(state, (s8) state->playerPadSlot[slotIndex]) == NULL) {
                    state->playerPadSlot[slotIndex] = 5;
                }
            }
            state->unk41 = 1;
            remaining = state->joinedPlayerCount + 1;
            slotIndex = 0;
            if ((s32) state->joinedPlayerCount >= 0) {
                for (;;) {
                    if (state->playerPadSlot[slotIndex] < 5) {
                        state->unk41 = 0;
                        break;
                    }
                    slotIndex += 1;
                    remaining -= 1;
                    if (remaining == 0) {
                        break;
                    }
                }
            }
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x200) {
                    state->unk55 = (state->unk65 != 0) ? 0 : 1;
                    MaybePlayUISound(0x17B);
                } else if (anyInput & 0x100) {
                    if (state->unk41 != 0) {
                        MaybePlayUISound(0x17C);
                    } else {
                        state->characterCursor[0] = 0;
                        state->frogCursor[0] = 0;
                        state->charPickTurn = 0;
                        state->frogPickTurn = (u8) -1;
                        state->unkB0 = lbl_8029EEC8;
                        state->unk55 = 3;
                        MaybePlayUISound(0x178);
                    }
                } else {
                    if (anyInput & 1) {
                        if (state->activePlayerCursor != 0) {
                            state->widgets[13 + state->activePlayerCursor].target = lbl_8029EEB0;
                            state->widgets[13 + state->activePlayerCursor].rate = lbl_8029EEB4;
                            state->unk92[state->activePlayerCursor] = 3;
                            state->unkA0[state->activePlayerCursor] = lbl_8029EEDC;
                            state->activePlayerCursor -= 1;
                            state->unk92[state->activePlayerCursor] = 3;
                            state->widgets[13 + state->activePlayerCursor].target = lbl_8029EEB8;
                            state->widgets[13 + state->activePlayerCursor].rate = lbl_8029EEBC;
                            MaybePlayUISound(0x177);
                        } else {
                            MaybePlayUISound(0x17C);
                        }
                    }
                    if (anyInput & 2) {
                        if (state->activePlayerCursor < state->joinedPlayerCount) {
                            state->widgets[13 + state->activePlayerCursor].target = lbl_8029EEB0;
                            state->widgets[13 + state->activePlayerCursor].rate = lbl_8029EEB4;
                            state->unk92[state->activePlayerCursor] = 3;
                            state->unkA0[state->activePlayerCursor] = lbl_8029EEDC;
                            state->activePlayerCursor += 1;
                            state->unk92[state->activePlayerCursor] = 3;
                            state->widgets[13 + state->activePlayerCursor].target = lbl_8029EEB8;
                            state->widgets[13 + state->activePlayerCursor].rate = lbl_8029EEBC;
                            MaybePlayUISound(0x177);
                        } else {
                            MaybePlayUISound(0x17C);
                        }
                    }
                    if (anyInput & 8) {
                        state->playerPadSlot[state->activePlayerCursor] = GetPrevPadSlot(state, state->playerPadSlot[state->activePlayerCursor]);
                        state->unk92[state->activePlayerCursor] = 4;
                        state->unkA0[state->activePlayerCursor] = lbl_8029EEE0;
                        MaybePlayUISound(0x177);
                    }
                    if (anyInput & 4) {
                        state->playerPadSlot[state->activePlayerCursor] = GetNextPadSlot(state, state->playerPadSlot[state->activePlayerCursor]);
                        state->unk92[state->activePlayerCursor] = 4;
                        state->unkA0[state->activePlayerCursor] = lbl_8029EEE0;
                        MaybePlayUISound(0x177);
                    }
                }
            }
            for (slotIndex = 0; slotIndex < 4; slotIndex++) {
                if (state->unk92[slotIndex] != 3) {
                    state->unkA0[slotIndex] -= lbl_8029EEC4;
                }
                if (state->unkA0[slotIndex] < lbl_8029EEC8) {
                    switch (state->unk92[slotIndex]) {
                    case 0:
                        randBit = MTRandomSmall() & 1;
                        state->unk92[slotIndex] = (u8) (randBit + 1);
                        state->unkA0[slotIndex] = (lbl_8029EED4 * fn_80141044()) + lbl_8029EEE4;
                        break;
                    case 4:
                        state->unk92[slotIndex] = 3;
                        state->unkA0[slotIndex] = lbl_8029EEB0;
                        break;
                    default:
                        state->unk92[slotIndex] = 0;
                        state->unkA0[slotIndex] = (lbl_8029EEE8 * fn_80141044()) + lbl_8029EECC;
                        break;
                    }
                }
            }
            break;
        case 3:
            realPlayer = state->playerPadSlot[(s8) state->charPickTurn];
            if (realPlayer < 5) {
                anyHeld = playerHeld[realPlayer];
                anyInput = playerInput[realPlayer];
            }
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x200) {
                    if ((s8) state->charPickTurn != 0) {
                        state->charPickTurn -= 1;
                        state->availableFrogMask |= 1 << state->frogCursor[(s8) state->frogPickTurn];
                        state->unk55 = 4;
                    } else {
                        state->unk55 = 2;
                    }
                    MaybePlayUISound(0x17B);
                } else if (anyInput & 0x100) {
                    state->availableCharacterMask &= ~(1 << state->characterCursor[(s8) state->charPickTurn]);
                    state->frogPickTurn = state->charPickTurn;
                    state->frogCursor[(s8) state->frogPickTurn] = lbl_802502B0[state->characterCursor[(s8) state->charPickTurn]];
                    while (!(state->availableFrogMask & (1 << state->frogCursor[(s8) state->frogPickTurn]))) {
                        state->frogCursor[(s8) state->frogPickTurn] = (u8) ((state->frogCursor[(s8) state->frogPickTurn] + 0xE) % 15);
                    }
                    state->unk55 = 4;
                    MaybePlayUISound(0x178);
                } else {
                    if (anyInput & 1) {
                        do {
                            state->characterCursor[(s8) state->charPickTurn] = (u8) ((state->characterCursor[(s8) state->charPickTurn] + 0x13) % 20);
                        } while (!(state->availableCharacterMask & (1 << state->characterCursor[(s8) state->charPickTurn])));
                        MaybePlayUISound(0x177);
                    }
                    if (anyInput & 2) {
                        do {
                            state->characterCursor[(s8) state->charPickTurn] = (u8) ((state->characterCursor[(s8) state->charPickTurn] + 1) % 20);
                        } while (!(state->availableCharacterMask & (1 << state->characterCursor[(s8) state->charPickTurn])));
                        MaybePlayUISound(0x177);
                    }
                }
            }
            break;
        case 4:
            realPlayer = state->playerPadSlot[(s8) state->charPickTurn];
            if (realPlayer < 5) {
                anyHeld = playerHeld[realPlayer];
                anyInput = playerInput[realPlayer];
            }
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x200) {
                    state->frogPickTurn -= 1;
                    state->availableCharacterMask |= 1 << state->characterCursor[(s8) state->charPickTurn];
                    state->unk55 = 3;
                    MaybePlayUISound(0x17B);
                } else if (anyInput & 0x100) {
                    state->availableFrogMask &= ~(1 << state->frogCursor[(s8) state->frogPickTurn]);
                    if ((s8) state->frogPickTurn >= (s32) state->joinedPlayerCount) {
                        state->unkB0 = lbl_8029EEB0;
                        state->unk55 = 5;
                    } else {
                        state->charPickTurn = (u8) ((s8) state->frogPickTurn + 1);
                        state->characterCursor[(s8) state->charPickTurn] = lbl_802502B0[0x14 + state->characterCursor[(s8) state->frogPickTurn]];
                        while (!(state->availableCharacterMask & (1 << state->characterCursor[(s8) state->charPickTurn]))) {
                            state->characterCursor[(s8) state->charPickTurn] = (u8) ((state->characterCursor[(s8) state->charPickTurn] + 0x13) % 20);
                        }
                        state->unk55 = 3;
                    }
                    MaybePlayUISound(0x178);
                } else {
                    if (anyInput & 1) {
                        do {
                            state->frogCursor[(s8) state->frogPickTurn] = (u8) ((state->frogCursor[(s8) state->frogPickTurn] + 0xE) % 15);
                        } while (!(state->availableFrogMask & (1 << state->frogCursor[(s8) state->frogPickTurn])));
                        MaybePlayUISound(0x177);
                    }
                    if (anyInput & 2) {
                        do {
                            state->frogCursor[(s8) state->frogPickTurn] = (u8) ((state->frogCursor[(s8) state->frogPickTurn] + 1) % 15);
                        } while (!(state->availableFrogMask & (1 << state->frogCursor[(s8) state->frogPickTurn])));
                        MaybePlayUISound(0x177);
                    }
                }
            }
            break;
        case 5:
            state->unkB0 -= lbl_8029EEC4;
            if (state->unkB0 <= lbl_8029EEEC) {
                memcpy(state->stockedItemCounts, lbl_802502B0 + 0x28, 0x11);
                state->unk55 = 6;
            }
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            playerIndex = state->unk55 - 6;
            realPlayer = state->playerPadSlot[playerIndex];
            curInput = playerInput[realPlayer];
            state->menuInputLocked = (u8) ((playerHeld[realPlayer] >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (curInput & 0x1000) {
                    state->unk55 += 1;
                    if (state->unk55 <= 9) {
                        memcpy(state->stockedItemCounts, lbl_802502B0 + 0x28, 0x11);
                    }
                    MaybePlayUISound(0x179);
                } else {
                    switch (state->readySubState[playerIndex]) {
                    case 0:
                        if (curInput & 0x100) {
                            if (state->pickedCount[playerIndex] >= 5) {
                                MaybePlayUISound(0x17C);
                            } else if (state->stockedItemCounts[(s8) state->stockedCursor[playerIndex]] != 0) {
                                state->stockedItemCounts[(s8) state->stockedCursor[playerIndex]] -= 1;
                                state->pickedItems[playerIndex][state->pickedCount[playerIndex]] = state->stockedCursor[playerIndex];
                                widgetIdx = 89 + playerIndex * 5 + state->pickedCount[playerIndex];
                                x0 = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4);
                                state->widgets[widgetIdx].target = x0;
                                state->widgets[widgetIdx].current = x0;
                                y0 = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4 + 2);
                                state->widgets[widgetIdx + 88].target = y0;
                                state->widgets[widgetIdx + 88].current = y0;
                                state->widgets[widgetIdx].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + 0x44 + state->pickedCount[playerIndex] * 4);
                                state->widgets[widgetIdx].rate = lbl_8029EEBC;
                                state->widgets[widgetIdx + 88].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + 0x46 + state->pickedCount[playerIndex] * 4);
                                state->widgets[widgetIdx + 88].rate = lbl_8029EEBC;
                                state->pickedCount[playerIndex] += 1;
                                MaybePlayUISound(0x178);
                            } else {
                                MaybePlayUISound(0x17C);
                            }
                        } else {
                            u32 leftHeld = curInput & 8;
                            if (leftHeld && (s8) state->stockedCursor[playerIndex] < 2) {
                                state->readySubState[playerIndex] = 2;
                                state->widgets[13 + playerIndex].target = lbl_8029EEF0;
                                state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                                state->widgets[17 + playerIndex].target = lbl_8029EEF8;
                                state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                                MaybePlayUISound(0x184);
                            } else if (leftHeld && (s8) state->stockedCursor[playerIndex] < 5) {
                                if (state->pickedCount[playerIndex] != 0) {
                                    state->pickedCursor[playerIndex] = state->pickedCount[playerIndex] - 1;
                                    state->readySubState[playerIndex] = 1;
                                    state->widgets[13 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + 0x44 + ((s8) state->pickedCursor[playerIndex]) * 4) + 0x1A;
                                    state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                                    state->widgets[17 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + 0x46 + ((s8) state->pickedCursor[playerIndex]) * 4) + 0x12;
                                    state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                                    MaybePlayUISound(0x184);
                                } else {
                                    MaybePlayUISound(0x17C);
                                }
                            } else {
                                if (leftHeld) {
                                    if ((s8) state->stockedCursor[playerIndex] > 4) {
                                        state->stockedCursor[playerIndex] -= 5;
                                        state->widgets[13 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4) + 0x1A;
                                        state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                                        state->widgets[17 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4 + 2) + 0x12;
                                        state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                                        MaybePlayUISound(0x184);
                                    } else {
                                        MaybePlayUISound(0x17C);
                                    }
                                }
                                if (curInput & 4) {
                                    if ((s8) state->stockedCursor[playerIndex] < 0xC) {
                                        state->stockedCursor[playerIndex] += 5;
                                        state->widgets[13 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4) + 0x1A;
                                        state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                                        state->widgets[17 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4 + 2) + 0x12;
                                        state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                                        MaybePlayUISound(0x184);
                                    } else {
                                        MaybePlayUISound(0x17C);
                                    }
                                }
                                if (curInput & 1) {
                                    if ((s8) state->stockedCursor[playerIndex] > 0) {
                                        state->stockedCursor[playerIndex] -= 1;
                                        state->widgets[13 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4) + 0x1A;
                                        state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                                        state->widgets[17 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4 + 2) + 0x12;
                                        state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                                        MaybePlayUISound(0x184);
                                    } else {
                                        MaybePlayUISound(0x17C);
                                    }
                                }
                                if (curInput & 2) {
                                    if ((s8) state->stockedCursor[playerIndex] < 0x10) {
                                        state->stockedCursor[playerIndex] += 1;
                                        state->widgets[13 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4) + 0x1A;
                                        state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                                        state->widgets[17 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4 + 2) + 0x12;
                                        state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                                        MaybePlayUISound(0x184);
                                    } else {
                                        MaybePlayUISound(0x17C);
                                    }
                                }
                            }
                        }
                        FadeDownPicwickOverlay(&state->unkFC, lbl_8029EEFC);
                        break;
                    case 1:
                        if (curInput & 0x100) {
                            /* remove the currently-selected item from the picked-item list,
                             * shifting everything after it down by one slot */
                            s32 removeIdx = (s8) state->pickedCursor[playerIndex];
                            u8 removedItem = state->pickedItems[playerIndex][removeIdx];
                            state->pickedCount[playerIndex] -= 1;
                            for (slotIndex = removeIdx; slotIndex < (s32) state->pickedCount[playerIndex]; slotIndex++) {
                                state->pickedItems[playerIndex][slotIndex] = state->pickedItems[playerIndex][slotIndex + 1];
                                state->widgets[89 + playerIndex * 5 + slotIndex].target = state->widgets[89 + playerIndex * 5 + slotIndex + 1].current;
                                state->widgets[89 + playerIndex * 5 + slotIndex].current = state->widgets[89 + playerIndex * 5 + slotIndex].current;
                                state->widgets[177 + playerIndex * 5 + slotIndex].target = state->widgets[177 + playerIndex * 5 + slotIndex + 1].current;
                                state->widgets[177 + playerIndex * 5 + slotIndex].current = state->widgets[177 + playerIndex * 5 + slotIndex].current;
                            }
                            state->pickedItems[playerIndex][state->pickedCount[playerIndex]] = removedItem;
                            if (state->stockedItemCounts[removedItem] == 0) {
                                x0 = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + 0x44 + ((s8) state->pickedCursor[playerIndex]) * 4);
                                y0 = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + 0x46 + ((s8) state->pickedCursor[playerIndex]) * 4);
                                state->widgets[89 + playerIndex * 5 + state->pickedCount[playerIndex]].target = x0;
                                state->widgets[89 + playerIndex * 5 + state->pickedCount[playerIndex]].current = x0;
                                state->widgets[177 + playerIndex * 5 + state->pickedCount[playerIndex]].target = y0;
                                state->widgets[177 + playerIndex * 5 + state->pickedCount[playerIndex]].current = y0;
                            } else {
                                f32 fadeX = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + 0x48 + state->pickedCount[playerIndex] * 4);
                                f32 fadeY = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + 0x4A + state->pickedCount[playerIndex] * 4);
                                state->widgets[89 + playerIndex * 5 + state->pickedCount[playerIndex]].target = fadeX;
                                state->widgets[89 + playerIndex * 5 + state->pickedCount[playerIndex]].current = fadeX;
                                state->widgets[177 + playerIndex * 5 + state->pickedCount[playerIndex]].target = fadeY;
                                state->widgets[177 + playerIndex * 5 + state->pickedCount[playerIndex]].current = fadeY;
                            }
                            state->stockedItemCounts[removedItem] += 1;
                            if (state->pickedCount[playerIndex] == 0) {
                                state->readySubState[playerIndex] = 0;
                                state->widgets[13 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4) + 0x1A;
                                state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                                state->widgets[17 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4 + 2) + 0x12;
                                state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                            } else if ((s8) state->pickedCursor[playerIndex] >= (s32) state->pickedCount[playerIndex]) {
                                state->pickedCursor[playerIndex] = state->pickedCount[playerIndex] - 1;
                                state->widgets[13 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + 0x44 + ((s8) state->pickedCursor[playerIndex]) * 4) + 0x1A;
                                state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                            }
                            MaybePlayUISound(0x178);
                        } else if (curInput & 4) {
                            state->readySubState[playerIndex] = 0;
                            state->widgets[13 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4) + 0x1A;
                            state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                            state->widgets[17 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4 + 2) + 0x12;
                            state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                            MaybePlayUISound(0x184);
                        } else {
                            u32 upHeld = curInput & 1;
                            if (upHeld && (s8) state->pickedCursor[playerIndex] == 0) {
                                state->readySubState[playerIndex] = 2;
                                state->widgets[13 + playerIndex].target = lbl_8029EEF0;
                                state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                                state->widgets[17 + playerIndex].target = lbl_8029EEF8;
                                state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                                MaybePlayUISound(0x184);
                            } else {
                                if (upHeld) {
                                    if ((s8) state->pickedCursor[playerIndex] > 0) {
                                        state->pickedCursor[playerIndex] -= 1;
                                        state->widgets[13 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + 0x44 + ((s8) state->pickedCursor[playerIndex]) * 4) + 0x1A;
                                        state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                                        state->widgets[17 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + 0x46 + ((s8) state->pickedCursor[playerIndex]) * 4) + 0x12;
                                        state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                                        MaybePlayUISound(0x184);
                                    } else {
                                        MaybePlayUISound(0x17C);
                                    }
                                }
                                if (curInput & 2) {
                                    if ((s8) state->pickedCursor[playerIndex] < (s32) (state->pickedCount[playerIndex] - 1)) {
                                        state->pickedCursor[playerIndex] += 1;
                                        state->widgets[13 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + 0x44 + ((s8) state->pickedCursor[playerIndex]) * 4) + 0x1A;
                                        state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                                        state->widgets[17 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + 0x46 + ((s8) state->pickedCursor[playerIndex]) * 4) + 0x12;
                                        state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                                        MaybePlayUISound(0x184);
                                    } else {
                                        MaybePlayUISound(0x17C);
                                    }
                                }
                            }
                        }
                        FadeDownPicwickOverlay(&state->unkFC, lbl_8029EEFC);
                        break;
                    case 2:
                        if (curInput & 0x100) {
                            state->readySubState[playerIndex] = 3;
                            state->widgets[13 + playerIndex].target = lbl_8029EF00;
                            state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                            state->widgets[17 + playerIndex].target = (f32) (state->doneMenuCursor[playerIndex] * 0x50 + 0xD7);
                            state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                            MaybePlayUISound(0x178);
                        } else if (curInput & 2) {
                            if (state->pickedCount[playerIndex] != 0) {
                                state->pickedCursor[playerIndex] = 0;
                                state->readySubState[playerIndex] = 1;
                                state->widgets[13 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + 0x44 + ((s8) state->pickedCursor[playerIndex]) * 4) + 0x1A;
                                state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                                state->widgets[17 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + 0x46 + ((s8) state->pickedCursor[playerIndex]) * 4) + 0x12;
                                state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                                MaybePlayUISound(0x184);
                            } else {
                                MaybePlayUISound(0x17C);
                            }
                        } else if (curInput & 4) {
                            state->readySubState[playerIndex] = 0;
                            state->widgets[13 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4) + 0x1A;
                            state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                            state->widgets[17 + playerIndex].target = (f32) M2C_FIELD(lbl_802502B0, s16 *, 0x50 + ((s8) state->stockedCursor[playerIndex]) * 4 + 2) + 0x12;
                            state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                            MaybePlayUISound(0x184);
                        }
                        FadeDownPicwickOverlay(&state->unkFC, lbl_8029EEFC);
                        break;
                    case 3:
                        if (curInput & 0x200) {
                            state->readySubState[playerIndex] = 2;
                            state->widgets[13 + playerIndex].target = lbl_8029EEF0;
                            state->widgets[13 + playerIndex].rate = lbl_8029EEF4;
                            state->widgets[17 + playerIndex].target = lbl_8029EEF8;
                            state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                            MaybePlayUISound(0x17B);
                        } else {
                            if (curInput & 8) {
                                if (state->doneMenuCursor[playerIndex] != 0) {
                                    state->doneMenuCursor[playerIndex] -= 1;
                                    state->widgets[17 + playerIndex].target = (f32) (state->doneMenuCursor[playerIndex] * 0x50 + 0xD7);
                                    state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                                    MaybePlayUISound(0x184);
                                } else {
                                    MaybePlayUISound(0x17C);
                                }
                            }
                            if (curInput & 4) {
                                if (state->doneMenuCursor[playerIndex] < 2) {
                                    state->doneMenuCursor[playerIndex] += 1;
                                    state->widgets[17 + playerIndex].target = (f32) (state->doneMenuCursor[playerIndex] * 0x50 + 0xD7);
                                    state->widgets[17 + playerIndex].rate = lbl_8029EEF4;
                                    MaybePlayUISound(0x184);
                                } else {
                                    MaybePlayUISound(0x17C);
                                }
                            }
                        }
                        FadeUpPicwickOverlay(&state->unkFC, lbl_8029EF04);
                        FadeUpPicwickOverlay(base + ((state->doneMenuCursor[playerIndex] + 9) * 8) + 0xBC, lbl_8029EF04);
                        FadeDownPicwickOverlay(base + (((state->doneMenuCursor[playerIndex] + 1) % 3 + 9) * 8) + 0xBC, lbl_8029EEFC);
                        FadeDownPicwickOverlay(base + (((state->doneMenuCursor[playerIndex] + 2) % 3 + 9) * 8) + 0xBC, lbl_8029EEFC);
                        break;
                    }
                }
            }
            break;
        case 10:
            state->unk55 = 0xFF;
            g_nextGameStateIndex = GAME_STATE_CHARACTER_SELECT;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            break;
        }

        for (slotIndex = 0; slotIndex < 0xC5; slotIndex++) {
            TickApproachIntegratorWidget((f32 *) &state->widgets[slotIndex]);
        }
        if (state->unk55 == 0) {
            FadeUpPicwickOverlay(&state->tabGlow[0].value, lbl_8029EF04);
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[0].value, lbl_8029EEFC);
        }
        if (state->unk55 == 1) {
            FadeUpPicwickOverlay(&state->tabGlow[1].value, lbl_8029EF04);
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[1].value, lbl_8029EEFC);
        }
        if (state->unk55 == 2) {
            FadeUpPicwickOverlay(&state->tabGlow[2].value, lbl_8029EF04);
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[2].value, lbl_8029EEFC);
        }
        if (state->unk55 >= 3 && state->unk55 <= 5) {
            FadeUpPicwickOverlay(&state->tabGlow[3].value, lbl_8029EF04);
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[3].value, lbl_8029EEFC);
        }
        if (state->unk55 == 6) {
            if ((s32) (state->unk55 - 6) > (s32) state->joinedPlayerCount) {
                state->unk55 += 1;
            } else if (state->playerPadSlot[0] > 4) {
                state->unk55 += 1;
            } else {
                FadeUpPicwickOverlay(&state->tabGlow[4].value, lbl_8029EF04);
            }
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[4].value, lbl_8029EEFC);
        }
        if (state->unk55 == 7) {
            if ((s32) (state->unk55 - 6) > (s32) state->joinedPlayerCount) {
                state->unk55 += 1;
            } else if (state->playerPadSlot[1] > 4) {
                state->unk55 += 1;
            } else {
                FadeUpPicwickOverlay(&state->tabGlow[5].value, lbl_8029EF04);
            }
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[5].value, lbl_8029EEFC);
        }
        if (state->unk55 == 8) {
            if ((s32) (state->unk55 - 6) > (s32) state->joinedPlayerCount) {
                state->unk55 += 1;
            } else if (state->playerPadSlot[2] > 4) {
                state->unk55 += 1;
            } else {
                FadeUpPicwickOverlay(&state->tabGlow[6].value, lbl_8029EF04);
            }
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[6].value, lbl_8029EEFC);
        }
        if (state->unk55 == 9) {
            if ((s32) (state->unk55 - 6) > (s32) state->joinedPlayerCount) {
                state->unk55 += 1;
            } else if (state->playerPadSlot[3] > 4) {
                state->unk55 += 1;
            } else {
                FadeUpPicwickOverlay(&state->tabGlow[7].value, lbl_8029EF04);
            }
        } else {
            FadeDownPicwickOverlay(&state->tabGlow[7].value, lbl_8029EEFC);
        }
        state->bgScrollCounter += 1;
        TickChampionActorManagerFrame((s32) g_actorManager, lbl_8029EEC4);
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029EEC4);
        catchUpIndex += 1;
        goto loop_316;
    }
}
