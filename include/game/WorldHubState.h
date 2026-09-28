#ifndef _GAME_WORLDHUBSTATE
#define _GAME_WORLDHUBSTATE

#include <dolphin/types.h>
#include "game/TextWindow.h"
#include "game/Movie.h"
#include "game/GameSystem.h"
#include "game/TextureCacheEntry.h"
#include "game/DrawItemListSetup.h"
#include "game/WidgetRecord.h"
#include <dolphin/mtx.h>
#include "game/PadTriggerPopup.h"
#include "game/WorldHubCourse.h"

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
#include "game/CollisionNode.h"
#include "game/DrawQuad.h"

/* Real per-frame state for GAME_STATE_WORLD_HUB (3) - the "pick a
 * planet" world-select screen, confirmed via a real screenshot (a rotating
 * 3D "Ribbetopia" planet model with its name/description). Allocated
 * (Z_Malloc(0x230), zeroed) by InitWorldHubState and pointed
 * to by the real global `g_selectScreenState` - the SAME global
 * GAME_STATE_CHARACTER_SELECT's own CharacterSelectState uses (the 2
 * states are never live at once, so they share one allocation slot).
 *
 * WorldHubState is 0x230 bytes, the EXACT same size as
 * CharacterSelectState, and shares that struct's 0x14 (helpOverlayHandle)
 * and 0x154 (helpOverlayWanted) fields byte-for-byte (confirmed via 3
 * independent call sites each: SetupHelpPopupWidget/ReleasePadTriggerPopupRecord alloc/free gated on
 * these same offsets) - strong evidence both "carousel" menu screens were
 * built from one shared template. Only fields touched by
 * Init/Update/Exit/UpdateCourseSelectSelection are named here; most of
 * the 0x230 bytes remain unconfirmed padding.
 *
 * THE REAL 3D ROTATION MECHANISM (see InitWorldHubState.c and
 * UpdateCourseSelectSelection.c for the full writeup): unlike
 * CharacterSelectState's own "carousel" field (highlightPulsePhase, later
 * found to only feed a 2D color-tint blend), this screen's rotation is a
 * REAL Mtx44-based transform - InitWorldHubState calls
 * game/BuildRotationMatrices.c's own `RotYToMtx44` (a real Y-axis
 * rotation-matrix builder: Mtx44Identity + SinCosPoly) once per spawned
 * planet actor and copies the resulting 3x3 rotation submatrix into that
 * actor's own render-slot transform fields (+0x44..+0x64 on the shared
 * `g_renderSlotHandleTable[2]` record - the SAME field range game/CharacterSelectState.c's
 * own render-slot write touches, confirming this is a real GX/actor
 * transform slot, not 2D UI state). UpdateCourseSelectSelection then
 * RE-BUILDS that same 3x3 submatrix every frame during a world-switch
 * transition by hand (inlined SinCosPoly + paired-single ps_merge/ps_neg,
 * matching RotYToMtx44's exact cos/0/-sin / 0/1/0 / sin/0/cos cell layout),
 * blending the Y-axis angle between 2 entries of `g_worldHubCarouselAngles` via
 * GetHermiteWeight01 - and those angle entries are REAL evenly-spaced
 * carousel positions: `g_worldHubCarouselAngles[0..5]` = {pi, 1.885, 0.6283, -0.6283,
 * -1.885, -pi} radians, i.e. {180, 108, 36, -36, -108, -180} degrees - 5
 * positions exactly 72 degrees apart around a full circle (the +-180
 * degree entries are the same physical spot mod 2*pi). This IS the real
 * rotating carousel: each of up to 5 visible planets sits at its own
 * 72-degree Y-axis rotation slot, and confirming a new world smoothly
 * rotates the shared render slot's transform from its old slot angle to
 * its new one via a real Hermite-eased Mtx44 rotation, not a 2D sprite
 * swap. */
typedef struct WorldHubState {
    u8 phase;         /* 0x00: index into UpdateWorldHubState's substep table (0-11); substep 0 can return 11 */
    u8 prevPhase;     /* 0x01: previous phase, latched whenever phase changes */
    u8 phaseEntered;  /* 0x02: reset to 0 on every phase change; UpdateCourseSelectSelection (substep 7) checks this ==0 to run its own one-time phase-entry setup (allocate the cursor widget, look up + store this world's localized name) */
    u8 pendingTransitionKind; /* 0x03: read by UpdateCourseSelectTransitionOut (substep 4) to pick which real GAME_STATE g_nextGameStateIndex becomes once the shared fade-state struct (g_fadeState) finishes fading out: 0->GAME_STATE_LOGO, 1->GAME_STATE_SAVE_SLOT_SELECT, 2->GAME_STATE_SAVE_SCREEN, 4->GAME_STATE_FRONT_END, 5->GAME_STATE_BOTTLE_CAP (value 3 is a real no-op: skips the whole dispatch that call). UPDATED 2026-09-10: rawdiff confirms value 4 is its own explicit `case 4:`, NOT a generic `default:` catch-all - any value >5 falls out of the switch doing nothing (retail's real compiled binary comparison tree has an explicit `bge <exit>` after the `case 5` test that a true `default:` label could never produce). Only value CONFIRMED set within substeps 0-6 is 4, by UpdateCourseSelectHintSubmenu (substep 2)'s own "line 1" choice. UPDATED 2026-09-11: found the real external trigger, game/RequestCourseSelectTransitionOut.c (address 0x80045D9C) - sets pendingTransitionKind to its own `kind` parameter (0-5, whichever the caller passes) and forces phase to 4/phaseEntered to 0, genuinely entering this flow from outside substeps 0-7. UPDATED 2026-09-18: TRUE 100%, real caller found - OpForwardTwoValues23 (game/ActorEventHandlerCluster_80027300.c, 0x80027378), a g_actorEventOpcodeTable 2-value forwarder, so the real values 0/1/2/5 actually get passed in practice remain unconfirmed (depends on that opcode's own argSlots at runtime). */
    u8 pad04[8 - 4];  /* 0x04: unconfirmed */
    f32 pulsePhase;   /* 0x08: advances by elapsedFrames*kWorldHubTickSeconds each Update call and wraps at kWorldHubPulsePeriod - same accumulator shape as CharacterSelectState's own (ruled-out) highlightPulsePhase. ALSO independently written/read by UpdateCourseSelectPlanetTilt (substep 5/6, was fn_800459BC) as a local 0..lbl_8029D3C8 flash/glow timer while state->phase==5 - real intentional dual-purpose field reuse or a coincidental offset collision, not chased further. */
    WidgetRecord *cursorWidget; /* 0x0C: an AllocWidgetRecord-allocated list/cursor widget handle, opened by UpdateCourseSelectSelection's phase-entry setup, closed via fn_800BAF34/ToggleRecordFlagAndTeardown/fn_800BA768 */
    PadTriggerPopupRecord *activePopupWidget; /* 0x10: the popup the current phase is polling (GetPadTriggerPopupResult), then releases: the hint menus' SetupHelpPopupWidget boxes and the pause menu's CONTINUE/QUIT and Yes/No popups. Distinct from cursorWidget and helpOverlayHandle. */
    u32 helpOverlayHandle; /* 0x14: SAME offset/role as CharacterSelectState's own field - an SetupHelpPopupWidget-allocated handle, freed via ReleasePadTriggerPopupRecord when helpOverlayWanted becomes 0 */
    s32 planetActorCount; /* 0x18: count of successfully-spawned planet actors, incremented once per successful entry in Init's own per-course spawn loop */
    CollisionNode *field0x1C; /* 0x1C: the first model node Init spawns (g_courseSelectModels[0], also stored at g_renderSlotHandleTable[0x18F]); handed to SetupVec3AddPairedSingle with the active view by Init, ticked via fn_80010F90 by substeps 0-3 */
    void *planetActors[(0x38 - 0x20) / 4]; /* 0x20: one spawned planet-actor pointer per g_resolvedCourseHandle.templates entry (bounded by g_resolvedCourseHandle.courseCount, empirically <=6 here since state->pads immediately follows at 0x38) - see include/game/ResolvedCourseHandle.h */
    PadSlot *pads[4]; /* 0x38: SAME offset/shape as CharacterSelectState's own pads[4] - this frame's 4 cached PadSlot pointers, refreshed every catch-up tick */
    s32 overrideTextureId; /* 0x48: when not -1, the texture binding render slot 3's first primitive draws with (SetupWorldHubScene); starts at -1 */
    s32 field0x4C; /* 0x4C: render slot 4's first-primitive texture binding (SetupWorldHubScene); substep 5/6 (game/UpdateCourseSelectPlanetTilt.c) fades it in, and a negative value skips that. */
    Vec spinRate; /* 0x50: per-axis spin of render slot 2's model, radians per second, randomized by SetupWorldHubScene and applied by DrawWorldHubScene while phase < 5 */
    f32 orientationBlend; /* 0x5C: substep 5/6's own (game/UpdateCourseSelectPlanetTilt.c, was fn_800459BC) 0..lbl_8029D384 progress accumulator driving a Hermite-eased QuatSlerp planet-tilt animation - see that file's own writeup. Distinct field from worldTransitionBlend (+0xA0) despite the similar role/shape. */
    u8 pad60[0xA0 - 0x60]; /* 0x60: 4 real 0x10-byte quaternion scratch buffers (+0x60/+0x70 "ambient" from/to, +0x80/+0x90 "render-slot" from/to) confirmed via game/UpdateCourseSelectPlanetTilt.c's own fn_80142CB4/fn_80143340/QuatSlerp call shapes - kept as one raw block rather than 4 named f32[4] fields since only that one function touches them so far. */
    f32 worldTransitionBlend; /* 0xA0: 0..1-ish progress accumulator (advances by elapsed deltaTime while targetWorldIndex != currentWorldIndex) driving the Hermite-eased Y-axis rotation blend between the old and new world's carousel angle */
    s8 targetWorldIndex;  /* 0xA4: world slot the pad is currently steering toward (wraps 0..4 - 5 visible carousel slots) */
    s8 currentWorldIndex; /* 0xA5: world slot actually displayed/committed; snapped to targetWorldIndex once worldTransitionBlend crosses its threshold */
    u8 pad_a6[0xA8 - 0xA6]; /* 0xA6: unconfirmed */
    WorldHubWorld worldSlots[5]; /* 0xA8: one per carousel planet, render slots 5-9 */
    u8 pad148[0x14C - 0x148]; /* 0x148: unconfirmed */
    s8 cursorCourseIndex; /* 0x14C: which course within worldSlots[currentWorldIndex] the pad cursor currently highlights */
    u8 field0x14D;    /* 0x14D: the chosen course's WorldHubCourseSlot.characterId, copied on A-button confirm */
    u8 field0x14E;    /* 0x14E: the chosen course's WorldHubCourseSlot.courseIndex, copied on A-button confirm */
    u8 field0x14F;    /* 0x14F: cleared to 0 on A-button confirm */
    s32 field0x150; /* 0x150: nonzero -> Update's phase-7 draw step (DrawWorldHubCourseList) is SKIPPED */
    s32 helpOverlayWanted; /* 0x154: SAME offset/role as CharacterSelectState's own unk154 - nonzero while PAD_BUTTON_X is held (gates the help overlay), reset every substep-7 phase entry */
    u8 pad158[0x15C - 0x158]; /* 0x158: unconfirmed */
    u32 worldMask; /* 0x15C: bit per world with a course the save slot has unlocked, OR the save slot's own world mask (SetupWorldHubScene) */
    TextureCacheEntry texCache[6]; /* 0x160: filled from the map-select asset by Init, except [1] */
    void *dvdAssetEntry; /* 0x1A8: SAME offset/role as CharacterSelectState's own field - LoadDvdAssetEntry's returned decompressed-asset pointer, cached for teardown */
    Movie *movie; /* 0x1AC: the video playing, if any; drawn by Update */
    s32 movieIndex; /* 0x1B0: which movie (g_moviePaths index) and subtitle set is playing */
    TextWindowState *textWindow; /* 0x1B4: the video's subtitles, drawn by Update */
    DrawItemList *msgTexCacheSlot; /* 0x1B8: a GetTextureCacheSlot() result cached during Init */
    s32 field0x1BC;   /* 0x1BC: msgTexCacheSlot->items[0].unk8 (its texture index) as loaded */
    /* 0x1C0-0x1EC: 3 identical 0x10-byte "pulse animation" records (u8
     * phase; pad[3]; f32 timer; f32 threshold; void *actorHandle) -
     * CONFIRMED real shape via substep 0 (game/UpdateCourseSelectIdle.c,
     * was fn_800464E8/fn_800467F4)'s own ground-truth disasm: only the
     * FIRST (pickerXxx, @0x1C0) and THIRD (blinkXxx, @0x1E0) records are
     * touched by that substep; the middle one (@0x1D0) is initialized
     * identically but never read back by it - real consumer, if any, not
     * found yet. */
    u8 pickerPhase;    /* 0x1C0: substep 0's own local sub-state machine (0/1/4/5) for the stick-driven "planet picker" highlight-ring actor (field0x1CC) - advanced by that substep's own static helper from analog-stick deadzone input. */
    u8 pad1C1[0x1C4 - 0x1C1]; /* 0x1C1: unconfirmed */
    f32 pickerTimer;     /* 0x1C4: counts up by dt while pickerPhase==0/4, compared against pickerThreshold */
    f32 pickerThreshold; /* 0x1C8: randomized (10*rand()+5 or 15*rand()+7.5, per substep 0's own ground-truth disasm) re-arm interval for pickerTimer */
    void *field0x1CC; /* 0x1CC: CONFIRMED set from field0x1C at substep 0's own phase-entry (game/UpdateCourseSelectIdle.c) - the "planet picker" highlight-ring actor handle, also read by substep 5/6 (game/UpdateCourseSelectPlanetTilt.c) as a handle argument to fn_800482D4 during its own phase-5 one-time setup. */
    u8 field0x1D0;     /* 0x1D0: set to 0 at substep 0's own phase-entry, same shape as pickerPhase/blinkPhase - real consumer not found yet */
    u8 pad1D1[0x1D4 - 0x1D1]; /* 0x1D1: unconfirmed */
    f32 field0x1D4;    /* 0x1D4: set to 0.0 at substep 0's own phase-entry, same shape as pickerTimer/blinkTimer - real consumer not found yet */
    f32 field0x1D8;    /* 0x1D8: set to 10.0 (lbl_8029D3E8) at substep 0's own phase-entry, same shape as pickerThreshold/blinkThreshold - real consumer not found yet */
    void *field0x1DC;  /* 0x1DC: set from planetActors[0] at substep 0's own phase-entry, same shape as field0x1CC/field0x1EC - real consumer not found yet */
    u8 blinkPhase;     /* 0x1E0: substep 0's own local sub-state machine (0/1/2) driving field0x1EC's own periodic "bob/blink" animation clip (fn_800478EC, random clip index 6-9) */
    u8 pad1E1[0x1E4 - 0x1E1]; /* 0x1E1: unconfirmed */
    f32 blinkTimer;    /* 0x1E4: counts up by dt while blinkPhase==0, compared against blinkThreshold */
    f32 blinkThreshold; /* 0x1E8: randomized (10*rand()+10, per substep 0's own ground-truth disasm) re-arm interval for blinkTimer */
    void *field0x1EC; /* 0x1EC: CONFIRMED set from planetActors[1] at substep 0's own phase-entry (game/UpdateCourseSelectIdle.c) - a cached actor/UI-element handle whose own +0x10 is a bitflag word (bit 0x40 toggled by substep 5/6's own confirm/cancel transition) and which is passed directly to fn_800478EC. */
    u8 digitGlyphIndices[8]; /* 0x1F0: per-slot glyph/sub-rect selector (0 = no glyph drawn) consumed by Update's own phase-8 draw loop - draws up to 8 glyphs from a shared texture, each a 16-byte-stride DrawQuadOffsetX variant of the same base rect, 42px apart; real semantic meaning (a digit string? a hole-count readout?) unconfirmed */
    u8 pad1F8[0x1FC - 0x1F8]; /* 0x1F8: unconfirmed */
    struct {
        void *handle; /* freed via Z_Free if non-NULL, then cleared - Exit's own per-slot teardown loop */
        u32 unk4;     /* companion word, real meaning unconfirmed - never independently read in Init/Update/Exit */
    } iconSlots[5];   /* 0x1FC: 5 heap-allocated per-planet-icon handles (stride 8), all freed by Exit's own loop */
    s32 field0x224;   /* 0x224: nonzero gates one of Update's draw-phase branches (BindTextTexture/MTRandomSmall/DrawTiledScrollBackground block) */
    u8 paused;        /* 0x228: the pause menu is up; UpdateWorldHubPauseMenu runs instead of the phase handlers */
    u8 pauseMenuStep; /* 0x229: UpdateWorldHubPauseMenu's step: 0 plain pause, 1 open CONTINUE/QUIT, 2 poll it, 3 poll the quit Yes/No */
    u8 pad22A[0x230 - 0x22A]; /* 0x22A: unconfirmed */
} WorldHubState;

/* GAME_STATE_WORLD_HUB (3)'s real init/update/exit - see this header's
 * own struct writeup and include/game/GameState.h's enum entry. The slot
 * signatures are the uniform per-slot convention resolved in
 * game/GameStates.c (init: void, update: (s32), exit: void); MainLoop's
 * boot/transition dispatch leaves the table base in r3 as an indirect-call
 * pointer-load artifact that no init function reads. */
void InitWorldHubState(void);
void UpdateWorldHubState(s32 elapsedFrames);
void ExitWorldHubState(void);

/* Real substep-0 handler (phase 0, was fn_800464E8) - the
 * confirmed "idle/browse" phase (see game/UpdateCourseSelectHintMenu.c's
 * own extern comment, which already names substep 0 this way from the
 * hint-menu family's own return-to-idle dispatch). See this function's own
 * file for the full writeup, including the stick-direction "which planet
 * is the player pointing at" hit-test loop and the pickerPhase/blinkPhase
 * pulse-animation sub-state machines it introduces. Shares
 * UpdateCourseSelectSelection's own real 3-arg substep signature. */
s32 UpdateCourseSelectIdle(WorldHubState *state, PadSlot *pad, f32 dt);

/* Real substep-7 handler (was fn_800451D4) - the confirmed "look up this
 * world's localized name" AND "pad-driven world/course cursor + smoothed
 * carousel rotation" step. See this file's own struct-level comment and
 * this function's own file for the full writeup. Like every substep it is
 * called with state->pads[0] and one fixed 1/30 s tick (kWorldHubTickSeconds),
 * once per elapsed frame. */
s32 UpdateCourseSelectSelection(WorldHubState *state, PadSlot *pad, f32 dt);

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

/* Real substep-4 handler (phase 4) - the transition-out step
 * this hint-menu family funnels into: fades the shared g_fadeState
 * widget, then jumps to a real GAME_STATE based on
 * state->pendingTransitionKind. See this function's own file for the full
 * writeup. */
s32 UpdateCourseSelectTransitionOut(WorldHubState *state, PadSlot *pad, f32 dt);

/* Real substep 5 AND 6 handler (phases 5 and 6 both point here) - the
 * confirm ("5") / cancel ("6") planet-tilt animation. See this function's
 * own file for the full writeup, including the real
 * `orientationBlend` field (+0x5C) and quaternion scratch buffers
 * (+0x60/+0x70/+0x80/+0x90) it introduces. */
s32 UpdateCourseSelectPlanetTilt(WorldHubState *state, PadSlot *pad, f32 dt);

struct Scene;

void UpdateWorldHubPauseMenu(WorldHubState *state, PadSlot *pad, f32 dt);
void SetupWorldHubScene(WorldHubState *state, struct Scene *scene);
void DrawWorldHubScene(WorldHubState *state, struct Scene *scene, f32 dt);
void DrawWorldHubCourseList(WorldHubState *state);

/* Phase 8's substep: always returns -1 (stay in phase 8). */
s32 fn_800451CC(WorldHubState *state, PadSlot *pad, f32 dt);

/* Phases 9-11: the Champion mode cutscene, course start and unlock notices. */
s32 UpdateWorldHubMovie(WorldHubState *state, PadSlot *pad, f32 dt);
s32 StartChampionCourse(WorldHubState *state, PadSlot *pad, f32 dt);
s32 UpdateWorldHubUnlockNotices(WorldHubState *state, PadSlot *pad, f32 dt);
void ToggleFuvObject(WorldHubState *state, s32 id);

/* The hub's substep signature; UpdateWorldHubState's table holds one per
 * phase (0-11). A substep returns the next phase, or a negative value to
 * stay. */
typedef s32 (*WorldHubSubstepFn)(WorldHubState *state, PadSlot *pad, f32 dt);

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

/* The FUV's switchable objects: bit `id` of the save slot's
 * fuvObjectsShown, render slot g_renderSlotHandleTable[0x32 + id]. */
#define FUV_OBJECT_COUNT 0x22
#define FUV_OBJECT_SLOT_BASE 0x32
#define FUV_OBJECT_HIDDEN 0x40

#endif
