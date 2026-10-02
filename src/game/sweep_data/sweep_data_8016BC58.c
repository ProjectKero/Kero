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
#include "game/sweep_data/TickActorCode20.h"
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
#include "game/sweep_data/TickActorCode2E.h"
#include "game/TickActorCode28.h"
#include "game/sweep_data/TickLandingBonusBalloon.h"
#include "game/JpTitlePhases.h"
#include "game/ParticleEffectPresets.h"
#include "game/sweep_data/TickActorCode39.h"
#include "game/sweep_data/TickActorCode3B.h"
#include "game/sweep_data/TickActorCode3A.h"
#include "game/UpdateStrokePlayTransitionPhase.h"
#include "game/UpdateStrokePlayCameraPhase.h"
#include "game/UpdateStrokePlayDialogPhase.h"
#include "game/AdvanceStrokePlayTurn.h"
#include "game/DispatchStrokePlayAimReaction.h"
#include "game/UpdateStrokePlayPowerPhase.h"
#include "game/SetupStrokePlayTurnState.h"
#include "game/AutoAdvanceStrokePlayThrowResult.h"
#include "game/sweep_data/fn_80094BFC.h"
#include "game/fn_80075838.h"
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
extern void fn_80070E3C(void);
extern void fn_8006FFB4(void);
#include "game/sweep_data/sweep_data_8016A5F8.h"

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

struct {
    void* p1;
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
    void* p13;
    void* p14;
} jumptable_8016C2D8 = {
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xCE8),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xCDC),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xCE8),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xCD0),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xCE8),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xCD0),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xCDC),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xCDC),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xCD0),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xCD0),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xCDC),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xCF4),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xCD0),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xCDC)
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
    void* p9;
    void* p10;
    void* p11;
    void* p12;
    void* p13;
    void* p14;
} jumptable_8016C310 = {
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xBFC),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xBF0),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xBFC),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xBE4),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xBFC),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xBE4),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xBF0),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xBF0),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xBE4),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xBE4),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xBF0),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xC08),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xBE4),
    (void*)((u8*)UpdateSuddenDeathThrowResult + 0xBF0)
};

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
