#include <dolphin/types.h>
#include "musyx/musyx.h"
#include <dolphin/mtx.h>
#include "game/FadeColors.h"
#include "game/GashaponStateRodata.h"
#include "game/VsSetupStateRodata.h"

#pragma force_active on

Color4f kFadeColorBlackOpaqueVsArena = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f kFadeColorBlackTransparentVsArena = {0.0f, 0.0f, 0.0f, 0.0f};

char kHolePreviewFadeColorStart[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\?\200\000\000";

char kHolePreviewFadeColorEnd[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000";
