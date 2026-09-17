#ifndef _GAME_ACTORMANAGERVIEWPORTWIDGETHELPERS
#define _GAME_ACTORMANAGERVIEWPORTWIDGETHELPERS

#include <dolphin/types.h>

/* Shared, still-undecompiled callees of the viewport-progress-widget setup
 * tail shared by game/InitActorManager.c and game/MaybeResetActorManager.c
 * (both call this same sequence: fn_8012D4A0/fn_8012D48C/fn_8012D284/
 * SetupActorFogCurveParams (game/SetupActorFogCurveParams.h)/fn_8012D274 (game/SetVec3Fields.h)/
 * fn_8012CEC0 (game/fn_8012CEC0.h, kept local in both - real per-call-site
 * ABI divergence)/fn_8012D1A0/fn_800BDA6C) - consolidated here instead of
 * each file re-declaring its own copy. */
void fn_8012D4A0(void *dest, s32 width, s32 height, s32 scaledWidth, s32 scaledHeight, f32 e);
void fn_8012D48C(void *dest, s32 a, s32 color, f32 c, f32 d);
void fn_8012D284(void *dest);
void fn_8012D1A0(void *a, void *b);
void fn_800BDA6C(void *a);

#endif
