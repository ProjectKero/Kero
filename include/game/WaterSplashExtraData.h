#ifndef GAME_WATERSPLASHEXTRADATA_H
#define GAME_WATERSPLASHEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/gx/GXStruct.h>
#include "game/AnimBlendState.h"

struct Actor;

/* Actor.extraData of a water splash (code 0x40), thrown up when the
 * Salamander leaps out of the water: a flipbook of up to eight models, each
 * shown for a number of 1/30 s frames, fading between their colours. */
typedef struct WaterSplashExtraData {
    AnimBlendState anim;
    struct Actor *parent; /* 0x1C: what the splash follows (the Salamander) */
    u8 count;                     /* 0x20: entries in use */
    u8 pad21[3];
    struct Actor *frames[8];      /* 0x24: the models shown in turn */
    GXColor colors[8];            /* 0x44: the color at each time */
    u8 times[8];                  /* 0x64: frame i is shown from times[i] to times[i + 1], in 1/30 s */
    Vec offset;                   /* 0x6C: where it sits relative to the parent */
    u8 index;                     /* 0x78: the entry being shown */
    u8 pad79[3];
    f32 timer;                    /* 0x7C */
    GXColor color;                /* 0x80: colors[index] and colors[index + 1] blended */
    struct Actor *sequence;       /* 0x84: the child actor that plays the frames */
} WaterSplashExtraData;

#endif
