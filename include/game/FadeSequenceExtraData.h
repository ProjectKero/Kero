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

/* Actor.extraData (kind 1) of the actor TickNumberPopupPulse steps: a pulsing scale
 * that hands over to a fade out. Only the fields that function touches are
 * named. */
typedef struct FadeSequenceExtraData {
    u8 kind;              /* 0x00: 1 */
    u8 count;             /* 0x01: entries in use */
    u8 state;             /* 0x02: 0 and 1 pulse, 2 fades out */
    u8 signFlags;         /* 0x03: 1 draws a minus, 2 a plus, 3 and 0 are the popup's own */
    f32 timer;            /* 0x04: counted down (twice per step while pulsing) */
    f32 unused;           /* 0x08: SetNumberPopupMode's 4th argument (0 at spawn), never read */
    f32 phase;            /* 0x0C: counted up while pulsing, down while fading */
    s32 sizeKind;         /* 0x10: 0 or 1, which glyph size row of the popup tables */
    FadeSequenceEntry entries[1]; /* 0x14: really `count` */
} FadeSequenceExtraData;

#endif
