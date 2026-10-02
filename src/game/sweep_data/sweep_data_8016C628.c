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
#include "game/sweep_data/TickActorCode22.h"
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
extern void UpdateVsSetupWizard(void);
extern void SetupStrokePlayAimTurnState(void);
extern void SetupBallisticPowerTurnState(void);
extern void SetupAimTurnState(void);
extern void UpdateAttractModePowerPhase(void);
extern void DispatchAttractModeAimReaction(void);
extern void UpdateAttractModeRetryPhase(void);
extern void UpdateAttractModeDialogPhase(void);
extern void UpdateAttractModeCameraPhase(void);


/* TexturedRect[6]: disasm at 0x800726DC-0x80072718 confirms entries 0 and 1
 * (offset 0, 0x10) are passed directly to DrawQuadOffsetXY; the object's
 * total size is an exact 0x10-byte multiple matching its many sibling
 * tables in this file.
 */
TexturedRect lbl_8016C628[0x6] = {
    { 0, 0, 248, 184, 8192, 0, 16128, 5888 },
    { 0, 0, 160, 40, 0, 7936, 5120, 9216 },
    { 0, 0, 120, 40, 5120, 7936, 8960, 9216 },
    { 0, 0, 160, 40, 8960, 7936, 14080, 9216 },
    { 0, 0, 200, 64, 8192, 5888, 14592, 7936 },
    { 0, 0, 256, 248, 0, 0, 8192, 7936 },
};


/* TexturedRect[0x27]: disasm at 0x80071C44-0x80072900 loads this table with
 * a clean 0x10-byte stride (0x10,0x20,0x30,0x40) and passes each entry to
 * DrawColoredQuadOffset/DrawQuadOffsetXY.
 */
TexturedRect lbl_8016C688[0x27] = {
    { 0, 0, 240, 176, 7936, 0, 15616, 5632 },
    { 0, 0, 152, 32, 7936, 5632, 12800, 6656 },
    { 0, 0, 112, 32, 12800, 5632, 16384, 6656 },
    { 0, 0, 152, 32, 7936, 6656, 12800, 7680 },
    { 0, 0, 192, 56, 0, 7680, 6144, 9472 },
    { 0, 0, 16, 24, 6144, 7680, 6656, 8448 },
    { 0, 0, 16, 24, 6656, 7680, 7168, 8448 },
    { 0, 0, 16, 24, 7168, 7680, 7680, 8448 },
    { 0, 0, 16, 24, 7680, 7680, 8192, 8448 },
    { 0, 0, 16, 24, 8192, 7680, 8704, 8448 },
    { 0, 0, 16, 24, 8704, 7680, 9216, 8448 },
    { 0, 0, 16, 24, 9216, 7680, 9728, 8448 },
    { 0, 0, 16, 24, 9728, 7680, 10240, 8448 },
    { 0, 0, 16, 24, 10240, 7680, 10752, 8448 },
    { 0, 0, 16, 24, 10752, 7680, 11264, 8448 },
    { 0, 0, 16, 24, 11264, 7680, 11776, 8448 },
    { 0, 0, 16, 24, 11776, 7680, 12288, 8448 },
    { 0, 0, 248, 240, 0, 0, 7936, 7680 },
    { 0, 0, 128, 64, 12032, 7936, 16128, 9984 },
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
    { 0, 0, 48, 48, 13824, 0, 15360, 6144 },
    { 0, 0, 48, 48, 13824, 6144, 15360, 12288 },
};


/* TexturedRect: disasm at 0x80071D74-0x80071D84 passes this object directly
 * (no stride) to DrawColoredQuad as its rect arg; size is exactly one
 * TexturedRect (0x10 bytes).
 */
TexturedRect lbl_8016C8F8 = { 152, 294, 488, 366, 0, 0, 10752, 9216 };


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
} jumptable_8016C908 = {
    (void*)((u8*)RunGashaponFrames + 0x778),
    (void*)((u8*)RunGashaponFrames + 0xC0),
    (void*)((u8*)RunGashaponFrames + 0x16C),
    (void*)((u8*)RunGashaponFrames + 0x1E8),
    (void*)((u8*)RunGashaponFrames + 0x6F4),
    (void*)((u8*)RunGashaponFrames + 0x220),
    (void*)((u8*)RunGashaponFrames + 0x260),
    (void*)((u8*)RunGashaponFrames + 0x2B0),
    (void*)((u8*)RunGashaponFrames + 0x3EC),
    (void*)((u8*)RunGashaponFrames + 0x454),
    (void*)((u8*)RunGashaponFrames + 0x508),
    (void*)((u8*)RunGashaponFrames + 0x618)
};

/* Same language-0 default-table cluster as g_stockedItemTableJapanese above (see that
 * table's own comment for the SetLanguageStringTables citation) - this
 * is the slot stored to -0x7ed0(r13) at 0x800ce144. */
FrogRosterEntry g_frogRosterTableJapanese[15] = {
    { kSkitterFrogNameJp, kSkitterFrogBioJp }, /* Skitter */
    { kSebastianFrogNameJp, kSebastianFrogBioJp }, /* Sebastian */
    { kSluggerFrogNameJp, kSluggerFrogBioJp }, /* Slugger */
    { kPouncerFrogNameJp, kPouncerFrogBioJp }, /* Pouncer */
    { kDipsyFrogNameJp, kDipsyFrogBioJp }, /* Dipsy */
    { kLilLunkFrogNameJp, kLilLunkFrogBioJp }, /* Li'l Lunk */
    { kBinkyFrogNameJp, kBinkyFrogBioJp }, /* Binky */
    { kWadsworthFrogNameJp, kWadsworthFrogBioJp }, /* Wadsworth */
    { kShakeyFrogNameJp, kShakeyFrogBioJp }, /* Shakey */
    { kAtomFrogNameJp, kAtomFrogBioJp }, /* Atom */
    { kFlippyFrogNameJp, kFlippyFrogBioJp }, /* Flippy */
    { kFlyGuyFrogNameJp, kFlyGuyFrogBioJp }, /* Fly Guy */
    { kScrappyFrogNameJp, kScrappyFrogBioJp }, /* Scrappy */
    { kKingCroakyFrogNameJp, kKingCroakyFrogBioJp }, /* King Croaky */
    { kPigStyFrogNameJp, kPigStyFrogBioJp }, /* Pig Sty */
};

/* Accessor search done: real callers found (disasm, across a large function
 * at 0x800749B0+) - BindTextTexture, DrawQuadOffsetXY, fn_800A4FA8
 * (DrawQuadAtCorners), fn_800A4CAC (DrawColoredQuadAtCorners),
 * DrawFullscreenGradientQuad, ResetRenderState,
 * SetTextRenderState, SetFontAtlas, SetTevPresetA/B - this
 * object's own address is loaded once into a callee-saved register (r31)
 * and held live across the whole function, the same "persistent module
 * singleton" idiom as a text/window render-state object, but no confirmed
 * fixed-offset field was found for THIS specific object within the scanned
 * window. */
TexturedRect lbl_8016C9B0[0x32] = {
    { 0, 0, 128, 64, 8192, 11776, 12288, 15872 },
    { 0, 0, 128, 64, 8192, 7936, 12288, 9984 },
    { 0, 0, 80, 72, 0, 0, 2560, 2304 },
    { 0, 0, 80, 72, 2560, 0, 5120, 2304 },
    { 0, 0, 80, 72, 5120, 0, 7680, 2304 },
    { 0, 0, 80, 72, 7680, 0, 10240, 2304 },
    { 0, 0, 80, 72, 10240, 0, 12800, 2304 },
    { 0, 0, 80, 72, 12800, 0, 15360, 2304 },
    { 0, 0, 80, 72, 0, 2304, 2560, 4608 },
    { 0, 0, 80, 72, 2560, 2304, 5120, 4608 },
    { 0, 0, 80, 72, 5120, 2304, 7680, 4608 },
    { 0, 0, 80, 72, 7680, 2304, 10240, 4608 },
    { 0, 0, 80, 72, 10240, 2304, 12800, 4608 },
    { 0, 0, 80, 72, 12800, 2304, 15360, 4608 },
    { 0, 0, 80, 72, 12800, 4608, 15360, 6912 },
    { 0, 0, 80, 72, 0, 4608, 2560, 6912 },
    { 0, 0, 80, 72, 2560, 4608, 5120, 6912 },
    { 0, 0, 80, 72, 5120, 4608, 7680, 6912 },
    { 0, 0, 80, 72, 7680, 4608, 10240, 6912 },
    { 0, 0, 80, 72, 10240, 4608, 12800, 6912 },
    { 0, 0, 80, 72, 0, 6912, 2560, 9216 },
    { 0, 0, 80, 72, 2560, 6912, 5120, 9216 },
    { 0, 0, 416, 248, 0, 0, 13312, 15872 },
    { 0, 0, 248, 64, 0, 7680, 7936, 9728 },
    { 0, 0, 328, 56, 0, 10240, 10496, 12032 },
    { 0, 0, 80, 80, 13056, 0, 15616, 2560 },
    { 0, 0, 408, 240, 0, 0, 13056, 7680 },
    { 0, 0, 48, 48, 13056, 4096, 14592, 5632 },
    { 0, 0, 48, 48, 14592, 2560, 16128, 4096 },
    { 0, 0, 48, 48, 13056, 2560, 14592, 4096 },
    { 0, 0, 448, 96, 0, 0, 14336, 12288 },
    { 0, 0, 80, 72, 0, 0, 2560, 4608 },
    { 0, 0, 248, 64, 0, 8192, 7936, 12288 },
    { 0, 0, 80, 80, 13824, 8192, 16384, 13312 },
    { 0, 0, 440, 80, 0, 3072, 14080, 8192 },
    { 0, 0, 40, 48, 7936, 8192, 9216, 11264 },
    { 0, 0, 40, 48, 9216, 8192, 10496, 11264 },
    { 0, 0, 40, 48, 10496, 8192, 11776, 11264 },
    { 0, 0, 40, 48, 11776, 8192, 13056, 11264 },
    { 0, 0, 48, 48, 13824, 0, 15360, 3072 },
    { 0, 0, 48, 48, 0, 0, 1536, 3072 },
    { 0, 0, 48, 48, 1536, 0, 3072, 3072 },
    { 0, 0, 48, 48, 3072, 0, 4608, 3072 },
    { 0, 0, 48, 48, 4608, 0, 6144, 3072 },
    { 0, 0, 48, 48, 6144, 0, 7680, 3072 },
    { 0, 0, 48, 48, 7680, 0, 9216, 3072 },
    { 0, 0, 48, 48, 9216, 0, 10752, 3072 },
    { 0, 0, 48, 48, 10752, 0, 12288, 3072 },
    { 0, 0, 48, 48, 12288, 0, 13824, 3072 },
    { 0, 0, 200, 200, 0, 0, 6400, 12800 },
};

struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
} jumptable_8016CCD0 = {
    (void*)((u8*)fn_80075838 + 0x6A8),
    (void*)((u8*)fn_80075838 + 0x128),
    (void*)((u8*)fn_80075838 + 0x24C),
    (void*)((u8*)fn_80075838 + 0x2E0),
    (void*)((u8*)fn_80075838 + 0x428),
    (void*)((u8*)fn_80075838 + 0x4A4),
    (void*)((u8*)fn_80075838 + 0x4E0)
};

u8 gap_05_8016CCEC_data[0x4] = {
    0x00,0x00,0x00,0x00,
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
} jumptable_8016CCF0 = {
    (void*)((u8*)TickActorCode2E + 0x3B8),
    (void*)((u8*)TickActorCode2E + 0x68),
    (void*)((u8*)TickActorCode2E + 0xA0),
    (void*)((u8*)TickActorCode2E + 0xAC),
    (void*)((u8*)TickActorCode2E + 0xC8),
    (void*)((u8*)TickActorCode2E + 0x154),
    (void*)((u8*)TickActorCode2E + 0x160),
    (void*)((u8*)TickActorCode2E + 0x28C),
    (void*)((u8*)TickActorCode2E + 0x2B0)
};

u8 gap_05_8016CD14_data[0x4] = {
    0x00,0x00,0x00,0x00,
};
