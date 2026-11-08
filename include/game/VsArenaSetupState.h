#ifndef GAME_VSARENASETUPSTATE_H
#define GAME_VSARENASETUPSTATE_H

#include <dolphin/types.h>
#include "game/ApproachValue.h"
#include "game/GameSystem.h"
#include "game/OverlayFade.h"

/* One entry of the 197-slot animated-value array that starts at
 * VsArenaSetupState+0x11C: a 4-float current/target/rate/threshold
 * approach integrator, ticked by TickApproachIntegratorWidget (see
 * TickLevelPicwickMenuApproachValues). UpdateVsArenaSetupState ticks all of
 * them every frame and addresses single widgets by index (state->joinedPlayerCount,
 * state->joinedPlayerCount+4, 13+playerIndex, 17+playerIndex, and the GET READY
 * screen's 5-slot loadout icons at 89+playerIndex*5+slot /
 * 177+playerIndex*5+slot). It never touches `threshold`. */
typedef ApproachValue VsArenaWidget;

/* VsArenaSetupState.screen: the VS setup wizard's screens, in order. */
typedef enum VsArenaScreen {
    VS_ARENA_SCREEN_ENTRY = 0, /* each of up to four player slots is assigned to a controller or COM; B backs out to the hole preview */
    VS_ARENA_SCREEN_PAD_MAP = 1, /* the connected controller ports are mapped to player slots */
    VS_ARENA_SCREEN_ASSIGN_PLAYERS = 2, /* ASSIGN PLAYERS: controller-port cycling */
    VS_ARENA_SCREEN_CHARACTER = 3, /* SELECT A CHARACTER AND FROG: the character pick */
    VS_ARENA_SCREEN_FROG = 4, /* its frog pick */
    VS_ARENA_SCREEN_TRANSITION = 5, /* a short pause before GET READY */
    VS_ARENA_SCREEN_GET_READY_1 = 6, /* GET READY for player 1: pick up to five items from the STOCKED pool */
    VS_ARENA_SCREEN_GET_READY_2 = 7, /* GET READY for player 2 */
    VS_ARENA_SCREEN_GET_READY_3 = 8, /* GET READY for player 3 */
    VS_ARENA_SCREEN_GET_READY_4 = 9, /* GET READY for player 4 */
    VS_ARENA_SCREEN_DONE = 10, /* all done: on to the planet select */
    VS_ARENA_SCREEN_LEAVING = 255 /* a transition is pending */
} VsArenaScreen;

/* Persistent state for VS Mode's player-setup wizard (GAME_STATE_
 * VS_ARENA's UpdateVsArenaState, game/GameStates.c). The screen sequence
 * is `ENTRY` (assign each of up to 4 player
 * slots to a controller or COM) -> `ASSIGN PLAYERS` (map which physical
 * controller port drives which player number) -> `SELECT A CHARACTER AND
 * FROG` (per player, pick 1 of 20 characters then 1 of 15 "frogs" - the
 * throwing implement/ball equivalent - with mutual exclusion so no two
 * players can share a character or a frog) -> `GET READY` (per player, one
 * after another: pick up to 5 items from a shared "STOCKED" pool into a
 * 5-slot loadout, then confirm with "START...Done!") -> transition to
 * gameplay. */
typedef struct VsArenaSetupState {
    PadSlot *pads[4];     /* 0x00: this frame's 4 cached local PadSlot pointers, refreshed every call */
    s32 unused10;         /* 0x10: cleared once per catch-up-frame iteration, never read */
    s32 stickXAccum[5];   /* 0x14: per-player accumulated horizontal stick tilt (deadzone-integrated, wraps at +-500 by +-200) */
    s32 stickYAccum[5];   /* 0x28: per-player accumulated vertical stick tilt */
    u8 pad3C[0x40 - 0x3C];
    u8 port1AltIcon;      /* 0x40: nonzero draws port 1 with its alternate controller icon; cleared
                            * once per call, before the catch-up loop, and never set */
    u8 allPlayersCom;     /* 0x41: ASSIGN PLAYERS: set while no joined player has a controller;
                            * confirming is refused then */
    u8 cancelled;         /* 0x42: set when B backs out to the hole preview; ExitVsArenaState then leaves g_levelTransitionParams alone */
    u8 stockedItemCounts[0x11]; /* 0x43: current player's remaining pickable count per STOCKED item
                                  * type during GET READY - memcpy'd fresh FROM g_vsStockedItemCounts at
                                  * the start of every player's turn (TRANSITION -> GET_READY_1, and again
                                  * each time a GET_READY screen advances to the next player), so this
                                  * is a per-player-turn allotment reset every turn, NOT a pool that
                                  * depletes across players.
                                  * Decremented as the current player picks an item (a GET_READY screen,
                                  * readySubState 0), incremented back if they un-pick it
                                  * (readySubState 1). */
    u8 bgScrollCounter;   /* 0x54: incremented once per catch-up-frame iteration; drives the
                            * scrolling-tile background offset in UpdateVsArenaState's
                            * own draw pass */
    u8 screen;            /* 0x55: a VsArenaScreen (the comment that follows is the older description):
                            * 0/1 = ENTRY (controller-vs-COM assignment), 2 = ASSIGN PLAYERS
                            * (controller-port cycling), 3 = SELECT A CHARACTER AND FROG's
                            * character pick, 4 = its frog pick, 5 = brief transition, 6-9 =
                            * GET READY for players 0-3 respectively (one player's turn per
                            * state value), 10 = all done.
                            *
                            * Case 10 sets `g_nextGameStateIndex = GAME_STATE_PLANET_SELECT`,
                            * not a direct-to-gameplay transition and not
                            * GAME_STATE_HOLE_PREVIEW (case 0's "cancel" target).
                            * UpdateVsSetupWizard also goes to GAME_STATE_PLANET_SELECT. PlanetSelectState has
                            * no VS/mode flag that skips its pick UI; whether the player sees
                            * the planet picker again after a VS Mode per-hole re-setup is
                            * not known. */
    u8 menuInputLocked;   /* 0x56: "menu input locked" flag, recomputed from the held-bits each state */
    s8 charPickTurn;      /* 0x57: which joined-player slot (index into playerPadSlot[]) is
                            * currently picking a character (VS_ARENA_SCREEN_CHARACTER/VS_ARENA_SCREEN_FROG) */
    s8 frogPickTurn;      /* 0x58: which joined-player slot is currently picking a frog
                            * (VS_ARENA_SCREEN_CHARACTER/VS_ARENA_SCREEN_FROG), -1 = none yet */
    s8 readySubState[4];  /* 0x59: per-player GET READY sub-mode: 0 = browsing the STOCKED
                            * item grid, 1 = reviewing an already-picked item in the 5-slot
                            * loadout row, 2 = focused on the "START...Done!" prompt, 3 = a
                            * further 3-option sub-menu reachable from the Done prompt
                            * (on-screen meaning unknown) */
    s8 stockedCursor[4];  /* 0x5D: per-player cursor position in the STOCKED item grid
                            * during GET READY */
    s8 pickedCursor[4];   /* 0x61: per-player cursor position within their own 5-slot
                            * picked-item list when reviewing (readySubState == 1) */
    u8 ruleset;           /* 0x65: the ruleset picked on the ENTRY screen, up and down choose
                            * between the two - 0 Stroke Play (total score over four holes), 1 Match Play (most holes won)
                            * (needs two players); the text shown under the list is
                            * vsRuleStrokePlayDesc or vsRuleMatchPlayDesc by this value */
    u8 joinedPlayerCount; /* 0x66: number of joined players (also a widget index, see VsArenaWidget) */
    u8 playerPadSlot[4];  /* 0x67: real controller/pad-slot index assigned to each player
                            * (0-4 = a real controller port, 5 = none/COM), set during ENTRY/
                            * ASSIGN PLAYERS and re-validated every frame in VS_ARENA_SCREEN_ASSIGN_PLAYERS */
    u8 activePlayerCursor; /* 0x6B: current player cursor - used both as the ENTRY/ASSIGN
                             * PLAYERS join-order cursor (VS_ARENA_SCREEN_ASSIGN_PLAYERS) and to index the per-player
                             * GET READY tail (VS_ARENA_SCREEN_TRANSITION's own advance-to-next-player logic) */
    u8 characterCursor[4]; /* 0x6C: per-player CHARACTER selection cursor (0-19), see
                             * SELECT A CHARACTER AND FROG's character pick (VS_ARENA_SCREEN_CHARACTER);
                             * mutual exclusion via availableCharacterMask */
    u8 frogCursor[4];      /* 0x70: per-player FROG selection cursor (0-14), see SELECT A
                             * CHARACTER AND FROG's frog pick (VS_ARENA_SCREEN_FROG); mutual exclusion via
                             * availableFrogMask */
    u8 doneMenuCursor[4]; /* 0x74: per-player cursor (0-2) within the GET READY "Done" prompt's
                            * own 3-option sub-menu (readySubState == 3, reached from
                            * readySubState 2's "Done" prompt via curInput 0x100) */
    u8 pickedCount[4];    /* 0x78: per-player count of items picked so far during GET
                            * READY (0-5) */
    u8 pickedItems[4][5]; /* 0x7C: per-player picked-item-id list, i.e. the GET READY
                            * loadout (row = player, col = slot) */
    u8 rulesetIdleAnim;   /* 0x90: ENTRY ruleset screen (0) idle variant: 0 none, 1 or 2, while rulesetIdleTimer runs */
    u8 playerCountIdleAnim; /* 0x91: ENTRY player count screen (1) idle variant: 0 none or 1, while playerCountIdleTimer runs */
    u8 slotAnim[4];          /* 0x92: per-player ENTRY-row animation-phase byte, paired with
                            * slotAnimTimer's per-slot idle timer. Values: 0 (idle default,
                            * randomly rolls to 1 or 2 on timeout), 1/2 (2 idle-blink variants,
                            * decay back to 0 via the switch's `default` case), 3 (cursor is on
                            * this slot - the only value that pauses the idle timer, see the
                            * `!= 3` decay guard), 4 (just cycled this slot's controller/COM
                            * assignment - a brief flash that decays back to 3). A small
                            * per-slot animation state machine, not a boolean. */
    f32 rulesetIdleTimer; /* 0x98: seconds until rulesetIdleAnim changes */
    f32 playerCountIdleTimer; /* 0x9C: seconds until playerCountIdleAnim changes */
    f32 slotAnimTimer[4]; /* 0xA0: per-slot seconds until slotAnim changes */
    f32 transitionTimer;  /* 0xB0: seconds left of the pause before GET READY (screen 5) */
    s32 availableCharacterMask; /* 0xB4: bitmask over characterCursor-space (bit N set = character
                                  * N is still selectable). SET means available, not taken: the
                                  * cursor skips forward to the next set bit, and choosing a
                                  * character CLEARS its bit. */
    s32 availableFrogMask;      /* 0xB8: bitmask over frogCursor-space, same set-means-available
                                  * polarity as availableCharacterMask */
    union {
        OverlayFade glows[12];         /* 0xBC: the "Done" choices are indexed as glows[9 + choice] */
        struct {
            OverlayFade tabGlow[8];    /* 0xBC: per-tab highlight (ENTRY, PAD_MAP,
                                        * ASSIGN_PLAYERS, CHARACTER to TRANSITION, then
                                        * GET_READY_1 to _4);
                                        * UpdateVsArenaState only updates a tab whose alpha is
                                        * nonzero (tabs 4-7 are the players' GET READY panels) */
            OverlayFade doneMenuFade;  /* 0xFC: fades up while a player is in the GET READY "Done"
                                        * prompt, crossfading DrawVsArenaItemShop's item panel into it */
            OverlayFade doneChoices[3]; /* 0x104: the "Done" prompt's three choices, by doneMenuCursor */
        };
    };
    VsArenaWidget widgets[0xC5]; /* 0x11C: generic animated-value array, ticked every frame */
} VsArenaSetupState;

/* The VS arena setup state, allocated by InitVsArenaState and freed by ExitVsArenaState; NULL otherwise. */
extern VsArenaSetupState *g_vsArenaSetupState;

#endif
