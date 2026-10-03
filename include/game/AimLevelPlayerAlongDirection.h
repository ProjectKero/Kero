#ifndef _GAME_FN_8000942C
#define _GAME_FN_8000942C

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct LevelData;
struct MotionSweep;

/* Aims the current player's actor along the sweep's heading (its third basis row, the other
 * rows worked out from it), places the aim's child actors and, depending on
 * the scene view's camera mode, moves the view's eye goal along the aim line. */
void AimLevelPlayerAlongDirection(struct LevelData *level, struct MotionSweep *sweep);

#endif
