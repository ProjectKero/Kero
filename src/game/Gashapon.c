#include <dolphin/types.h>
#include "main.h"
#include "game/InitGashaponState.h"
#include "game/Scene.h"
#include "game/Actor.h"
#include "game/UpdateGashaponState.h"
#include "game/DrawGashaponPanelAndCoins.h"
#include "game/DrawGashaponPrizePopup.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/GashaponRects.h"
#include "game/RenderPipelineState.h"
#include "game/SetTevPresetA.h"
#include "game/Message.h"
#include "game/DrawGradientQuad.h"
#include "game/DrawMultilineText.h"
#include "game/LanguageStringTables.h"
#include "game/DrawChampionSceneFrame.h"
#include "game/FadeState.h"
#include "game/ScreenFadeOverlay.h"
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/DolphinRuntimeState.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/GashaponState.h"
#include "game/BuildRotationMatrices.h"
#include "game/MTRandom.h"
#include "game/Mtx33ToMtx44Alt.h"
#include "game/Mtx44ToMtx33.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/PlayUISound.h"
#include "game/RenderSlotAnim.h"
#include "game/SaveSlotState.h"
#include "game/TickChampionSceneFrame.h"
#include "game/UnlockBottleCap.h"
#include "game/GetItemPurchaseCount.h"
#include "game/PickGashaponPrize.h"
#include "game/RunGashaponFrames.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetChannelMtx.h"
#include "game/ExitGashaponState.h"
#include "game/PoolNodeList.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/ResetScene.h"
#include "doom/z_zone.h"
#include "game/AmbientSoundChannel.h"
#include "game/game.h"
#include "game/DvdAssetPaths.h"
#include "game/StateAssetTable.h"
#include "game/DvdReadMode.h"
#include <string.h>
#include "game/LoadStateScene.h"
#include "game/SpawnSceneModel.h"
#include "game/InitObjectPoolNodes.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/GetTextureCacheSlot.h"
#include "game/SetVec3.h"
#include "game/UpdateSceneViewProjection.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/GashaponStateRodata.h"
#include "game/Color4f.h"







































































/* Real 2-arg still-unclaimed sibling, address-contiguous right after this
 * function (0x80071E98, size 0x7F8) - forwards `state`/this function's own
 * `arg` unchanged. Very likely the Gashapon screen's own substate machine
 * (drives the +0x10 result-code field this function's own 2 switches
 * dispatch on below) - not independently decompiled yet. */
#include "game/RunGashaponFrames.h"
#include "game/DolphinRuntimeState.h"

/* Both still-unclaimed 1-arg siblings, called only with `state` from the
 * 2 switches below - real bodies not independently decompiled yet. */

TexturedRect lbl_8016C628[6] = {
    { 0, 0, 248, 184, 8192, 0, 16128, 5888 },
    { 0, 0, 160, 40, 0, 7936, 5120, 9216 },
    { 0, 0, 120, 40, 5120, 7936, 8960, 9216 },
    { 0, 0, 160, 40, 8960, 7936, 14080, 9216 },
    { 0, 0, 200, 64, 8192, 5888, 14592, 7936 },
    { 0, 0, 256, 248, 0, 0, 8192, 7936 },
};

TexturedRect lbl_8016C688[39] = {
    { 0, 0, 240, 176, 7936, 0, 15616, 5632 },
    { 0, 0, 152, 32, 7936, 5632, 12800, 6656 },
    { 0, 0, 112, 32, 12800, 5632, 16384, 6656 },
    { 0, 0, 152, 32, 7936, 6656, 12800, 7680 },
    { 0, 0, 192, 56, 0, 7680, 6144, 9472 },
    { 0, 0, 16, 24, 6144, 7680, 6656, 8448 },
    { 0, 0, 16, 24, 6656, 7680, 7168, 8448 },
    { 0, 0, 16, 24, 7168, 7680, 7680, 8448 },
    { 0, 0, 16, 24, 7680, 7680, 8192, 8448 },
    { 0, 0, 16, 24, 8192, 7680, 8704, 8448 },
    { 0, 0, 16, 24, 8704, 7680, 9216, 8448 },
    { 0, 0, 16, 24, 9216, 7680, 9728, 8448 },
    { 0, 0, 16, 24, 9728, 7680, 10240, 8448 },
    { 0, 0, 16, 24, 10240, 7680, 10752, 8448 },
    { 0, 0, 16, 24, 10752, 7680, 11264, 8448 },
    { 0, 0, 16, 24, 11264, 7680, 11776, 8448 },
    { 0, 0, 16, 24, 11776, 7680, 12288, 8448 },
    { 0, 0, 248, 240, 0, 0, 7936, 7680 },
    { 0, 0, 128, 64, 12032, 7936, 16128, 9984 },
    { 0, 0, 48, 48, 0, 0, 1536, 6144 },
    { 0, 0, 48, 48, 1536, 0, 3072, 6144 },
    { 0, 0, 48, 48, 3072, 0, 4608, 6144 },
    { 0, 0, 48, 48, 4608, 0, 6144, 6144 },
    { 0, 0, 48, 48, 6144, 0, 7680, 6144 },
    { 0, 0, 48, 48, 7680, 0, 9216, 6144 },
    { 0, 0, 48, 48, 9216, 0, 10752, 6144 },
    { 0, 0, 48, 48, 10752, 0, 12288, 6144 },
    { 0, 0, 48, 48, 12288, 0, 13824, 6144 },
    { 0, 0, 48, 48, 0, 6144, 1536, 12288 },
    { 0, 0, 48, 48, 1536, 6144, 3072, 12288 },
    { 0, 0, 48, 48, 3072, 6144, 4608, 12288 },
    { 0, 0, 48, 48, 4608, 6144, 6144, 12288 },
    { 0, 0, 48, 48, 6144, 6144, 7680, 12288 },
    { 0, 0, 48, 48, 7680, 6144, 9216, 12288 },
    { 0, 0, 48, 48, 9216, 6144, 10752, 12288 },
    { 0, 0, 48, 48, 10752, 6144, 12288, 12288 },
    { 0, 0, 48, 48, 12288, 6144, 13824, 12288 },
    { 0, 0, 48, 48, 13824, 0, 15360, 6144 },
    { 0, 0, 48, 48, 13824, 6144, 15360, 12288 },
};

TexturedRect lbl_8016C8F8 = { 152, 294, 488, 366, 0, 0, 10752, 9216 };

/**
 * @note Address: 0x80071B94
 * @note Size: 0x304
 * @note Match: 98.96% (fuzzy)
 *
 * GAME_STATE_GASHAPON (8)'s real `update` handler - see game/GameStates.c's
 * own dispatch-table entry. First forwards (state, arg) to the still-
 * unclaimed RunGashaponFrames (very likely the screen's own substate machine,
 * see that extern's own comment), unconditionally. The remaining per-
 * frame DRAW only runs when g_frameUpdateSuspended is zero - same "hide/
 * suppress this frame's own draw" gate every other GAME_STATE_*'s own
 * `update` checks (see game/ShopStateUpdate.c's own comment).
 *
 * The draw itself: resets/binds text render state, paints a solid
 * fullscreen overlay quad, rebinds the active player's own render-slot
 * portrait texture (g_actorTable[4], the SAME slot/idiom game/
 * DrawHolePreviewModeSelector.c's own `EnableBlendingB`/`BindTextTexture`
 * pair uses) and a 10-row x 6-column scrolling tiled background (60
 * quads from a single source tile, lbl_8016C688[0x12], offset by a
 * running per-tile position derived from `state`'s own +0x38 float
 * field - the same field InitGashaponState's own conditional block
 * initializes, see that file's own comment).
 *
 * Then 2 switches on `state`'s own +0x10 byte (a real, but still
 * unconfirmed beyond this usage, "purchase result" code - starts at 1
 * per InitGashaponState, later driven to other values by the still-
 * unclaimed RunGashaponFrames substate machine): the first (cases 3/5, empty
 * case 4) only forwards to DrawGashaponPanelAndCoins; the second draws a real "Need
 * more C's"/"inventory full" message box (`g_activeVsSetupStringTable`'s
 * own `needMoreCoinsMsg`/`inventoryFullMsg` fields - real per-field
 * names/content confirmed via include/game/LanguageStringTables.h,
 * strongly suggesting +0x10 == 3 is an insufficient-funds result and
 * ==4 is an inventory-full result) for case 3, and both that box AND a
 * DrawGashaponPrizePopup(state) call for case 4 (case 11 only calls DrawGashaponPrizePopup).
 * Finishes with the same shared "flush the screen-fade overlay/fade-state
 * struct, then finish the frame" tail every other GAME_STATE_*'s own `update` uses
 * verbatim (see game/ShopStateUpdate.c's own comment for the identical
 * sequence).
 *
 * NonMatching, 85% match (29/194 real instruction mismatches per
 * objdiff-cli, raw_bytes_match confirms - build/GKREB2/asm/
 * auto_01_80071B94_text.s). 2 real m2c call-site misattributions found
 * and fixed by hand, both already-documented classes project-wide:
 * `EnableBlendingB` guessed a bogus 2-arg call (real signature is 0-arg,
 * TRUE 100% elsewhere - see game/SetTevPresetA.c/game/
 * DrawHolePreviewModeSelector.c's own comment, the 2 registers m2c
 * grabbed only compute BindTextTexture's own real argument);
 * `DrawQuadOffsetXY` guessed 2 bogus trailing float args (real
 * signature is the established 4-arg (rect, depth, dx, dy) shape, TRUE
 * 100% elsewhere - see game/DrawOffsetQuad.c - f1/f2 at that call site
 * are dead leftover register contents, same class as the
 * EnableBlendingB fix). Also fixed 2 real structural bugs found via
 * elfutil.py diff --full against ground-truth disasm: (1) the render-
 * slot texture lookup and the 4 draw calls preceding it were in the
 * WRONG order in the first hand-written pass (retail issues
 * ResetRenderState/SetTextRenderState/
 * DrawFullscreenGradientQuad/SetRenderOption BEFORE computing the
 * texture handle, not after); (2) retail duplicates the
 * `DrawGashaponPanelAndCoins(state)` call into 2 SEPARATE case bodies (case 5 AND
 * case 3) rather than a shared `case 5: case 3:` fallthrough - same
 * branch-duplication class this project has already confirmed
 * elsewhere (see [[kero_branch_duplication_pattern]] memory). The
 * render-slot lookup itself needed the same real `table[idx+1].a`
 * array-indexed addressing game/DrawVsArenaItemShop.c's own GetRenderSlotIcon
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
 * switch's own real per-value meaning and RunGashaponFrames/DrawGashaponPanelAndCoins/
 * DrawGashaponPrizePopup's own bodies remain unconfirmed - reasonable next targets
 * for this cluster.
 */
void UpdateGashaponState(s32 arg) {
    void *state = g_gashaponState;

    RunGashaponFrames(state, arg);

    if (g_frameUpdateSuspended == 0) {
        ShapeRecord *shape;
        f32 pitchX, pitchY;
        f32 rowStart, colOffset;
        s32 row, col;
        u8 resultCode;

        ResetRenderState();
        SetTextRenderState();
        DrawFullscreenGradientQuad(0x95EA33FF, 0x6BE927FF);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);

        {
            Actor *slot = g_actorTable[4];

            shape = g_scene->shapeTable->entries[slot->param2].shape;
        }

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetB(1);

        {
            TexturedRect *rect = &lbl_8016C688[0x12];

            pitchX = 128.0f;
            pitchY = 64.0f;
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

        /* Retail duplicates the DrawGashaponPanelAndCoins(state) call into 2 separate
         * case bodies (case 5 AND case 3, NOT a shared fallthrough) -
         * confirmed via elfutil.py diff --full (2 distinct `bl
         * DrawGashaponPanelAndCoins` sites in the real compare chain). Same
         * branch-duplication class this project has already confirmed
         * elsewhere (see [[kero_branch_duplication_pattern]] memory) - a
         * "cleaner" shared `case 5: case 3:` fallthrough compiles to a
         * genuinely different (single-site) dispatch chain shape. */
        resultCode = *(u8 *) ((u8 *) state + 0x10);
        switch (resultCode) {
        case 4:
            break;
        case 5:
            DrawGashaponPanelAndCoins(state);
            break;
        case 3:
            DrawGashaponPanelAndCoins(state);
            break;
        }

        RestoreRenderState();
        DrawChampionSceneFrame(g_scene);
        SetTextRenderState();

        resultCode = *(u8 *) ((u8 *) state + 0x10);
        switch (resultCode) {
        case 3:
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
            SetTexturedBlendState();
            SetTevPresetA(1);
            DrawColoredQuad(&lbl_8016C8F8, 1, 0x7F);
            SetFontAtlas(0);
            DrawMultilineText(0xEB, 0x13D, 0x12, 0x18, 0,
                                      g_activeVsSetupStringTable->needMoreCoinsMsg, -1);
            break;
        case 11:
            DrawGashaponPrizePopup(state);
            break;
        case 4:
            DrawGashaponPrizePopup(state);
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
            SetTexturedBlendState();
            SetTevPresetA(1);
            DrawColoredQuad(&lbl_8016C8F8, 1, 0x7F);
            SetFontAtlas(0);
            DrawMultilineText(0x9E, 0x13D, 0x12, 0x18, 1,
                                      g_activeVsSetupStringTable->inventoryFullMsg, -1);
            break;
        }

        SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1U);
        SetTextRenderState();
        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }
        if (g_fadeState.phase != 0) {
            DrawFadeState(&g_fadeState);
        }
        RestoreRenderState();
        FinishFrameCopy();
    }
}

/* True once the machine animation has finished (the top bit of the first word
 * of the machine extra data). */
#define GASHAPON_ANIM_DONE(state) (*(u32 *) (state)->machine->extraData & 0x80000000)

/**
 * @note Address: 0x80071E98
 * @note Size: 0x7F8
 * @note Match: 96.97% (fuzzy)
 *
 * The Gashapon screen update, run `frames` times. Each step refreshes the four
 * pads and runs the machine for the current phase: wait for A (B leaves, and
 * with less than 2000 money it is refused), tilt the machine with the stick,
 * take the money, turn the crank, drop a random capsule from the machine and
 * bounce it out and up to the prize popup, which then eases to its corner
 * until A is pressed. Every step also scrolls the background and advances the
 * machine animation, the scene and the screen fade by 1/30 s.
 *
 * NonMatching: callee-saved register numbering (retail keeps the actor table
 * base and the save data in different registers).
 */
void RunGashaponFrames(void *state_, s32 frames) {
    GashaponState *state = (GashaponState *) state_;
    SaveSlotData *save = g_currentSaveSlot;
    f32 one = 1.0f;
    f32 scrollStep = 0.0078125f;
    s32 step;

    for (step = 0; step < frames; step++) {
        if (step > 0) {
            state->pads[0] = UpdatePadSystem(0);
        } else {
            state->pads[0] = g_padStatus;
        }
        state->pads[1] = UpdatePadSystem(1);
        state->pads[2] = UpdatePadSystem(2);
        state->pads[3] = UpdatePadSystem(3);

        switch (state->phase) {
        case GASHAPON_PHASE_IDLE: {
            PadSlot *pad = state->pads[0];

            if (pad->trg & 0x200) {
                PlayUISound(0x17B);
                g_nextGameStateIndex = 3;
                g_gameStateFlags |= 0x1000;
                state->phase = GASHAPON_PHASE_LEAVE;
            } else if ((u32) g_currentSaveSlot->money < 0x7D0U) {
                state->phase = GASHAPON_PHASE_NO_MONEY;
            } else if (pad->trg & 0x100) {
                PlayUISound(0x42);
                state->phase = GASHAPON_PHASE_PAY;
            } else if (pad->prevSubstickX < -0x1E || pad->prevSubstickX > 0x1E || pad->prevSubstickY < -0x1E || pad->prevSubstickY > 0x1E) {
                state->phase = GASHAPON_PHASE_TILT;
            }
            break;
        }
        case GASHAPON_PHASE_TILT: {
            PadSlot *pad = state->pads[0];

            if (pad->prevSubstickX >= -0x1E && pad->prevSubstickX <= 0x1E && pad->prevSubstickY >= -0x1E && pad->prevSubstickY <= 0x1E) {
                if (GASHAPON_ANIM_DONE(state)) {
                    state->phase = GASHAPON_PHASE_IDLE;
                }
            } else if (GASHAPON_ANIM_DONE(state)) {
                SwitchAnimChannel(state->machine, 1);
                PlayUISound(0x44);
            }
            break;
        }
        case GASHAPON_PHASE_NO_MONEY:
            if (state->pads[0]->trg & 0x300) {
                PlayUISound(0x17B);
                g_nextGameStateIndex = 3;
                g_gameStateFlags |= 0x1000;
                state->phase = GASHAPON_PHASE_LEAVE;
            }
            break;
        case GASHAPON_PHASE_PAY:
            if (GASHAPON_ANIM_DONE(state)) {
                g_currentSaveSlot->money = g_currentSaveSlot->money - 0x7D0;
                state->timer = 0.16666667f;
                state->phase = GASHAPON_PHASE_TURN;
                PlayUISound(0x43);
            }
            break;
        case GASHAPON_PHASE_TURN:
            if (state->timer > 0.0f) {
                state->timer = state->timer - 0.033333335f;
            } else if (GASHAPON_ANIM_DONE(state)) {
                SwitchAnimChannel(state->machine, 2);
                state->timer = 0.16666667f;
                state->phase = GASHAPON_PHASE_DROP;
            }
            break;
        case GASHAPON_PHASE_DROP:
            if (state->timer > 0.0f) {
                state->timer = state->timer - 0.033333335f;
            } else {
                Actor *capsule = g_actorTable[19];
                AlignedMtx44 identity;
                ShapeRecord *capsuleShape;
                u32 pick;

                capsule->flags &= 0xDFFFFFBF;
                capsuleShape = g_scene->shapeTable->entries[capsule->param2].shape;
                pick = MTRandom();
                capsuleShape->firstPrimitive.textureId = g_scene->shapeTable->entries[g_actorTable[20 + pick % 6]->param2].shape->firstPrimitive.textureId;
                state->capsuleShown = 1;
                state->popupX = 220.0f;
                state->popupY = 330.0f;
                state->unk20 = 0.7f;
                state->popupScale = 0.7f;
                state->capsuleSpeed = 0.0f;
                Mtx44Identity(identity.m);
                Mtx44ToMtx33(identity.m, capsule->rotMtx);
                capsule->pos.x = state->machine->pos.x;
                capsule->pos.y = 0.31f + state->machine->pos.y;
                capsule->pos.z = state->machine->pos.z - 0.05f;
                capsule->scale.z = 0.8f;
                capsule->scale.y = 0.8f;
                capsule->scale.x = 0.8f;
                state->prize = PickGashaponPrize(save);
                state->phase = GASHAPON_PHASE_FALL;
            }
            break;
        case GASHAPON_PHASE_FALL: {
            f32 floor;

            state->capsuleSpeed = state->capsuleSpeed - 0.002f;
            g_actorTable[19]->pos.y = g_actorTable[19]->pos.y + state->capsuleSpeed;
            floor = 0.18f + state->machine->pos.y;
            if (g_actorTable[19]->pos.y <= floor) {
                g_actorTable[19]->pos.y = floor;
                state->capsuleSpeed = 0.8f * -state->capsuleSpeed;
                state->phase = GASHAPON_PHASE_BOUNCE;
            }
            break;
        }
        case GASHAPON_PHASE_BOUNCE: {
            Actor *capsule = g_actorTable[19];
            AlignedMtx44 rot33;
            AlignedMtx44 turn;
            AlignedMtx44 both;

            Mtx33ToMtx44Alt(rot33.m, capsule->rotMtx);
            RotYXZToMtx44(turn.m, -0.83775806f, 0.0f, 0.0f);
            ConcatMtx44(both.m, rot33.m, turn.m);
            Mtx44ToMtx33(both.m, capsule->rotMtx);
            state->capsuleSpeed = state->capsuleSpeed - 0.002f;
            capsule->pos.y = capsule->pos.y + state->capsuleSpeed;
            capsule->pos.z = capsule->pos.z - 0.01f;
            if (capsule->pos.y <= state->machine->pos.y) {
                capsule->pos.y = state->machine->pos.y;
                state->timer = 0.016666668f;
                state->phase = GASHAPON_PHASE_OPEN;
                g_actorTable[19]->flags |= 0x20000040;
            }
            break;
        }
        case GASHAPON_PHASE_OPEN: {
            Actor *capsule = g_actorTable[19];
            AlignedMtx44 rot33;
            AlignedMtx44 turn;
            AlignedMtx44 both;

            Mtx33ToMtx44Alt(rot33.m, capsule->rotMtx);
            RotYXZToMtx44(turn.m, -0.83775806f, 0.0f, 0.0f);
            ConcatMtx44(both.m, rot33.m, turn.m);
            Mtx44ToMtx33(both.m, capsule->rotMtx);
            state->popupY = state->popupY + 8.0f;
            state->popupScale = state->popupScale + 0.02f;
            state->timer = state->timer - 0.033333335f;
            if (state->timer <= 0.0f) {
                AlignedMtx44 identity;

                Mtx44Identity(identity.m);
                Mtx44ToMtx33(identity.m, capsule->rotMtx);
                state->popupX = 200.0f;
                state->popupY = 420.0f;
                state->unk20 = 0.5f;
                state->capsuleShown = 0;
                state->popupGoalX = 496.0f;
                state->popupGoalY = 236.0f;
                state->popupScale = 0.3f;
                state->phase = GASHAPON_PHASE_PRIZE;
                PlayUISound(0x45);
                if (g_currentSaveSlot->prizeCount < 0x32U) {
                    g_currentSaveSlot->prizeCount = g_currentSaveSlot->prizeCount + 1;
                    if (g_currentSaveSlot->prizeCount >= 0x32U) {
                        UnlockBottleCap(0x30);
                    }
                }
            }
            break;
        }
        case GASHAPON_PHASE_PRIZE:
            if (state->prize < 0x11U && GetItemPurchaseCount(save, state->prize) >= 0x63) {
                PlayUISound(0x17C);
                state->phase = GASHAPON_PHASE_FULL;
            } else if (state->pads[0]->trg & 0x300) {
                PlayUISound(0x179);
                switch (state->prize) {
                case 18:
                    save->keyProgress[1] = 1;
                    break;
                case 19:
                    save->keyProgress[2] = 1;
                    break;
                default:
                    ((u8 *) save)[state->prize + 0x1E] = ((u8 *) save)[state->prize + 0x1E] + 1;
                    break;
                }
                state->phase = GASHAPON_PHASE_IDLE;
            } else {
                state->popupX = 0.3f * (state->popupGoalX - state->popupX) + state->popupX;
                state->popupY = 0.3f * (state->popupGoalY - state->popupY) + state->popupY;
                state->popupScale = 0.3f * (1.0f - state->popupScale) + state->popupScale;
            }
            break;
        case GASHAPON_PHASE_FULL:
            if (state->pads[0]->trg & 0x300) {
                PlayUISound(0x181);
                state->phase = GASHAPON_PHASE_IDLE;
            } else {
                state->popupX = 0.3f * (state->popupGoalX - state->popupX) + state->popupX;
                state->popupY = 0.3f * (state->popupGoalY - state->popupY) + state->popupY;
                state->popupScale = 0.3f * (1.0f - state->popupScale) + state->popupScale;
            }
            break;
        default:
            if (GASHAPON_ANIM_DONE(state)) {
                state->phase = GASHAPON_PHASE_IDLE;
            }
            break;
        }

        state->scroll = state->scroll + scrollStep;
        while (state->scroll > one) {
            state->scroll = state->scroll - one;
        }
        AdvanceAnimTimerAndEvaluate(state->machine, 0.033333335f);
        TickChampionSceneFrame(g_scene, 0.033333335f);
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, 0.033333335f);
    }
}

/**
 * @note Address: 0x80072690
 * @note Size: 0x2E4
 * @note Match: 100% (TRUE)
 *
 * Draws the Gashapon panel twice, once with the texture of the actor in
 * g_actorTable[5] and once with the one in [4]; the second pass skips the
 * lever quad when the purchase result (`state` byte 0x10) is 3 and draws it
 * tinted instead. Then the player coin total, capped at 999999, goes in one
 * digit at a time from the right.
 */
void DrawGashaponPanelAndCoins(void *state_) {
    ShapeRecord *shape;
    s32 i;
    s32 coins;
    s32 x;
    s32 digits;

    shape = g_scene->shapeTable->entries[g_actorTable[5]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    DrawQuadOffsetXY(&lbl_8016C628[0], 1, 0x176, 0x1F);
    if (((u8 *) state_)[0x10] != 3) {
        DrawQuadOffsetXY(&lbl_8016C628[1], 1, 0x1B7, 0xEA);
    }
    DrawQuadOffsetXY(&lbl_8016C628[2], 1, 0x1E1, 0x114);
    DrawQuadOffsetXY(&lbl_8016C628[3], 1, 0x1B7, 0x13A);
    DrawQuadOffsetXY(&lbl_8016C628[4], 1, 0x198, 0x16E);

    shape = g_scene->shapeTable->entries[g_actorTable[4]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    DrawQuadOffsetXY(&lbl_8016C688[0], 1, 0x176, 0x1F);
    if (((u8 *) state_)[0x10] != 3) {
        DrawQuadOffsetXY(&lbl_8016C688[1], 1, 0x1B9, 0xEC);
    }
    DrawQuadOffsetXY(&lbl_8016C688[2], 1, 0x1E1, 0x114);
    DrawQuadOffsetXY(&lbl_8016C688[3], 1, 0x1B9, 0x13C);
    DrawQuadOffsetXY(&lbl_8016C688[4], 1, 0x197, 0x16E);
    if (((u8 *) state_)[0x10] == 3) {
        SetTevPresetA(1);
        DrawColoredQuadOffset(&lbl_8016C688[1], 1, 0xFFFFFF7F, 0x1B9, 0xEC);
    }
    SetTevPresetB(1);

    coins = g_currentSaveSlot->money;
    if (coins > 1000000) {
        coins = 999999;
    }
    if (coins < 10) {
        digits = 1;
    } else if (coins < 100) {
        digits = 2;
    } else if (coins < 1000) {
        digits = 3;
    } else if (coins < 10000) {
        digits = 4;
    } else if (coins < 100000) {
        digits = 5;
    } else {
        digits = 6;
    }
    x = 0x228;
    for (i = 0; i < digits; i++) {
        DrawQuadOffsetXY(&lbl_8016C688[coins % 10 + 5], 1, x, 0x181);
        coins /= 10;
        x -= 12;
    }
}

/**
 * @note Address: 0x80072974
 * @note Size: 0x39C
 * @note Match: 82.51% (fuzzy)
 *
 * Draws the Gashapon prize popup scaled by the state float at +0x24 and
 * centred on (+0x18, +0x1C): a backdrop quad, a panel quad and the prize
 * picture (the atlas entry for the prize in byte +0x12), then, through a
 * channel matrix carrying the same scale and position, the prize name and
 * its description. The channel matrix goes back to a unit scale at the end.
 *
 * NonMatching: retail keeps the address of lbl_8016C628 in a saved register for
 * the three quads (adding 0x60 and 0x110 for the second, so the second and
 * third come from lbl_8016C688 as one object with the first) and numbers the
 * float registers differently; this compile rebuilds the address each time.
 */
void DrawGashaponPrizePopup(void *state_) {
    u8 *state = (u8 *) state_;
    TexturedRect *rects = lbl_8016C628;
    AlignedMtx44 mtx;
    ShapeRecord *shape;
    f32 scale;
    f32 posX;
    f32 posY;

    shape = g_scene->shapeTable->entries[g_actorTable[5]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    scale = *(f32 *) (state + 0x24);
    posY = *(f32 *) (state + 0x1C);
    posX = *(f32 *) (state + 0x18);
    DrawQuadAtCorners(&rects[5], 1, (s32) (-128.0f * scale + posX), (s32) (-124.0f * scale + posY),
                      (s32) (128.0f * scale + posX), (s32) (124.0f * scale + posY));

    shape = g_scene->shapeTable->entries[g_actorTable[4]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    posY = *(f32 *) (state + 0x1C);
    posX = *(f32 *) (state + 0x18);
    scale = *(f32 *) (state + 0x24);
    DrawQuadAtCorners(&rects[0x17], 1, (s32) (-124.0f * scale + (f32) (s32) posX), (s32) (-120.0f * scale + (f32) (s32) posY),
                      (s32) (124.0f * scale + posX), (s32) (120.0f * scale + posY));

    shape = g_scene->shapeTable->entries[g_actorTable[7]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    posY = *(f32 *) (state + 0x1C);
    posX = *(f32 *) (state + 0x18);
    scale = *(f32 *) (state + 0x24);
    DrawQuadAtCorners(&rects[0x19 + state[0x12]], 1, (s32) (-24.0f * scale + (f32) (s32) posX),
                      (s32) (-74.0f * scale + (f32) (s32) posY), (s32) (24.0f * scale + posX),
                      (s32) (-26.0f * scale + posY));

    Mtx44Identity(mtx.m);
    mtx.m[0][0] = *(f32 *) (state + 0x24);
    mtx.m[1][1] = mtx.m[0][0];
    mtx.m[3][0] = *(f32 *) (state + 0x18);
    mtx.m[3][1] = *(f32 *) (state + 0x1C);
    SetChannelMtx(0, mtx.m);
    SetFontAtlas(0);
    DrawMultilineText(-0x5B, -0x11, 0x12, 0x18, 0, g_activeStockedItemTable[state[0x12]].name, 0xE758A5FF);
    DrawMultilineText(-0x4A, 0xB, 0x12, 0x18, 2, g_activeStockedItemTable[state[0x12]].desc, 0x7DFCFF);
    mtx.m[1][1] = 1.0f;
    mtx.m[0][0] = 1.0f;
    mtx.m[3][1] = 0.0f;
    mtx.m[3][0] = 0.0f;
    SetChannelMtx(0, mtx.m);
}

/**
 * @note Address: 0x80072D08
 * @note Size: 0x74
 * @note Match: 100.00% (fuzzy)
 *
 * GAME_STATE_GASHAPON (8)'s real exit handler: mutes the ambient sound
 * channel, clears pad slot 1's own flags, releases the state's own
 * +0x14 pool-node child (if any) via ReleasePoolNode, releases
 * the state's own +0x400 object-pool chain via
 * ReleaseObjectPoolNodes, resets the scene, frees the
 * whole state blob via Z_Free, and clears the state pointer.
 */
void ExitGashaponState(void) {
    void *child;

    SetAmbientSoundChannel(0, 0);
    ClearPadSlotFlags(1);
    child = *(void **) ((u8 *) g_gashaponState + 0x14);
    if (child != NULL) {
        ReleasePoolNode(g_scene->actorPool, child);
    }
    ReleaseObjectPoolNodes(g_scene, (u8 *) g_gashaponState + 0x400);
    ResetScene(g_scene);
    Z_Free(g_gashaponState);
    g_gashaponState = NULL;
}

/* Real 2-arg signature confirmed via game/ExitGashaponState.c's own
 * call site (called with (0, 0)); not yet independently landed. */

/**
 * @note Address: 0x80072D7C
 * @note Size: 0x2F4
 * @note Match: 97.65% (fuzzy)
 *
 * GAME_STATE_GASHAPON (8)'s real `init` handler - see game/GameStates.c's
 * own dispatch-table entry. Allocates the Gashapon state's own 0x788C-byte
 * heap blob (`Z_Malloc`, zeroed via `memset`, stored to `g_gashaponState`
 * - see game/ExitGashaponState.c's own extern comment for the shared
 * global), then runs the SAME generic per-level-entry setup sequence every
 * other Init*State function in this cluster uses (`ResetScene`,
 * `ResetFontAtlases`, `SetDvdReadMode(1)` - see game/InitVsArenaState.c/
 * game/InitVsSetupState.c's own top comments for the establishe
 * pattern), then `LoadStateScene(g_scene, &g_stateAssetTable[3], 0, 0)` -
 * the SAME shared "populate scene from template list" helper game/
 * PicwickState.c ([2]) and game/ShopState.c ([2]) call with their own
 * index into `g_stateAssetTable` (real name `g_stateAssetTable`) - Gashapon's
 * own real index here is 3 (`+0xC` == `[3]`, confirmed via direct disasm).
 *
 * `state->0x14` ("child", same field/name ExitGashaponState.c's own
 * top comment already documents) is set from `SpawnSceneModel(g_scene,
 * &g_gashpongMsfPath, &lbl_8014A2C0[0x2C])`'s return; when non-NULL, a real
 * child-init block runs: clears bits 0x68000040 of `child->0x10`, writes
 * 6 real float fields (+0x38/+0x40/+0x44/+0x4C/+0x5C/+0x64 - from a fixed
 * set of .sdata2 constants, `-0.25f` reused for both +0x44 and
 * +0x64), and ORs 0xC0000000 into `*(s32*)(child->0x74)` (a further
 * nested pointer this function only ever reaches through `child`, not
 * independently identified). Real field NAMES beyond this usage are
 * unconfirmed - kept as raw offset casts with this comment as the only
 * documentation, matching this project's established honest-first-cut
 * convention (see e.g. game/ShopState.c's own InitShopState).
 *
 * `InitObjectPoolNodes(g_scene, state + 0x400, 3)` pairs with
 * ExitGashaponState's own `ReleaseObjectPoolNodes(g_scene,
 * state + 0x400)` call - CONFIRMED exact +0x400 offset match, same
 * "Init pairs with Exit" convention game/ShopState.c's own comment
 * documents for its own +0x334 pool.
 *
 * Then, only when `g_actorTable[0]` (a render-slot handle) is set, binds
 * that slot's own texture-cache entry via `GetTextureCacheSlot` (base
 * = `g_renderState`'s own +0x1168 field, index = the texture id of the
 * render slot's shape's first primitive - the same lookup
 * DrawHolePreviewModeSelector.c's own `EnableBlendingB`/`BindTextTexture`
 * pair and this cluster's own UpdateGashaponState use) and writes a
 * computed fade-progress byte (`(s8)(255.0f * (1.0f -
 * cacheSlot->0x14))`, stored to both +3 and +0xF) plus an OR-mask on the
 * slot's own +0x1C halfword and a byte write through its own +0x20
 * pointer field - all raw offsets, real struct unconfirmed.
 *
 * Sets `state->0x10 = 1` (the Gashapon "purchase result" code this
 * cluster's own UpdateGashaponState later switches on - starts at
 * 1, i.e. no result yet) and `state->0x38` (the scrolling-background
 * pitch/offset accumulator UpdateGashaponState's own tiled-
 * background loop reads). ORs 0x18000040 into
 * `((s32*)g_actorTable[0x13])->0x10` - a 2nd, DIFFERENT render slot
 * (index 0x13/19) than the one just bound above; real purpose
 * unconfirmed.
 *
 * The remainder initializes the real "game context" pointer
 * (`*(void**)(g_scene + 0xC)`, the SAME base game/
 * SetGameContextByte0x2F0.c's own `OpSetGameContextByte0x2F0` writes
 * through - confirmed via that file's own extern comment): clears its
 * own +0x2F0 byte, calls the established 4-arg `SetVec3(dst, x, y,
 * z)` (game/SetVec3.h, TRUE 4-arg confirmed via 5+ other real
 * callers project-wide) with `x` reusing the SAME `0.0f` value
 * just stored to `state->0x38` (a genuine single-value C-level reuse,
 * not a register-allocation artifact - confirmed via disasm: the value
 * is never reloaded from `0.0f` between the 2 uses), then writes
 * 9 more float fields (+0xC/+0x10/+0x14/+0x18/+0x1C/+0x20/+0x24/+0x28/
 * +0x2C, alternating between 2 fixed constants) plus a 10th at +0x164
 * and a final `UpdateSceneViewProjection(gameContext)` call.
 *
 * Finishes with `SetSyncDvdRead()`, a fade from opaque to transparent
 * black on g_screenFadeOverlay (colors from `lbl_8014A2C0`, see
 * game/GashaponStateRodata.h),
 * clears `g_fadeState[0]`, and finally
 * `SetAmbientSoundChannel(0, 5)` (game/ExitGashaponState.c's
 * own already-confirmed 2-arg signature).
 *
 * Remaining gap: MWCC re-materializes `&lbl_8014A2C0` with a fresh
 * lis/addi at the first SpawnSceneModel call instead of keeping `tbl` live in
 * one saved register for the whole body as retail does, and the
 * message-tex-cache lookup uses indexed instead of immediate-offset
 * addressing (the same open gap as game/DrawHolePreviewModeSelector.c's
 * "entry+8").
 */
void InitGashaponState(void) {
    GashaponStateRodata *tbl = &lbl_8014A2C0;
    Scene *scene = g_scene;
    u8 *state;
    void *child;
    void *gameContext;
    f32 scrollPitch;
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;

    state = (u8 *) Z_Malloc(0x788C);
    g_gashaponState = state;
    memset(state, 0, 0x788C);

    ResetScene(scene);
    ResetFontAtlases();
    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[3], FALSE, NULL);

    *(void **) (state + 0x14) = SpawnSceneModel(scene, &g_gashpongMsfPath, tbl->name);
    child = *(void **) (state + 0x14);
    if (child != NULL) {
        s32 mask = *(s32 *) ((u8 *) child + 0x10);
        s32 *flagsField = *(s32 **) ((u8 *) child + 0x74);
        f32 v0B8 = 0.9848077f; /* same value written to both +0x44 and +0x64 below - a genuine single-value C-level reuse, matching retail's own real single-register caching (confirmed via disasm: only 1 real lfs of this constant) */

        mask &= 0x97FFFFBF;
        *(s32 *) ((u8 *) child + 0x10) = mask;
        *(f32 *) ((u8 *) child + 0x38) = -0.25f;
        *(f32 *) ((u8 *) child + 0x40) = 0.31f;
        *(f32 *) ((u8 *) child + 0x44) = v0B8;
        *(f32 *) ((u8 *) child + 0x4C) = 0.17364818f;
        *(f32 *) ((u8 *) child + 0x5C) = -0.17364818f;
        *(f32 *) ((u8 *) child + 0x64) = v0B8;
        *flagsField |= 0xC0000000;
    }

    InitObjectPoolNodes(scene, state + 0x400, 3);
    ConfigurePadRepeatState(1, 0xF, 8, 4);

    if (g_actorTable[0] != 0) {
        Actor *slotRec = g_actorTable[0];
        u16 idx = slotRec->param2;
        void *base = g_renderState.texBindingCache;
        ShapeRecord *shape = scene->shapeTable->entries[idx].shape;
        u16 texId = shape->firstPrimitive.textureId;
        void *cacheSlot = GetTextureCacheSlot(base, texId);
        f32 progress = 0.1f;
        s8 fadeByte;

        *(f32 *) ((u8 *) cacheSlot + 0x14) = progress;
        fadeByte = (s8) (255.0f * (1.0f - *(f32 *) ((u8 *) cacheSlot + 0x14)));
        *(s8 *) ((u8 *) cacheSlot + 3) = fadeByte;
        *(s8 *) ((u8 *) cacheSlot + 0xF) = fadeByte;
        *(u16 *) ((u8 *) cacheSlot + 0x1C) |= 0x10;
        *(s8 *) (*(u8 **) ((u8 *) cacheSlot + 0x20) + 4) = 3;
    }

    state[0x10] = 1;
    scrollPitch = 0.0f;
    *(f32 *) (state + 0x38) = scrollPitch;

    g_actorTable[0x13]->flags |= 0x18000040;

    *(f32 *) (state + 0x18) = 320.0f;
    *(f32 *) (state + 0x1C) = 160.0f;
    *(f32 *) (state + 0x20) = 0.2f;
    *(f32 *) (state + 0x24) = 1.0f;

    gameContext = scene->activeView;
    *(u8 *) ((u8 *) gameContext + 0x2F0) = 0;
    SetVec3(gameContext, scrollPitch, 0.5f, -1.4f);
    *(f32 *) ((u8 *) gameContext + 0x164) = 0.9599311f;
    UpdateSceneViewProjection(gameContext);
    {
        /* Retail caches BOTH of these constants in 1 register each,
         * reused 3x (v088) / 6x (v034) - confirmed via disasm (only 2
         * real lfs instructions cover all 9 stores below). */
        f32 v088 = 1.0f;
        f32 v034 = 0.0f;

        *(f32 *) ((u8 *) gameContext + 0xC) = v088;
        *(f32 *) ((u8 *) gameContext + 0x10) = v034;
        *(f32 *) ((u8 *) gameContext + 0x14) = v034;
        *(f32 *) ((u8 *) gameContext + 0x18) = v034;
        *(f32 *) ((u8 *) gameContext + 0x1C) = v088;
        *(f32 *) ((u8 *) gameContext + 0x20) = v034;
        *(f32 *) ((u8 *) gameContext + 0x24) = v034;
        *(f32 *) ((u8 *) gameContext + 0x28) = v034;
        *(f32 *) ((u8 *) gameContext + 0x2C) = v088;
    }

    SetSyncDvdRead();

    colorStart.c = tbl->fadeColorStart;
    colorEnd.c = tbl->fadeColorEnd;
    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);

    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    SetAmbientSoundChannel(0, 5);
}

/* The common prizes, rolled again until one that can be given comes up:
 * the two key items (18 and 19) only while not already owned and not
 * already one of the player's frog presets. */
static inline u8 PickCommonGashaponPrize(SaveSlotData *save) {
    u16 roll;

    for (;;) {
        roll = MTRandom();
        if (roll < 0x3333) {
            return 3;
        }
        if (roll < 0x6666) {
            return 14;
        }
        if (roll < 0x999A) {
            return 5;
        }
        if (roll < 0xCCCD) {
            if (save->keyProgress[1] == 0 && save->unk6 != 2 && save->companionPresets[0] != 2 && save->companionPresets[1] != 2) {
                return 18;
            }
        } else if (save->keyProgress[2] == 0 && save->unk6 != 3 && save->companionPresets[0] != 3 && save->companionPresets[1] != 3) {
            return 19;
        }
    }
}

/* The rare prizes, eleven roughly equal slices of the roll. */
static inline u8 PickRareGashaponPrize(void) {
    u16 roll = MTRandom();

    if (roll < 0x1746) {
        return 4;
    }
    if (roll < 0x2E8C) {
        return 6;
    }
    if (roll < 0x45D1) {
        return 7;
    }
    if (roll < 0x5D17) {
        return 8;
    }
    if (roll < 0x745D) {
        return 9;
    }
    if (roll < 0x8BA3) {
        return 11;
    }
    if (roll < 0xA2E9) {
        return 12;
    }
    if (roll < 0xBA2F) {
        return 13;
    }
    if (roll < 0xD174) {
        return 15;
    }
    if (roll < 0xE8BA) {
        return 10;
    }
    return 16;
}

/* The three most frequent prizes, a third of the roll each. */
static inline u8 PickPlainGashaponPrize(void) {
    u16 roll = MTRandom();

    if (roll < 0x5555) {
        return 0;
    }
    if (roll < 0xAAAB) {
        return 1;
    }
    return 2;
}

/**
 * @note Address: 0x80073070
 * @note Size: 0x4C0
 *
 * Picks the prize (0-19) a gashapon capsule holds. A first roll chooses the
 * kind: the common prizes, the rare ones or the plain ones, with the
 * common and rare shares shifting as the save's `progress` grows (below 6,
 * below 12, then beyond).
 */
u8 PickGashaponPrize(SaveSlotData *save) {
    u16 roll = MTRandom();

    if (save->progress < 6) {
        if (roll < 0xCCD) {
            return PickCommonGashaponPrize(save);
        }
        if (roll < 0x4000) {
            return PickRareGashaponPrize();
        }
    } else if (save->progress < 12) {
        if (roll < 0x199A) {
            return PickCommonGashaponPrize(save);
        }
        if (roll < 0xA666) {
            return PickRareGashaponPrize();
        }
    } else {
        if (roll < 0x2666) {
            return PickCommonGashaponPrize(save);
        }
        if (roll < 0xC000) {
            return PickRareGashaponPrize();
        }
    }
    return PickPlainGashaponPrize();
}
