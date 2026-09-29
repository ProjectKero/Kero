#ifndef GAME_FADEMOTION_H
#define GAME_FADEMOTION_H

#include <dolphin/types.h>
#include "game/CollisionNode.h"

/* Starts the fade motion on `node` (the fade node of a target): mode 1
 * fades out, mode 2 fades in and shows the target when it is done. The
 * completion callback `onDone` is stored for later. Always returns 1. */
s32 StartFadeMotion(CollisionNode *node, u8 mode, s32 (*onDone)(void *));

/* The draw callback a fade installs on its target node: calls the
 * callback it replaced, then draws with the fade's alpha. Always returns 1. */
s32 FadeTargetDrawCallback(CollisionNode *root, void *arg);

#endif
