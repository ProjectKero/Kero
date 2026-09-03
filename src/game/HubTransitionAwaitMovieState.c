#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameState.h"

extern void fn_80140098(void *widget, s32 a);
extern void fn_801400A0(void *widget, s32 kind, s32 *thresholdsA, s32 *thresholdsB, s32 a, s32 b, s32 c, void *d, f32 e, f32 f); /* real signature confirmed via game/OptionsLanguageSetting.c's own identical call site */
extern u8 lbl_80262520[0xC];
/* CONFIRMED via direct DOL byte read (.rodata:0x801436A0, 4 big-endian
 * u32 words): {0, 0, 0, 0} - an all-zero rect/threshold block. */
extern u32 lbl_801436A0[4];
/* CONFIRMED via direct DOL byte read (.rodata:0x801436B0, 8 big-endian
 * u32 words): {0, 0, 0, 0x3f800000, 0x40a00000, 0x40a00000, 0x40a00000, 0}
 * - i.e. as s32: {0, 0, 0, ...} for indices 0-2 (all zero, matching this
 * call's own w/h/mode-like args being 0/0/0 - consistent with "kind 2"
 * being a non-visual completion gate with no bar geometry), then as f32
 * from index 3 on: {1.0, 5.0, 5.0, 5.0, 0.0}. This call also passes
 * `lbl_801436B0` itself (the whole array) as fn_801400A0's own `d`
 * pointer argument - since indices 0-2 are the only ones EITHER real
 * caller (this file and game/OptionsLanguageSetting.c's identical call)
 * reads directly, the trailing floats are most likely read internally by
 * fn_801400A0 through that same `d` pointer (not yet independently
 * landed/decompiled), not unused padding - symbols.txt's own 0x20-byte
 * size is confirmed correct either way (the next real symbol,
 * lbl_801436D0, starts exactly at +0x20 with no gap). */
extern u32 lbl_801436B0[8];
extern f32 lbl_8029CBE4;
extern f32 lbl_8029CC04;

/**
 * @note Address: 0x80023958
 * @note Size: 0x134
 *
 * Phase 5 of g_hubTransitionHandlers - see game/HubTransition.c's own top
 * comment for the full phases 1/4/5 identification writeup. A loading-bar
 * completion gate: runs the exact same fn_801400A0/fn_80140098 progress-
 * bar-widget setup call as game/OptionsLanguageSetting.c's own phase 8
 * (identical lbl_80262520/lbl_801436A0/lbl_801436B0 globals and argument
 * shape), then waits for that bar to fill before queuing a transition to
 * g_gameStates index 11 or 21 depending on the hub item's own byte 3 - both
 * indices hold byte-identical init/update/exit function pointers
 * (MaybeInitMovieState2/MaybeUpdateMovieState2/MaybeExitMovieState2,
 * confirmed via a raw dump of the g_gameStates table itself). Keeps
 * returning -1 (stay) throughout, including after queuing the transition -
 * the actual state change happens via MainLoop's own pending-transition
 * flag, not this phase's return value. Not yet byte-diffed against retail.
 */
s32 MaybeHubTransitionAwaitMovieState(void *item) {
    if (M2C_FIELD(item, u8 *, 2) == 0) {
        fn_801400A0(lbl_80262520, 2, (s32 *) lbl_801436A0, (s32 *) lbl_801436B0,
                    lbl_801436B0[2], lbl_801436B0[1], lbl_801436B0[0], lbl_801436B0,
                    lbl_8029CBE4, lbl_8029CC04);
        fn_80140098(lbl_80262520, 1);
        M2C_FIELD(item, u8 *, 2) = 1;
    }

    if (*(f32 *) (lbl_80262520 + 4) >= *(f32 *) (lbl_80262520 + 8)) {
        switch (M2C_FIELD(item, u8 *, 3)) {
        case 0:
            g_nextGameStateIndex = GAME_STATE_MOVIE2;
            g_gameStateFlags |= 0x1000;
            break;
        case 1:
            g_nextGameStateIndex = GAME_STATE_MOVIE2_ALIAS;
            g_gameStateFlags |= 0x1000;
            break;
        }
    }

    return -1;
}
