#ifndef GAME_ATTACHPOINT_H
#define GAME_ATTACHPOINT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* One bone's pull on an attach point: the bone, and its weight as s16 with
 * 14 fraction bits (read through GQR6). */
typedef struct AttachInfluence {
    u16 bone;
    s16 weight;
} AttachInfluence;

/* A point on a model (a hand, a foot, ...) that moves with its skeleton:
 * `pos` in the model's own space, then `influenceCount` bones that carry
 * it. Records are packed one after another (each is 0x10 + 4 *
 * influenceCount bytes), so point N is found by stepping over N of them
 * from the first. */
typedef struct AttachPoint {
    Vec pos;                /* 0x00 */
    u16 influenceCount;     /* 0x0C */
    u8 pad0E[2];
    AttachInfluence influences[]; /* 0x10: `influenceCount` of them */
} AttachPoint;

#endif
