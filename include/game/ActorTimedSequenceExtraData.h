#ifndef GAME_ACTORTIMEDSEQUENCEEXTRADATA_H
#define GAME_ACTORTIMEDSEQUENCEEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/gx/GXStruct.h>

struct Actor;
struct CollisionNode;

/* Actor.extraData set up by fn_8008C890: a list of actors and the time
 * (in some unit, one byte each) each one is shown for. Only the fields that
 * function touches are named. */
typedef struct ActorTimedSequenceExtraData {
    u8 pad00[0x1C];
    struct CollisionNode *parent; /* 0x1C: what the sequence is placed relative to */
    u8 count;                     /* 0x20: entries in use */
    u8 pad21[3];
    struct Actor *items[8];       /* 0x24 */
    GXColor colors[8];            /* 0x44: the color at each time */
    u8 times[8];                  /* 0x64: entry i is shown from times[i] to times[i + 1] */
    Vec offset;                   /* 0x6C: where it sits relative to the parent */
    u8 index;                     /* 0x78: the entry being shown */
    u8 pad79[3];
    f32 timer;                    /* 0x7C */
    GXColor color;                /* 0x80: colors[index] and colors[index + 1] blended */
    struct Actor *sequence;       /* 0x84: the actor that plays the history entries */
} ActorTimedSequenceExtraData;

#endif
