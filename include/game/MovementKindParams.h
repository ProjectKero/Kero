#ifndef GAME_MOVEMENTKINDPARAMS_H
#define GAME_MOVEMENTKINDPARAMS_H

#include <dolphin/types.h>

/* Per-kind movement tuning, indexed by the movement object's u16 at +0x78.
 * The u16 fields are frame thresholds compared against the object's +0xB8
 * frame counter; 0xFFFF means never. */
typedef struct MovementKindParams {
    f32 unk00;   /* 0x00: probe radius for FindGroundReachFraction/FindSteppableNodeAhead */
    f32 unk04;   /* 0x04: probe radius for FindGroundReachFraction/FindSteppableNodeAhead */
    f32 unk08;   /* 0x08: distance limit */
    u16 unk0C;   /* 0x0C */
    u16 unk0E;   /* 0x0E */
    u16 unk10;   /* 0x10 */
    u16 unk12;   /* 0x12 */
} MovementKindParams;

extern MovementKindParams g_frogKindMovementParams[15];

#endif
