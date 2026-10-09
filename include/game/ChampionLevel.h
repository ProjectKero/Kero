#ifndef GAME_CHAMPIONLEVEL_H
#define GAME_CHAMPIONLEVEL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"
#include "game/ActorSnapshot.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/Scene.h"
#include "game/RenderEngine.h"
#include "game/RenderPipeline.h"
#include "game/PadTriggerPopup.h"
#include "game/SpawnAttachedGimmickModels.h"
#include "game/LevelTransitionParams.h"
#include "game/LocalizedText.h"
#include "game/Color4f.h"
#include "game/DrawQuad.h"
#include "game/TextureCacheEntry.h"

struct LevelData;
#include "game/TexObjCache.h"
#include "game/Message.h"

void NoStateHandler(void);

void DismissLevelMessageOnStart(struct LevelData *level, PadSlot *activePad);

s32 IsLevelMessageHoldingDispatch(struct LevelData *level, PadSlot *pad, f32 dt);

void StartChampionFade(void);

s32 GetCoursePlanetIndex(void);

void SetCurrentSlotFlag0x92(void);

struct Actor *SwapActivePlayerActor(s32 kind, struct Actor *newFrog);

void PointAimAt(Vec *target);

void IncrementStickyErrorCounter(void);

s32 GetLevelDataValue(s32 a, s32 b);

void AddPlayerSlotFloatDelta(s32 index, f32 delta);

void AddPlayerSlotCounterDelta(s32 index, s32 delta);

/* Ends item `id` if it is the active one (g_levelData->activeItem); returns whether it did. */
s32 CancelActiveItem(s32 id);

s32 UseStockedItem(s32 kind);

s32 GetStickWorldDirection(Vec *out);

struct ActorSnapshot *AllocSnapshotRingSlot(void);

s32 RewindSnapshotRing(s32 a);

/* Puts the actor back as `snapshot` recorded it. */
void RestoreActorSnapshot(ActorSnapshot *snapshot, Actor *actor, RenderSlotExtraData *extra);

/* Records the actor's pose in `snapshot`. */
void SaveActorSnapshot(ActorSnapshot *snapshot, Actor *actor, RenderSlotExtraData *extra);

/* Adds the actor's pose to the level's snapshot ring buffer when it is the tracked actor. */
void PushActorSnapshot(Actor *actor, RenderSlotExtraData *extra);

void RecordPlayerTurn(void);

void DrawCameraTargetBillboard(struct LevelData *level, Scene *scene);

BOOL InstallChannel6ScrollMtx(Actor *node, void *item);

void DrawDebugHighlightRect(ViewportRect *rect, void *actorObj, f32 a, f32 b, f32 c, f32 d, f32 e);

/* `scene` is not read. */
void DrawLevelSlotHighlights(struct LevelData *level, struct Scene *scene);

void TurnSlot7ToRandomHeading(void *ctx, s32 a, s32 flags, void *actorObj);

Actor *SpawnAttachedGimmickModels(GimmickPartOwner *owner, s32 kind);

void SpawnLevelPlayer(struct LevelData *level, s32 playerIndex, LevelTransitionPlayerRecord *entry);

void SetLevelSubState(s32 newState);

s32 UpdateChampionCompletionPhase(struct LevelData *arg0, PadSlot *pad, f32 dt);

s32 UpdateChampionResultsTransitionPhase(struct LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateChampionCameraPhase(struct LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateChampionDialogPhase(struct LevelData *level, PadSlot *pad, f32 dt);

s32 PopupItemListCallback(PadTriggerPopupRecord *record, s32 op, s32 arg);

void AimPlayerAtTarget(struct LevelData *level, s32 playerIndex);

/* Picks the course's kind and sub-kind (g_levelData+0x2CE/0x2CF) and flags the render slots for them. */
void PickCourseKinds(void);

/* Aims the current player's actor along the sweep's heading (its third basis row, the other
 * rows worked out from it), places the aim's child actors and, depending on
 * the scene view's camera mode, moves the view's eye goal along the aim line. */
void AimLevelPlayerAlongDirection(struct LevelData *level, struct MotionSweep *sweep);

void ApplyChampionAimInput(struct LevelData *level, SceneView *view, PadSlot *pad, f32 dt);

s32 AdvanceChampionTurn(struct LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateChampionSwingPhase(struct LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateChampionPowerPhase(struct LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateChampionAimPhase(struct LevelData *level, PadSlot *pad, f32 dt);

void OnLevelPadTick(PadSlot *pad);

void OnLevelPadRead(PadSlot *pad);

void PlaceAimTurnChildActors(struct PlayerState *player, Actor *child, Actor *childB);

s32 SetupLevelStateTurn(struct LevelData *arg0, PadSlot *arg1, f32 dt);

void UpdateLevelState(s32 elapsedFrames);

void ExitLevelState(void);

/* The champion level state's setup once its scene has loaded (see the .c). */
void FinishChampionLevelLoad(struct LevelData *level);

void InitLevelState(void);

/* Sound event ids, halfword-indexed by the thrown actor's extraData field 0x78. */
extern u16 g_frogKindSfxIds[];

/* The sound bank each character's voice lives in, indexed by character id. */
extern u8 g_characterVoiceBanks[20];

/* Champion mode's fade colors (.data, game/ChampionLevel.c):
 * {0,0,0,0.3} fading to transparent black. */
extern Color4f g_messageDimColor;

extern Color4f g_messageDimClearColor;

/* The three backdrop pieces of a popup row, highlighted first, then plain (PopupItemListCallback). */
extern TexturedRect g_itemListPopupRects[6];

#endif
