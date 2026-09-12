#ifndef _GAME_HUBTRANSITION
#define _GAME_HUBTRANSITION

#include <dolphin/types.h>

/* The g_hubTransitionHandlers phase index (HubItem.phase/.prevPhase,
 * game/HubItem.h; see game/HubTransition.c's own top comment for the full
 * mechanism) - the shared hub/loading-screen dispatcher's OWN outer state,
 * not any individual phase's private internal sub-state (e.g.
 * MaybeRunHubTransitionLoadSequence's own 0-14 `initialized` step counter,
 * or MaybeUpdateLanguageSettingScreen's own 0-2 `initialized` sub-step -
 * both reuse the same struct byte generically per phase, see HubItem.h's
 * own field comment, and are NOT HubPhase values). Each real tick,
 * game/HubTransitionUpdate.c's MaybeUpdateLoadingScreenState calls
 * `g_hubTransitionHandlers[phase](item, pad, elapsedSeconds)` and moves to
 * whatever phase the handler returns (-1 stays put). Every name below is
 * the real function currently installed at that index in
 * g_hubTransitionHandlers (game/HubTransitionHandlers.c).
 *
 * Struct fields storing this value (HubItem.phase/.prevPhase,
 * MainMenuState.phase/.prevPhase) stay declared as plain `u8` - their real
 * memory layout is a single confirmed byte, and MaybeUpdateLoadingScreenState's
 * own `u8 phase` dispatch local is required to stay `u8` too (not this
 * enum, which is a plain `int` under this project's `-enum int` codegen)
 * to keep retail's real unsigned `cmplwi`-based `phase != 6` compare byte-
 * exact - see that function's own doc comment, fix #13. This enum exists
 * for naming the small set of literal phase values compared/switched/
 * returned throughout the hub-transition file cluster, not for typing the
 * storage itself.
 *
 * GOTCHA (confirmed via a real rebuild + raw_bytes_match regression,
 * game/MainMenuState.c's own UpdateMainMenuState): MWCC types a bare
 * `cond ? HUB_PHASE_A : HUB_PHASE_B` ternary expression as HubPhase itself,
 * not as plain `int` (despite both enumerators being `int` per the C
 * standard) - this silently disables MWCC's adjacent-integer-values
 * optimization (computing `base + (cond)` directly instead of a
 * li/cmp/branch/li sequence) whenever the 2 real values happen to be
 * adjacent integers and retail's own compile used that optimization.
 * Casting each branch to `(s32)` restores the plain-int typing and the
 * original byte-identical codegen - do this at every such ternary/
 * arithmetic call site using 2 HubPhase constants as VALUES (not needed
 * for a plain `return HUB_PHASE_X;`, a `switch`/`case` label, or an
 * `== HUB_PHASE_X` comparison - all 3 confirmed unaffected). */
typedef enum HubPhase {
    HUB_PHASE_LOAD_SEQUENCE = 0,     /* MaybeRunHubTransitionLoadSequence - multi-segment asset-streaming loading screen; the phase MaybeInitLoadingScreenState's own sequence eventually reaches once HUB_PHASE_ENTRY's one-time bootstrap finishes on a fresh boot */
    HUB_PHASE_FORWARD_TO_CONFIRM = 1, /* MaybeHubTransitionForwardToConfirm - trivial, unconditional forward to HUB_PHASE_TITLE_SCREEN. NOT CONFIRMED reachable: the complete real return-value set of all 10 g_hubTransitionHandlers entries (exhaustively enumerated in HubTransitionUpdate.c's own doc comment) never includes 1 - no currently-decompiled code has been found to transition here. */
    HUB_PHASE_TITLE_SCREEN = 2,      /* UpdateTitleScreenState - the real "press START" title gate/pulse (game/TitleScreenState.c), also the 30-second attract-mode idle timeout */
    HUB_PHASE_MAIN_MENU = 3,         /* UpdateMainMenuState - the real interactive 3-item main menu (Start a game/Delete a saved game/Options), TRUE 100% confirmed (game/MainMenuState.c) */
    HUB_PHASE_OPTIONS_MENU = 4,      /* MaybeUpdateSoundOptionsMenu - the real interactive Options menu (game/OptionsMenu.c) */
    HUB_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD = 5, /* MaybeHubTransitionAwaitSaveSlotSelectLoad - loading-bar gate before GAME_STATE_SAVE_SLOT_SELECT/_DELETE (game/HubTransitionAwaitSaveSlotSelectLoad.c). CONFIRMED reachable: UpdateMainMenuState's own `(cursor < 2) ? 5 : 4` return (TRUE 100% match) is the one real producer of this value - the "no confirmed entry point" wording in this phase's own file/HubTransition.c predates that cross-check and is now stale. */
    HUB_PHASE_FIRST_BOOT = 6,        /* MaybeHubTransitionFirstBoot - one-time default-language bootstrap on a genuine first boot (g_prevGameStateIndex == -1), then unconditionally forwards to HUB_PHASE_ENTRY */
    HUB_PHASE_ENTRY = 7,             /* MaybeHubTransitionEntry - the hub's real entry phase, seeded as the very first phase by MaybeInitLoadingScreenState; loads the shared title%s.cat background/decoration texture set once and picks the next phase from g_prevGameStateIndex */
    HUB_PHASE_LANGUAGE_SETTING = 8,  /* MaybeUpdateLanguageSettingScreen - the Options-menu-reachable "change language" screen (game/OptionsLanguageSetting.c) */
    HUB_PHASE_IDLE = 9               /* MaybeHubTransitionIdle - always returns -1 (stay); an always-idle placeholder never used as an entry phase by anything found so far */
} HubPhase;

#endif
