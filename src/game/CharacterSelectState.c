#include <dolphin/types.h>
#include <string.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/CharacterSelectState.h"
#include "game/PlayUISound.h"
#include "game/MTRandom.h"
#include "game/AdvanceGrowState.h"
#include "game/fn_800AD144.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/fn_800BB260.h"
#include "game/fn_800BC7EC.h"
#include "game/fn_800BC618.h"
#include "game/fn_800BFC14.h"
#include "game/fn_800BB594.h"
#include "game/fn_800BC998.h"
#include "game/fn_800BB32C.h"
#include "game/fn_800BC8B8.h"
#include "game/fn_8013FD1C.h"
#include "game/fn_8013F0F0.h"
#include "game/fn_80140A30.h"
#include "game/fn_800AD458.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/UpdateFadeState.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawQuad.h"
#include "game/game.h"
#include "game/fn_801400A0.h"
#include "game/GameHeap.h"
#include "game/RenderPipelineState.h"
#include "game/AmbientSoundChannel.h"
#include "m2c_macros.h"

extern void fn_80043F9C(void *state, void *actorManager, void *slotRec, f32 a, f32 b); /* still-unclaimed neighbor - real 5-arg signature confirmed via this call site only */
extern PadSlot *g_padStatus;
extern u8 g_levelTransitionParams[0xAC]; /* see include/game/GameState.h's own declaration */
extern f32 lbl_8029E540; /* 0.5 */
extern f32 lbl_8029E544; /* 8.0 */
extern f32 lbl_8029E548; /* 255.0 */
extern f32 lbl_8029E54C; /* 1.0 */
extern f32 lbl_8029E55C; /* value unconfirmed, shared with lbl_8029E560 group */
extern f32 lbl_8029E560; /* -1.0 */
extern f32 lbl_8029E564; /* 0.033333335, 1/30 */
extern f32 lbl_8029E568; /* 37.699112, 12*pi - highlightPulsePhase wrap bound */

typedef s32 (*CharacterSelectPhaseFn)(CharacterSelectState *state, s32 trgOr, s32 heldOr, f32 dt);

extern CharacterSelectPhaseFn lbl_8029BD58[2]; /* real 2-entry phase-handler table: [0]=fn_80084370 (main selection screen, 0x80084370, size 0x620), [1]=fn_80084260 (a much smaller confirm/exit screen, 0x80084260, size 0x110) - both confirmed via a direct .sdata relocation read against retail (orig/GKREB2/sys/main.dol @0x8029BD58), neither independently decompiled (out of this pass's scope). NOTE: an earlier pass called phase 0 "the main carousel" based on the wrapping highlightPulsePhase angle below - that inference does NOT hold up (see that field's own comment); phase 0's real visual behavior is UNCONFIRMED until it's actually decompiled, don't assume a rotating/carousel UI. */
extern void fn_80083E94(CharacterSelectState *state, s32 actorManager, f32 dt); /* still-unclaimed neighbor in the same auto blob (0x80083E94) - called unconditionally every Update; real 3-arg signature confirmed via this call site */
extern void *lbl_8029C0A8; /* the real CharacterSelectState blob pointer - see game/OSInternalStateGap1a.c's own placeholder reservation */
extern void *lbl_8029BC60; /* CharacterSelectState's own DVD asset table entry (distinct from game/ResultsState.c's lbl_8029BC64 and game/MaybeLoadSongBank.c's lbl_8029BC7C, same neighborhood) */
extern void *lbl_80167448[]; /* g_levelAssetTable, see game/LevelState.c's own extern comment */
extern s32 g_actorManager;
extern s32 lbl_80262AD8[]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */
extern u8 lbl_802624E0[0x40];
extern u8 lbl_80262520[0xA0]; /* shared ambient "grow state" progress-bar widget */
extern TexturedRect lbl_8016D8E0[4]; /* highlight-pulse quad set for the selection screen (0x40 bytes / sizeof(TexturedRect) == 4) - a real 2D screen-space quad type, NOT evidence of a 3D rotating carousel */
extern TexturedRect lbl_8016D920;    /* single confirm-panel quad */
extern s8 g_frameTimeNeedsReset;
extern s32 lbl_8014A9A0[4]; /* real rodata source array for fn_801400A0's own 2nd threshold-group argument */
extern s32 lbl_8014A9B0[4]; /* real rodata source array for fn_801400A0's own 1st threshold-group argument */

/* Real per-call-site 4-arg shape of MaybeFlushMessageTextureCacheEntry, as
 * used by MaybeInitCharacterSelectState below - differs from
 * include/game/FlushMessageTextureCacheEntry.h's own established 3-arg
 * (entry, value, flags) signature used by every OTHER known caller; ground-
 * truth disasm here confirms a real 4th argument (a byte COUNT computed as
 * `nextOffset - offset`, inserted between `value` and `flags`) that the
 * existing header's other call sites don't pass. Declared locally rather
 * than changing the shared header (which would need re-verifying every
 * other already-landed caller). */
extern void MaybeFlushMessageTextureCacheEntry(void *entry, void *value, s32 count, s32 flags);

/* See game/CharacterSelectState.h for the real Init/Update/Exit writeup
 * and the CharacterSelectState struct's own field-by-field evidence. */
void MaybeInitCharacterSelectState(void *gameStates, s32 prevState, s32 initFlag, s32 stateIndex) {
    s32 actorManager = g_actorManager;
    CharacterSelectState *state;
    s32 sizeOut;
    void *asset;

    state = (CharacterSelectState *) GameHeapAlloc(sizeof(CharacterSelectState));
    lbl_8029C0A8 = state;
    memset(state, 0, sizeof(CharacterSelectState));
    state->phase = 0;

    MaybeResetActorManager((void *) actorManager);
    ResetFontAtlases();
    fn_800BB260();
    fn_800BC7EC();
    SetDvdReadMode(1);
    fn_800AD458((void *) actorManager, lbl_80167448, 0, 0);

    asset = LoadDvdAssetEntry(&lbl_8029BC60, &sizeOut);
    if (asset != NULL) {
        u8 *base = (u8 *) asset;
        s32 off0 = *(s32 *) (base + 8);
        s32 off1 = *(s32 *) (base + 0xC);
        s32 off2 = *(s32 *) (base + 0x10);
        MaybeFlushMessageTextureCacheEntry(state->texCacheEntry16C, base + off0, off1 - off0, 0x530);
        MaybeFlushMessageTextureCacheEntry(state->texCacheEntry178, base + off1, off2 - off1, 0x530);
    }
    state->dvdAssetEntry = asset;

    /* Real shape of actorManager->+0xC and lbl_80262AD8[0]/[2]'s own
     * pointed-to records NOT independently confirmed - raw offset casts
     * flagged honestly rather than guessed field names (same precedent as
     * game/LevelStateUpdateSuddenDeath.c's own analogous slotRec block). */
    *(u8 *) (*(u8 **) ((u8 *) actorManager + 0xC) + 0x2F0) = 0;
    {
        u8 *slot0 = (u8 *) lbl_80262AD8[0];
        u8 *slot2 = (u8 *) lbl_80262AD8[2];
        *(s32 *) (slot0 + 0x10) |= (s32) (0x20000000 | 0x40);
        *(f32 *) (slot2 + 0x44) = lbl_8029E560;
        *(f32 *) (slot2 + 0x48) = lbl_8029E55C;
        *(f32 *) (slot2 + 0x4C) = lbl_8029E55C;
        *(f32 *) (slot2 + 0x50) = lbl_8029E55C;
        *(f32 *) (slot2 + 0x54) = lbl_8029E54C;
        *(f32 *) (slot2 + 0x58) = lbl_8029E55C;
        *(f32 *) (slot2 + 0x5C) = lbl_8029E55C;
        *(f32 *) (slot2 + 0x60) = lbl_8029E55C;
        *(f32 *) (slot2 + 0x64) = lbl_8029E560;
        fn_80043F9C(state, (void *) actorManager, slot2, lbl_8029E55C, lbl_8029E560);
    }

    SetSyncDvdRead();
    g_levelTransitionParams[0x94] = 0xFF; /* real store is a byte -1, not a word - see game/ActorEventHandlerCluster_8002A358.c's own +0x94/+0x95 field notes */
    g_levelTransitionParams[0x95] = 0xFF;
    *(u16 *) (g_levelTransitionParams + 0x96) = 1; /* real store is a halfword, matches this field's already-documented "+0x96 flag bit" role */

    {
        s32 groupB[4]; /* real source: lbl_8014A9A0 */
        s32 groupA[4]; /* real source: lbl_8014A9B0 */
        groupB[0] = lbl_8014A9A0[0];
        groupB[1] = lbl_8014A9A0[1];
        groupB[2] = lbl_8014A9A0[2];
        groupB[3] = lbl_8014A9A0[3];
        groupA[0] = lbl_8014A9B0[0];
        groupA[1] = lbl_8014A9B0[1];
        groupA[2] = lbl_8014A9B0[2];
        groupA[3] = lbl_8014A9B0[3];
        fn_801400A0(lbl_80262520, 1, groupB, groupA,
            lbl_8014A9B0[2], lbl_8014A9B0[1], lbl_8014A9B0[0], (void *) lbl_8014A9A0[3],
            lbl_8029E54C, lbl_8029E540);
    }

    g_frameTimeNeedsReset = 1;
    lbl_80262520[3] |= 1;
    lbl_802624E0[0] = 0;
}

/* See game/CharacterSelectState.h for the full writeup. */
void MaybeUpdateCharacterSelectState(s32 elapsedFrames) {
    CharacterSelectState *state = (CharacterSelectState *) lbl_8029C0A8;
    s32 actorManager = g_actorManager;
    s32 tick;
    s32 newPhase;

    state->highlightPulsePhase += (f32) elapsedFrames * lbl_8029E564;
    if (state->highlightPulsePhase > lbl_8029E568) {
        state->highlightPulsePhase -= lbl_8029E568;
    }

    for (tick = 0; tick < elapsedFrames; tick++) {
        s32 input;
        s32 heldOr;
        s32 i;
        u8 *rec;

        if (tick > 0) {
            state->pads[0] = UpdatePadSystem(0);
        } else {
            state->pads[0] = g_padStatus;
        }
        state->pads[1] = UpdatePadSystem(1);
        state->pads[2] = UpdatePadSystem(2);
        state->pads[3] = UpdatePadSystem(3);

        /* OR together every active player's own `trg` (and, separately,
         * `held`) bits - real per-record shape of g_levelTransitionParams'
         * own stride-0x24 player array not independently confirmed, raw
         * offset casts flagged honestly (same as
         * game/UpdateVsArenaSetupState.c's own per-player record
         * accesses). */
        input = 0;
        heldOr = 0;
        rec = g_levelTransitionParams;
        for (i = 0; i < (s8) g_levelTransitionParams[2]; i++) {
            s8 padSlot = (s8) rec[0xC];
            if (padSlot >= 0) {
                input |= state->pads[(u32) padSlot]->trg;
                heldOr |= state->pads[(u32) padSlot]->held;
            }
            rec += 0x24;
        }

        /* Real 3rd argument here is `heldOr` - a genuinely dead-but-still-
         * resident register value (r5, last written by the loop above)
         * that retail's own compile happens to leave live across this
         * indirect call, NOT a table-pointer as a naive reading of the
         * call site might suggest. Neither phase handler (fn_80084370/
         * fn_80084260) is independently decompiled, so whether they
         * actually consume it is unconfirmed - kept faithful to the real
         * register content regardless, per this project's own convention
         * for coincidentally-live argument registers (see
         * game/fn_80140A30.h's own comment for the same class of finding). */
        newPhase = lbl_8029BD58[state->phase](state, input, heldOr, lbl_8029E564);
        if (newPhase >= 0 && newPhase != state->phase) {
            state->prevPhase = state->phase;
            state->phase = (u8) newPhase;
            state->unk2 = 0;
            state->unk154 = 0;
        }

        if (state->unk154 != 0) {
            if (state->helpOverlayHandle == 0) {
                state->helpOverlayHandle = (u32) fn_800BFC14(4, -1, (u32) state->texCacheEntry178);
            }
        } else if (state->helpOverlayHandle != 0) {
            fn_800BC618((void *) state->helpOverlayHandle);
            state->helpOverlayHandle = 0;
        }

        fn_800AD144(actorManager, lbl_8029E564);
        fn_800BB594(input, lbl_8029E564);
        fn_800BC998(input, lbl_8029E564);
        if (lbl_80262520[0] != 0) {
            MaybeAdvanceGrowState(lbl_80262520, lbl_8029E564);
        }
        if (lbl_802624E0[0] != 0) {
            MaybeUpdateFadeState(lbl_802624E0, lbl_8029E564);
        }
    }

    MaybeResetTextWindows();
    fn_80083E94(state, actorManager, lbl_8029E564);
    MaybeSetTextRenderState();

    {
        f32 blend = (lbl_8029E540 * fn_80140A30(lbl_8029E544 * state->highlightPulsePhase, lbl_8029E564)) + lbl_8029E540;
        u32 tint = ((u32) (s32) (lbl_8029E548 * blend) & 0xFF) | 0xFFFF0000;

        BindTextTexture((s32) state->texId174);
        MaybeResetTevStage(0);
        MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
        MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        MaybeSetSlotOption(0, 4, 4);
        MaybeSetSlotOption(0, 5, 2);
        MaybeSetSlotOption(0, 6, 0);
        MaybeFlushChannelState();

        if (!(*(u16 *) (g_levelTransitionParams + 0x96) & 1)) {
            DrawColoredQuad(&lbl_8016D8E0[0], 1, (u32) -1);
            DrawColoredQuad(&lbl_8016D8E0[3], 1, tint);
        } else {
            DrawColoredQuad(&lbl_8016D8E0[1], 1, (u32) -1);
            DrawColoredQuad(&lbl_8016D8E0[2], 1, tint);
        }
    }

    BindTextTexture((s32) state->texId180);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeFlushChannelState();
    DrawQuad(&lbl_8016D920, 1);

    fn_800BB32C();
    fn_800BC8B8();
    if (lbl_80262520[0] != 0) {
        fn_8013FD1C(lbl_80262520);
    }
    if (lbl_802624E0[0] != 0) {
        fn_8013F0F0();
    }
    MaybeRestoreRenderState();
    MaybeFinishFrameCopy();
}

/* See game/CharacterSelectState.h for the full writeup. */
void MaybeExitCharacterSelectState(void) {
    CharacterSelectState *state = (CharacterSelectState *) lbl_8029C0A8;

    MaybeSetAmbientSoundChannel(0, 0);
    if (state->helpOverlayHandle != 0) {
        fn_800BC618((void *) state->helpOverlayHandle);
    }
    if (state->dvdAssetEntry != NULL) {
        GameHeapFree(state->dvdAssetEntry);
        state->dvdAssetEntry = NULL;
    }
    fn_800BB260();
    fn_800BC7EC();
    MaybeResetActorManager((void *) g_actorManager);
    GameHeapFree(state);
    lbl_8029C0A8 = NULL;
}
