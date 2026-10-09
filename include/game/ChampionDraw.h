#ifndef GAME_CHAMPIONDRAW_H
#define GAME_CHAMPIONDRAW_H

#include <dolphin/types.h>
#include "game/DrawChampionOverlay.h"
#include "game/DrawFormattedLevelMessage.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/FreeLevelTextureSets.h"
#include "game/LoadLevelTextureSets.h"
#include "game/ShotMeter.h"

void DrawPlayerColorRings(void *ctx, s32 slot, f32 time, f32 depth, f32 fade);
void DrawFormattedLevelMessage(s32 a, s32 b);
void DrawIndexedLevelBox(u32 a, s8 b);
void DrawChampionTurnIntro(void *ctx, void *activeRecord);
void DrawTextBannerQuadRuns(void *ctx, s32 texture, FloatUvUvCorners *uvA, s32 countA, FloatUvUvCorners *uvB, s32 countB, f32 depth);
void DrawChampionOverlay(struct LevelData *level);
void SlideShotHud(ShotMeter *meter, s32 show);
void UpdateShotMeter(ShotMeter *meter, f32 dt);
void LockShotMeterPower(ShotMeter *meter);
void StartShotMeterCharge(ShotMeter *meter, struct MotionSweep *sweep);
void FreeLevelTextureSets(struct LevelData *level);

/* Loads the in-level texture sets into `ctx`'s texture entries (+0x488, 29 of
 * them), for the variant GetCoursePlanetIndex picks: the game texture catalog is
 * trimmed to that variant's slice, split into entries, and a per-variant
 * asset goes in the entry at +0x5D8. Also resets the level fade values
 * (+0x470 to +0x47F). */
void LoadLevelTextureSets(struct LevelData *level);

#endif
