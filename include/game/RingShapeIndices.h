#ifndef GAME_RINGSHAPEINDICES_H
#define GAME_RINGSHAPEINDICES_H

#include <dolphin/types.h>

/* The two ring-shape record indices a level creates lazily (-1 until
 * then, reset by ResetLevelExitGlobalsGroupA). InitActorCollisionShape...
 * creates both; the level-exit ring actors write them into their
 * `shapeIndex` (+0x14). */
extern s32 lbl_8029BD60;
extern s32 lbl_8029BD64;

#endif
