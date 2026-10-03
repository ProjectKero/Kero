#ifndef _GAME_APPENDMOTIONFRAME
#define _GAME_APPENDMOTIONFRAME

#include <dolphin/types.h>

/* Appends `frame`, held for `duration` seconds, with `mode` to the motion
 * frame sequence of `actor` (its MotionNodeState's MotionFrames). */
void AppendMotionFrame(void *actor, u16 frame, f32 duration, s32 mode);

#endif
