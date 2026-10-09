#ifndef GAME_BOTTLECAPGALLERY_H
#define GAME_BOTTLECAPGALLERY_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/GameSystem.h"

void UpdateBottleCapState(s32 elapsedFrames);

/* One Bottle Cap of the gallery grid (0xA0 bytes): its model, whether the
 * player has it, where it sits and how it is turned. */
typedef struct BottleCapSlot {
    struct Actor *model; /* 0x00: the cap's render model */
    u8 mode;           /* 0x04: BOTTLE_CAP_SLOT_* */
    u8 unlocked;       /* 0x05 */
    u8 pad06[2];
    f32 x;             /* 0x08: where it sits, in the gallery's own units */
    f32 y;             /* 0x0C */
    f32 scale;         /* 0x10 */
    u8 pad14[0x20 - 0x14];
    Mtx44 spin;        /* 0x20: the turn the player has given it while inspecting */
    Mtx44 modelMtx;    /* 0x60: the model's own matrix (Mtx33ToMtx44Alt of its +0x44) */
} BottleCapSlot;

/* BottleCapSlot.mode */
#define BOTTLE_CAP_SLOT_GRID 0     /* sitting in the grid */

#define BOTTLE_CAP_SLOT_INSPECTED 1 /* the cap being looked at */

#define BOTTLE_CAP_SLOT_LEAVING_NEXT 2 /* slides away to the left as the next cap comes in */

#define BOTTLE_CAP_SLOT_LEAVING_PREV 3 /* slides away to the right as the previous cap comes in */

/* The Bottle Cap gallery's state (0x1F90 bytes, g_bottleCapState): the four
 * pads, the cursor, the state of the screen and the 50 caps. */
typedef struct BottleCapGallery {
    PadSlot *pads[4];      /* 0x00 */
    s32 stickRepeatX;      /* 0x10: how long the left stick has been tilted, as a repeat counter */
    s32 stickRepeatY;      /* 0x14 */
    u8 mode;               /* 0x18: BOTTLE_CAP_GALLERY_* */
    u8 inspecting;         /* 0x19: a cap is being looked at (the info panel is eased in) */
    u8 hideUi;             /* 0x1A: X is held */
    u8 unlockedCount;      /* 0x1B */
    u8 infoShown;          /* 0x1C: the info text is shown (START toggles it) */
    u8 pad1D;
    s16 flashAlpha;        /* 0x1E: strength of the screen flash while inspecting */
    s16 infoAlpha;         /* 0x20 */
    u8 pad22[0x2C - 0x22];
    s32 selected;          /* 0x2C: the cap under the cursor */
    s32 previousSelected;  /* 0x30 */
    f32 spin;              /* 0x34: advances every update */
    f32 titleX;            /* 0x38 */
    f32 titleY;            /* 0x3C */
    f32 age;               /* 0x40: seconds since the screen started, in 1/60 steps */
    u8 pad44[0x50 - 0x44];
    BottleCapSlot slots[50]; /* 0x50 */
} BottleCapGallery;

/* BottleCapGallery.mode */
#define BOTTLE_CAP_GALLERY_IDLE 0

#define BOTTLE_CAP_GALLERY_BROWSE 1  /* moving the cursor over the grid */

#define BOTTLE_CAP_GALLERY_INSPECT 2 /* looking at one cap, turning it */

#define BOTTLE_CAP_GALLERY_LEAVE 3   /* fading out to the hub */

/* The gallery screen's pooled constants (0x8029E700..). */
/* Steps the gallery `frames` times: reads the pads, runs the input state
 * machine, eases the panels and the caps toward where they belong and
 * advances the scene and the fades. */
void StepBottleCapGallery(BottleCapGallery *gallery, s32 frames);

/* The gallery's input state machine for one frame (see BOTTLE_CAP_GALLERY_*). */
void HandleBottleCapGalleryInput(BottleCapGallery *gallery, PadSlot *pad);

void UpdateBottleCapGallery(BottleCapGallery *ctx);

void DrawBottleCapGalleryPanel(BottleCapGallery *ctx);

void ExitBottleCapState(void);

void InitBottleCapState(void);

/* The Bottle Cap gallery state's own private blob pointer: a 0x1F90-byte
 * Z_Malloc'd blob, zeroed and filled by InitBottleCapState,
 * freed and NULLed by ExitBottleCapState. */
extern BottleCapGallery *g_bottleCapState;

#endif
