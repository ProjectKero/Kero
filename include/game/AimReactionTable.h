#ifndef GAME_AIMREACTIONTABLE_H
#define GAME_AIMREACTIONTABLE_H

#include <dolphin/types.h>

/* Aim reaction values, one row per record kind (the record's byte at +3).
 * The reaction code k (0, 2, 4 or 6) selects the pair [k], [k + 1] passed
 * to SetActorExtraDataFields0x114And0x7E. */
extern s16 g_characterAimReactions[20][8];

/* Sound event ids, halfword-indexed by the thrown actor's extraData field 0x78. */
extern u16 g_frogKindSfxIds[];

#endif
