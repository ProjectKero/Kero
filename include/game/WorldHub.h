#ifndef GAME_WORLDHUB_H
#define GAME_WORLDHUB_H

#include <dolphin/types.h>
#include "game/TextWindow.h"
#include "game/Movie.h"
#include "game/GameSystem.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"
#include <dolphin/mtx.h>
#include "game/PadTriggerPopup.h"
#include "game/WorldHubCourse.h"
#include "game/CompareLevelTransitionParamRecords.h"
#include "game/Actor.h"
#include "game/DrawQuad.h"
#include "game/WorldHubState.h"
#include "game/RenderSlotExtraData.h"
#include "game/RenderSlotPose.h"
#include "game/ChampionLevel.h"

void UpdateWorldHubPauseMenu(WorldHubState *state, PadSlot *pad, f32 dt);

void UpdateIdleModelActor(Actor *actor, RenderSlotExtraData *extra, f32 dt);

/* GAME_STATE_WORLD_HUB (3)'s init/update/exit - see game/WorldHubState.h
 * and include/game/GameState.h's enum entry. The
 * signatures are the per-slot convention of game/GameStates.c's table
 * (init: void, update: (s32), exit: void). */
void InitWorldHubState(void);

void ExitWorldHubState(void);

void UpdateWorldHubState(s32 elapsedFrames);

void UpdateCourseSelectPickerHighlight(WorldHubState *state, WorldHubIdleTimer *player, struct SceneView *view, PadSlot *pad,
                                       f32 dt);

/* Substep-0 handler (phase 0) - the idle/browse phase the hint-menu
 * family returns to. See its definition for the "which model is the player
 * pointing at" test and the idle timers it runs. Shares
 * UpdateCourseSelectSelection's 3-arg substep signature. */
s32 UpdateCourseSelectIdle(WorldHubState *state, PadSlot *pad, f32 dt);

/* Substep 1/2/3 handlers (phases 1-3) - a 3-tier hint/tutorial menu tree
 * reachable from this screen (the trigger and on-screen text are not yet
 * identified). See each function's definition. All 3
 * share UpdateCourseSelectSelection's 3-arg substep signature, though none
 * of them uses `pad`. */
s32 UpdateCourseSelectHintMenu(WorldHubState *state, PadSlot *pad, f32 dt);

s32 UpdateCourseSelectHintSubmenu(WorldHubState *state, PadSlot *pad, f32 dt);

s32 UpdateCourseSelectHintCategoryBrowser(WorldHubState *state, PadSlot *pad, f32 dt);

void ToggleFuvObject(WorldHubState *state, s32 id);

/* Substep-4 handler (phase 4) - the transition-out step
 * the hint-menu family funnels into: fades the shared g_fadeState
 * widget, then jumps to a GAME_STATE based on
 * state->pendingTransitionKind. */
s32 UpdateCourseSelectTransitionOut(WorldHubState *state, PadSlot *pad, f32 dt);

void RequestCourseSelectTransitionOut(s32 kind, s32 ctxOrId);

/* Substep 5 and 6 handler (phases 5 and 6 both point here) - the
 * confirm (5) / cancel (6) planet-tilt animation, driven by
 * `orientationBlend` (+0x5C) and the quaternion scratch buffers
 * (+0x60/+0x70/+0x80/+0x90). */
s32 UpdateCourseSelectPlanetTilt(WorldHubState *state, PadSlot *pad, f32 dt);

void RotateWorldCarousel(s32 from, s32 to, f32 blend);

/* Substep-7 handler - looks up the world's localized name and runs the
 * pad-driven world/course cursor and the smoothed carousel rotation. See
 * WorldHubState.h for the state struct. Like every substep it is
 * called with state->pads[0] and one fixed 1/30 s tick (kWorldHubTickSeconds),
 * once per elapsed frame. */
s32 UpdateCourseSelectSelection(WorldHubState *state, PadSlot *pad, f32 dt);

/* Phase 8's substep: always returns -1 (stay in phase 8). */
s32 HoldWorldHubPhase(WorldHubState *state, PadSlot *pad, f32 dt);

s32 StartChampionCourse(WorldHubState *state, PadSlot *pad, f32 dt);

s32 UpdateWorldHubUnlockNotices(WorldHubState *state, PadSlot *pad, f32 dt);

void DrawWorldHubCourseList(WorldHubState *state);

void DrawWorldHubScene(WorldHubState *state, struct Scene *scene, f32 dt);

void SetupWorldHubScene(WorldHubState *state, struct Scene *scene);

/* Phases 9-11: the Champion mode cutscene, course start and unlock notices. */
s32 UpdateWorldHubMovie(WorldHubState *state, PadSlot *pad, f32 dt);

void PlayWorldHubMovie(s32 movieIndex);

void *GetWorldHubPlayer(void);

extern const f32 kWorldHubTickSeconds; /* 1/30: the dt every substep is ticked with */

extern const f32 kWorldHubPulsePeriod; /* 12*pi: pulsePhase wraps here */

/* The camera eye positions UpdateCourseSelectPlanetTilt blends between;
 * the rest position is also where InitWorldHubState puts the eye. */
extern Vec g_worldHubCameraRestPos;

extern Vec g_worldHubCameraTiltPos;

/* The 5 carousel slots' Y angles, 72 degrees apart (pi, 3pi/5, pi/5,
 * -pi/5, -3pi/5), plus -pi so a blend from the last slot can wrap. */
extern f32 g_worldHubCarouselAngles[6];

/* Each carousel planet's tilt, radians, about the horizontal axis
 * perpendicular to its position. */
extern f32 g_worldHubPlanetTilts[5];

/* The course list's frame behind the prompt, drawn from resource slot 9. */
extern TexturedRect g_worldHubCourseListPromptRect;

/* The course list's row pieces: [0] the row, [1] the not-yet-cleared
 * mark, [2]/[3] the character icon strip (characters 0-8, then 9 on),
 * [4] the cursor. */
extern TexturedRect g_worldHubCourseListRects[5];

#endif
