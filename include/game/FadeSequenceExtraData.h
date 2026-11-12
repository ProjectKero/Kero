#ifndef GAME_FADESEQUENCEEXTRADATA_H
#define GAME_FADESEQUENCEEXTRADATA_H

#include <dolphin/types.h>

/* One glyph of a number popup (0x34 bytes): a quad of the glyph atlas, with
 * its colour as four floats of 0-1, the last being the fade. */
typedef struct FadeSequenceEntry {
    s8 column;       /* 0x00: its place in the row, counted from the left */
    u8 glyph;        /* 0x01: the digit, or 10 for a plus and 11 for a minus */
    f32 x0;          /* 0x04 */
    f32 y0;          /* 0x08 */
    f32 x1;          /* 0x0C */
    f32 y1;          /* 0x10 */
    u8 pad14[0x24 - 0x14];
    f32 color[3];    /* 0x24: red, green, blue */
    f32 fade;        /* 0x30: alpha */
} FadeSequenceEntry;

/* NumberPopup signFlags */
#define NUMBER_POPUP_SIGN_MINUS 1  /* led by a minus */
#define NUMBER_POPUP_SIGN_PLUS 2  /* led by a plus */

/* FadeSequenceExtraData.kind: what the number popup does each frame (SetNumberPopupMode) */
typedef enum NumberPopupMode {
    NUMBER_POPUP_MODE_STILL = 0, /* stays as spawned */
    NUMBER_POPUP_MODE_PULSE = 1  /* pulses its scale, then fades out (TickNumberPopupPulse) */
} NumberPopupMode;

/* FadeSequenceExtraData.state while NUMBER_POPUP_MODE_PULSE */
typedef enum FadeSequenceState {
    FADE_SEQUENCE_STATE_GROW = 0,   /* the scale eases toward 1.2 */
    FADE_SEQUENCE_STATE_SHRINK = 1, /* the scale eases toward 0.8 */
    FADE_SEQUENCE_STATE_FADE = 2    /* the entries fade out, then the actor is released */
} FadeSequenceState;

/* Actor.extraData of a number popup; TickNumberPopupPulse steps it: a pulsing scale
 * that hands over to a fade out. Only the fields that function touches are
 * named. */
typedef struct FadeSequenceExtraData {
    u8 kind;              /* 0x00: a NumberPopupMode */
    u8 count;             /* 0x01: entries in use */
    u8 state;             /* 0x02: a FadeSequenceState */
    u8 signFlags;         /* 0x03: NUMBER_POPUP_SIGN_MINUS draws a minus, _PLUS a plus */
    f32 timer;            /* 0x04: counted down (twice per step while pulsing) */
    f32 unused;           /* 0x08: SetNumberPopupMode's 4th argument (0 at spawn), never read */
    f32 phase;            /* 0x0C: counted up while pulsing, down while fading */
    s32 sizeKind;         /* 0x10: 0 or 1, which glyph size row of the popup tables */
    FadeSequenceEntry entries[1]; /* 0x14: really `count` */
} FadeSequenceExtraData;

#endif
