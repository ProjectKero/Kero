#include <dolphin/types.h>
#include <game/GameState.h>
#include "game/ExitNowLoadingState.h"
#include "game/InitNowLoadingState.h"
#include "game/UpdateNowLoadingState.h"

u8 g_pendingPlayMode;

/**
 * @note Address: 0x80022CBC
 * @note Size: 0xE4
 *
 * Routes to whatever was queued before entering this state: by
 * g_pendingStageIndex to the world hub (0), the save screen (7) or the
 * results (0x20-0x24), and for a course (8 and up) by g_pendingPlayMode
 * to attract mode, Stroke Play or Champion. It reads no input.
 */
void UpdateNowLoadingState(s32 elapsedFrames) {

    switch (g_pendingStageIndex) {
    case 0:
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
        return;
    case 7:
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_SAVE_SCREEN;
        return;
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_RESULTS;
        return;
    }
    if (g_pendingStageIndex >= 8) {
        switch (g_pendingPlayMode) {
        case 1:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_ATTRACT_MODE;
            break;
        case 2:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_STROKE_PLAY;
            break;
        default:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_CHAMPION;
            break;
        }
    }
}

/**
 * @note Address: 0x80022DA0
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Resets g_pendingPlayMode (the logo-state routing byte UpdateNowLoadingState
 * reads, see its own comment above) to 0.
 */
void ExitNowLoadingState(void) {

    g_pendingPlayMode = 0;
}

/**
 * @note Address: 0x80022DAC
 * @note Size: 0x4
 *
 * Init for game state 1, a no-op. The state draws nothing and waits for
 * nothing: UpdateNowLoadingState routes to the queued destination on its first
 * tick.
 */
void InitNowLoadingState(void) {
}
