#ifndef GAME_FROLFHUD_H
#define GAME_FROLFHUD_H

#include <dolphin/types.h>
#include "game/Quads.h"
#include "game/ShotMeter.h"
#include "game/MotionSweep.h"
#include "game/StickWiggle.h"
#include "game/PauseMenu.h"

struct PlayerState;

struct LevelData;

void DrawPlayerColorRings(struct LevelData *ctx, s32 slot, f32 time, f32 depth, f32 fade);

void DrawPadDisconnectedMessage(s32 unused, s32 player);

void DrawPauseBox(PauseBox box, s32 unused);

void DrawTurnIntro(struct LevelData *ctx, struct PlayerState *rec);

void DrawTextBannerQuadRuns(struct LevelData *ctx, s32 texture, UvRect *uvA, s32 countA, UvRect *uvB, s32 countB, f32 depth);

void DrawFrolfHud(struct LevelData *level);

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

/* The frolf HUD layout (game/FrolfHud.c). */
extern FloatUvRect g_shotMeterRects[4];

extern FloatUvRect g_hudRects[34];

extern FloatUvRect g_characterIconRects[20];

extern FloatUvRect g_frogPortraitRects[8];

/* The course name banner's quad tables and their quad counts, [language][planet]. */
extern UvRect *g_nameBannerUvRects[6][5];
extern u8 g_nameBannerQuadCounts[6][5];
#define NAMEBANNERUVRECTS(planet) (g_nameBannerUvRects[GetLanguage()][planet])
#define NAMEBANNERQUADCOUNT(planet) (g_nameBannerQuadCounts[GetLanguage()][planet])

/* Six screen rects (position + UV corners), directly before g_pauseBoxUvRects. */
extern FloatUvRect g_bonusCounterRects[6];

extern FloatUvRect g_pauseBoxUvRects[2];

extern FloatUvRect g_championBlinkRects[9];

#endif
