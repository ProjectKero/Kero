#ifndef _GAME_UPDATEVSARENASETUPSTATE
#define _GAME_UPDATEVSARENASETUPSTATE

#include <dolphin/types.h>
#include "game/GameSystem.h"

/* One entry of the ~197-slot generic animated-value array that starts at
 * VsArenaSetupState+0x11C. This is the SAME struct TickApproachIntegratorWidget already has
 * a confirmed real signature for (see game/TickChannelApproachValues.c:
 * `s32 TickApproachIntegratorWidget(f32 *approach)`, a 4-float current/target/rate/threshold
 * approach-integrator) - independently re-confirmed here via 2 more pieces
 * of evidence: (1) the function's own per-frame "tick everything" loop
 * calls TickApproachIntegratorWidget(&widgets[i]) for i in [0,0xC5) with a flat 0x10 stride;
 * (2) every other widget access in the function (indices state->unk66,
 * state->unk66+4, 13+playerIndex, 17+playerIndex, and the picked-item-icon
 * grid indices 89+playerIndex*5+slot / 177+playerIndex*5+slot, used by the
 * GET READY screen's 5-slot loadout row) lands exactly on this same
 * 0x10-aligned grid when solved algebraically from the real disassembly's
 * immediate displacements (0x120/0x124/0x160/0x164/0x1F0/0x1F4/0x230/0x234/
 * 0x6AC/0x6B0/0x6B4 etc), all of which resolve to `current@base+0` /
 * `target@base+4` / `rate@base+8` for a consistent integer widget index.
 * `threshold` (base+0xC) is never touched by this function. */
typedef struct VsArenaWidget {
    f32 current; /* 0x0 */
    f32 target;  /* 0x4 */
    f32 rate;    /* 0x8 */
    f32 threshold; /* 0xC - unconfirmed here, see TickApproachIntegratorWidget's own signature */
} VsArenaWidget;

/* Real persistent state for VS Mode's player-setup wizard (GAME_STATE_
 * VS_ARENA's MaybeUpdateVsArenaState, game/GameStates.c - that wrapper
 * itself is still undecompiled and presumably just forwards here with a
 * computed catch-up frame count). Confirmed via the user's own real
 * gameplay screenshots (see memory kero_vs_mode_screenshot_walkthrough) to
 * be the real screen sequence: `ENTRY` (assign each of up to 4 player
 * slots to a controller or COM) -> `ASSIGN PLAYERS` (map which physical
 * controller port drives which player number) -> `SELECT A CHARACTER AND
 * FROG` (per player, pick 1 of 20 characters then 1 of 15 "frogs" - the
 * throwing implement/ball equivalent - with mutual exclusion so no two
 * players can share a character or a frog) -> `GET READY` (per player, one
 * after another: pick up to 5 items from a shared "STOCKED" pool into a
 * 5-slot loadout, then confirm with "START...Done!") -> transition to
 * gameplay. This directly corrects an earlier pass's wrongly-guessed
 * "champion/move select screen" framing with a "2-stage category/move
 * picker", which was never seen in the actual game. Landed against exactly
 * ONE function (UpdateVsArenaSetupState, game/UpdateVsArenaSetupState.c)
 * so far - most of the tail is still raw padding. Field names are generic
 * unkXX offsets where semantics aren't confirmed, following this project's
 * established convention for partially-understood state blobs (see game/
 * Message.h's FontAtlasContext). */
typedef struct VsArenaSetupState {
    PadSlot *pads[4];     /* 0x00: this frame's 4 cached local PadSlot pointers, refreshed every call */
    s32 unk10;            /* 0x10: cleared once per catch-up-frame iteration, real purpose unconfirmed */
    s32 stickXAccum[5];   /* 0x14: per-player accumulated horizontal stick tilt (deadzone-integrated, wraps at +-500 by +-200) */
    s32 stickYAccum[5];   /* 0x28: per-player accumulated vertical stick tilt */
    u8 pad3C[0x40 - 0x3C];
    u8 unk40;             /* 0x40: cleared once per call, before the catch-up loop */
    u8 unk41;             /* 0x41 */
    u8 unk42;             /* 0x42 */
    u8 stockedItemCounts[0x11]; /* 0x43: current player's remaining pickable count per STOCKED item
                                  * type during GET READY - memcpy'd fresh FROM lbl_802502B0+0x28 at
                                  * the start of every player's turn (state 5->6, and again each time
                                  * states 6-9 advance to the next player), so this is a per-player-
                                  * turn allotment reset every turn, NOT a pool that depletes across
                                  * players (an earlier guess, based on the GET READY screenshot alone,
                                  * assumed it was shared/cross-player - the code shows otherwise).
                                  * Decremented as the current player picks an item (state 6-9, sub-
                                  * state 0), incremented back if they un-pick it (sub-state 1). */
    u8 bgScrollCounter;   /* 0x54: incremented once per catch-up-frame iteration; drives the
                            * scrolling-tile background offset in game/MaybeUpdateVsArenaState.c's
                            * own draw pass (confirmed there via disasm) */
    u8 unk55;             /* 0x55: main screen state - see UpdateVsArenaSetupState's switch:
                            * 0/1 = ENTRY (controller-vs-COM assignment), 2 = ASSIGN PLAYERS
                            * (controller-port cycling), 3 = SELECT A CHARACTER AND FROG's
                            * character pick, 4 = its frog pick, 5 = brief transition, 6-9 =
                            * GET READY for players 0-3 respectively (one player's turn per
                            * state value), 10 = all done.
                            *
                            * CORRECTED 2026-09-18 (was "transition to gameplay"): case 10's own
                            * real body (game/UpdateVsArenaSetupState.c) stores
                            * `g_nextGameStateIndex = GAME_STATE_CHARACTER_SELECT` (14), NOT a
                            * direct-to-gameplay transition and NOT GAME_STATE_HOLE_PREVIEW (19,
                            * this state's own documented "cancel" target from case 0). This is a
                            * genuinely new, unresolved wrinkle: GameState.h's own
                            * GAME_STATE_CHARACTER_SELECT (14) entry describes that screen as
                            * Champion mode's own single-player character picker, and its own
                            * decompiled source (game/CharacterSelectState.c) has no read of any
                            * VS/mode flag gating a skip of its own pick UI - yet here is a
                            * confirmed real call site storing literal 14 from state 20
                            * (VS_ARENA)'s own "GET READY all done" case, alongside
                            * MaybeUpdateVsSetupWizard.c's own 2 stores of the same literal 14
                            * (its state 5's "someone still unassigned" bail, a different trigger).
                            * Whether the player actually sees Champion's character-select screen
                            * again after finishing a VS Mode per-hole re-setup, whether case 10 is
                            * rare/unreachable in normal play, or whether CharacterSelectState has
                            * an un-modeled early-out this project hasn't decompiled yet, is NOT
                            * resolved - flagged as an open lead, not guessed at. No exhaustive
                            * project-wide scan for every other literal-14 store site was performed
                            * this pass (unlike the literal-19/20 scans already documented in
                            * include/game/MaybeUpdateVsSetupWizard.h), so this may not be the only
                            * other real entry point into state 14. */
    u8 menuInputLocked;   /* 0x56: "menu input locked" flag, recomputed from the held-bits each state */
    u8 charPickTurn;      /* 0x57: which joined-player slot (index into playerPadSlot[]) is
                            * currently picking a character (states 3/4) */
    u8 frogPickTurn;      /* 0x58: which joined-player slot is currently picking a frog
                            * (states 3/4), -1 = none yet */
    u8 readySubState[4];  /* 0x59: per-player GET READY sub-mode: 0 = browsing the STOCKED
                            * item grid, 1 = reviewing an already-picked item in the 5-slot
                            * loadout row, 2 = focused on the "START...Done!" prompt, 3 = a
                            * further 3-option sub-menu reachable from the Done prompt
                            * (exact on-screen meaning of this last one not confirmed from
                            * screenshots, only from control flow) */
    u8 stockedCursor[4];  /* 0x5D: per-player cursor position in the STOCKED item grid
                            * during GET READY */
    u8 pickedCursor[4];   /* 0x61: per-player cursor position within their own 5-slot
                            * picked-item list when reviewing (readySubState == 1) */
    u8 unk65;             /* 0x65: "extra mode" toggle - genuinely unconfirmed; doesn't obviously
                            * map to anything seen in the real screenshots (all 4 ENTRY rows are
                            * always shown, not gated behind a toggle) - left as an honest unknown
                            * rather than guessing, see memory kero_vs_mode_screenshot_walkthrough */
    u8 joinedPlayerCount; /* 0x66: number of joined players (also a widget index, see VsArenaWidget) */
    u8 playerPadSlot[4];  /* 0x67: real controller/pad-slot index assigned to each player
                            * (0-4 = a real controller port, 5 = none/COM), set during ENTRY/
                            * ASSIGN PLAYERS and re-validated every frame in state 2 */
    u8 activePlayerCursor; /* 0x6B: current player cursor - used both as the ENTRY/ASSIGN
                             * PLAYERS join-order cursor (state 2) and to index the per-player
                             * GET READY tail (states 5's own advance-to-next-player logic) */
    u8 characterCursor[4]; /* 0x6C: per-player CHARACTER selection cursor (0-19), see
                             * SELECT A CHARACTER AND FROG's character pick (state 3);
                             * mutual exclusion via availableCharacterMask */
    u8 frogCursor[4];      /* 0x70: per-player FROG selection cursor (0-14), see SELECT A
                             * CHARACTER AND FROG's frog pick (state 4); mutual exclusion via
                             * availableFrogMask */
    u8 doneMenuCursor[4]; /* 0x74: per-player cursor (0-2) within the GET READY "Done" prompt's
                            * own 3-option sub-menu (readySubState == 3, reached from
                            * readySubState 2's "Done" prompt via curInput 0x100) - confirmed via
                            * its own 3-way modulo tab-glow cycling at the case-3 tail */
    u8 pickedCount[4];    /* 0x78: per-player count of items picked so far during GET
                            * READY (0-5) */
    u8 pickedItems[4][5]; /* 0x7C: per-player picked-item-id list, i.e. the GET READY
                            * loadout (row = player, col = slot) */
    /* 0x90-0x95: unk90/unk91 below, then unk92[4] - see field. Note 0x19C-
     * 0x1D0 (used elsewhere to reset 4 "ready" widgets) are NOT separate
     * fields - they algebraically resolve to widgets[8..11].current/target,
     * so are addressed as such (not modeled here) rather than duplicated. */
    u8 unk90;             /* 0x90 */
    u8 unk91;             /* 0x91 */
    u8 unk92[4];          /* 0x92: per-player ENTRY-row animation-phase byte, paired with
                            * unkA0's own per-slot idle timer. CORRECTED 2026-09-18 (was
                            * wrongly described as a boolean "seated" flag - real usage in
                            * UpdateVsArenaSetupState.c's own ENTRY tail contradicts that: values
                            * seen are 0 (idle default, randomly rolls to 1 or 2 on timeout), 1/2
                            * (2 idle-blink variants, decay back to 0 via the switch's `default`
                            * case), 3 (cursor is on this slot - the ONLY value that pauses the
                            * idle timer, see the `!= 3` decay guard), 4 (just cycled this
                            * slot's controller/COM assignment - a brief flash that decays back
                            * to 3). A real small per-slot animation state machine, not a
                            * boolean. */
    u8 pad96[0x98 - 0x96];
    f32 unk98;            /* 0x98: idle-animation timer */
    f32 unk9C;            /* 0x9C: idle-animation timer */
    f32 unkA0[4];         /* 0xA0: per-slot idle-animation timer */
    f32 unkB0;            /* 0xB0: state-5 transition idle timer */
    s32 availableCharacterMask; /* 0xB4: bitmask over characterCursor-space (bit N set = character
                                  * N is still selectable). Note the polarity: SET means available,
                                  * not taken - confirmed by the cursor-cycling do/while loops, which
                                  * skip forward until they land on a set bit, and by the "confirm"
                                  * path, which CLEARS a character's bit when it's chosen. */
    s32 availableFrogMask;      /* 0xB8: bitmask over frogCursor-space, same set-means-available
                                  * polarity as availableCharacterMask */
    struct {
        f32 value;         /* fed to FadeDownPicwickOverlay/FadeUpPicwickOverlay as the counter itself */
        u8 active;         /* NOT alignment padding - a real per-tab gate byte, confirmed
                             * via game/MaybeUpdateVsArenaState.c: that function reads
                             * tabGlow[0..3].active to conditionally call one of 4 still-
                             * unclaimed per-tab update functions (fn_800C2FC0/fn_800C3314/
                             * fn_800C3668/fn_800C3A08), and tabGlow[4..7].active to
                             * conditionally call DrawVsArenaItemShop(state, 0..3) - the real
                             * per-player GET READY tab updater (tabs 4-7 == states 6-9,
                             * GET READY for players 0-3, matching this field's own
                             * per-tab state-index comment below). */
        u8 padD[3];         /* remaining 3 bytes, never read by MaybeUpdateVsArenaState -
                              * still genuinely unconfirmed */
    } tabGlow[8];          /* 0xBC: per-tab (state 0/1/2/{3,4,5}/6/7/8/9) highlight fade */
    f32 unkFC;             /* 0xFC: generic per-frame flash timer for the character/frog/item-pick states */
    u8 unk100;             /* 0x100: read-only in every confirmed site so far (game/
                             * DrawVsArenaItemShop.c, its sole known consumer) - compared
                             * both `< 0xFF` and `!= 0` to gate 2 different GET READY
                             * sub-panels (STOCKED catalog/picked-item review vs the
                             * 3-row ENTRY/ASSIGN-PLAYERS-style controller-port
                             * highlight), consistent with a small phase/sub-mode value
                             * (0xFF = one mode exclusively, 0 = the other exclusively,
                             * values in between show both) - no write site found yet. */
    u8 pad101[0x11C - 0x101];
    VsArenaWidget widgets[0xC5]; /* 0x11C: generic animated-value array, ticked every frame */
} VsArenaSetupState;

/* Real body behind GAME_STATE_VS_ARENA's MaybeUpdateVsArenaState (game/
 * GameStates.c) - runs `catchUpFrames` fixed (1/60s) timesteps of VS Mode's
 * player-setup wizard: reads up to 4 PadSlots plus accumulates per-player
 * stick tilt into synthesized cursor-repeat pulses, dispatches a state
 * machine covering ENTRY (join as controller or COM), ASSIGN PLAYERS
 * (controller-port cycling), SELECT A CHARACTER AND FROG (per-player
 * character then frog pick with mutual exclusion), a short idle transition,
 * and GET READY for each of up to 4 players in turn (picking up to 5 items
 * from a shared-catalog "STOCKED" pool into a loadout), and finally ticks
 * every VsArenaWidget and 3 fixed cursor-highlight widgets before advancing
 * g_actorManager/g_screenFadeOverlay by one frame. */
void UpdateVsArenaSetupState(VsArenaSetupState *state, s32 catchUpFrames);

/* The VS arena setup state, allocated by MaybeInitVsArenaState and freed by MaybeExitVsArenaState; NULL otherwise. */
extern VsArenaSetupState *g_vsArenaSetupState;

#endif
