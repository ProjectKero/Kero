#ifndef _GAME_MAYBEUPDATEVSSETUPWIZARD
#define _GAME_MAYBEUPDATEVSSETUPWIZARD

#include <dolphin/types.h>

/**
 * @note Address: 0x8007F544
 * @note Size: 0x1BAC
 *
 * Real per-frame update for the ENTIRE VS-mode setup flow reached from
 * GAME_STATE_VS_SETUP (state 13, "VS SETTINGS" - see GameState.h's own
 * comment). Called once per active player slot (loop 0..b-1) by
 * MaybeUpdateVsSetupState (game/VsSetupState.c), which passes the
 * shared wizard-state id as `a` (currently typed s32 for ABI purposes
 * only - real ground-truth disasm/m2c output treats it as a pointer to
 * one large per-wizard record; the true struct type hasn't been landed
 * yet) and the number of active players as `b`.
 *
 * Read via m2c against build/GKREB2/asm/auto_01_8007D718_text.s (this
 * function's own real ground-truth disasm - not yet a standalone
 * Object() in configure.py, still folded into that unclaimed auto
 * span) plus build/GKREB2/asm/game/sweep_data/sweep_data_8016A5F8.s for
 * the real `jumptable_8016D660` switch-table data it needs (7 entries,
 * matching the 6 confirmed sub-states below plus one fallthrough/tail
 * case). Not yet compiled/verified byte-for-byte - this is an honest
 * partial landing (real address/size/behavior confirmed, no attempt at
 * a byte-matching decompile yet given the function's size and the
 * amount of still-unnamed struct state it touches).
 *
 * A single state byte at offset +0x30 of `a` drives 6 confirmed
 * sub-states, i.e. this ONE function is the real shared driver for
 * every screen in the VS setup flow, not just VS SETTINGS:
 *
 *   state 1/2 - THE REAL "VS SETTINGS" RULESET PICKER SCREEN. A 2-item
 *     vertical list toggled by a boolean at +0x33 (D-pad up/down),
 *     confirmed via the exact retail rule-description strings this
 *     screen shows: lbl_801486C8 ("The player with the highest total
 *     score after 4 holes wins...") for choice 0 = Stroke, and
 *     lbl_80148718 ("After each hole, a winner is picked by high
 *     score...") for choice 1 = Match Play - both entries 6/7 of the
 *     same shared 24-entry per-language UI string table
 *     (lbl_8016A148 English / lbl_8016A1A8 Spanish, in
 *     game/sweep_data/sweep_data_801696EC.c) that also holds the
 *     SELECT MODE screen's own Champion/VS Mode description strings
 *     (indices 20/21: lbl_8014883C/lbl_8014886C) at different indices -
 *     one shared localized-text table serving multiple menu screens.
 *     Confirm (A) branches to state 3 or 2 depending on the +0x33
 *     choice; state 2 is a 2nd page of the same picker (back returns to
 *     state 1) whose own confirm either skips straight to character
 *     select (state 4) or continues to state 3, depending on a 2nd
 *     counter at +0x34 - exact real-world meaning of that branch not
 *     resolved (possibly a hole-count sub-choice unique to Stroke play,
 *     matching that ruleset's own "(1 to 4 players)"/hole-count wording
 *     - not confirmed).
 *   state 3 - ASSIGN PLAYERS/controllers: scans 4 controller-assignment
 *     slots at +0x3C..+0x3F (value 4 = unassigned) and a "someone still
 *     unassigned" flag at +0xB1B.
 *   state 4 - SELECT A CHARACTER AND FROG: a cursor at +0x36 wrapped
 *     mod 18 against an exclusion bitmask at +0xB1C (18 = the real
 *     character count) and mod 11 against a 2nd bitmask at +0xB20
 *     (11 = the real frog count), toggled by a per-slot mode flag at
 *     +0x31.
 *   state 5 - transition-out bookkeeping: builds g_levelTransitionParams
 *     from each active slot's course-hole selections then either moves
 *     to state 6 (an active player remains) or bails to
 *     g_nextGameStateIndex = GAME_STATE_CHARACTER_SELECT (14).
 *   state 6 - GET READY item-shop screen: a nested sub-state machine
 *     (its own switch on +0x38) for browsing/buying/selling a per-slot
 *     item list, confirmed via the real "Need more C's" /
 *     "You have 99 of these items and can't hold anymore." purchase-
 *     limit strings it's built around (lbl_801487B4/lbl_801487C4).
 *
 * RELATIONSHIP TO UpdateVsArenaSetupState.c RESOLVED 2026-09-05: this is a
 * DIFFERENT implementation from the already-landed UpdateVsArenaSetupState.c
 * (0x800C09CC, GAME_STATE_VS_ARENA state 20's own MaybeUpdateVsArenaState),
 * which covers what looks like the same Entry/Assign/Character+Frog/Get
 * Ready screen set through a completely different state byte (+0x55) and
 * struct shape - but the two are SEQUENTIAL STAGES of one VS Mode session,
 * not duplicates, dead code, or unrelated modes. Evidence (a project-wide
 * scan of every real `li rX,<imm>` feeding a `sth`/`stw` to
 * g_nextGameStateIndex's own SDA offset across the whole retail
 * orig/GKREB2/sys/main.dol .text, cross-checked against find_bl_callers):
 *
 *   - This wizard's own compiled body (the full 0x1BAC bytes at 0x8007F544)
 *     contains exactly 2 literal transition stores, BOTH to
 *     GAME_STATE_CHARACTER_SELECT (14, at 0x800805D0 and 0x80080744) -
 *     matching state 5's documented "moves to state 6, or bails to
 *     GAME_STATE_CHARACTER_SELECT" behavior above. It NEVER stores 19
 *     (GAME_STATE_HOLE_PREVIEW) or 20 (GAME_STATE_VS_ARENA) anywhere in its
 *     own body - so this wizard cannot itself hand off directly into state
 *     20; every real exit from GAME_STATE_VS_SETUP goes through
 *     GAME_STATE_CHARACTER_SELECT (14) first.
 *
 *   - The literal store `g_nextGameStateIndex = 20` (`li r0,0x14` @
 *     0x800C6320 into 0x8029C028) exists in exactly ONE place in the ENTIRE
 *     retail binary: inside `MaybeUpdateHolePreviewLogic` (was `fn_800C6080`,
 *     now DECOMPILED 2026-09-05, 91.1% fuzzy - see
 *     game/MaybeUpdateHolePreviewLogic.c), a per-catch-up-tick loop that
 *     reads pad state and a per-tick "mode" byte at its own state's +0x22,
 *     dispatching mode 1 -> nextState 20 (VS_ARENA), mode 2 -> nextState 0
 *     (LOADING), mode 0 -> (nested checks against the active save slot's
 *     own world-cleared/tutorial-gate fields, falls back to nextState
 *     3/COURSE_SELECT), mode 3 -> no-op. `find_bl_callers` shows this
 *     function is called from exactly one place: 0x800C5AF4, inside
 *     MaybeUpdateHolePreviewState (0x800C5ABC, GAME_STATE_HOLE_PREVIEW = 19's
 *     own real per-frame update, now ALSO decompiled, 97.5% fuzzy - see
 *     game/MaybeUpdateHolePreviewState.c). So the REAL forward trigger into
 *     GAME_STATE_VS_ARENA is GAME_STATE_HOLE_PREVIEW, not GAME_STATE_VS_SETUP
 *     directly.
 *
 *   - This is independently confirmed from the OTHER direction by code
 *     already landed: UpdateVsArenaSetupState's own ENTRY state (case 0,
 *     game/UpdateVsArenaSetupState.c) sets
 *     `g_nextGameStateIndex = GAME_STATE_HOLE_PREVIEW` when the player backs
 *     out (B pressed) - i.e. state 20's own real "cancel" target is exactly
 *     the same state (19) that fn_800C6080 forward-transitions FROM. Forward
 *     (19->20 for "VS round, arena mode") and backward (20->19 on cancel)
 *     agree on the same edge.
 *
 * Real flow (per this evidence): SELECT MODE "VS Mode" -> GAME_STATE_VS_SETUP
 * (13, this wizard: ruleset picker + one-time initial Assign/Character+Frog/
 * Get Ready) -> GAME_STATE_CHARACTER_SELECT (14, now DECOMPILED 2026-09-05 -
 * see game/CharacterSelectState.c/include/game/CharacterSelectState.h,
 * CONFIRMED to be Champion mode's own single-player character-select screen,
 * a separate implementation/struct from this wizard's own state 4) ->
 * eventually GAME_STATE_HOLE_PREVIEW (19, shown between holes for multiple
 * modes per its own enum comment) -> when that hole's per-tick "mode" byte
 * says VS, GAME_STATE_VS_ARENA (20, UpdateVsArenaSetupState's OWN
 * Entry/Assign/Character+Frog/Get Ready, presumably the PER-HOLE re-setup:
 * confirm controllers/COM, optionally reselect character+frog, and shop
 * again) -> back to gameplay, with state 20's own cancel path returning to
 * 19. The apparent duplication (both implement Assign Players/Character+Frog
 * select/Get Ready) is because the same UI concept is genuinely implemented
 * TWICE: once as this wizard's one-time initial setup (state 13, run once
 * from the main menu), and again as UpdateVsArenaSetupState's recurring
 * per-hole re-setup (state 20, run from the between-holes HOLE_PREVIEW
 * dispatch) - not dead code and not two unrelated modes.
 *
 * The 14->19 link itself remains INFERRED, not directly observed, even after
 * decompiling CHARACTER_SELECT's own init/update/exit AND both of its own
 * per-tick phase handlers' addresses: an exhaustive scan of every
 * `sth ...,g_nextGameStateIndex@sda21` in CharacterSelectState's ENTIRE
 * containing auto-blob (0x80083CC0-0x800850D0 - covers fn_80084370/
 * fn_80084260, the 2 real phase-table targets `lbl_8029BD58` dispatches to,
 * neither independently decompiled) found exactly ONE such store, and it
 * sets nextState to 1 (GAME_STATE_LOGO), not 19 - gated on a
 * `lbl_80262520`-based progress/threshold check (the same shared "grow
 * state"/progress-bar widget used project-wide, e.g. game/GameBoot.c's own
 * loading-bar fill). This is consistent with (not contradicting) the 14->19
 * link: this project has ALREADY independently established that starting a
 * Champion/Stroke-Play/tutorial run routes THROUGH GAME_STATE_LOGO's own
 * central router first (see game/ActorEventHandlerCluster_8002A358.c's own
 * `OpStartChampionOrStrokePlayPreset` comment and game/LogoState.c) rather
 * than jumping directly to gameplay - so CHARACTER_SELECT's own real "done
 * picking, continue" edge most plausibly ALSO routes back through LOGO (1)
 * as the same shared entry point, which then picks the actual next state
 * (eventually HOLE_PREVIEW) via its own already-documented
 * `lbl_8029C070`/`lbl_8029C090` dispatch - not a direct 14->19 literal store.
 * Confirming that exact indirection chain is left for a future session that
 * decompiles fn_80084370/fn_80084260 and traces LOGO's own router for this
 * specific entry path.
 */
void MaybeUpdateVsSetupWizard(s32 a, s32 b);

#endif
