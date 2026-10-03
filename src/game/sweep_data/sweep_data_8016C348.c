/* The part of the 0x8016A5F8-0x8016F3C0 .data span that follows
   game/DrawBillboardNumber.c's tables; see sweep_data_8016A5F8.c for how
   these objects were recovered. */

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
#include "game/sweep_data/DrawOffsetQuadWithScroll.h"
#include "game/DrawAlphaBlendedOffsetQuad.h"
#include "game/DrawWindowFrame.h"
#include "game/sweep_data/fn_8006C4F0.h"
#include "game/sweep_data/DrawSplitFrame.h"
#include "game/sweep_data/fn_8006C68C.h"
#include "game/sweep_data/DrawWideFrame.h"
#include "game/sweep_data/DrawFrameWithIconUnlessOne.h"
#include "game/sweep_data/DrawFrameWithIconWhenSet.h"
#include "game/sweep_data/DrawSmallFrame.h"
#include "game/sweep_data/fn_8006CA88.h"
#include "game/sweep_data/fn_8006CAF4.h"
#include "game/ResultsPhases.h"
#include "game/sweep_data/fn_80071020.h"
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
#include "game/sweep_data/fn_80094BFC.h"
#include "game/TickScorecardState.h"
#include "game/sweep_80060BAC.h"
#include "game/sweep_data/sweep_data_80143640.h"

#pragma force_active on

extern char kFrogFuelItemNameJp[];
extern char kFrogFuelItemDescJp[];
extern char kPowerFuelItemNameJp[];
extern char kPowerFuelItemDescJp[];
extern char kBetaRibbotinItemNameJp[];
extern char kBetaRibbotinItemDescJp[];
extern char kJumpPumpItemNameJp[];
extern char kJumpPumpItemDescJp[];
extern char kWingItemNameJp[];
extern char kWingItemDescJp[];
extern char kFlyDarItemNameJp[];
extern char kFlyDarItemDescJp[];
extern char kFrogGuardItemNameJp[];
extern char kFrogGuardItemDescJp[];
extern char kSloMoMakerItemNameJp[];
extern char kSloMoMakerItemDescJp[];
extern char kSuperSpringItemNameJp[];
extern char kSuperSpringItemDescJp[];
extern char kInstaIceItemNameJp[];
extern char kInstaIceItemDescJp[];
extern char kFlyByeItemNameJp[];
extern char kFlyByeItemDescJp[];
extern char kFrocketItemNameJp[];
extern char kFrocketItemDescJp[];
extern char kScubaFrogItemNameJp[];
extern char kScubaFrogItemDescJp[];
extern char kDeBouncerItemNameJp[];
extern char kDeBouncerItemDescJp[];
extern char kPowerStarItemNameJp[];
extern char kPowerStarItemDescJp[];
extern char kRockItemNameJp[];
extern char kRockItemDescJp[];
extern char kLuckyPlaqueItemNameJp[];
extern char kLuckyPlaqueItemDescJp[];
extern char kBig10BangItemNameJp[];
extern char kBig10BangItemDescJp[];
extern char kSebastianItemNameJp[];
extern char kSebastianItemDescJp[];
extern char kSluggerItemNameJp[];
extern char kSluggerItemDescJp[];
#include "game/sweep_data/sweep_data_8016A5F8.h"
#include "game/sweep/sweep_80070E3C.h"
#include "game/sweep/sweep_8006FFB4.h"

/* TexturedRect[3]: disasm at 0x8006E070-0x8006E188 loads this table with a
 * clean 0x10-byte stride (0,0x10,0x20) and passes each entry to
 * DrawQuadAtPoints, an undecompiled sibling of DrawQuadAtCorners/
 * DrawColoredQuadAtCorners (0x800A4CAC/0x800A4FA8, same TexturedRect*
 * first-arg convention).
 */
TexturedRect lbl_8016C348[0x3] = {
    { 0, 0, 136, 64, 0, 0, 8704, 16384 },
    { 0, 0, 40, 40, 8704, 6144, 11264, 16384 },
    { 0, 0, 32, 32, 11264, 8192, 13312, 16384 },
};

DrawItemListDesc g_fontBindingDesc = {
    {0xFFFFFFFF},
    {0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00},
    {0x00000000},
    {0x00, 0x00, 0x00, 0x00},
    0.0f,
    0xFFFFFFFF,
    0x0070,
    1,
    0,
    {4, 2, 3, 1, 4, 2, 3, 1, -1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};

/* struct { f32 a, b; }[0xA]: field-level shape RE-DERIVED by re-running the
 * accessor search with a full-.text find_address_taken_refs sweep (the
 * u8-flag/pointer/f32-56/64 reading in the older comment above this one
 * conflated a DIFFERENT function's stack offsets with this object's own
 * layout - superseded here). Real disasm at game/GameStates.c's
 * InitResultsState (still asm, not yet decompiled to C, but the
 * symbol name itself is already real per symbols.txt), 0x80071944-
 * 0x80071964: `slwi r5,r0,3` (index*8 - real 8-byte stride) then
 * `lfs f0,0(r4)` / `lfs f0,4(r4)` copy both floats out of the indexed
 * record into a destination struct's own fields. Field b reads as 0.0 in
 * every one of the 10 retail records - real content, not a placeholder;
 * evidently unused/reserved for this record set. g_resultsPlacePositions below is the
 * same struct shape via a different accessor. */
struct {
    f32 a, b;
} lbl_8016C3C0[0xA] = {
    { -1.60000002f, 0.0f },
    { 1.60000002f, 0.0f },
    { -2.0f, 0.0f },
    { 0.0f, 0.0f },
    { 2.0f, 0.0f },
    { -2.0f, 0.0f },
    { -0.699999988f, 0.0f },
    { 0.699999988f, 0.0f },
    { 2.0f, 0.0f },
    { -0.699999988f, 0.0f },
};

/* struct { f32 a, b; }[9]: same struct shape as lbl_8016C3C0 above (see
 * that table's own comment for the general pattern) - confirmed via real
 * disasm at AssignResultsPlaceScaleRecords, two independent sites (0x8006fde0-0x8006fe1c and
 * 0x8006fe40-0x8006fe88), both computing `index*8` (`slwi r0,r0,3`) then
 * `lfs f1,0(r4)` / `lfs f2,4(r4)` and forwarding both floats as args to the
 * same still-undecompiled callee (0x800a20cc). */
struct {
    f32 a, b;
} g_resultsPlacePositions[9] = {
    { 148.0f, 118.0f },
    { 480.0f, 118.0f },
    { 88.0f, 118.0f },
    { 320.0f, 118.0f },
    { 540.0f, 118.0f },
    { 88.0f, 118.0f },
    { 240.0f, 118.0f },
    { 400.0f, 118.0f },
    { 560.0f, 118.0f },
};

/* 20-entry flat byte lookup: field-level role confirmed via real disasm at
 * InitResultsState (0x80071a74-0x80071a98) - a state/type byte read
 * from another struct is used to `lbzx` (byte-indexed, stride 1) into this
 * table, and the resulting byte is shifted left 3 (`slwi r0,r29,3`) to
 * index a SEPARATE stride-8 pointer/data table at 0x801677F8 (inside
 * game/ActorInitValueHandlers.c's claimed .data range). Same exact
 * code shape as lbl_8016E4A8 later in this file (same remap-table family,
 * different state's own remap contents) - genuinely a flat table, no
 * further struct shape. */
u8 lbl_8016C458[0x14] = {
    0x08,0x09,0x13,0x0A,0x0A,0x0B,0x0B,0x0E,0x0E,0x0C,0x0D,0x10,0x10,0x11,0x11,0x0F,
    0x0F,0x12,0x16,0x17,
};

struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
    void* p8;
} g_resultsPhaseHandlers = {
    (void*)((u8*)fn_80071020),
    (void*)((u8*)fn_80070E3C),
    (void*)((u8*)UpdateResultsFadeOutPhase),
    (void*)((u8*)UpdateResultsDigitRevealPhase),
    (void*)((u8*)UpdateResultsDigitRollPhase),
    (void*)((u8*)UpdateResultsTallyPhase),
    (void*)((u8*)UpdateResultsPopupPhase),
    (void*)((u8*)fn_8006FFB4)
};

/* Accessor search done: real callers found (disasm) - Z_Malloc,
 * Z_Free, InflateBuffer, SpawnSceneModel, SetAnimChannelNodeFlag - a real
 * compressed-resource-load descriptor (InflateBuffer is this project's
 * confirmed real zlib decompressor entry point). Confirmed real fields:
 * u8 at offsets 1/2, a 4-byte pointer/word at offset 16, u8 at offset 23,
 * u16 at offset 24, f32 at offsets 36/48/68/72 - a plausible "heap alloc +
 * inflate + init" parameter block, but the full record shape isn't
 * confirmed. Left opaque. */
u8 g_characterModelParts[0x3C] = {
    0x00,0xFF,0xFF,0x01,0xFF,0xFF,0x02,0xFF,0xFF,0x03,0xFF,0xFF,0x04,0xFF,0xFF,0x05,
    0xFF,0xFF,0x06,0xFF,0xFF,0x07,0xFF,0xFF,0x08,0xFF,0xFF,0x09,0xFF,0xFF,0x0A,0x14,
    0x15,0x0B,0xFF,0xFF,0x0C,0xFF,0xFF,0x0D,0x16,0xFF,0x0E,0x16,0xFF,0x0F,0xFF,0xFF,
    0x10,0xFF,0xFF,0x11,0xFF,0xFF,0x12,0xFF,0xFF,0x13,0xFF,0xFF,
};

/* The award picture's rectangle on the results screen (drawn from the second
 * texture, texCache[1]). */
TexturedRect g_resultsAwardRect = { 37, 74, 133, 106, 0, 12288, 12288, 16384 };

/* TexturedRect[0x10]: REAL, independently confirmed via already-decompiled
 * project source - game/fn_8006F5A4.c declares
 * `extern u8 g_resultsRects[0x130];` and passes `g_resultsRects + 0x50` (entry
 * 5) directly to DrawQuad; disasm at 0x8006EFF4-0x8006F008 additionally
 * confirms entries 3 and 4 (offsets 0x30/0x40) feed DrawQuadOffsetY.
 */
TexturedRect g_resultsRects[0x10] = {
    { 70, 40, 570, 80, 0, 9557, 16000, 11264 },
    { 409, 382, 601, 438, 4096, 11264, 10240, 13653 },
    { 494, 401, 510, 421, 10240, 11264, 10752, 12117 },
    { 53, 352, 157, 400, 0, 11264, 3328, 13312 },
    { 53, 352, 157, 400, 0, 13312, 3328, 15360 },
    { 0, 0, 192, 80, 10240, 12288, 16384, 15701 },
    { 152, 403, 184, 443, 0, 0, 1024, 1706 },
    { 31, 403, 63, 443, 0, 0, 1024, 1706 },
    { 433, 403, 465, 443, 0, 0, 1024, 1706 },
    { 0, 403, 32, 443, 0, 0, 1024, 1706 },
    { 248, 403, 280, 443, 0, 0, 1024, 1706 },
    { 476, 403, 508, 443, 0, 0, 1024, 1706 },
    { 7, 403, 39, 443, 0, 0, 1024, 1706 },
    { 149, 403, 181, 443, 0, 0, 1024, 1706 },
    { 339, 403, 371, 443, 0, 0, 1024, 1706 },
    { 505, 403, 537, 443, 0, 0, 1024, 1706 },
};

/* The rectangles of the award icons (indexed by the scale record type minus 0xF), as texture coordinates. */
FloatUvUvCorners g_resultsAwardUvs[6] = {
    { 0, 1706, 5376, 4778 },
    { 5376, 1706, 12288, 4778 },
    { 12288, 1706, 16128, 4778 },
    { 0, 4778, 4800, 7850 },
    { 4800, 4778, 9152, 7850 },
    { 9152, 4778, 13504, 7850 },
};
