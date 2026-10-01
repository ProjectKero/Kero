#ifndef _GAME_JPTITLEPHASES
#define _GAME_JPTITLEPHASES

#include <dolphin/types.h>
#include "game/GameSystem.h"

/* The JP title screen's phase handlers, called through the table at
 * lbl_8016D680 with the title state, the pad and the frame time. They return
 * the phase to switch to, or -1 to stay in the current one. */
s32 fn_800821B0(void *ctx, PadSlot *pad, f32 dt);
s32 fn_80082474(void *ctx, PadSlot *pad, f32 dt);
s32 fn_80082584(void *ctx, PadSlot *pad, f32 dt);
s32 fn_80082730(void *ctx, PadSlot *pad, f32 dt);
s32 fn_80082840(void *ctx, PadSlot *pad, f32 dt);

#endif
