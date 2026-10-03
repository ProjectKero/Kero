#ifndef GAME_DRAWLEVELSLOTHIGHLIGHTS_H
#define GAME_DRAWLEVELSLOTHIGHLIGHTS_H

#include <dolphin/types.h>

/* Real 2-arg (ctx, scene) signature confirmed via ground-truth
 * disasm at its sole known call site (game/LevelStateUpdateAttractMode.c),
 * same shape as the address-neighboring DrawLevelEffectActors/DrawCameraTargetBillboard. */
void DrawLevelSlotHighlights(void *ctx, s32 scene);

#endif
