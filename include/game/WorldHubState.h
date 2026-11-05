#ifndef _GAME_WORLDHUBSTATE
#define _GAME_WORLDHUBSTATE

#include <dolphin/types.h>
#include "game/TextWindow.h"
#include "game/Movie.h"
#include "game/GameSystem.h"
#include "game/TextureCacheEntry.h"
#include "game/DrawItemList.h"
#include "game/WidgetRecord.h"
#include <dolphin/mtx.h>
#include "game/PadTriggerPopup.h"
#include "game/Actor.h"

/* One row of a world's course list. */
typedef struct WorldHubCourseSlot {
    s8 characterId; /* 0x0 */
    s8 courseIndex; /* 0x1: g_worldHubCourses index, -1 for the rows every unlocked world adds */
} WorldHubCourseSlot;

/* A carousel planet (WorldHubState.worldSlots). */
typedef struct WorldHubWorld {
    f32 spinAngle;   /* 0x00: Y rotation of the planet's own model, radians */
    f32 spinSpeed;   /* 0x04: radians per second */
    f32 highlight;   /* 0x08: 0..1 selection blend; the planet grows with it */
    u8 pad0C[4];
    u8 courseCount;  /* 0x10: rows used in `courses` */
    u8 pad11;
    WorldHubCourseSlot courses[7]; /* 0x12 */
} WorldHubWorld; /* 0x20 bytes */

/* WorldHubIdleTimer.phase: where a hub character is in its idle cycle.
 * The player uses WAIT, WALK, IDLE_POSE and END_IDLE_POSE
 * (UpdateCourseSelectPickerHighlight); the posed model uses WAIT and
 * POSE (UpdateCourseSelectIdle). */
typedef enum WorldHubIdlePhase {
    WORLD_HUB_IDLE_PHASE_WAIT = 0,          /* standing still, counting up to `threshold` */
    WORLD_HUB_IDLE_PHASE_WALK = 1,          /* the player moved; waits until back in the standing pose */
    WORLD_HUB_IDLE_PHASE_POSE = 2,          /* the posed model plays a random pose until it ends */
    WORLD_HUB_IDLE_PHASE_IDLE_POSE = 4,     /* the player's idle pose, held for a random 5-15 seconds */
    WORLD_HUB_IDLE_PHASE_END_IDLE_POSE = 5  /* the player's idle pose is closing */
} WorldHubIdlePhase;

/* An idle timer for one hub character: after a random wait the character
 * plays an idle animation (UpdateCourseSelectIdle). */
typedef struct WorldHubIdleTimer {
    s8 phase;        /* 0x0: WorldHubIdlePhase */
    f32 timer;       /* 0x4: counts up by dt */
    f32 threshold;   /* 0x8: randomized wait before the next idle */
    Actor *actor;    /* 0xC */
} WorldHubIdleTimer;

/* WorldHubState.phase: the index of the handler in the hub's phase table (sWorldHubSubsteps). */
typedef enum WorldHubPhase {
    WORLD_HUB_PHASE_IDLE = 0, /* UpdateCourseSelectIdle */
    WORLD_HUB_PHASE_HINT_MENU = 1, /* UpdateCourseSelectHintMenu */
    WORLD_HUB_PHASE_HINT_SUBMENU = 2, /* UpdateCourseSelectHintSubmenu */
    WORLD_HUB_PHASE_HINT_CATEGORY_BROWSER = 3, /* UpdateCourseSelectHintCategoryBrowser */
    WORLD_HUB_PHASE_TRANSITION_OUT = 4, /* UpdateCourseSelectTransitionOut */
    WORLD_HUB_PHASE_TILT_IN = 5, /* UpdateCourseSelectPlanetTilt: the camera tilts in to pick a world */
    WORLD_HUB_PHASE_TILT_BACK = 6, /* UpdateCourseSelectPlanetTilt: the camera tilts back out to the hub */
    WORLD_HUB_PHASE_SELECTION = 7, /* UpdateCourseSelectSelection */
    WORLD_HUB_PHASE_HOLD = 8, /* HoldWorldHubPhase: tilted in with skipCourseList set; stays until the event scripts move the hub on */
    WORLD_HUB_PHASE_MOVIE = 9, /* UpdateWorldHubMovie */
    WORLD_HUB_PHASE_START_COURSE = 10, /* StartChampionCourse */
    WORLD_HUB_PHASE_UNLOCK_NOTICES = 11 /* UpdateWorldHubUnlockNotices */
} WorldHubPhase;

/* Per-frame state for GAME_STATE_WORLD_HUB (3) - the "pick a planet"
 * world-select screen (a rotating 3D "Ribbetopia" planet model with its
 * name/description). Allocated (Z_Malloc(0x230), zeroed) by
 * InitWorldHubState and pointed to by `g_selectScreenState`, the same
 * global GAME_STATE_PLANET_SELECT's PlanetSelectState uses (the two
 * states are never live at once, so they share one allocation).
 *
 * WorldHubState is 0x230 bytes, the same size as PlanetSelectState, and
 * shares that struct's 0x14 (helpOverlayHandle) and 0x154
 * (helpOverlayWanted) fields: both "carousel" menu screens appear to be
 * built from one shared template. Only fields touched by
 * Init/Update/Exit/UpdateCourseSelectSelection are named here.
 *
 * The 3D rotation (see InitWorldHubState and UpdateCourseSelectSelection):
 * unlike PlanetSelectState's highlightPulsePhase, which only feeds a 2D
 * color-tint blend, this screen rotates with an Mtx44 transform.
 * InitWorldHubState calls `RotYToMtx44` (a Y-axis rotation-matrix
 * builder: Mtx44Identity + SinCosPoly) once per spawned planet actor and
 * copies the resulting 3x3 rotation into that actor's render-slot
 * transform fields (+0x44..+0x64 of the shared `g_actorTable[2]` record,
 * the same range PlanetSelectState's render-slot write touches).
 * UpdateCourseSelectSelection rebuilds that 3x3 every frame during a
 * world-switch transition (the same cos/0/-sin / 0/1/0 / sin/0/cos layout
 * as RotYToMtx44), blending the Y-axis angle between two entries of
 * `g_worldHubCarouselAngles` via GetHermiteWeight01. Those entries are
 * evenly spaced carousel positions: {pi, 1.885, 0.6283, -0.6283, -1.885,
 * -pi} radians, i.e. {180, 108, 36, -36, -108, -180} degrees - 5
 * positions 72 degrees apart around a full circle (the +-180 degree
 * entries are the same spot). Each of up to 5 visible planets sits at its
 * own 72-degree slot, and choosing a new world smoothly rotates the shared
 * render slot's transform from its old slot angle to its new one with a
 * Hermite-eased rotation, not a 2D sprite swap. */
typedef struct WorldHubState {
    u8 phase;         /* 0x00: a WorldHubPhase; the idle handler can return UNLOCK_NOTICES */
    u8 prevPhase;     /* 0x01: previous phase, latched whenever phase changes */
    u8 phaseStep;     /* 0x02: the step within the phase, reset to 0 on every phase change; UpdateCourseSelectSelection (WORLD_HUB_PHASE_SELECTION) checks this ==0 to run its own one-time phase-entry setup (allocate the cursor widget, look up + store this world's localized name) */
    u8 pendingTransitionKind; /* 0x03: read by UpdateCourseSelectTransitionOut (WORLD_HUB_PHASE_TRANSITION_OUT) to pick the GAME_STATE g_nextGameStateIndex becomes once the shared fade-state struct (g_fadeState) finishes fading out: 0->GAME_STATE_NOW_LOADING, 1->GAME_STATE_SAVE_SLOT_SELECT, 2->GAME_STATE_SAVE_SCREEN, 4->GAME_STATE_FRONT_END, 5->GAME_STATE_BOTTLE_CAP; 3 and any value above 5 do nothing. The hub's own phases only ever set 4, by UpdateCourseSelectHintSubmenu's (WORLD_HUB_PHASE_HINT_SUBMENU) "line 1" choice. RequestCourseSelectTransitionOut sets it to its `kind` parameter (0-5) and forces phase to WORLD_HUB_PHASE_TRANSITION_OUT/phaseStep to 0; it is called by the script native OpRequestCourseSelectTransitionOut with a value from the script stack. */
    u8 pad04[8 - 4];  /* 0x04: unconfirmed */
    f32 pulsePhase;   /* 0x08: advances by elapsedFrames*kWorldHubTickSeconds each Update call and wraps at kWorldHubPulsePeriod - same accumulator shape as PlanetSelectState's highlightPulsePhase. UpdateCourseSelectPlanetTilt also uses it as a 0..0.5f flash/glow timer during WORLD_HUB_PHASE_TILT_IN. */
    WidgetRecord *cursorWidget; /* 0x0C: an AllocWidgetRecord-allocated list/cursor widget handle, opened by UpdateCourseSelectSelection's phase-entry setup, closed via SetWidgetRecordCellSize/CloseWidgetRecord/ClearWidgetRecordText */
    PadTriggerPopupRecord *activePopupWidget; /* 0x10: the popup the current phase is polling (GetPadTriggerPopupResult), then releases: the hint menus' SetupHelpPopupWidget boxes and the pause menu's CONTINUE/QUIT and Yes/No popups. Distinct from cursorWidget and helpOverlayHandle. */
    PadTriggerPopupRecord *helpOverlayHandle; /* 0x14: SAME offset/role as PlanetSelectState's own field - an SetupHelpPopupWidget-allocated handle, freed via ReleasePadTriggerPopupRecord when helpOverlayWanted becomes 0 */
    s32 modelCount;          /* 0x18: models spawned so far (Init) */
    Actor *models[7]; /* 0x1C: [0] the player (g_courseSelectModels[0]), then one per
                               * g_resolvedCourseHandle template; the characters and planets
                               * UpdateCourseSelectIdle's A button can point at */
    PadSlot *pads[4]; /* 0x38: SAME offset/shape as PlanetSelectState's own pads[4] - this frame's 4 cached PadSlot pointers, refreshed every catch-up tick */
    s32 overrideTextureId; /* 0x48: when not -1, the texture binding render slot 3's first primitive draws with (SetupWorldHubScene); starts at -1 */
    s32 slot4TexBinding; /* 0x4C: render slot 4's first-primitive texture binding (SetupWorldHubScene); the planet tilt (UpdateCourseSelectPlanetTilt) fades it in, and a negative value skips that. */
    Vec spinRate; /* 0x50: per-axis spin of render slot 2's model, radians per second, randomized by SetupWorldHubScene and applied by DrawWorldHubScene until the camera tilts in (phase < WORLD_HUB_PHASE_TILT_IN) */
    f32 orientationBlend; /* 0x5C: the planet tilt's (UpdateCourseSelectPlanetTilt) 0..1.0f progress accumulator driving a Hermite-eased QuatSlerp planet-tilt animation. Distinct field from worldTransitionBlend (+0xA0) despite the similar role/shape. */
    Quaternion cameraFrom; /* 0x60: the camera basis when the planet tilt starts (UpdateCourseSelectPlanetTilt) */
    Quaternion cameraTo;   /* 0x70: the camera basis the tilt turns to */
    Quaternion planetFrom; /* 0x80: render slot 2's planet basis when the tilt starts */
    Quaternion planetTo;   /* 0x90: the planet basis the tilt turns to */
    f32 worldTransitionBlend; /* 0xA0: 0..1-ish progress accumulator (advances by elapsed deltaTime while targetWorldIndex != currentWorldIndex) driving the Hermite-eased Y-axis rotation blend between the old and new world's carousel angle */
    s8 targetWorldIndex;  /* 0xA4: world slot the pad is currently steering toward (wraps 0..4 - 5 visible carousel slots) */
    s8 currentWorldIndex; /* 0xA5: world slot actually displayed/committed; snapped to targetWorldIndex once worldTransitionBlend crosses its threshold */
    WorldHubWorld worldSlots[5]; /* 0xA8: one per carousel planet, render slots 5-9 */
    u8 pad148[0x14C - 0x148]; /* 0x148: unconfirmed */
    s8 cursorCourseIndex; /* 0x14C: which course within worldSlots[currentWorldIndex] the pad cursor currently highlights */
    u8 chosenCharacterId; /* 0x14D: the chosen course's WorldHubCourseSlot.characterId, copied on A-button confirm */
    s8 chosenCourseIndex; /* 0x14E: the chosen course's WorldHubCourseSlot.courseIndex, copied on A-button confirm */
    u8 introPlayed;   /* 0x14F: cleared on A-button confirm, set once the course's rival intro
                       * movie has played (StartChampionCourse runs twice around it) */
    s32 skipCourseList; /* 0x150: nonzero: tilting in goes to WORLD_HUB_PHASE_HOLD instead of WORLD_HUB_PHASE_SELECTION, and the course list (DrawWorldHubCourseList) is not drawn. Set by OpAdvanceCourseSelectPhase */
    s32 helpOverlayWanted; /* 0x154: SAME offset/role as PlanetSelectState's helpRequested - nonzero while PAD_BUTTON_X is held (gates the help overlay), cleared by WORLD_HUB_PHASE_SELECTION on every frame X is not held */
    u8 pad158[0x15C - 0x158]; /* 0x158: unconfirmed */
    u32 worldMask; /* 0x15C: bit per world with a course the save slot has unlocked, OR the save slot's own world mask (SetupWorldHubScene) */
    TextureCacheEntry texCache[6]; /* 0x160: filled from the map-select asset by Init, except [1] */
    void *dvdAssetEntry; /* 0x1A8: SAME offset/role as PlanetSelectState's own field - LoadDvdAssetEntry's returned decompressed-asset pointer, cached for teardown */
    Movie *movie; /* 0x1AC: the video playing, if any; drawn by Update */
    s32 movieIndex; /* 0x1B0: which movie (g_moviePaths index) and subtitle set is playing */
    TextWindowState *textWindow; /* 0x1B4: the video's subtitles, drawn by Update */
    DrawItemList *msgTexCacheSlot; /* 0x1B8: a GetTextureCacheSlot() result cached during Init */
    s32 savedMsgTexIndex;   /* 0x1BC: msgTexCacheSlot->items[0].texIndex as loaded */
    WorldHubIdleTimer player; /* 0x1C0: the stick-steered player (models[0]): walks, and idles with
                               * a random pose after a while (UpdateCourseSelectPickerHighlight) */
    WorldHubIdleTimer spare;  /* 0x1D0: models[1]; set up like the others but never read */
    WorldHubIdleTimer posed;  /* 0x1E0: models[2], varied with random idle poses
                               * (SetActorPose 6-9); the planet tilt poses it 10/11
                               * and toggles its flag 0x40 */
    u8 digitGlyphIndices[8]; /* 0x1F0: per-slot glyph/sub-rect selector (0 = no glyph drawn) drawn by Update during WORLD_HUB_PHASE_HOLD (phaseStep 3-6, which no known code sets) - draws up to 8 glyphs from a shared texture, each a 16-byte-stride DrawQuadOffsetX variant of the same base rect, 42px apart; meaning (a digit string? a hole-count readout?) unknown */
    u8 pad1F8[0x1FC - 0x1F8]; /* 0x1F8: unconfirmed */
    struct {
        void *handle; /* freed via Z_Free if non-NULL, then cleared - Exit's own per-slot teardown loop */
        u32 pad4;
    } iconSlots[5];   /* 0x1FC: 5 heap-allocated per-planet-icon handles (stride 8), all freed by Exit's own loop */
    s32 staticCountdown;   /* 0x224: nonzero gates one of Update's draw-phase branches (BindTexture/MTRandomSmall/DrawTiledScrollBackground block) */
    u8 paused;        /* 0x228: the pause menu is up; UpdateWorldHubPauseMenu runs instead of the phase handlers */
    u8 pauseMenuStep; /* 0x229: UpdateWorldHubPauseMenu's step: 0 plain pause, 1 open CONTINUE/QUIT, 2 poll it, 3 poll the quit Yes/No */
    u8 pad22A[0x230 - 0x22A]; /* 0x22A: unconfirmed */
} WorldHubState;

struct Scene;

/* The hub's substep signature; UpdateWorldHubState's table holds one per
 * phase (0-11). A substep returns the next phase, or a negative value to
 * stay. */
typedef s32 (*WorldHubSubstepFn)(WorldHubState *state, PadSlot *pad, f32 dt);

/* The FUV's switchable objects: bit `id` of the save slot's
 * fuvObjectsShown, render slot g_actorTable[0x32 + id]. */
#define FUV_OBJECT_COUNT 0x22

#define FUV_OBJECT_SLOT_BASE 0x32

#define FUV_OBJECT_HIDDEN 0x40

#endif
