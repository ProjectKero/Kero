#ifndef GAME_GASHAPONSTATE_H
#define GAME_GASHAPONSTATE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/GameSystem.h"
#include "game/CatalogDisplay.h"
#include "game/LayoutCatalogDisplay.h"
#include "game/ReleaseObjectPoolNodes.h"

/* The Gashapon screen (state 8): the 0x788C-byte blob g_gashaponState points
 * to. Only the fields the update steps touch are named. */
typedef struct GashaponState {
    PadSlot *pads[4];   /* 0x00: the four controller ports, refreshed every step */
    u8 phase;           /* 0x10: GASHAPON_PHASE_* */
    u8 capsuleShown;    /* 0x11: the prize capsule is out and drawn */
    u8 prize;           /* 0x12: the prize index the machine picked, 0-19 */
    u8 pad13;
    Actor *machine;     /* 0x14: the gashapon machine; its extra data counts the animation */
    f32 popupX;         /* 0x18: where the prize popup is drawn */
    f32 popupY;         /* 0x1C */
    f32 popupZ;         /* 0x20: set with popupX/Y but never read; probably the popup's depth */
    f32 popupScale;     /* 0x24 */
    f32 capsuleSpeed;   /* 0x28: the capsule fall speed, per step */
    f32 popupGoalX;     /* 0x2C: where the popup settles */
    f32 popupGoalY;     /* 0x30 */
    u8 pad34[4];
    f32 scroll;         /* 0x38: how far the background has scrolled */
    f32 timer;          /* 0x3C: seconds left in a timed phase */
    u8 pad40[0x400 - 0x40];
    CatalogDisplay catalog; /* 0x400 */
} GashaponState;

#define GASHAPON_PHASE_LEAVE 0      /* going back to the hub */
#define GASHAPON_PHASE_IDLE 1       /* waiting for A */
#define GASHAPON_PHASE_TILT 2       /* the machine is tilting with the stick */
#define GASHAPON_PHASE_NO_MONEY 3   /* not enough money */
#define GASHAPON_PHASE_FULL 4       /* the prize has no room left */
#define GASHAPON_PHASE_PAY 5        /* the coin goes in */
#define GASHAPON_PHASE_TURN 6       /* the crank turns */
#define GASHAPON_PHASE_DROP 7       /* waiting out the crank */
#define GASHAPON_PHASE_FALL 8       /* the capsule falls to the machine floor */
#define GASHAPON_PHASE_BOUNCE 9     /* it bounces out of the machine */
#define GASHAPON_PHASE_OPEN 10      /* it spins up to the popup */
#define GASHAPON_PHASE_PRIZE 11     /* the popup is shown */

/* NULL outside the Gashapon screen. */
extern GashaponState *g_gashaponState;

#endif
