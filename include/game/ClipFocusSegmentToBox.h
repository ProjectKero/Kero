#ifndef GAME_CLIPFOCUSSEGMENTTOBOX_H
#define GAME_CLIPFOCUSSEGMENTTOBOX_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Scene.h"

s32 ClipFocusSegmentToBox(Vec *corners, s32 focusActive, SceneViewFocus *focus);

#endif
