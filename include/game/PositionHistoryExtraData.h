#ifndef GAME_POSITIONHISTORYEXTRADATA_H
#define GAME_POSITIONHISTORYEXTRADATA_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* The part of an actor's extra data that AppendPositionHistory appends positions to:
 * a ring of positions indexed by a signed counter. Only these fields are
 * named. */
typedef struct PositionHistoryExtraData {
    u8 pad00[0x2B];
    s8 count;               /* 0x2B: how many positions were appended */
    u8 pad2C[0x34];
    Vec ring[1];            /* 0x60: really as many as the counter reaches */
} PositionHistoryExtraData;

#endif
