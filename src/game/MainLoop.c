#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <string.h>
#include "game/game.h"
#include "game/Message.h"
#include "game/GameState.h"
#include "game/UIMessageUpdate.h"
#include "game/GameSystem.h"

extern u32 g_retraceCount;
extern u32 g_frameStartRetraceCount;
extern BOOL g_resetInProgress;
extern BOOL g_resetButtonPressed;
extern BOOL g_resetHandled;

extern void MaybeInitTextStringData(void);

/* real names/purposes unconfirmed - see MainLoop.c's own investigation */
extern void fn_80023928(void); /* real body (game/sweep/sweep_8002391C.c) takes no args - ignores the r3/r4/r5 setup real callers leave live before this K&R-style call, same pattern as MaybeSetSlotOption/MaybeSetChannelParams elsewhere this session */
extern void fn_800CCF94(void);
extern void MaybeSeedRandomState(u32 seed);
extern void fn_800AE6E0(void);
extern s32 fn_800AD8F8(void);
extern void MaybeRunBootSequence(void);
extern u32 MTRandomSmall(void); /* real Mersenne Twister RNG, see game/MTRandom.c - ticked once per frame here (result discarded) to keep advancing regardless of whether anything explicitly requests a random value */
extern void fn_800CBC44(void); /* self-contained delay/counter state machine, never reads its would-be argument register - see this file's own investigation */

/* Real per-language message-language-code lookup table entry, size 5,
 * confirmed via disasm shape (2-byte s16 duration, 3 bytes of per-language
 * override flags) - fields beyond [0] are unconfirmed/unnamed. */
extern u8 lbl_8029C060[5];

extern PadSlot* lbl_8029C02C;
extern s32 lbl_8029C038;
extern void* lbl_8029C03C;
extern s32 lbl_8029C044;
extern s32 lbl_8029C048;
extern s32 g_useSyncDvdRead;
extern s32 lbl_8029C06C;
extern s32 lbl_8029C074;
extern u32 lbl_8029C078;
extern s8 lbl_8029C07C;
extern s8 lbl_8029C07D;
extern u8 lbl_8029C07E;
extern f32 lbl_8029C8AC;

extern s16 g_gameStateIndex;
extern s32 g_gameStateFlags;
extern s16 g_nextGameStateIndex;
extern s16 g_prevGameStateIndex;

/* Real per-frame game loop, called once from main() after GameInit(). Drives
 * the top-level game-state machine (g_gameStates, see GameState.h): each
 * state's `update` function pointer is called once per real frame (the
 * two different call shapes below - (elapsed, self) vs (avg, byteOffset,
 * signBit, elapsed+1) - are both confirmed via disasm, but their real
 * purpose/whichever field selects between them (lbl_8029C06C) is not yet
 * understood). A state requests a transition by setting bit 0x1000 of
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
    void* stateEntry;

    g_resetInProgress = 0;
    g_resetButtonPressed = 0;
    g_resetHandled = 0;

    soundModeOffset = (OSGetSoundMode() != 0) + 4;
    lbl_8029C060[2] = 3;
    *(s16*) lbl_8029C060 = soundModeOffset;
    lbl_8029C060[3] = 3;
    lbl_8029C060[4] = 0;
    fn_80023928();

    fn_800CCF94();
    g_useSyncDvdRead = 0;
    lbl_8029C048 = 0;
    lbl_8029C06C = 0;
    lbl_8029C03C = NULL;
    lbl_8029C038 = 0;
    memset(g_levelTransitionParams, 0, 0xAC);
    MaybeSeedRandomState(0x12B9B0A1);
    MaybeInitTextStringData();
    fn_800AE6E0();
    lbl_8029C074 = fn_800AD8F8();
    MaybeRunBootSequence();

    g_retraceCount = 0;
    g_frameStartRetraceCount = 0;
    accumTicks = 0;
    lbl_8029C07E = 1;
    lbl_8029C044 = 0;
    lbl_8029C07C = 0;
    lbl_8029C07D = 0;
    g_prevGameStateIndex = -1;
    g_gameStateIndex = 0;
    ((void (*)(void*, s32, s32, s32)) g_gameStates[0].init)(&g_gameStates[0], -1, 1, 0);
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
                loopCount = accumTicks / 480;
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
        lbl_8029C02C = padStatus;

        if ((padStatus->held & 0x1600) == 0x1600) {
            if (g_gameStateIndex != 0 && g_gameStateIndex != 2) {
                lbl_8029C078 += elapsed;
                if (lbl_8029C078 >= 0x1E) {
                    g_resetButtonPressed = 1;
                }
            }
        } else {
            lbl_8029C078 = 0;
        }

        if (lbl_8029C048 == 0) {
            stateEntry = &g_gameStates[g_gameStateIndex];
            if (lbl_8029C06C != 0) {
                ((void (*)(s32, void*)) g_gameStates[g_gameStateIndex].update)(elapsed, stateEntry);
            } else {
                byteOffset = (u8*) stateEntry - (u8*) g_gameStates;
                signBit = ((u32) elapsed + 1) >> 31;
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
