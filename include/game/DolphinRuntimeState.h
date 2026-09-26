#ifndef _GAME_DOLPHINRUNTIMESTATE
#define _GAME_DOLPHINRUNTIMESTATE

#include <dolphin/types.h>
#include "game/ConfigState.h"

extern s32 g_renderSlotHandleTable[];
extern ConfigState lbl_80263D90;

/* Argument scratch table the actor-event handlers fill before calling fn_800BA7E8. */
extern s32 lbl_80262678[16];

/* 1-indexed value table read by LookupAndStoreFieldPair. */
extern u32 lbl_80263EC8[18];

#endif
