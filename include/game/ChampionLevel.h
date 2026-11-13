#ifndef GAME_CHAMPIONLEVEL_H
#define GAME_CHAMPIONLEVEL_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ModelExtraData.h"
#include "game/ActorSnapshot.h"
#include "game/GameSystem.h"
#include "game/Scene.h"
#include "game/RenderEngine.h"
#include "game/PadTriggerPopup.h"
#include "game/LevelTransitionParams.h"
#include "game/Color4f.h"
#include "game/Quads.h"
#include "game/DrawPlayerMarkerBillboard.h"
#include "game/LoadLevelThread.h"
#include "game/MotionSweep.h"
#include "game/StickWiggle.h"
#include "game/TableSearch.h"
#include "game/TimingCountdown.h"
#include "game/GameState.h"

struct LevelData;

void NoStateHandler(void);

void DismissLevelMessageOnStart(struct LevelData *level, PadSlot *activePad, f32 dt);

s32 IsLevelMessageHoldingDispatch(struct LevelData *level, PadSlot *pad, f32 dt);

void StartChampionFade(void);

s32 GetCoursePlanetIndex(void);

void GrantActivePlayerLaunchBoost(void);

struct Actor *SwapActivePlayerActor(s32 kind, struct Actor *newFrog);

void PointAimAt(Vec *target);

void CountFrogOutOfBoundsFrame(void);

/* The values GetLevelDataValue reads for the event scripts. The ACTIVE_ ones
 * read the active player; the PLAYER_ ones, all but PLAYER_COUNT, read
 * the player passed with them. */
typedef enum LevelDataValue {
    LEVEL_VALUE_FINISH_BONUS = 0,              /* LevelData.finishBonus */
    LEVEL_VALUE_SUB_STATE = 1,                 /* LevelData.subState */
    LEVEL_VALUE_PHASE_STEP = 2,                /* LevelData.phaseStep */
    LEVEL_VALUE_TURN_NUMBER = 3,               /* LevelData.turnsTaken + 1 */
    LEVEL_VALUE_ACTIVE_PLAYER_MODEL = 4,       /* the active player's character model (parts[0]) */
    LEVEL_VALUE_ACTIVE_FROG = 5,               /* the active player's frog */
    LEVEL_VALUE_PLAYER_CHARACTER_KIND = 6,     /* the player's character model's modelKind */
    LEVEL_VALUE_ACTIVE_FROG_KIND = 7,          /* the active player's frog's modelKind (FrogKind) */
    LEVEL_VALUE_LEVEL_MODE = 8,                /* LevelData.levelMode */
    LEVEL_VALUE_START_ZONE = 9,                /* LevelData.startZone + 1 */
    LEVEL_VALUE_AIM_ZONE = 10,                 /* LevelData.aimZone + 1 */
    LEVEL_VALUE_ACTIVE_PLAYER_STROKE_INDEX = 11, /* the active player's strokeIndex */
    LEVEL_VALUE_PLAYER_FINISHED = 12,          /* whether the player has holed out */
    LEVEL_VALUE_PLAYER_SCORE = 13,             /* the player's score */
    LEVEL_VALUE_PLAYER_COUNT = 14,             /* LevelData.playerCount */
    LEVEL_VALUE_ACTIVE_PLAYER = 15,            /* LevelData.activePlayer */
    LEVEL_VALUE_PLAYER_IS_CPU = 16,            /* whether the player has no pad slot */
    LEVEL_VALUE_ACTIVE_PLAYER_MODEL_2 = 17,    /* the active player's first gimmick model (parts[1]) */
    LEVEL_VALUE_ACTIVE_PLAYER_MODEL_3 = 18,    /* the active player's second gimmick model (parts[2]) */
    LEVEL_VALUE_PLAYER_CONTROL_SCHEME = 19     /* the player's controlScheme */
} LevelDataValue;

s32 GetLevelDataValue(LevelDataValue kind, s32 player);

void AddPlayerSlotFloatDelta(s32 index, f32 delta);

void AddPlayerSlotCounterDelta(s32 index, s32 delta);

/* Ends item `id` if it is the active one (g_levelData->activeItem); returns whether it did. */
s32 CancelActiveItem(s32 id);

s32 UseStockedItem(s32 kind);

s32 GetStickWorldDirection(Vec *out);

struct ActorSnapshot *AllocSnapshotRingSlot(void);

s32 RewindSnapshotRing(s32 steps);

/* Puts the actor back as `snapshot` recorded it. */
void RestoreActorSnapshot(ActorSnapshot *snapshot, Actor *actor, ModelExtraData *extra);

/* Records the actor's pose in `snapshot`. */
void SaveActorSnapshot(ActorSnapshot *snapshot, Actor *actor, ModelExtraData *extra);

/* Adds the actor's pose to the level's snapshot ring buffer when it is the tracked actor. */
void PushActorSnapshot(Actor *actor, ModelExtraData *extra);

void RecordPlayerTurn(void);

void DrawCameraTargetBillboard(struct LevelData *level, Scene *scene);

BOOL InstallChannel6ScrollMtx(Actor *node, void *item);

void DrawDebugHighlightRect(ViewportRect *rect, SceneView *actorObj, f32 x0, f32 y0, f32 x1, f32 y1, f32 scale);

/* `scene` is not read. */
void DrawLevelSlotHighlights(struct LevelData *level, struct Scene *scene);

void RandomizeWind(struct LevelData *level);

Actor *SpawnAttachedGimmickModels(struct PlayerState *player, s32 kind);

void SpawnLevelPlayer(struct LevelData *level, s32 playerIndex, LevelTransitionPlayerRecord *entry);

void SetLevelSubState(s32 newState);

s32 UpdateChampionGiveUpPhase(struct LevelData *levelData, PadSlot *pad, f32 dt);

s32 UpdateChampionFlyoverPhase(struct LevelData *level, PadSlot *pad, f32 dt);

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

void ApplyChampionAimInput(struct LevelData *levelData, SceneView *view, PadSlot *pad, f32 dt);

s32 AdvanceChampionTurn(struct LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateChampionSwingPhase(struct LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateChampionPowerPhase(struct LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateChampionAimPhase(struct LevelData *level, PadSlot *pad, f32 dt);

void OnLevelPadTick(PadSlot *pad);

void OnLevelPadRead(PadSlot *pad);

void PlaceAimTurnChildActors(struct PlayerState *player, Actor *child, Actor *childB);

s32 SetupLevelStateTurn(struct LevelData *level, PadSlot *pad, f32 dt);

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
