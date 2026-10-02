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

struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
    void* p8;
} jumptable_8016B678 = {
    (void*)((u8*)TickGadget + 0x54),
    (void*)((u8*)TickGadget + 0x60),
    (void*)((u8*)TickGadget + 0x6C),
    (void*)((u8*)TickGadget + 0xA0),
    (void*)((u8*)TickGadget + 0x100),
    (void*)((u8*)TickGadget + 0x1F8),
    (void*)((u8*)TickGadget + 0x180),
    (void*)((u8*)TickGadget + 0x208)
};

/* Real evidence via direct disasm at SetLanguageStringTables
 * (0x800CE0F0 - a real symbols.txt name already referenced by
 * game/GameBoot.c's own comments, though the function body itself is
 * still asm, not yet decompiled to C) - its `cmpwi r3,0` (language id 0,
 * the default/first language) case
 * at 0x800ce124-0x800ce154 loads FOUR pointer constants and stores them
 * into four fixed SDA-relative global slots (the project's "current active
 * localized table" pointers): this object (g_stockedItemTableJapanese, stored to
 * -0x7f20(r13)), plus g_frogRosterTableJapanese and g_bottleCapTableJapanese later in this file
 * (stored to -0x7ed0(r13) and -0x7ef0(r13)), plus one more table outside
 * this file's own range. Every OTHER language id (1-5) points these same
 * four slots at a completely different address range (0x8025xxxx) instead
 * - real, confirmed evidence this is language-0's own version of one of
 * four parallel per-language string/data tables, not a one-off. The 40
 * pointers themselves mostly target un-owned addresses in the
 * still-unclaimed span below this file (kFrogFuelItemDescJp etc.) so their own
 * pointee content isn't independently confirmed here. */
StockedItemEntry g_stockedItemTableJapanese[20] = {
    { kFrogFuelItemNameJp, kFrogFuelItemDescJp }, /* #1  Frog-Fuel */
    { kPowerFuelItemNameJp, kPowerFuelItemDescJp }, /* #2  Power-Fuel */
    { kBetaRibbotinItemNameJp, kBetaRibbotinItemDescJp }, /* #3  Beta-Ribbotin */
    { kJumpPumpItemNameJp, kJumpPumpItemDescJp }, /* #4  Jump-Pump */
    { kWingItemNameJp, kWingItemDescJp }, /* #5  Wing */
    { kFlyDarItemNameJp, kFlyDarItemDescJp }, /* #6  FlyDar */
    { kFrogGuardItemNameJp, kFrogGuardItemDescJp }, /* #7  Frog-Guard */
    { kSloMoMakerItemNameJp, kSloMoMakerItemDescJp }, /* #8  Slo-Mo Maker */
    { kSuperSpringItemNameJp, kSuperSpringItemDescJp }, /* #9  Super-Spring */
    { kInstaIceItemNameJp, kInstaIceItemDescJp }, /* #10 Insta-Ice */
    { kFlyByeItemNameJp, kFlyByeItemDescJp }, /* #11 Fly-Bye */
    { kFrocketItemNameJp, kFrocketItemDescJp }, /* #12 Frocket */
    { kScubaFrogItemNameJp, kScubaFrogItemDescJp }, /* #13 Scuba-Frog */
    { kDeBouncerItemNameJp, kDeBouncerItemDescJp }, /* #14 De-Bouncer */
    { kPowerStarItemNameJp, kPowerStarItemDescJp }, /* #15 Power-Star */
    { kRockItemNameJp, kRockItemDescJp }, /* #16 Rock */
    { kLuckyPlaqueItemNameJp, kLuckyPlaqueItemDescJp }, /* #17 Lucky Plaque */
    { kBig10BangItemNameJp, kBig10BangItemDescJp }, /* #18 Big 10 Bang */
    { kSebastianItemNameJp, kSebastianItemDescJp }, /* Sebastian - Picwick's frog */
    { kSluggerItemNameJp, kSluggerItemDescJp }, /* Slugger - Sluggy's frog */
};

/* struct { f32 x, y, z; }[3]: REAL, independently confirmed via already-
 * decompiled project source - game/ShopState.c and game/ShopMenuGrid.c both
 * declare `extern u8 lbl_8016B738[0x24];` with the comment "3 x 0xC-byte
 * per-tab camera-target records", and game/ShopMenuGrid.c reads
 * `target[0x0]/[0x4]/[0x8]` (plus an extra [0xC] read spilling into the
 * next record) as 3 consecutive f32 fields to lerp a shop-camera render
 * target position per tab. Field values verified round-trip exactly as
 * IEEE-754 float32 decimal literals (not re-derived, same bits). */
struct {
    f32 x, y, z;
} lbl_8016B738[3] = {
    { 0.303439975f, 0.710000038f, -0.0700000003f },
    { 0.473439962f, 0.75f, -0.0500000007f },
    { 0.613439918f, 0.710000038f, -0.150000006f },
};


/* TexturedRect[0x35]: REAL, independently confirmed via already-decompiled
 * project source - game/DrawShopGlowPanelsAndReadouts.c, game/ShopGridBadgeDraw.c and
 * game/ShopStateUpdate.c all declare
 * `extern TexturedRect lbl_8016B75C[0x35];` and index it directly
 * (`&lbl_8016B75C[i]`) as a shop-screen icon/digit atlas table. Not a
 * disasm re-derivation - this is the real, already-landed type.
 */
TexturedRect lbl_8016B75C[0x35] = {
    { 0, 0, 128, 64, 4352, 9472, 8448, 11520 },
    { 0, 0, 216, 48, 0, 0, 6912, 1536 },
    { 0, 0, 216, 48, 0, 1536, 6912, 3072 },
    { 0, 0, 216, 48, 6912, 0, 13824, 1536 },
    { 0, 0, 216, 48, 6912, 1536, 13824, 3072 },
    { 0, 0, 360, 72, 0, 4608, 11520, 6912 },
    { 0, 0, 360, 72, 0, 6912, 11520, 9216 },
    { 0, 0, 64, 72, 11520, 4608, 13568, 6912 },
    { 0, 0, 8, 72, 13568, 4608, 13824, 6912 },
    { 0, 0, 40, 72, 13824, 4608, 15104, 6912 },
    { 0, 0, 64, 72, 11520, 6912, 13568, 9216 },
    { 0, 0, 8, 72, 13568, 6912, 13824, 9216 },
    { 0, 0, 40, 72, 13824, 6912, 15104, 9216 },
    { 0, 0, 272, 40, 0, 11776, 8704, 13056 },
    { 0, 0, 32, 32, 13824, 2816, 14848, 3840 },
    { 0, 0, 128, 80, 0, 9216, 4096, 11776 },
    { 0, 0, 80, 40, 8704, 9216, 11264, 10496 },
    { 0, 0, 80, 40, 11264, 9216, 13824, 10496 },
    { 0, 0, 80, 40, 8704, 10496, 11264, 11776 },
    { 0, 0, 80, 40, 11264, 10496, 13824, 11776 },
    { 0, 0, 216, 48, 0, 3072, 6912, 4608 },
    { 0, 0, 216, 48, 6912, 3072, 13824, 4608 },
    { 0, 0, 32, 88, 13824, 0, 14848, 2816 },
    { 0, 0, 8, 88, 14848, 0, 15104, 2816 },
    { 0, 0, 32, 88, 15104, 0, 16128, 2816 },
    { 0, 0, 16, 24, 8704, 11776, 9216, 12544 },
    { 0, 0, 16, 24, 9216, 11776, 9728, 12544 },
    { 0, 0, 16, 24, 9728, 11776, 10240, 12544 },
    { 0, 0, 16, 24, 10240, 11776, 10752, 12544 },
    { 0, 0, 16, 24, 10752, 11776, 11264, 12544 },
    { 0, 0, 16, 24, 11264, 11776, 11776, 12544 },
    { 0, 0, 16, 24, 11776, 11776, 12288, 12544 },
    { 0, 0, 16, 24, 12288, 11776, 12800, 12544 },
    { 0, 0, 16, 24, 12800, 11776, 13312, 12544 },
    { 0, 0, 16, 24, 13312, 11776, 13824, 12544 },
    { 0, 0, 48, 48, 0, 13056, 1536, 14592 },
    { 0, 0, 48, 48, 1536, 13056, 3072, 14592 },
    { 0, 0, 48, 48, 3072, 13056, 4608, 14592 },
    { 0, 0, 48, 48, 4608, 13056, 6144, 14592 },
    { 0, 0, 48, 48, 6144, 13056, 7680, 14592 },
    { 0, 0, 48, 48, 7680, 13056, 9216, 14592 },
    { 0, 0, 48, 48, 9216, 13056, 10752, 14592 },
    { 0, 0, 48, 48, 10752, 13056, 12288, 14592 },
    { 0, 0, 48, 48, 12288, 13056, 13824, 14592 },
    { 0, 0, 48, 48, 0, 14592, 1536, 16128 },
    { 0, 0, 48, 48, 1536, 14592, 3072, 16128 },
    { 0, 0, 48, 48, 3072, 14592, 4608, 16128 },
    { 0, 0, 48, 48, 4608, 14592, 6144, 16128 },
    { 0, 0, 48, 48, 6144, 14592, 7680, 16128 },
    { 0, 0, 48, 48, 7680, 14592, 9216, 16128 },
    { 0, 0, 48, 48, 9216, 14592, 10752, 16128 },
    { 0, 0, 48, 48, 10752, 14592, 12288, 16128 },
    { 0, 0, 48, 48, 12288, 14592, 13824, 16128 },
};


/* TexturedRect[0x12]: REAL, independently confirmed via already-decompiled
 * project source - game/DrawShopGlowPanelsAndReadouts.c declares
 * `extern TexturedRect lbl_8016BAAC[0x12];` and indexes it directly
 * (`&lbl_8016BAAC[i]`) for the shop screen's panel/border quads.
 */
TexturedRect lbl_8016BAAC[0x12] = {
    { 0, 0, 32, 56, 0, 5120, 1024, 8704 },
    { 0, 0, 8, 56, 1024, 5120, 1280, 8704 },
    { 0, 0, 32, 56, 1280, 5120, 2304, 8704 },
    { 0, 0, 32, 80, 0, 0, 1024, 5120 },
    { 0, 0, 8, 80, 1024, 0, 1280, 5120 },
    { 0, 0, 32, 80, 1280, 0, 2304, 5120 },
    { 0, 0, 32, 96, 2304, 0, 3328, 6144 },
    { 0, 0, 8, 96, 3328, 0, 3584, 6144 },
    { 0, 0, 32, 96, 3584, 0, 4608, 6144 },
    { 0, 0, 32, 88, 4608, 0, 5632, 5632 },
    { 0, 0, 8, 88, 5632, 0, 5888, 5632 },
    { 0, 0, 32, 88, 5888, 0, 6912, 5632 },
    { 0, 0, 280, 48, 6912, 0, 15872, 3072 },
    { 0, 0, 40, 40, 5120, 6144, 6400, 8704 },
    { 0, 0, 80, 40, 6912, 3072, 9472, 5632 },
    { 0, 0, 80, 40, 9728, 3072, 12288, 5632 },
    { 0, 0, 80, 40, 12544, 3072, 15104, 5632 },
    { 0, 0, 80, 40, 2304, 6144, 4864, 8704 },
};


/* Real MWCC switch jump table (HIGH confidence): all 9 slots are internal
   case-label addresses inside the already-decompiled UpdateShopMenuGrid
   (offsets 0x21C-0xA44), not separate whole functions - `void*` is the
   correct/honest type here (a mid-function label has no valid standalone C
   function type), matching this file's other `jumptable_*`-named siblings. */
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
} jumptable_8016BBCC = {
    (void*)((u8*)UpdateShopMenuGrid + 0x21C),
    (void*)((u8*)UpdateShopMenuGrid + 0x3B8),
    (void*)((u8*)UpdateShopMenuGrid + 0x428),
    (void*)((u8*)UpdateShopMenuGrid + 0x524),
    (void*)((u8*)UpdateShopMenuGrid + 0x63C),
    (void*)((u8*)UpdateShopMenuGrid + 0x6D8),
    (void*)((u8*)UpdateShopMenuGrid + 0x75C),
    (void*)((u8*)UpdateShopMenuGrid + 0x824),
    (void*)((u8*)UpdateShopMenuGrid + 0xA44)
};

/* TexturedRect[3]: disasm at 0x80066D00-0x80066D20 confirms this table is
 * indexed by `slwi r5, r29, 4` (index*0x10) added to the table base, then
 * passed to DrawQuadOffsetXY - a dynamically-indexed sibling of this file's
 * many other TexturedRect atlas tables.
 */
TexturedRect lbl_8016BBF0[3] = {
    { 0, 0, 64, 64, 0, 0, 8192, 8192 },
    { 0, 0, 64, 64, 8192, 0, 16384, 8192 },
    { 0, 0, 64, 64, 0, 8192, 8192, 16384 },
};
