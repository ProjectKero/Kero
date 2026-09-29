#ifndef GAME_QUATEXPLOG_H
#define GAME_QUATEXPLOG_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* exp of the pure quaternion (q.x, q.y, q.z, 0): a unit quaternion. */
Quaternion *QuatExp(Quaternion *dst, Quaternion *q);
/* log of a unit quaternion: a pure quaternion (its w is 0). */
Quaternion *QuatLog(Quaternion *dst, Quaternion *q);

#endif
