#ifndef _GAME_STICKWIGGLE
#define _GAME_STICKWIGGLE

#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/LoadLevelThread.h"

/* The C-stick wiggle meter: while active, every frame of C-stick movement on
 * the active player's pad adds to `wiggleAmount` (CPU players get a fixed
 * amount per frame instead), and a struggle succeeds once it reaches
 * `wiggleGoal`. The Snake's coil and the Blizzard Monster's swirl run on it. */
typedef struct StickWiggle {
    u8 active;          /* +0x0 */
    u8 pad1;            /* +0x1 */
    s8 lastCStickX;     /* +0x2 - the C-stick position last frame, for the */
    s8 lastCStickY;     /* +0x3   movement AccumulateStickWiggle adds */
    s32 wiggleAmount;   /* +0x4 */
    s32 wiggleGoal;     /* +0x8 */
    u32 wiggleTicks;    /* +0xC - frames counted; bits 3-4 animate the prompt */
    s32 wiggleStage;    /* +0x10 - set by the struggling actor, read back by script */
    u8 pad14[0x18 - 0x14];
} StickWiggle; /* 0x18 bytes */

/* The pad slot the struggling actors pass, unread, to the meter's functions. */
extern s8 g_stickWigglePadSlot;

/* Every function below except StartStickWiggle and ClearStickWiggle takes a
 * pad slot it never reads: the callers all load it before the call. */
void StartStickWiggle(s32 unused, s32 goal);
s32 GetStickWiggleAmount(s32 padSlot);
s32 IsStickWiggleGoalReached(s32 padSlot);
void StopStickWiggle(s32 padSlot);
s32 GetStickWiggleStage(s32 padSlot);
void SetStickWiggleStage(s32 padSlot, s32 stage);
void CompleteStickWiggle(s32 padSlot);

/* Clears the meter. */
void ClearStickWiggle(void);

extern StickWiggle g_stickWiggle;

struct LevelData;

void AccumulateStickWiggle(s32 unused, s32 ticks, struct LevelData *level);

void DrawStickWigglePrompt(void);

#endif
