#include <dolphin/types.h>
#include <string.h>
#include <game/KeroVM.h>
#include "game/GameState.h"
#include "game/SaveSlotState.h"
#include "game/NewGameSetup.h"
#include "game/GetStrokePlayGrade.h"
#include "game/StrokePlayThrowKind.h"
#include "game/InitTargetLockState.h"
#include "game/OpStartChampionOrStrokePlayPreset.h"
#include "game/OpCheckMusicEnabled.h"
#include "game/OpSetStrokePlayThrowKind.h"
#include "game/OpStartNewGameSetup.h"
#include "game/OpStartNewGameSetupWithSeed.h"
#include "game/OpInitTargetLockState.h"
#include "game/OpUnlockByte0x156.h"
#include "game/OpGetStrokePlayGrade.h"
#include "game/OpGetStrokePlayThrowKind.h"


/**
 * @note Address: 0x8002A358
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns the stroke-play result code (0-3) for case stack[-1]
 * (GetStrokePlayGrade).
 */
void OpGetStrokePlayGrade(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = GetStrokePlayGrade(stack[-1]);
}

/**
 * @note Address: 0x8002A38C
 * @note Size: 0x30
 *
 * Returns the pending stroke-play throw kind (GetStrokePlayThrowKind).
 */
void OpGetStrokePlayThrowKind(KeroFiber *dest, void *stack) {
    dest->result = GetStrokePlayThrowKind();
}

/**
 * @note Address: 0x8002A3BC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Sets the pending stroke-play throw kind to stack[-1]
 * (SetStrokePlayThrowKind).
 */
void OpSetStrokePlayThrowKind(KeroFiber *unused, void *ctx) {
    SetStrokePlayThrowKind(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A3E0
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Returns g_strokePlaySelected, the preset
 * OpStartChampionOrStrokePlayPreset last started.
 */
void OpUnlockByte0x156(KeroFiber *dest, void *stack) {
    extern u8 g_strokePlaySelected;

    dest->result = g_strokePlaySelected;
}

/**
 * @note Address: 0x8002A3EC
 * @note Size: 0x284
 * @note Match: 97.80% (fuzzy)
 *
 * Starts tutorial preset stack[-1] (stored in g_strokePlaySelected): sets
 * up a two-player g_levelTransitionParams on course 0x1D (the tutorial)
 * with exit reason 7, the preset choosing mode0 and which player slot is
 * the computer opponent; g_pendingPlayMode is 2 for a nonzero preset, else
 * 0. Copies the save slot's controller type to both players, clears its
 * courseHole and requests GAME_STATE_NOW_LOADING.
 *
 * For a preset above 10 `flag` is left uninitialized, as in retail.
 *
 * NonMatching: register allocation through the shared tail (retail keeps
 * g_currentSaveSlot in another callee-saved register).
 */
void OpStartChampionOrStrokePlayPreset(KeroFiber *record, void *stack) {
    extern u8 g_strokePlaySelected;
    s32 flag;
    u8 controllerType;

    g_strokePlaySelected = (u8) ((s32 *) stack)[-1];
    g_levelTransitionParams.flags = 1;
    g_levelTransitionParams.playerCount = 2;
    memset(g_levelTransitionParams.players, 0, sizeof(g_levelTransitionParams.players));

    g_pendingPlayMode = (g_strokePlaySelected != 0) ? 2 : 0;

    if (g_strokePlaySelected <= 10) {
        switch (g_strokePlaySelected) {
        case 0:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 1:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 2:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 3:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 4:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 1;
            break;
        case 5:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 6:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 7:
            flag = 1;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 8:
            flag = 0;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        case 9:
            flag = 0;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 1;
            break;
        case 10:
            flag = 0;
            g_levelTransitionParams.mode1 = 2;
            g_levelTransitionParams.mode0 = 0;
            break;
        }
    }

    {
        /* players[flag ^ 1] is the computer opponent, players[flag] the player on pad 0. */
        g_pendingStageIndex = 0x1D;
        g_levelTransitionParams.players[flag ^ 1].id = 1;
        g_levelTransitionParams.players[flag ^ 1].field2 = 1;
        g_levelTransitionParams.players[flag ^ 1].padSlot = -1;
        g_levelTransitionParams.players[flag ^ 1].stockedItems[0] = 1;
        g_levelTransitionParams.players[flag ^ 1].stockedItems[1] = 5;
        g_levelTransitionParams.players[flag].id = 0;
        g_levelTransitionParams.players[flag].field2 = 0;
        g_levelTransitionParams.players[flag].padSlot = 0;

        g_levelTransitionParams.players[1].unk1 = 0;
        g_levelTransitionParams.players[0].unk1 = 0;
        g_levelTransitionParams.players[1].unk9 = 0;
        g_levelTransitionParams.players[0].unk9 = 0;
        g_levelTransitionParams.players[1].score = 0;
        g_levelTransitionParams.players[0].score = 0;
        g_levelTransitionParams.rank[3] = -1;
        g_levelTransitionParams.rank[2] = -1;
        g_levelTransitionParams.rank[1] = -1;
        g_levelTransitionParams.rank[0] = -1;
        g_levelTransitionParams.courseIndex = 0x1D; /* the tutorial course */
        g_levelTransitionParams.exitReason = 7;

        controllerType = g_currentSaveSlot->controllerType;
        g_levelTransitionParams.players[1].fieldA = controllerType;
        g_levelTransitionParams.players[0].fieldA = controllerType;
        g_currentSaveSlot->courseHole = 0;

        g_nextGameStateIndex = GAME_STATE_NOW_LOADING;
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    }
}

/**
 * @note Address: 0x8002A670
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Runs the next attract-mode setup step (StartNewGameSetup); the result is
 * 0 once all steps are done.
 */
void OpStartNewGameSetup(KeroFiber *dest, void *stack) {

    dest->result = StartNewGameSetup();
}

/**
 * @note Address: 0x8002A6A0
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Picks a random world and course order for the attract-mode demo
 * (SeedNewGameRandomOrder), then runs StartNewGameSetup; the result is its
 * return.
 */
void OpStartNewGameSetupWithSeed(KeroFiber *dest, void *stack) {

    SeedNewGameRandomOrder();
    dest->result = StartNewGameSetup();
}

/**
 * @note Address: 0x8002A6D4
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Makes actor stack[-2] a code 0x3C target lock on actor stack[-1]
 * (InitTargetLockState).
 */
void OpInitTargetLockState(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    InitTargetLockState((void *) stack[-2], (void *) stack[-1]);
}

/**
 * @note Address: 0x8002A6FC
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Returns 1 if the save slot's bgmVolume is nonzero, else 0.
 */
void OpCheckMusicEnabled(KeroFiber *dest, void *stack) {
    dest->result = (g_currentSaveSlot->bgmVolume != 0);
}

/* Padding after the switch table; kept here so the next split starts 8-byte aligned. */
u32 gap_05_80167D44_data[1] = {
    0x00000000,
};
