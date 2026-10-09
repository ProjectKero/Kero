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

/* GAME_STATE_WORLD_HUB (3)'s real init/update/exit - see this header's
 * own struct writeup and include/game/GameState.h's enum entry. The slot
 * signatures are the uniform per-slot convention resolved in
 * game/GameStates.c (init: void, update: (s32), exit: void); MainLoop's
 * boot/transition dispatch leaves the table base in r3 as an indirect-call
 * pointer-load artifact that no init function reads. */
void InitWorldHubState(void);

void ExitWorldHubState(void);

void UpdateWorldHubState(s32 elapsedFrames);

void UpdateCourseSelectPickerHighlight(WorldHubState *state, WorldHubIdleTimer *player, struct SceneView *view, PadSlot *pad,
                                       f32 dt);

/* Real substep-0 handler (phase 0, was fn_800464E8) - the
 * confirmed "idle/browse" phase (see game/UpdateCourseSelectHintMenu.c's
 * own extern comment, which already names substep 0 this way from the
 * hint-menu family's own return-to-idle dispatch). See this function's own
 * file for the full writeup, including the "which model is the player
 * pointing at" test and the idle timers it runs. Shares
 * UpdateCourseSelectSelection's own real 3-arg substep signature. */
s32 UpdateCourseSelectIdle(WorldHubState *state, PadSlot *pad, f32 dt);

/* Real substep 1/2/3 handlers (phases 1-3) - a 3-tier hint/
 * tutorial menu tree reachable from this screen (exact real trigger/on-
 * screen text not identified - only the widget plumbing, dispatch values,
 * and shared state fields are confirmed via ground-truth disasm). See
 * each function's own file for the full writeup. All 3 share
 * UpdateCourseSelectSelection's own real 3-arg substep signature,
 * even though `pad` goes unused by all 3 (same "real shared function-
 * pointer-table signature" convention as that sibling). */
s32 UpdateCourseSelectHintMenu(WorldHubState *state, PadSlot *pad, f32 dt);

s32 UpdateCourseSelectHintSubmenu(WorldHubState *state, PadSlot *pad, f32 dt);

s32 UpdateCourseSelectHintCategoryBrowser(WorldHubState *state, PadSlot *pad, f32 dt);

void ToggleFuvObject(WorldHubState *state, s32 id);

/* Real substep-4 handler (phase 4) - the transition-out step
 * this hint-menu family funnels into: fades the shared g_fadeState
 * widget, then jumps to a real GAME_STATE based on
 * state->pendingTransitionKind. See this function's own file for the full
 * writeup. */
s32 UpdateCourseSelectTransitionOut(WorldHubState *state, PadSlot *pad, f32 dt);

void RequestCourseSelectTransitionOut(s32 kind, s32 ctxOrId);

/* Real substep 5 AND 6 handler (phases 5 and 6 both point here) - the
 * confirm ("5") / cancel ("6") planet-tilt animation. See this function's
 * own file for the full writeup, including the real
 * `orientationBlend` field (+0x5C) and quaternion scratch buffers
 * (+0x60/+0x70/+0x80/+0x90) it introduces. */
s32 UpdateCourseSelectPlanetTilt(WorldHubState *state, PadSlot *pad, f32 dt);

void RotateWorldCarousel(s32 from, s32 to, f32 blend);

/* Real substep-7 handler (was fn_800451D4) - the confirmed "look up this
 * world's localized name" AND "pad-driven world/course cursor + smoothed
 * carousel rotation" step. See this file's own struct-level comment and
 * this function's own file for the full writeup. Like every substep it is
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

void *GetGlobalStateField(void);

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
