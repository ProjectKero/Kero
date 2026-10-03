/* The .data span 0x8016E728-0x8016EFF0, the part of
   sweep_data_8016C628.c after the stroke play and attract mode jump tables
   (0x8016E510-0x8016E728). Same mechanical claim as that file: bytes
   verbatim from the retail DOL, pointers confirmed by relocation. */

#include "game/CornerShot.h"
#include "game/DrawItemListSetup.h"
#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/LanguageStringTables.h"
#include "game/DrawQuad.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/SaveSlotSelectDraw.h"
#include "game/ShopMenuGrid.h"
#include "game/UpdateSuddenDeathThrowResult.h"
#include "game/TryClaimFlaggedSlot.h"
#include "game/TryClaimFlaggedSlot2.h"
#include "game/TickActorCode1CParts.h"
#include "game/TickActorCode20.h"
#include "game/sweep_data/TickGadget.h"
#include "game/TickActorCode22.h"
#include "game/ResultsPhases.h"
#include "game/UpdateResultsLeavePhase.h"
#include "game/RunGashaponFrames.h"
#include "game/TickActorCode2E.h"
#include "game/TickActorCode28.h"
#include "game/TickLandingBonusBalloon.h"
#include "game/JpTitlePhases.h"
#include "game/ParticleEffectPresets.h"
#include "game/TickActorCode39.h"
#include "game/TickActorCode3B.h"
#include "game/TickActorCode3A.h"
#include "game/UpdateStrokePlayTransitionPhase.h"
#include "game/UpdateStrokePlayCameraPhase.h"
#include "game/UpdateStrokePlayDialogPhase.h"
#include "game/AdvanceStrokePlayTurn.h"
#include "game/DispatchStrokePlayAimReaction.h"
#include "game/UpdateStrokePlayPowerPhase.h"
#include "game/SetupStrokePlayTurnState.h"
#include "game/AutoAdvanceStrokePlayThrowResult.h"
#include "game/UpdateAttractModeTransitionPhase.h"
#include "game/TickScorecardState.h"
#include "game/sweep_80060BAC.h"
#include "game/sweep_data/sweep_data_80143640.h"
#include "game/sweep_data/sweep_data_8016A5F8.h"
#include "game/AttractMode.h"


#pragma force_active on

/* Accessor search done: no `bl` call or direct load/store found referencing
 * this object directly, but it is byte-identical to this file's own
 * g_strokePlayCharacterPicks above (see that table's comment, and the neighboring
 * g_attractModePhaseHandlers dispatch-table comment) - real evidence this is the same
 * per-"kind" dispatch-slot-selector table shape reused verbatim. Left
 * opaque - no further field shape confirmed. */
u8 g_attractCharacterPicks[0x14] = {
    0x08,0x09,0x13,0x0A,0x0A,0x0B,0x0B,0x0E,0x0E,0x0C,0x0D,0x10,0x10,0x11,0x11,0x0F,
    0x0F,0x12,0x16,0x17,
};

/* 28-entry flat byte lookup: REAL, independently confirmed via already-
 * decompiled project source - game/NewGameSetup.c declares
 * `extern u8 g_attractStartHoles[0x1C];` and indexes it with
 * `MTRandomSmall() % 0x1B` (mod 27) to pick a "start hole" - indices 0-10
 * are 0, indices 11-26 ramp 1..16 (index 27 exists but is unreachable).
 * A real weighted-random-pick table, not a day-of-year table (that file's
 * own comment documents an earlier, wrong name for this same object). No
 * further struct shape - genuinely a flat table. */
u8 g_attractStartHoles[0x1C] = {
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0x02,0x03,0x04,0x05,
    0x06,0x07,0x08,0x09,0x0A,0x0B,0x0C,0x0D,0x0E,0x0F,0x10,0x00,
};

/* 20-entry flat byte lookup: REAL, independently confirmed via already-
 * decompiled project source - game/NewGameSetup.c declares
 * `extern u8 g_attractRivalByHole[0x14];` and indexes it with the "start hole"
 * value from g_attractStartHoles above, storing the result into
 * `g_levelTransitionParams[6]`. A monotonic many-to-one grouping (indices
 * 0-2 map identically, 3-16 pair up 2-to-1); indices 17-19 are unused
 * padding since startHole tops out at 16. No further struct shape -
 * genuinely a flat table. */
u8 g_attractRivalByHole[0x14] = {
    0x00,0x01,0x02,0x03,0x03,0x04,0x04,0x05,0x05,0x06,0x06,0x07,0x07,0x08,0x08,0x09,
    0x09,0x0A,0x00,0x00,
};

/* TexturedRect: disasm at 0x80097D48-0x80097DB0 confirms this object (never
 * re-loaded after its address is first materialized, still resident in r3)
 * is passed as the `uvRect` arg to DrawQuadAtCorners (fn_800A4FA8) with 4
 * computed corner coordinates; size is exactly one TexturedRect (0x10
 * bytes).
 */
TexturedRect g_attractShakeRect = { 0, 0, 128, 64, 0, 0, 16384, 16384 };

/* Attract mode's phases, indexed by LevelData.subState
 * (UpdateLevelStateAttractMode). */
LevelPhaseHandler g_attractModePhaseHandlers[10] = {
    SetupBallisticPowerTurnState,
    SetupAimTurnState,
    UpdateAttractModePowerPhase,
    DispatchAttractModeAimReaction,
    UpdateAttractModeRetryPhase,
    UpdateAttractModeDialogPhase,
    UpdateAttractModeCameraPhase,
    UpdateSuddenDeathThrowResult,
    TryClaimFlaggedSlot2,
    UpdateAttractModeTransitionPhase,
};

/* u8[4][3]: same real row/column shape as g_strokePlayZoneEntries above (see that
 * table's own comment) - UpdateAttractModeTransitionPhase (this "kind"'s own Update
 * handler, per g_attractModePhaseHandlers's slot-9 entry two tables up) reproduces the
 * IDENTICAL disasm shape at 0x80094d1c-0x80094d40 (`mulli r5,r0,3` row
 * stride, `lbzx` row+col byte read, forwarded into
 * game/ActorEventVM.c's `ResolveRelOffsetEntry`) - and the byte
 * content is byte-for-byte identical to g_strokePlayZoneEntries too, confirming this
 * is the same shared table shape reused per "kind", not a coincidence. */
u8 g_attractZoneEntries[4][3] = {
    { 0x00, 0x00, 0x01 },
    { 0x02, 0x00, 0x03 },
    { 0x04, 0x05, 0x00 },
    { 0x00, 0x00, 0x00 },
};

/* struct { u8 r, g, b, a; }[8]: RE-DERIVED via a fresh full-.text accessor
 * search (the old "no accessor found" verdict above was wrong - narrower
 * window missed it). SetupBallisticPowerTurnState (per g_attractModePhaseHandlers's own slot-0 entry two
 * tables up) materializes this object's address into r22
 * (0x80097290-0x800972a8) as `base + clampedIndex*4` (`slwi r5,r5,2` - real
 * 4-byte row stride, 0x20/4 = 8 rows exactly), then copies bytes 0/1/2 of
 * the row (`lbz r0,0(r22)` / `lbz r0,0(r19)` r19=r22+1 / `lbz r0,0(r18)`
 * r18=r22+2) into a destination color's own r/g/b bytes at
 * 0x800972c4-0x800972dc. The raw data confirms it: every row's 4th byte is
 * 0xFF and the first 3 read as a real, plausible 8-color palette - white,
 * blue, red, green, orange, light-cyan, pale-yellow, pink/magenta (alpha
 * is real data, just not consumed by this particular caller). */
struct {
    u8 r, g, b, a;
} g_attractSlotColors[8] = {
    { 0xFF, 0xFF, 0xFF, 0xFF },
    { 0x00, 0x00, 0xFF, 0xFF },
    { 0xFF, 0x00, 0x00, 0xFF },
    { 0x00, 0xFF, 0x00, 0xFF },
    { 0xFA, 0x66, 0x40, 0xFF },
    { 0x80, 0xE6, 0xF5, 0xFF },
    { 0xF0, 0xF0, 0x80, 0xFF },
    { 0xE8, 0x80, 0xF0, 0xFF },
};
