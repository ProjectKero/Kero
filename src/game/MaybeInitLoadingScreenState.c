#include <dolphin/types.h>
#include <string.h>
#include "game/MaybeInitLoadingScreenState.h"
#include "game/GameHeap.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/fn_8012ED64.h"
#include "game/fn_801400A0_6arg.h"
#include "game/SetProgressBarWidgetMode.h"

extern u8 g_levelTransitionParams[0xAC]; /* see include/game/GameState.h's own extensive per-field writeup */
extern void *g_actorManager;
extern void MaybeInitSoundEngineState(void); /* defined game/InitSoundEngineState.c */
extern void fn_800BB260(void); /* real 0-arg signature, see game/MaybeExitMovieState.c's own extern comment */
extern void fn_800BC7EC(void); /* real 0-arg signature, see game/MaybeExitMovieState.c's own extern comment */

extern void *lbl_8029C098; /* the Loading-screen state's own private blob pointer, size 0x8 per symbols.txt, see game/MaybeExitLoadingScreenState.c's own extern comment - this function's only write site */
extern u8 lbl_80262520[0xA0]; /* shared UI transition widget (real visual unconfirmed - despite an existing project-wide "progress-bar" nickname elsewhere, the game has no loading-progress bar, so that framing is a misread) */
extern u8 lbl_802624E0[0x40]; /* shared fade-state widget */
extern s32 lbl_80143680[4]; /* .rodata, real content {0, 0, 0, 1.0f} - fed to fn_801400A0_6arg's own thresholdsA slot; also referenced (as a pair) by game/HubTransition.c's own comment. Unlike game/CharacterSelectState.c's own analogous groupA/groupB (real non-zero per-item data), this pair looks like a placeholder/default-valued init, not real per-field threshold data. Plausible but UNCONFIRMED reading: {0,0,0,1.0f} paired with lbl_80143690's {0,0,0,0} could be opaque-black/transparent-black RGBA color constants rather than "thresholds" at all - fits the bit pattern, but there's no corroborating evidence yet (no other call site reads these 2 arrays as colors), so not asserted as fact. */
extern s32 lbl_80143690[4]; /* .rodata, real content {0, 0, 0, 0} - see lbl_80143680 */
extern f32 lbl_8029CBE4; /* 0.5f - see game/HubTransitionUpdate.c's own extern comment */
extern u8 g_frameTimeNeedsReset;

/**
 * @note Address: 0x80025A30
 * @note Size: 0x130
 *
 * GAME_STATE_LOADING (0)'s real init handler - see game/GameStates.c's
 * own dispatch table. Clears g_levelTransitionParams entirely (the
 * results/podium-screen input data written by several other states'
 * exit handlers - see game/MaybeExitVsArenaState.c/game/
 * MaybeExitVsSetupState.c's own comments), resets the actor manager,
 * calls the 2 still-unclaimed 0-arg siblings fn_800BB260/fn_800BC7EC
 * (same pair game/MaybeExitMovieState.c/game/MaybeExitSlideshowState.c
 * call), then MaybeInitSoundEngineState/ResetFontAtlases - the same
 * generic per-level-entry cleanup sequence game/MaybeInitGashaponState.c/
 * game/MaybeInitVsArenaState.c's own comments already document.
 *
 * Allocates a 0x500-byte state blob (GameHeapAlloc, zeroed), sets its
 * own byte 0 to 7 (purpose unconfirmed - no sibling function reads this
 * state blob's fields yet), and stores it into lbl_8029C098 (this
 * screen's own private blob pointer, read by game/
 * MaybeExitLoadingScreenState.c but with a completely different real
 * struct shape/size accessed there - only a handful of its 0x500 bytes
 * are used by either landed function so far).
 *
 * Finishes with the same shared lbl_80262520/lbl_802624E0 widget-setup
 * sequence this project's other MaybeInit*State siblings use verbatim
 * (fn_801400A0's own reduced 6-register call shape, `lbl_80262520[3]
 * |= 1`, fn_80140098(widget, 1), `lbl_802624E0[0] = 0`) - NOTE: despite
 * this widget's existing project-wide "progress-bar" nickname (see
 * game/CharacterSelectState.c/game/MaybeInitVsArenaState.c's own
 * comments), the user has confirmed the game has no loading-progress
 * bar visual - that framing is a misread and should not be extended
 * further; what this widget actually renders is unconfirmed. Plus
 * fn_8012ED64(1, 0xf, 0xa, 5) - different literal args than the sibling
 * VS-Arena/Gashapon callers use (own screen-specific sound-channel
 * setup, per that function's own still-unconfirmed real signature) -
 * and sets g_frameTimeNeedsReset.
 *
 * NonMatching, 15/77 real instruction diffs (elfutil.py diff_symbol),
 * our compile 8 bytes shorter than retail (296 vs 304). Real bug found
 * and fixed during landing: `g_frameTimeNeedsReset` is a real u8
 * (symbols.txt confirms size 1), not s32 - an initial `s32` extern
 * compiled a `stw` where retail has `stb`. Remaining gap: retail keeps
 * one of the 8 threshold words (lbl_80143680's own element 0) live in a
 * saved register (r30, with a matching extra prologue/epilogue save/restore)
 * while our compile uses a volatile temp for it - a register-tiebreak
 * class residual (declaration-order reordering tried, zero effect),
 * not chased further by hand.
 */
void MaybeInitLoadingScreenState(void) {
    void *state;
    s32 thresholdsA[4];
    s32 thresholdsB[4];

    memset(g_levelTransitionParams, 0, 0xAC);
    MaybeResetActorManager(g_actorManager);
    fn_800BB260();
    fn_800BC7EC();
    MaybeInitSoundEngineState();
    ResetFontAtlases();

    state = GameHeapAlloc(0x500);
    memset(state, 0, 0x500);

    thresholdsA[0] = lbl_80143680[0];
    thresholdsA[1] = lbl_80143680[1];
    thresholdsA[2] = lbl_80143680[2];
    thresholdsA[3] = lbl_80143680[3];
    thresholdsB[0] = lbl_80143690[0];
    thresholdsB[1] = lbl_80143690[1];
    thresholdsB[2] = lbl_80143690[2];
    thresholdsB[3] = lbl_80143690[3];

    fn_801400A0_6arg(lbl_80262520, 1, thresholdsA, thresholdsB, lbl_8029CBE4, lbl_8029CBE4);
    lbl_80262520[3] |= 1;
    fn_80140098(lbl_80262520, 1);
    lbl_802624E0[0] = 0;

    *(u8 *) state = 7;
    lbl_8029C098 = state;
    fn_8012ED64(1, 0xF, 0xA, 5);
    g_frameTimeNeedsReset = 1;
}
