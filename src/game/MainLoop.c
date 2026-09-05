#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/pad.h>
#include <dolphin/vi.h>
#include <string.h>
#include "game/game.h"
#include "game/GameSettings.h"
#include "game/GetLanguage.h"
#include "game/Message.h"
#include "game/GameState.h"
#include "game/SoundEngineState.h"
#include "game/RenderPipelineState.h"
#include "game/GameSystem.h"
#include "game/GameBoot.h"
#include "game/MaybeInitTextStringData.h"
#include "game/SeedRandomState.h"
#include "game/InitActorManager.h"
#include "game/fn_800AE6E0.h"
#include "game/fn_800CBC44.h"
#include "game/fn_800CCF94.h"
#include "game/MTRandom.h"

extern u32 g_retraceCount;
extern u32 g_frameStartRetraceCount;
extern BOOL g_resetInProgress;
extern BOOL g_resetButtonPressed;
extern BOOL g_resetHandled;


/* real Mersenne Twister RNG, see game/MTRandom.c - ticked once per frame here (result discarded) to keep advancing regardless of whether anything explicitly requests a random value */
 /* self-contained delay/counter state machine, never reads its would-be argument register - see this file's own investigation */

extern PadSlot* g_padStatus;
extern void* lbl_8029C03C; /* real role unconfirmed - InitSoundEngineState.c's own comment guesses "counter/flag", but this file's later `!= NULL` check + `+0x78` dereference looks like a genuine, unrelated pointer; not reconciled */
extern s32 lbl_8029C044;
extern s32 lbl_8029C048;
extern s32 g_useSyncDvdRead;
extern s32 lbl_8029C06C;
extern s32 g_actorManager;
extern u32 lbl_8029C078;
extern s8 lbl_8029C07C;
extern s8 lbl_8029C07D;
extern s8 lbl_8029C07E;
extern f32 lbl_8029C8AC;

/* Real per-frame game loop, called once from main() after GameInit(). Drives
 * the top-level game-state machine (g_gameStates, see GameState.h): each
 * state's `update` function pointer is called once per real frame (the
 * two different call shapes below - (elapsed, self) vs (avg, byteOffset,
 * signBit, elapsed+1) - are both confirmed via disasm, but their real
 * purpose/whichever field selects between them (lbl_8029C06C) is not yet
 * understood). Re-verified byte-for-byte against retail disasm 2026-09-04:
 * the else-branch `byteOffset` arg is a plain `g_gameStateIndex * sizeof(
 * GameStateEntry)` (a `mulli`), NOT a pointer-subtraction from a shared
 * `stateEntry` local - retail recomputes `&g_gameStates[g_gameStateIndex]`
 * independently in each branch/call site (own `lis`/`addi` pair each time,
 * confirmed via separate relocation entries at each site), so there is no
 * real cached `stateEntry` variable in the source at all; each of the 4
 * call sites (`init` x2, `update` x2, `exit`) writes out its own array
 * subscript inline. A state requests a transition by setting bit 0x1000 of
 * g_gameStateFlags; MainLoop then calls the old state's `exit`, advances
 * g_gameStateIndex to g_nextGameStateIndex, and calls the new state's
 * `init`. */
void MainLoop(void) {
    s16 soundModeOffset;
    s32 elapsed;
    s32 accumTicks;
    s32 loopCount;
    s32 remCount;
    u32 avgTicks;
    u32 signBit;
    u32 byteOffset;
    PadSlot* padStatus;

    g_resetInProgress = 0;
    g_resetButtonPressed = 0;
    g_resetHandled = 0;

    soundModeOffset = (OSGetSoundMode() != 0) + 4;
    g_gameSettings.bgmVolume = 3;
    *(s16*) &g_gameSettings.soundModeOffset = soundModeOffset;
    g_gameSettings.seVolume = 3;
    g_gameSettings.controllerType = 0;
    MaybeResetLanguageToDefault();

    fn_800CCF94();
    g_useSyncDvdRead = 0;
    lbl_8029C048 = 0;
    lbl_8029C06C = 0;
    lbl_8029C03C = NULL;
    g_soundEngineState = 0;
    memset(g_levelTransitionParams, 0, 0xAC);
    MaybeSeedRandomState(0x12B9B0A1);
    MaybeInitTextStringData();
    fn_800AE6E0();
    g_actorManager = (s32) InitActorManager();
    MaybeRunBootSequence();

    g_retraceCount = 0;
    g_frameStartRetraceCount = 0;
    accumTicks = 0;
    lbl_8029C07E = 1;
    lbl_8029C044 = 0;
    lbl_8029C07C = 0;
    lbl_8029C07D = 0;
    g_prevGameStateIndex = -1;
    g_gameStateIndex = GAME_STATE_LOADING;
    ((void (*)(void*, s32, s32, s32)) g_gameStates[g_gameStateIndex].init)(&g_gameStates[0], -1, 1, g_gameStateIndex);
    lbl_8029C078 = 0;

    for (;;) {
        if (g_resetButtonPressed) {
            if (!OSGetResetButtonState() && !g_resetHandled) {
                VISetBlack(TRUE);
                VIFlush();
                VIWaitForRetrace();
                OSResetSystem(0, 0, 0);
            }
        } else if (OSGetResetButtonState()) {
            g_resetButtonPressed = 1;
        }

        if (lbl_8029C048 == 0) {
            MaybeSetTextTarget(3, lbl_8029C8AC, lbl_8029C044);
        }

        MTRandomSmall();

        elapsed = g_retraceCount - g_frameStartRetraceCount;

        if (lbl_8029C03C != NULL) {
            accumTicks += elapsed;
            avgTicks = (u32) accumTicks / 60;
            if (accumTicks >= 0x3C) {
                loopCount = avgTicks / 8;
                remCount = avgTicks & 7;
                accumTicks += avgTicks * -0x3C;
                while (loopCount != 0) {
                    *(s32*) ((u8*) lbl_8029C03C + 0x78) += 1;
                    loopCount--;
                }
                if (remCount == 0) {
                    remCount = 8;
                }
                while (remCount != 0) {
                    *(s32*) ((u8*) lbl_8029C03C + 0x78) += 1;
                    remCount--;
                }
            }
        }

        if (elapsed > 0xA || lbl_8029C07E) {
            lbl_8029C07E = 0;
            elapsed = 1;
        }
        g_frameStartRetraceCount = g_retraceCount;

        padStatus = UpdatePadSystem(0);
        g_padStatus = padStatus;

        if ((padStatus->held & (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B))
            == (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B)) {
            if (g_gameStateIndex != GAME_STATE_LOADING && g_gameStateIndex != GAME_STATE_CHAMPION) {
                lbl_8029C078 += elapsed;
                if (lbl_8029C078 >= 0x1E) {
                    g_resetButtonPressed = 1;
                }
            }
        } else {
            lbl_8029C078 = 0;
        }

        if (lbl_8029C048 == 0) {
            if (lbl_8029C06C != 0) {
                ((void (*)(s32, void*)) g_gameStates[g_gameStateIndex].update)(elapsed, &g_gameStates[g_gameStateIndex]);
            } else {
                signBit = ((u32) elapsed + 1) >> 31;
                byteOffset = g_gameStateIndex * sizeof(GameStateEntry);
                ((void (*)(s32, u32, u32, u32)) g_gameStates[g_gameStateIndex].update)(
                    (s32) (signBit + elapsed + 1) >> 1, byteOffset, signBit, elapsed + 1);
            }

            fn_800CBC44();

            if ((g_gameStateFlags & 0xF000) && (g_gameStateFlags & 0x1000)) {
                g_prevGameStateIndex = g_gameStateIndex;
                ((void (*)(void*, s16)) g_gameStates[g_gameStateIndex].exit)(&g_gameStates[g_gameStateIndex], g_gameStateIndex);
                g_gameStateIndex = g_nextGameStateIndex;
                if (g_nextGameStateIndex >= 0) {
                    ((void (*)(void*)) g_gameStates[g_nextGameStateIndex].init)(&g_gameStates[0]);
                }
                g_gameStateFlags &= ~0x1000;
            }
        }

        if (lbl_8029C048 == 0) {
            if (lbl_8029C06C == 0 && VIGetNextField() == 1) {
                VIWaitForRetrace();
            }
            do {
                g_retraceCount = VIGetRetraceCount();
            } while (g_retraceCount == g_frameStartRetraceCount);
            MaybeSwapFrameBuffer();
            g_retraceCount = VIGetRetraceCount();
        } else {
            MaybeShowDiscErrorMessage(-1);
            do {
                g_retraceCount = VIGetRetraceCount();
            } while (g_retraceCount == g_frameStartRetraceCount);
            g_retraceCount = VIGetRetraceCount();
        }
    }
}
