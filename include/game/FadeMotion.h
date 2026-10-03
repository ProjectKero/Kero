#ifndef GAME_FADEMOTION_H
#define GAME_FADEMOTION_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/MotionNodeState.h"

/* Starts the fade motion on `node` (the fade node of a target): mode 1
 * fades out, mode 2 fades in and shows the target when it is done. The
 * completion callback `onDone` is stored for later. Always returns 1. */
s32 StartFadeMotion(Actor *node, u8 mode, FadeDoneFn onDone);

/* The draw callback a fade installs on its target node: calls the
 * callback it replaced, then draws with the fade's alpha. Always returns 1. */
BOOL FadeTargetDrawCallback(Actor *node, void *item);

#endif
