#include <dolphin/types.h>
#include <string.h>
#include "game/MaybeInitLoadingScreenState.h"
#include "game/GameHeap.h"
#include "game/HubTransition.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/fn_8012ED64.h"
#include "game/MaybeSetScreenFadeOverlayThresholds_6arg.h"
#include "game/SetScreenFadeOverlayEasingType.h"

extern u8 g_levelTransitionParams[0xAC]; /* see include/game/GameState.h's own extensive per-field writeup */
extern void *g_actorManager;
extern void MaybeInitSoundEngineState(void); /* defined game/InitSoundEngineState.c */
extern void fn_800BB260(void); /* real 0-arg signature, see game/MaybeExitSaveScreenState.c's own extern comment */
extern void fn_800BC7EC(void); /* real 0-arg signature, see game/MaybeExitSaveScreenState.c's own extern comment */

extern void *lbl_8029C098; /* the Loading-screen state's own private blob pointer, size 0x8 per symbols.txt, see game/MaybeExitLoadingScreenState.c's own extern comment - this function's only write site */
extern u8 g_screenFadeOverlay[0xA0]; /* shared full-viewport screen-fade overlay - CONFIRMED mechanism (traced game/MaybeDrawScreenFadeOverlay.c's own still-unclaimed body, see memory kero_lbl_80262520_grow_widget_mechanism for the full writeup): MaybeSetScreenFadeOverlayThresholds's thresholdsA/thresholdsB args are 2 endpoint value-pairs (start/end) stored into this overlay at +0x10/+0x20; MaybeDrawScreenFadeOverlay lerps them (real paired-single `ps_sub`/`ps_madds0`, MaybeLerpScreenFadeOverlay) by an elapsed/duration ratio, then quantizes the result to bytes via this project's own established GQR2/`g_colorQuantizeScale255` color-quantize idiom (same one game/fn_8003E8FC.c already documents) - i.e. this IS a lerped RGBA color, fed as one vertex attribute of a real `GXBegin(0x80 [GX_QUADS], 0, 4)` draw via raw write-gather-pipe FIFO writes (0xCC008000), not a call to any named `GXColor` wrapper. NOT a loading-progress bar (the game has no such visual - a since-corrected "progress-bar" nickname elsewhere was a misread; this is a full-screen fade-to/from-color overlay). */
extern u8 g_fadeState[0x40]; /* shared fade-state struct */
extern s32 kFadeColorOpaqueBlack[4]; /* .rodata, real content {0, 0, 0, 1.0f} - this screen's own lerp START (t=0) RGBA color (MaybeLerpScreenFadeOverlay confirmed via disasm: thresholdsA is the ps_madds0 base operand), fed to MaybeSetScreenFadeOverlayThresholds_6arg's own thresholdsA slot (see g_screenFadeOverlay's own extern comment for the confirmed lerp-to-GX-color mechanism); also referenced (as a pair) by game/HubTransition.c's own comment. As RGBA: opaque black (R=G=B=0, A=1.0). */
extern s32 kFadeColorTransparentBlack[4]; /* .rodata, real content {0, 0, 0, 0} - this screen's own lerp END (t=1) RGBA color, see kFadeColorOpaqueBlack. As RGBA: fully transparent black. Together: this screen's overlay fades a black quad from opaque to transparent. */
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
 * (same pair game/MaybeExitSaveScreenState.c/game/MaybeExitSlideshowState.c
 * call), then MaybeInitSoundEngineState/ResetFontAtlases - the same
 * generic per-level-entry cleanup sequence game/MaybeInitGashaponState.c/
 * game/MaybeInitVsArenaState.c's own comments already document.
 *
 * Allocates a 0x500-byte state blob (GameHeapAlloc, zeroed) - this IS the
 * real HubItem (include/game/HubItem.h), confirmed via
 * game/HubTransitionUpdate.c's own identical GameHeapAlloc(0x500) callee
 * - and seeds its own byte 0 (HubItem.phase) to HUB_PHASE_ENTRY, the hub
 * dispatcher's real first phase (see include/game/HubTransition.h), then
 * stores it into lbl_8029C098 (this screen's own private blob pointer,
 * read by game/MaybeExitLoadingScreenState.c but with a completely
 * different real struct shape/size accessed there - only a handful of
 * its 0x500 bytes are used by either landed function so far).
 *
 * Finishes with the same shared g_screenFadeOverlay/g_fadeState overlay-setup
 * sequence this project's other MaybeInit*State siblings use verbatim
 * (MaybeSetScreenFadeOverlayThresholds's own reduced 6-register call shape, `g_screenFadeOverlay[3]
 * |= 1`, SetScreenFadeOverlayEasingType(overlay, 1), `g_fadeState[0] = 0`) - this screen's
 * own thresholds ({0,0,0,1}->{0,0,0,0}, see kFadeColorOpaqueBlack/
 * kFadeColorTransparentBlack above) confirm it renders a full-viewport
 * black quad fading from opaque to transparent, NOT a "progress-bar" -
 * an earlier same-project nickname used that framing before this
 * mechanism was fully traced; the game has no loading-progress-bar
 * visual (see memory kero_lbl_80262520_grow_widget_mechanism). Plus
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
 * one of the 8 threshold words (kFadeColorOpaqueBlack's own element 0) live in a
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

    thresholdsA[0] = kFadeColorOpaqueBlack[0];
    thresholdsA[1] = kFadeColorOpaqueBlack[1];
    thresholdsA[2] = kFadeColorOpaqueBlack[2];
    thresholdsA[3] = kFadeColorOpaqueBlack[3];
    thresholdsB[0] = kFadeColorTransparentBlack[0];
    thresholdsB[1] = kFadeColorTransparentBlack[1];
    thresholdsB[2] = kFadeColorTransparentBlack[2];
    thresholdsB[3] = kFadeColorTransparentBlack[3];

    MaybeSetScreenFadeOverlayThresholds_6arg(g_screenFadeOverlay, 1, thresholdsA, thresholdsB, lbl_8029CBE4, lbl_8029CBE4);
    g_screenFadeOverlay[3] |= 1;
    SetScreenFadeOverlayEasingType(g_screenFadeOverlay, 1);
    g_fadeState[0] = 0;

    *(u8 *) state = HUB_PHASE_ENTRY;
    lbl_8029C098 = state;
    fn_8012ED64(1, 0xF, 0xA, 5);
    g_frameTimeNeedsReset = 1;
}
