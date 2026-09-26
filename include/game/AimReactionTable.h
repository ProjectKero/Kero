#ifndef GAME_AIMREACTIONTABLE_H
#define GAME_AIMREACTIONTABLE_H

#include <dolphin/types.h>

/* Aim reaction values, one row per record kind (the record's byte at +3).
 * The reaction code k (0, 2, 4 or 6) selects the pair [k], [k + 1] passed
 * to MaybeSetActorExtraDataFields0x114And0x7E. */
extern s16 lbl_801693F4[20][8];

#endif
