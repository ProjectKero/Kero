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
 * Confirmed via ground-truth disasm of the retail passthrough object
 * (build/GKREB2/obj/game/InitSoundEngineState.o). Sound-engine state init:
 * zeroes the persistent lbl_80264280 block, resets a counter, points
 * g_soundEngineState at a sub-struct 0x18 bytes into that block, and seeds that
 * sub-struct's flags word (+0x3E) from g_gameSettings.soundModeOffset -
 * OR'ing in bit 0 if OSGetSoundMode() reports a non-default mode. Then
 * copies g_gameSettings.bgmVolume/seVolume/controllerType into 3 more
 * sub-struct fields (+0xB6/+0xB7/+0xC8) - see include/game/GameSettings.h
 * for how those 3 fields map to a real Options-screen screenshot. The
 * final 3-field-copy block is now TRUE 100% (raw_bytes_match) using plain
 * `g_gameSettings.field` reads and direct `((u8*)g_soundEngineState)[N]` stores -
 * no local re-caching `g_soundEngineState` across statements, matching the
 * "always re-fetch a nested pointer field" convention documented on
 * SoundEngineState.h/game/LevelState.c. Retyping
 * GameSettings.soundModeOffset from `s16` to `u16` (this function's own
 * read is the only load site; MainLoop.c's write always goes through an
 * explicit `*(s16*)&`/local-s16 cast so its store codegen is unaffected)
 * fixed a real `lha`-vs-`lhz` mismatch, dropping this function from 11
 * mismatched words down to 3. Residual gap (raw_bytes_match: 3/37 words):
 * retail schedules the `g_gameSettings.soundModeOffset` read AFTER the
 * `lbl_8029C03C = 0` store (word order zero-store, then read), while our
 * compile schedules the same read BEFORE that store regardless of the
 * two statements' source order - tried 4 reorderings (before/after each
 * other, with/without a separate `u16` temp) and all 4 produced the
 * identical 3-word diff, so this is treated as a genuine MWCC -O4
 * independent-store scheduling choice, not a source-shape bug; not
 * chased further.
 */
void MaybeInitSoundEngineState(void) {
    u8 *state;

    memset(lbl_80264280, 0, 0x418);
    lbl_8029C03C = 0;
    state = lbl_80264280 + 0x18;
    g_soundEngineState = state;
    *(u16 *) (state + 0x3E) = g_gameSettings.soundModeOffset;

    if (OSGetSoundMode() != 0) {
        *(u16 *) ((u8 *) g_soundEngineState + 0x3E) |= 1;
    }

    ((u8 *) g_soundEngineState)[0xB6] = g_gameSettings.bgmVolume;
    ((u8 *) g_soundEngineState)[0xB7] = g_gameSettings.seVolume;
    ((u8 *) g_soundEngineState)[0xC8] = g_gameSettings.controllerType;
}
