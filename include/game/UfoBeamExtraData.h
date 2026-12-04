#ifndef GAME_UFOBEAMEXTRADATA_H
#define GAME_UFOBEAMEXTRADATA_H

#include <dolphin/types.h>
#include "game/AnimBlendState.h"
#include <dolphin/gx/GXStruct.h>
#include "game/DrawItemList.h"

/* The UFO's tractor beam (ACTOR_CODE_UFO_BEAM, InitUfo's optional third part): a
 * spinning coloured cone under the UFO that fades in, holds and fades out. */
/* UfoBeamExtraData.state */
typedef enum UfoBeamState {
    UFO_BEAM_FADE_IN = 0,
    UFO_BEAM_HOLD = 1,  /* until the UFO sets FADE_OUT */
    UFO_BEAM_FADE_OUT = 2,
    UFO_BEAM_OVER = 3   /* hidden (InitUfo starts the beam here) */
} UfoBeamState;

typedef struct UfoBeamExtraData {
    AnimBlendState anim;
    f32 spinA;      /* 0x1C: radians, turns at 30 degrees a second */
    f32 spinB;      /* 0x20: radians, turns at 45 degrees a second */
    u8 state;       /* 0x24: 0 fades in, 1 holds, 2 fades out, 3 is over */
    u8 drawCount;   /* 0x25: draws so far this tick (DrawDoubleSpinShape); ApplyUfoBeamColor uses colorA for the first two */
    struct UfoExtraData *owner; /* 0x28: the UFO; the beam sits on its dome */
    union {
        s32 colorWords[3]; /* 0x2C: InitUfo seeds all three from the cone's texture slot */
        struct {
            u8 pad2C[3];
            u8 maxAlpha;    /* 0x2F: the alpha at full strength */
            PackedColor colorA; /* 0x30 */
            PackedColor colorB; /* 0x34 */
        };
    };
    f32 timer;      /* 0x38: seconds in the current state */
} UfoBeamExtraData;

#endif
