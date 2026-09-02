#include <dolphin/types.h>
#include <dolphin/os.h>
#include <string.h>
#include "game/GameSettings.h"
#include "game/SoundEngineState.h"

/* Real size confirmed via symbols.txt (0x418, matching this function's own
 * memset call exactly) - a persistent sound-engine state block, real
 * field layout unconfirmed beyond the +0x18 sub-struct this function
 * itself sets up. */
extern u8 lbl_80264280[0x418];

/* Only ever zeroed here - real role unconfirmed. game/MainLoop.c later
 * treats it as a genuine pointer (`!= NULL` check + `+0x78` dereference),
 * which doesn't fit a "counter" reading - possibly an unrelated pointer
 * this function just happens to also reset to NULL at init, not
 * reconciled. */
extern s32 lbl_8029C03C;

/**
 * @note Address: 0x8009A9A8
 * @note Size: 0x94
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8009A9A8_text.s).
 * Sound-engine state init: zeroes the persistent lbl_80264280 block, resets
 * a counter, points lbl_8029C038 at a sub-struct 0x18 bytes into that
 * block, and seeds that sub-struct's flags word (+0x3E) from
 * g_gameSettings.soundModeOffset - OR'ing in bit 0 if OSGetSoundMode()
 * reports a non-default mode. Then copies g_gameSettings.bgmVolume/
 * seVolume/controllerType into 3 more sub-struct fields
 * (+0xB6/+0xB7/+0xC8) - see include/game/GameSettings.h for how those 3
 * fields map to a real Options-screen screenshot. Not independently
 * byte-diffed against retail yet.
 */
void MaybeInitSoundEngineState(void) {
    u8 *state;

    memset(lbl_80264280, 0, 0x418);
    lbl_8029C03C = 0;

    state = lbl_80264280 + 0x18;
    lbl_8029C038 = state;
    *(u16 *) (state + 0x3E) = *(u16 *) &g_gameSettings.soundModeOffset;

    if (OSGetSoundMode() != 0) {
        state = lbl_8029C038;
        *(u16 *) (state + 0x3E) |= 1;
    }

    state = lbl_8029C038;
    state[0xB6] = g_gameSettings.bgmVolume;
    state = lbl_8029C038;
    state[0xB7] = g_gameSettings.seVolume;
    state = lbl_8029C038;
    state[0xC8] = g_gameSettings.controllerType;
}
