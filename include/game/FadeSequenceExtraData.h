#ifndef GAME_FADESEQUENCEEXTRADATA_H
#define GAME_FADESEQUENCEEXTRADATA_H

#include <dolphin/types.h>

/* One entry of a FadeSequenceExtraData (0x34 bytes); only the fade value at +0x30 is written. */
typedef struct FadeSequenceEntry {
    u8 pad00[0x30];
    f32 fade;        /* 0x30 */
} FadeSequenceEntry;

/* Actor.extraData (kind 1) of the actor fn_800527D4 steps: a pulsing scale
 * that hands over to a fade out. Only the fields that function touches are
 * named. */
typedef struct FadeSequenceExtraData {
    u8 kind;              /* 0x00: 1 */
    u8 count;             /* 0x01: entries in use */
    u8 state;             /* 0x02: 0 and 1 pulse, 2 fades out */
    u8 pad03;
    f32 timer;            /* 0x04: counted down (twice per step while pulsing) */
    u8 pad08[4];
    f32 phase;            /* 0x0C: counted up while pulsing, down while fading */
    u8 pad10[4];
    FadeSequenceEntry entries[1]; /* 0x14: really `count` */
} FadeSequenceExtraData;

#endif
