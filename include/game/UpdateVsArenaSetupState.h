#ifndef _GAME_UPDATEVSARENASETUPSTATE
#define _GAME_UPDATEVSARENASETUPSTATE

#include <dolphin/types.h>
#include "game/GameSystem.h"

/* One entry of the ~197-slot generic animated-value array that starts at
 * VsArenaSetupState+0x11C. This is the SAME struct fn_800699A8 already has
 * a confirmed real signature for (see game/MaybeTickChannelApproachValues.c:
 * `s32 fn_800699A8(f32 *approach)`, a 4-float current/target/rate/threshold
 * approach-integrator) - independently re-confirmed here via 2 more pieces
 * of evidence: (1) the function's own per-frame "tick everything" loop
 * calls fn_800699A8(&widgets[i]) for i in [0,0xC5) with a flat 0x10 stride;
 * (2) every other widget access in the function (indices state->unk66,
 * state->unk66+4, 13+playerIndex, 17+playerIndex, and the move-icon-grid
 * indices 89+playerIndex*5+slot / 177+playerIndex*5+slot) lands exactly on
 * this same 0x10-aligned grid when solved algebraically from the real
 * disassembly's immediate displacements (0x120/0x124/0x160/0x164/0x1F0/
 * 0x1F4/0x230/0x234/0x6AC/0x6B0/0x6B4 etc), all of which resolve to
 * `current@base+0` / `target@base+4` / `rate@base+8` for a consistent
 * integer widget index. `threshold` (base+0xC) is never touched by this
 * function. */
typedef struct VsArenaWidget {
    f32 current; /* 0x0 */
    f32 target;  /* 0x4 */
    f32 rate;    /* 0x8 */
    f32 threshold; /* 0xC - unconfirmed here, see fn_800699A8's own signature */
} VsArenaWidget;

/* Real persistent state for the "Vs Arena" mode's champion/move select
 * screen (GAME_STATE_VS_ARENA's MaybeUpdateVsArenaState, game/GameStates.c
 * - that wrapper itself is still undecompiled and presumably just forwards
 * here with a computed catch-up frame count). Landed against exactly ONE
 * function (UpdateVsArenaSetupState, game/UpdateVsArenaSetupState.c) so
 * far - most of the tail is still raw padding. Field names are generic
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
    u8 unk43[0x11];       /* 0x43: memcpy'd from lbl_802502B0+0x28 on entry to state 6 (and re-entry to state 5) */
    u8 unk54;             /* 0x54: incremented once per catch-up-frame iteration */
    u8 unk55;             /* 0x55: main select-screen state (0-10), see UpdateVsArenaSetupState's switch */
    u8 unk56;             /* 0x56: "menu input locked" flag, recomputed from the held-bits each state */
    u8 unk57;             /* 0x57: current move-category cursor (states 3/4) */
    u8 unk58;             /* 0x58: other move-category cursor (states 3/4), -1 = none */
    u8 unk59[4];          /* 0x59: per-player move-select sub-state (0-3) */
    u8 unk5D[4];          /* 0x5D: per-player move-category cursor */
    u8 unk61[4];          /* 0x61: per-player selected-move cursor */
    u8 unk65;             /* 0x65: "extra mode" toggle */
    u8 unk66;             /* 0x66: number of joined players (also a widget index, see VsArenaWidget) */
    u8 unk67[4];          /* 0x67: per-player move-category index chosen when joining */
    u8 unk6B;             /* 0x6B: current player cursor (states 2) */
    u8 unk6C[4];          /* 0x6C: move-order table, indexed by unk57 */
    u8 unk70[4];          /* 0x70: move-order table, indexed by unk58 */
    u8 unk74[4];          /* 0x74: per-player page cursor (0-2) */
    u8 unk78[4];          /* 0x78: per-player selected-move count */
    u8 unk7C[4][5];       /* 0x7C: per-player selected-move list (row = player, col = slot) */
    /* 0x90-0x95: unk90/unk91 below, then unk92[4] - see field. Note 0x19C-
     * 0x1D0 (used elsewhere to reset 4 "ready" widgets) are NOT separate
     * fields - they algebraically resolve to widgets[8..11].current/target,
     * so are addressed as such (not modeled here) rather than duplicated. */
    u8 unk90;             /* 0x90 */
    u8 unk91;             /* 0x91 */
    u8 unk92[4];          /* 0x92: per-player "seated" flag (mirrors the unk67[4] pattern) */
    u8 pad96[0x98 - 0x96];
    f32 unk98;            /* 0x98: idle-animation timer */
    f32 unk9C;            /* 0x9C: idle-animation timer */
    f32 unkA0[4];         /* 0xA0: per-slot idle-animation timer */
    f32 unkB0;            /* 0xB0: state-5 transition idle timer */
    s32 unkB4;             /* 0xB4: bitmask of taken move-order slots (unk6C-space) */
    s32 unkB8;             /* 0xB8: bitmask of taken move-order slots (unk70-space) */
    struct {
        f32 value;         /* fed to fn_800C5A2C/fn_800C5A74 as the counter itself */
        u8 pad[4];
    } tabGlow[8];          /* 0xBC: per-tab (state 0/1/2/{3,4,5}/6/7/8/9) highlight fade */
    f32 unkFC;             /* 0xFC: generic per-frame flash timer for the move-select states */
    u8 pad100[0x11C - 0x100];
    VsArenaWidget widgets[0xC5]; /* 0x11C: generic animated-value array, ticked every frame */
} VsArenaSetupState;

/* Real body behind GAME_STATE_VS_ARENA's MaybeUpdateVsArenaState (game/
 * GameStates.c) - runs `catchUpFrames` fixed (1/60s) timesteps of the Vs
 * Arena mode's champion/move select screen: reads up to 4 PadSlots plus
 * accumulates per-player stick tilt into synthesized cursor-repeat pulses,
 * dispatches a per-player-count state machine (join/leave, ready-up,
 * 2-stage move-category/move picking per player, a short idle timer, then
 * a per-player "locking in" sequence for up to 4 players), and finally
 * ticks every VsArenaWidget and 3 fixed cursor-highlight widgets before
 * advancing g_actorManager/lbl_80262520 by one frame. */
void UpdateVsArenaSetupState(VsArenaSetupState *state, s32 catchUpFrames);

#endif
