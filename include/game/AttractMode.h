#ifndef GAME_ATTRACTMODE_H
#define GAME_ATTRACTMODE_H

#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/GameSystem.h"
#include "game/Scene.h"

s32 DispatchAttractModeAimReaction(LevelData *level, PadSlot *pad, f32 dt);

s32 SetupAimTurnState(LevelData *level, PadSlot *pad, f32 dt);

s32 SetupBallisticPowerTurnState(LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateAttractModeCameraPhase(LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateAttractModeDialogPhase(LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateAttractModePowerPhase(LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateAttractModeRetryPhase(LevelData *level, PadSlot *pad, f32 dt);

/* A course attract mode can demonstrate, with the scripted shot it plays. */
typedef struct AttractCourse {
    u8 courseIndex; /* 0x00: g_levelTransitionParams.courseIndex */
    u8 mode1;       /* 0x01: g_levelTransitionParams.mode1 */
    u8 mode0;       /* 0x02: g_levelTransitionParams.mode0 */
    u8 unused03;    /* 0x03: 1 for one course, never read */
    f32 teeX;       /* 0x04: the frog's starting x */
    f32 teeZ;       /* 0x08: and z */
    f32 aimDirX;    /* 0x0C: the flat unit aim direction */
    f32 aimDirZ;    /* 0x10 */
    f32 landingX;   /* 0x14: the shot's landing point */
    f32 landingZ;   /* 0x18 */
    f32 speed;      /* 0x1C: sweep.speed */
    f32 angle;      /* 0x20: sweep.angle */
    f32 sideAccel;  /* 0x24: sweep.sideAccel */
    f32 power;      /* 0x28: where the power meter stops */
} AttractCourse; /* 0x2C */

/* AttractCourseTable.c */
extern AttractCourse g_levelTable[40];

/* Attract mode's phases, indexed by LevelData.subState. */
extern LevelPhaseHandler g_attractModePhaseHandlers[10];

s32 UpdateAttractModeTransitionPhase(LevelData *level, PadSlot *pad, f32 dt);

s32 SkipAttractModeCourseIntro(LevelData *ctx, PadSlot *pad, f32 dt);

void PickAttractModeKinds(void);

void ApplyAttractAimInput(struct LevelData *levelData, SceneView *view, PadSlot *pad, f32 dt);

void UpdateLevelStateAttractMode(s32 elapsedFrames);

void ExitLevelStateAttractMode(void);

void InitLevelStateAttractMode(void);

s32 StartNewGameSetup(void);

void SeedNewGameRandomOrder(void);

/* Attract mode's running time in seconds; the menu sway takes its sine. */
extern f32 g_attractModeTime;

#endif
