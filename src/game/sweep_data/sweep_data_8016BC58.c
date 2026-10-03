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

/* Accessor search done: real callers found (disasm) - SetActorTexturedBlendState,
 * Mtx44Identity, SetChannelMtx, DrawFadingRing, EvaluatePackedCurve - the exact same
 * call signature as this file's own lbl_8016A5F8 (a likely second instance
 * of the same struct type, used for a different channel/slot), but no
 * clean fixed-offset field access pattern was found for either instance.
 *
 * FOLLOW-UP (fresh full-.text accessor search, DrawGlowRings): pins down
 * WHICH sub-offsets feed EvaluatePackedCurve - `addi r3,r30,0x68` count=4
 * (0x80069188-0x80069190), `addi r3,r30,0x40` count=2 (0x800691a8-
 * 0x800691b0), then `addi r3,r30,0xe0` count=4 (0x800691dc-0x800691e4), all
 * with the same phase float in f1. Three separate curve-array sub-regions
 * at fixed byte offsets, each passed with its own element count to a
 * still-undecompiled evaluator - real structural evidence, but EvaluatePackedCurve
 * itself needs decompiling before a full per-element struct can be
 * written. Left opaque - field-level layout not determined. */
u8 lbl_8016BC58[0x220] = {
    0x40,0x19,0x99,0x9A,0x3F,0x73,0x33,0x33,0x00,0x00,0x00,0x00,0x3E,0x8A,0x3D,0x71,
    0x40,0x00,0x00,0x00,0x40,0x4B,0x85,0x1F,0x00,0x00,0x00,0x00,0x3F,0x6B,0x85,0x1F,
    0x40,0x7E,0xB8,0x52,0x3E,0x4C,0xCC,0xCD,0xBF,0xD9,0x99,0x9A,0x40,0x3D,0x70,0xA4,
    0x3F,0xE6,0xC8,0xB4,0x3D,0x38,0x51,0xEC,0x3F,0x00,0x00,0x00,0x3F,0x2C,0xCC,0xCD,
    0x00,0x00,0x00,0x00,0x00,0x05,0x00,0x03,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,0x00,0x0F,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x00,0x00,0x00,
    0x00,0x05,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x3F,0x00,0x00,0x00,0x00,0x0A,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,0x00,0x0F,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x0A,0x00,0x03,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,
    0x00,0x19,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x3F,0x80,0x00,0x00,0x00,0x05,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x0A,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x0F,0x00,0x03,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,
    0x00,0x14,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x0F,0x00,0x03,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,0x00,0x1E,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,0x00,0x0A,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x00,0x00,0x00,
    0x00,0x0F,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x3F,0x00,0x00,0x00,0x00,0x14,0x00,0x03,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,0x00,0x19,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,
    0x00,0x0F,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x3F,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x3F,0x00,0x00,0x00,0x00,0x05,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x00,0x00,0x00,0x00,0x0A,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,
    0x00,0x0F,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

/* Accessor search done: real callers found (disasm) - DisableTexCoordGen,
 * SetChannelParams, SetSlotOption, SetRenderOption, SetTevOrder,
 * SetTexCoordGenCount - the same render-state/TEV-stage setup cluster as
 * game/DrawBillboardNumber.c's draws, but no confirmed fixed-offset field pattern recovered.
 * Left opaque. */
u8 lbl_8016BE78[0x10] = {
    0x00,0x00,0x00,0x00,0x02,0x80,0x01,0xE0,0x00,0x00,0x00,0x00,0x40,0x00,0xF0,0x00,
};

/* TexturedRect[2]: disasm at 0x8006CAD8/0x8006CB44 loads this table with a
 * clean 0x10-byte stride and passes each entry to DrawQuadOffsetXY.
 */
TexturedRect lbl_8016BE88[0x2] = {
    { 0, 0, 224, 48, 0, 9216, 7168, 15360 },
    { 0, 0, 224, 40, 7168, 9216, 14336, 14336 },
};

/* TexturedRect: disasm at 0x8006CAC0-0x8006CAD8 passes this object directly
 * (no stride) to DrawQuadOffsetXY as its rect arg; size is exactly one
 * TexturedRect (0x10 bytes).
 */
TexturedRect lbl_8016BEA8 = { 0, 0, 216, 88, 2816, 10240, 9728, 15872 };

/* TexturedRect[3]: disasm at 0x8006CA10-0x8006CA58 loads this table with a
 * clean 0x10-byte stride (0,0x10,0x20) and passes each entry to
 * DrawQuadOffsetXY/DrawQuadAtCorners (fn_800A4FA8).
 */
TexturedRect g_smallFrameRects[0x3] = {
    { 1, 1, 24, 55, 11808, 128, 12544, 7040 },
    { 0, 1, 8, 55, 12544, 128, 12800, 7040 },
    { 0, 1, 23, 55, 12832, 128, 13568, 7040 },
};

/* TexturedRect[3]: disasm at 0x8006C81C-0x8006C960 loads this table with a
 * clean 0x10-byte stride (0,0x10,0x20) and passes each entry to
 * DrawQuadOffsetXY/DrawQuadAtCorners (fn_800A4FA8).
 */
TexturedRect g_iconFrameRects[0x3] = {
    { 1, 1, 24, 47, 14368, 4672, 15104, 7616 },
    { 0, 1, 8, 47, 15104, 4672, 15360, 7616 },
    { 0, 1, 23, 47, 15392, 4672, 16128, 7616 },
};

/* TexturedRect[2]: disasm at 0x8006C97C-0x8006C9A4 selects between entry 0 and
 * entry 1 (offset 0 or 0x20) via a boolean flag byte, then passes the
 * selected entry to DrawQuadOffsetXY - same flag-selects-template idiom as
 * this file's g_resultsRects.
 */
TexturedRect g_frameIconsWhenSet[2] = {
    { 1, 1, 87, 23, 32, 10304, 2784, 11712 },
    { 1, 1, 87, 23, 32, 11840, 2784, 13248 },
};

/* TexturedRect[2]: disasm at 0x8006C880-0x8006C8AC selects between entry 0 and
 * entry 1 (offset 0 or 0x20) via a boolean flag byte, then passes the
 * selected entry to DrawQuadOffsetXY - same flag-selects-template idiom as
 * this file's g_resultsRects.
 */
TexturedRect g_frameIconsUnlessOne[2] = {
    { 1, 1, 87, 23, 32, 13376, 2784, 14784 },
    { 1, 1, 87, 23, 32, 14912, 2784, 16320 },
};

/* TexturedRect[3]: disasm at 0x8006C75C-0x8006C7A4 loads this table with a
 * clean 0x10-byte stride (0,0x10,0x20) and passes each entry to
 * DrawQuadOffsetXY/DrawQuadAtCorners (fn_800A4FA8).
 */
TexturedRect g_wideFrameRects[0x3] = {
    { 0, 0, 368, 32, 0, 0, 11776, 4096 },
    { 0, 0, 368, 8, 0, 4096, 11776, 5120 },
    { 0, 0, 368, 32, 0, 5120, 11776, 9216 },
};

/* TexturedRect[2]: disasm at 0x8006C6C8/0x8006C6E8 loads this table with a
 * clean 0x10-byte stride and passes each entry to DrawQuadOffsetXY/
 * DrawQuadAtCorners (fn_800A4FA8).
 */
TexturedRect lbl_8016BF88[0x2] = {
    { 0, 0, 6, 6, 16160, 64, 16352, 448 },
    { 0, 0, 360, 80, 0, 0, 11520, 5120 },
};

/* TexturedRect[6]: disasm at 0x8006C5B8-0x8006C664 loads this table with a
 * clean 0x10-byte stride (0,0x10,...0x50) and passes each entry to
 * DrawQuadOffsetXY/DrawQuadAtCorners (fn_800A4FA8).
 */
TexturedRect g_splitFrameRects[0x6] = {
    { 0, 0, 200, 32, 0, 0, 6400, 4096 },
    { 0, 0, 200, 8, 0, 4096, 6400, 5120 },
    { 0, 0, 200, 32, 0, 5120, 6400, 9216 },
    { 0, 0, 32, 32, 13568, 0, 14592, 4096 },
    { 0, 0, 32, 8, 13568, 4096, 14592, 5120 },
    { 0, 0, 32, 32, 13568, 5120, 14592, 9216 },
};

/* TexturedRect[10]: disasm at 0x8006C52C-0x8006C554 confirms this table is
 * indexed with the same 0x10-byte stride as its sibling tables in this
 * file (8016BFA8/8016C0A8) and passed to DrawQuadOffsetXY/DrawQuadAtCorners
 * (fn_800A4FA8).
 */
TexturedRect lbl_8016C008[0xa] = {
    { 0, 0, 6, 6, 16160, 64, 16352, 448 },
    { 0, 0, 228, 80, 0, 5120, 7296, 10240 },
    { 0, 0, 8, 64, 15360, 0, 15616, 8192 },
    { 0, 0, 24, 64, 15616, 0, 16384, 8192 },
    { 0, 0, 24, 32, 15616, 8192, 16384, 12288 },
    { 0, 0, 24, 32, 15616, 12288, 16384, 16384 },
    { 0, 0, 8, 32, 15360, 12288, 15616, 16384 },
    { 0, 0, 24, 32, 14592, 12288, 15360, 16384 },
    { 0, 0, 24, 32, 14592, 8192, 15360, 12288 },
    { 0, 0, 24, 64, 14592, 0, 15360, 8192 },
};

/* TexturedRect[10]: disasm at 0x8006BDF0-0x8006C4A8 loads this table with a
 * clean 0x10-byte stride (0,0x10,...0x90) and passes each entry to
 * DrawColoredQuadOffset/DrawQuadAtCorners (fn_800A4FA8).
 */
TexturedRect lbl_8016C0A8[0xa] = {
    { 0, 0, 6, 6, 16160, 64, 16352, 448 },
    { 0, 0, 7, 64, 13568, 0, 13792, 4096 },
    { 0, 0, 32, 64, 13824, 0, 14848, 4096 },
    { 0, 0, 32, 7, 13824, 4096, 14848, 4544 },
    { 0, 0, 32, 32, 14848, 2048, 15872, 4096 },
    { 0, 0, 7, 32, 15872, 0, 16096, 2048 },
    { 0, 0, 32, 32, 14848, 0, 15872, 2048 },
    { 0, 0, 32, 7, 11520, 4096, 12544, 4544 },
    { 0, 0, 64, 64, 11520, 0, 13568, 4096 },
    { 0, 0, 32, 32, 14336, 7680, 15360, 9728 },
};

/* TexturedRect[0x15] header + real dispatch-table tail: disasm at
 * 0x8006BCC4 and 0x8006BD64 confirms entry 0 of this table is passed
 * directly to DrawColoredQuadOffset/DrawQuadOffsetXY (both real
 * TexturedRect*-first-arg callees); the object's own byte pattern for all
 * 21 entries (small x0/y0/x1/y1 values under 0x100 followed by u0/v0/u1/v1
 * values in the thousands, 16-byte-aligned) is IDENTICAL in shape to every
 * other independently-confirmed TexturedRect table in this file - not
 * guessed, the same exact-size-match self-consistency check this file's
 * own FOLLOW-UP PASS comment already documents as valid evidence. Only
 * entry 0 has a directly-observed reader; entries 1-20 are typed by this
 * shape-consistency evidence, not individually disasm-confirmed. Tail
 * fields (p2-p16 real function pointers, b13/b17 padding) unchanged. */
struct {
    TexturedRect b1[0x15];
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
    void* p8;
    void* p9;
    void* p10;
    void* p11;
    void* p12;
    u8 b13[4];
    void* p14;
    void* p15;
    void* p16;
    u8 b17[4];} lbl_8016C148 = {
    {
        { 0, 0, 72, 96, 12032, 4608, 14336, 10752 },
        { 0, 0, 48, 48, 0, 0, 1536, 6144 },
        { 0, 0, 48, 48, 1536, 0, 3072, 6144 },
        { 0, 0, 48, 48, 3072, 0, 4608, 6144 },
        { 0, 0, 48, 48, 4608, 0, 6144, 6144 },
        { 0, 0, 48, 48, 6144, 0, 7680, 6144 },
        { 0, 0, 48, 48, 7680, 0, 9216, 6144 },
        { 0, 0, 48, 48, 9216, 0, 10752, 6144 },
        { 0, 0, 48, 48, 10752, 0, 12288, 6144 },
        { 0, 0, 48, 48, 12288, 0, 13824, 6144 },
        { 0, 0, 48, 48, 0, 6144, 1536, 12288 },
        { 0, 0, 48, 48, 1536, 6144, 3072, 12288 },
        { 0, 0, 48, 48, 3072, 6144, 4608, 12288 },
        { 0, 0, 48, 48, 4608, 6144, 6144, 12288 },
        { 0, 0, 48, 48, 6144, 6144, 7680, 12288 },
        { 0, 0, 48, 48, 7680, 6144, 9216, 12288 },
        { 0, 0, 48, 48, 9216, 6144, 10752, 12288 },
        { 0, 0, 48, 48, 10752, 6144, 12288, 12288 },
        { 0, 0, 48, 48, 12288, 6144, 13824, 12288 },
        { 0, 0, 64, 64, 12288, 0, 16384, 8192 },
        { 0, 0, 48, 56, 14848, 12800, 16384, 16384 },
    },
    (void*)((u8*)fn_8006CA88),
    (void*)((u8*)fn_8006CAF4),
    (void*)((u8*)DrawFrameWithIconWhenSet),
    (void*)((u8*)DrawSmallFrame),
    (void*)((u8*)DrawFrameWithIconUnlessOne),
    (void*)((u8*)DrawSmallFrame),
    (void*)((u8*)fn_8006C68C),
    (void*)((u8*)DrawWideFrame),
    (void*)((u8*)fn_8006C4F0),
    (void*)((u8*)DrawSplitFrame),
    (void*)((u8*)DrawOffsetQuadWithScroll),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)DrawWindowFrame),
    (void*)((u8*)DrawWindowFrameCopy),
    (void*)((u8*)DrawAlphaBlendedOffsetQuad),
    {0x00,0x00,0x00,0x00}
};
