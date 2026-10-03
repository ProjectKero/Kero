/* The part of the 0x8016A5F8-0x8016F3C0 .data span from the THP volume table
   on; see sweep_data_8016A5F8.c for how these objects were recovered. */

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

extern char kSkitterFrogNameJp[];
extern char kSkitterFrogBioJp[];
extern char kSebastianFrogNameJp[];
extern char kSebastianFrogBioJp[];
extern char kSluggerFrogNameJp[];
extern char kSluggerFrogBioJp[];
extern char kPouncerFrogNameJp[];
extern char kPouncerFrogBioJp[];
extern char kDipsyFrogNameJp[];
extern char kDipsyFrogBioJp[];
extern char kLilLunkFrogNameJp[];
extern char kLilLunkFrogBioJp[];
extern char kBinkyFrogNameJp[];
extern char kBinkyFrogBioJp[];
extern char kWadsworthFrogNameJp[];
extern char kWadsworthFrogBioJp[];
extern char kShakeyFrogNameJp[];
extern char kShakeyFrogBioJp[];
extern char kAtomFrogNameJp[];
extern char kAtomFrogBioJp[];
extern char kFlippyFrogNameJp[];
extern char kFlippyFrogBioJp[];
extern char kFlyGuyFrogNameJp[];
extern char kFlyGuyFrogBioJp[];
extern char kScrappyFrogNameJp[];
extern char kScrappyFrogBioJp[];
extern char kKingCroakyFrogNameJp[];
extern char kKingCroakyFrogBioJp[];
extern char kPigStyFrogNameJp[];
extern char kPigStyFrogBioJp[];
extern char kScooterBcNameJp[];
extern char kScooterBcTaglineJp[];
extern char kScooterBcDescJp[];
extern char kPicwickBcNameJp[];
extern char kPicwickBcTaglineJp[];
extern char kPicwickBcDescJp[];
extern char kPanPan1BcNameJp[];
extern char kPanPan1BcTaglineJp[];
extern char kPanPan1BcDescJp[];
extern char kPanPan2BcNameJp[];
extern char kPanPan2BcTaglineJp[];
extern char kPanPan2BcDescJp[];
extern char kPrincessTippi1BcNameJp[];
extern char kPrincessTippi1BcTaglineJp[];
extern char kPrincessTippi1BcDescJp[];
extern char kPrincessTippi2BcNameJp[];
extern char kPrincessTippi2BcTaglineJp[];
extern char kPrincessTippi2BcDescJp[];
extern char kKosmo1BcNameJp[];
extern char kKosmo1BcTaglineJp[];
extern char kKosmo1BcDescJp[];
extern char kKosmo2BcNameJp[];
extern char kKosmo2BcTaglineJp[];
extern char kKosmo2BcDescJp[];
extern char kSirWaddlelot1BcNameJp[];
extern char kSirWaddlelot1BcTaglineJp[];
extern char kSirWaddlelot1BcDescJp[];
extern char kSirWaddlelot2BcNameJp[];
extern char kSirWaddlelot2BcTaglineJp[];
extern char kSirWaddlelot2BcDescJp[];
extern char kSparkyWhoosh1BcNameJp[];
extern char kSparkyWhoosh1BcTaglineJp[];
extern char kSparkyWhoosh1BcDescJp[];
extern char kSparkyWhoosh2BcNameJp[];
extern char kSparkyWhoosh2BcTaglineJp[];
extern char kSparkyWhoosh2BcDescJp[];
extern char kLunk1BcNameJp[];
extern char kLunk1BcTaglineJp[];
extern char kLunk1BcDescJp[];
extern char kLunk2BcNameJp[];
extern char kLunk2BcTaglineJp[];
extern char kLunk2BcDescJp[];
extern char kPappyBcNameJp[];
extern char kPappyBcTaglineJp[];
extern char kPappyBcDescJp[];
extern char kPepePappyPapooBcNameJp[];
extern char kPepePappyPapooBcTaglineJp[];
extern char kPepePappyPapooBcDescJp[];
extern char kGumbahGooBcNameJp[];
extern char kGumbahGooBcTaglineJp[];
extern char kGumbahGooBcDescJp[];
extern char kBubbleBcNameJp[];
extern char kBubbleBcTaglineJp[];
extern char kBubbleBcDescJp[];
extern char kFlyBcNameJp[];
extern char kFlyBcTaglineJp[];
extern char kFlyBcDescJp[];
extern char kSpiderWebBcNameJp[];
extern char kSpiderWebBcTaglineJp[];
extern char kSpiderWebBcDescJp[];
extern char kSnakeBcNameJp[];
extern char kSnakeBcTaglineJp[];
extern char kSnakeBcDescJp[];
extern char kDinoBirdBcNameJp[];
extern char kDinoBirdBcTaglineJp[];
extern char kDinoBirdBcDescJp[];
extern char kFrogLauncherBcNameJp[];
extern char kFrogLauncherBcTaglineJp[];
extern char kFrogLauncherBcDescJp[];
extern char kSalamanderBcNameJp[];
extern char kSalamanderBcTaglineJp[];
extern char kSalamanderBcDescJp[];
extern char kBlizzardMonsterBcNameJp[];
extern char kBlizzardMonsterBcTaglineJp[];
extern char kBlizzardMonsterBcDescJp[];
extern char kTinyTeesBcNameJp[];
extern char kTinyTeesBcTaglineJp[];
extern char kTinyTeesBcDescJp[];
extern char kChompBcNameJp[];
extern char kChompBcTaglineJp[];
extern char kChompBcDescJp[];
extern char kBlackHoleBcNameJp[];
extern char kBlackHoleBcTaglineJp[];
extern char kBlackHoleBcDescJp[];
extern char kWoollyBcNameJp[];
extern char kWoollyBcTaglineJp[];
extern char kWoollyBcDescJp[];
extern char kSlimiesBcNameJp[];
extern char kSlimiesBcTaglineJp[];
extern char kSlimiesBcDescJp[];
extern char kDropsieBcNameJp[];
extern char kDropsieBcTaglineJp[];
extern char kDropsieBcDescJp[];
extern char kBubbleGhostBcNameJp[];
extern char kBubbleGhostBcTaglineJp[];
extern char kBubbleGhostBcDescJp[];
extern char kSmushyBcNameJp[];
extern char kSmushyBcTaglineJp[];
extern char kSmushyBcDescJp[];
extern char kUFOBcNameJp[];
extern char kUFOBcTaglineJp[];
extern char kUFOBcDescJp[];
extern char kBubbleTowerBcNameJp[];
extern char kBubbleTowerBcTaglineJp[];
extern char kBubbleTowerBcDescJp[];
extern char kCloudBcNameJp[];
extern char kCloudBcTaglineJp[];
extern char kCloudBcDescJp[];
extern char kFrozoBcNameJp[];
extern char kFrozoBcTaglineJp[];
extern char kFrozoBcDescJp[];
extern char kFlyingWhaleBcNameJp[];
extern char kFlyingWhaleBcTaglineJp[];
extern char kFlyingWhaleBcDescJp[];
extern char kBombBcNameJp[];
extern char kBombBcTaglineJp[];
extern char kBombBcDescJp[];
extern char kClodBcNameJp[];
extern char kClodBcTaglineJp[];
extern char kClodBcDescJp[];
extern char kSluggyBcNameJp[];
extern char kSluggyBcTaglineJp[];
extern char kSluggyBcDescJp[];
extern char kKingBcNameJp[];
extern char kKingBcTaglineJp[];
extern char kKingBcDescJp[];
extern char kChamberlainsBcNameJp[];
extern char kChamberlainsBcTaglineJp[];
extern char kChamberlainsBcDescJp[];
extern char kCaptainOinkaBcNameJp[];
extern char kCaptainOinkaBcTaglineJp[];
extern char kCaptainOinkaBcDescJp[];
extern char kSnorkBcNameJp[];
extern char kSnorkBcTaglineJp[];
extern char kSnorkBcDescJp[];
extern char kSkitter2BcNameJp[];
extern char kSkitter2BcTaglineJp[];
extern char kSkitter2BcDescJp[];
extern char kBlasterIIBcNameJp[];
extern char kBlasterIIBcTaglineJp[];
extern char kBlasterIIBcDescJp[];
extern char kVendOMaticBcNameJp[];
extern char kVendOMaticBcTaglineJp[];
extern char kVendOMaticBcDescJp[];
extern char kFUVBcNameJp[];
extern char kFUVBcTaglineJp[];
extern char kFUVBcDescJp[];
extern char kTheFrolfCupBcNameJp[];
extern char kTheFrolfCupBcTaglineJp[];
extern char kTheFrolfCupBcDescJp[];
#include "game/sweep_data/sweep_data_8016A5F8.h"
#include "game/UpdateVsSetupWizard.h"
#include "game/SetupStrokePlayAimTurnState.h"
#include "game/AttractMode.h"

/* Same language-0 default-table cluster as g_stockedItemTableJapanese above (see that
 * table's own comment for the SetLanguageStringTables citation) - this
 * is the largest of the four (150 pointers), the slot stored to
 * -0x7e50(r13) at 0x800ce150. */
BottleCapEntry g_bottleCapTableJapanese[50] = {
    { kScooterBcNameJp, kScooterBcTaglineJp, kScooterBcDescJp }, /* #1 Scooter */
    { kPicwickBcNameJp, kPicwickBcTaglineJp, kPicwickBcDescJp }, /* #2 Picwick */
    { kPanPan1BcNameJp, kPanPan1BcTaglineJp, kPanPan1BcDescJp }, /* #3 Pan-Pan */
    { kPanPan2BcNameJp, kPanPan2BcTaglineJp, kPanPan2BcDescJp }, /* #4 Pan-Pan */
    { kPrincessTippi1BcNameJp, kPrincessTippi1BcTaglineJp, kPrincessTippi1BcDescJp }, /* #5 Princess Tippi */
    { kPrincessTippi2BcNameJp, kPrincessTippi2BcTaglineJp, kPrincessTippi2BcDescJp }, /* #6 Princess Tippi */
    { kKosmo1BcNameJp, kKosmo1BcTaglineJp, kKosmo1BcDescJp }, /* #7 Kosmo */
    { kKosmo2BcNameJp, kKosmo2BcTaglineJp, kKosmo2BcDescJp }, /* #8 Kosmo */
    { kSirWaddlelot1BcNameJp, kSirWaddlelot1BcTaglineJp, kSirWaddlelot1BcDescJp }, /* #9 Sir Waddlelot */
    { kSirWaddlelot2BcNameJp, kSirWaddlelot2BcTaglineJp, kSirWaddlelot2BcDescJp }, /* #10 Sir Waddlelot */
    { kSparkyWhoosh1BcNameJp, kSparkyWhoosh1BcTaglineJp, kSparkyWhoosh1BcDescJp }, /* #11 Sparky & Whoosh */
    { kSparkyWhoosh2BcNameJp, kSparkyWhoosh2BcTaglineJp, kSparkyWhoosh2BcDescJp }, /* #12 Sparky & Whoosh */
    { kLunk1BcNameJp, kLunk1BcTaglineJp, kLunk1BcDescJp }, /* #13 Lunk */
    { kLunk2BcNameJp, kLunk2BcTaglineJp, kLunk2BcDescJp }, /* #14 Lunk */
    { kPappyBcNameJp, kPappyBcTaglineJp, kPappyBcDescJp }, /* #15 Pappy */
    { kPepePappyPapooBcNameJp, kPepePappyPapooBcTaglineJp, kPepePappyPapooBcDescJp }, /* #16 Pepe, Pappy & Papoo */
    { kGumbahGooBcNameJp, kGumbahGooBcTaglineJp, kGumbahGooBcDescJp }, /* #17 Gumbah-Goo */
    { kBubbleBcNameJp, kBubbleBcTaglineJp, kBubbleBcDescJp }, /* #18 Bubble */
    { kFlyBcNameJp, kFlyBcTaglineJp, kFlyBcDescJp }, /* #19 Fly */
    { kSpiderWebBcNameJp, kSpiderWebBcTaglineJp, kSpiderWebBcDescJp }, /* #20 Spider & Web */
    { kSnakeBcNameJp, kSnakeBcTaglineJp, kSnakeBcDescJp }, /* #21 Snake */
    { kDinoBirdBcNameJp, kDinoBirdBcTaglineJp, kDinoBirdBcDescJp }, /* #22 Dino-Bird */
    { kFrogLauncherBcNameJp, kFrogLauncherBcTaglineJp, kFrogLauncherBcDescJp }, /* #23 Frog Launcher */
    { kSalamanderBcNameJp, kSalamanderBcTaglineJp, kSalamanderBcDescJp }, /* #24 Salamander */
    { kBlizzardMonsterBcNameJp, kBlizzardMonsterBcTaglineJp, kBlizzardMonsterBcDescJp }, /* #25 Blizzard Monster */
    { kTinyTeesBcNameJp, kTinyTeesBcTaglineJp, kTinyTeesBcDescJp }, /* #26 Tiny Tees */
    { kChompBcNameJp, kChompBcTaglineJp, kChompBcDescJp }, /* #27 Chomp */
    { kBlackHoleBcNameJp, kBlackHoleBcTaglineJp, kBlackHoleBcDescJp }, /* #28 Black Hole */
    { kWoollyBcNameJp, kWoollyBcTaglineJp, kWoollyBcDescJp }, /* #29 Woolly */
    { kSlimiesBcNameJp, kSlimiesBcTaglineJp, kSlimiesBcDescJp }, /* #30 Slimies */
    { kDropsieBcNameJp, kDropsieBcTaglineJp, kDropsieBcDescJp }, /* #31 Dropsie */
    { kBubbleGhostBcNameJp, kBubbleGhostBcTaglineJp, kBubbleGhostBcDescJp }, /* #32 Bubble Ghost */
    { kSmushyBcNameJp, kSmushyBcTaglineJp, kSmushyBcDescJp }, /* #33 Smushy */
    { kUFOBcNameJp, kUFOBcTaglineJp, kUFOBcDescJp }, /* #34 UFO */
    { kBubbleTowerBcNameJp, kBubbleTowerBcTaglineJp, kBubbleTowerBcDescJp }, /* #35 Bubble Tower */
    { kCloudBcNameJp, kCloudBcTaglineJp, kCloudBcDescJp }, /* #36 Cloud */
    { kFrozoBcNameJp, kFrozoBcTaglineJp, kFrozoBcDescJp }, /* #37 Frozo */
    { kFlyingWhaleBcNameJp, kFlyingWhaleBcTaglineJp, kFlyingWhaleBcDescJp }, /* #38 Flying Whale */
    { kBombBcNameJp, kBombBcTaglineJp, kBombBcDescJp }, /* #39 Bomb */
    { kClodBcNameJp, kClodBcTaglineJp, kClodBcDescJp }, /* #40 Clod */
    { kSluggyBcNameJp, kSluggyBcTaglineJp, kSluggyBcDescJp }, /* #41 Sluggy */
    { kKingBcNameJp, kKingBcTaglineJp, kKingBcDescJp }, /* #42 King */
    { kChamberlainsBcNameJp, kChamberlainsBcTaglineJp, kChamberlainsBcDescJp }, /* #43 Chamberlains */
    { kCaptainOinkaBcNameJp, kCaptainOinkaBcTaglineJp, kCaptainOinkaBcDescJp }, /* #44 Captain Oinka */
    { kSnorkBcNameJp, kSnorkBcTaglineJp, kSnorkBcDescJp }, /* #45 Snork */
    { kSkitter2BcNameJp, kSkitter2BcTaglineJp, kSkitter2BcDescJp }, /* #46 Skitter */
    { kBlasterIIBcNameJp, kBlasterIIBcTaglineJp, kBlasterIIBcDescJp }, /* #47 Blaster II */
    { kVendOMaticBcNameJp, kVendOMaticBcTaglineJp, kVendOMaticBcDescJp }, /* #48 Vend-o-matic */
    { kFUVBcNameJp, kFUVBcTaglineJp, kFUVBcDescJp }, /* #49 FUV */
    { kTheFrolfCupBcNameJp, kTheFrolfCupBcTaglineJp, kTheFrolfCupBcDescJp }, /* #50 The Frolf Cup */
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
} jumptable_8016E460 = {
    (void*)((u8*)TickActorCode3B + 0x44),
    (void*)((u8*)TickActorCode3B + 0x50),
    (void*)((u8*)TickActorCode3B + 0x138),
    (void*)((u8*)TickActorCode3B + 0x284),
    (void*)((u8*)TickActorCode3B + 0x2F0),
    (void*)((u8*)TickActorCode3B + 0x2FC),
    (void*)((u8*)TickActorCode3B + 0x33C),
    (void*)((u8*)TickActorCode3B + 0x384)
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
} jumptable_8016E480 = {
    (void*)((u8*)TickActorCode3A + 0x424),
    (void*)((u8*)TickActorCode3A + 0x84),
    (void*)((u8*)TickActorCode3A + 0xC8),
    (void*)((u8*)TickActorCode3A + 0x1A8),
    (void*)((u8*)TickActorCode3A + 0x204),
    (void*)((u8*)TickActorCode3A + 0x2D8),
    (void*)((u8*)TickActorCode3A + 0x310),
    (void*)((u8*)TickActorCode3A + 0x33C),
    (void*)((u8*)TickActorCode3A + 0x424)
};

u8 gap_05_8016E4A4_data[0x4] = {
    0x00,0x00,0x00,0x00,
};

/* 20-entry flat byte lookup: field-level role RECOVERED via a fresh
 * full-.text accessor search - game/GameStates.c's
 * InitLevelStateStrokePlay (still asm, real symbols.txt name)
 * materializes this object's address into r25 (0x800948f8-0x80094908),
 * then does `lbzx r31,r25,r0` (byte-indexed, stride 1) to remap a
 * per-"kind" state byte, and shifts the result left 3 (`slwi r0,r31,3`)
 * to index a SEPARATE stride-8 table at 0x801677F8 - byte-for-byte the
 * SAME code shape as lbl_8016C458 earlier in this file (see that table's
 * own comment; same remap-table family, different kind's own contents).
 * This also confirms the pre-existing cluster note below (byte-identical
 * to lbl_8016E728's sibling table) - genuinely a flat table, no further
 * struct shape. */
u8 lbl_8016E4A8[0x14] = {
    0x08,0x09,0x13,0x0A,0x0A,0x0B,0x0B,0x0E,0x0E,0x0C,0x0D,0x10,0x10,0x11,0x11,0x0F,
    0x0F,0x12,0x16,0x17,
};

/* Real 10-slot per-kind dispatch table (LOW-MEDIUM confidence on the exact
   shared signature): slot 8 (0-based) is the one independently confirmed
   entry, TryClaimFlaggedSlot (s32 (void*)). The other 9 slots are still
   unresolved fn_ addresses, so the table is intentionally left `void*`-typed
   rather than force-declaring a function-pointer type for signatures that
   aren't actually confirmed. The immediately-preceding sibling byte table
   (lbl_8016E4A8) is byte-identical to lbl_8016E728's own preceding sibling
   (lbl_8016E728) in sweep_data_8016A5F8.c - real evidence this 10-slot shape
   repeats per "kind" (see TryClaimFlaggedSlot2's own table below,
   same slot-8 role, different kind) rather than being a one-off. */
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
} lbl_8016E4BC = {
    (void*)((u8*)SetupStrokePlayTurnState),
    (void*)((u8*)SetupStrokePlayAimTurnState),
    (void*)((u8*)UpdateStrokePlayPowerPhase),
    (void*)((u8*)DispatchStrokePlayAimReaction),
    (void*)((u8*)AdvanceStrokePlayTurn),
    (void*)((u8*)UpdateStrokePlayDialogPhase),
    (void*)((u8*)UpdateStrokePlayCameraPhase),
    (void*)((u8*)AutoAdvanceStrokePlayThrowResult),
    (void*)((u8*)TryClaimFlaggedSlot),
    (void*)((u8*)UpdateStrokePlayTransitionPhase)
};

/* u8[4][3]: row/column shape RECOVERED via a fresh full-.text accessor
 * search on top of the existing ResolveRelOffsetEntry finding below -
 * UpdateStrokePlayTransitionPhase materializes this object's address into r4
 * (0x8008ffd8-0x8008ffe0), computes `mulli r5,r0,3` (a real 3-byte ROW
 * stride, from a "row" byte field at struct offset 0x2ce) to get
 * `r4 = base + row*3`, then `lbzx r0,r4,r0` reads the byte at
 * `row_base + col` (col from a second byte field at offset 0x2cf) - 0xC/3
 * = 4 rows exactly. That looked-up byte is then shifted left 2 and used to
 * index yet another table before being forwarded into
 * game/ResolveRelOffsetEntry.c's `ResolveRelOffsetEntry(s32 a, s32 b)` -
 * this project's confirmed real relative-offset-table resolver (see
 * kero_resolvereloffsetentry memory), consistent with the pre-existing
 * finding here. lbl_8016E7A4 later in this file is the SAME code shape
 * (shared cluster, different kind's own row contents). */
u8 lbl_8016E4E4[4][3] = {
    { 0x00, 0x00, 0x01 },
    { 0x02, 0x00, 0x03 },
    { 0x04, 0x05, 0x00 },
    { 0x00, 0x00, 0x00 },
};

/* Accessor search done (tools/elfutil.py find_address_taken_refs across
 * the full retail .text section, orig/GKREB2/sys/main.dol): no `bl` call
 * and no direct load/store using this object's own address were found
 * within the scanned code - real field semantics not determined. Left
 * opaque. */
u8 lbl_8016E4F0[0x20] = {
    0xFF,0xFF,0xFF,0xFF,0x00,0x00,0xFF,0xFF,0xFF,0x00,0x00,0xFF,0x00,0xFF,0x00,0xFF,
    0xFA,0x66,0x40,0xFF,0x80,0xE6,0xF5,0xFF,0xF0,0xF0,0x80,0xFF,0xE8,0x80,0xF0,0xFF,
};
