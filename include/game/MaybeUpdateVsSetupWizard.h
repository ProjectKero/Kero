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
 * This is a DIFFERENT, apparently independent implementation from the
 * already-landed UpdateVsArenaSetupState.c (0x800C09CC,
 * GAME_STATE_VS_ARENA state 20's own MaybeUpdateVsArenaState), which
 * covers what looks like the same Entry/Assign/Character+Frog/Get Ready
 * screen set through a completely different state byte (+0x55) and
 * struct shape - real relationship between the two (e.g. one might be
 * an earlier/unused code path, or the two might serve genuinely
 * different entry points into VS mode) is an OPEN QUESTION for a future
 * session, not resolved here.
 */
void MaybeUpdateVsSetupWizard(s32 a, s32 b);

#endif
