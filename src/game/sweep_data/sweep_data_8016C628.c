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
#include "game/sweep_data/fn_800596A4.h"
#include "game/sweep_data/fn_800599EC.h"
#include "game/sweep_data/fn_80059C44.h"
#include "game/sweep_data/fn_8005FCD8.h"
#include "game/sweep_data/fn_800628AC.h"
#include "game/sweep_data/fn_80067A94.h"
#include "game/sweep_data/fn_8006BD1C.h"
#include "game/sweep_data/fn_8006BD98.h"
#include "game/sweep_data/fn_8006C144.h"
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
#include "game/sweep_data/fn_80071E98.h"
#include "game/sweep_data/fn_80076B50.h"
#include "game/sweep_data/fn_80078E10.h"
#include "game/sweep_data/fn_800794F0.h"
#include "game/sweep_data/fn_8007CD00.h"
#include "game/JpTitlePhases.h"
#include "game/sweep_data/fn_80088388.h"
#include "game/sweep_data/fn_8008880C.h"
#include "game/sweep_data/fn_80088C90.h"
#include "game/sweep_data/fn_80089068.h"
#include "game/sweep_data/fn_8008951C.h"
#include "game/sweep_data/fn_800899C8.h"
#include "game/sweep_data/fn_80089E84.h"
#include "game/sweep_data/fn_8008A218.h"
#include "game/sweep_data/fn_8008CB1C.h"
#include "game/sweep_data/fn_8008DF74.h"
#include "game/sweep_data/fn_8008EEF4.h"
#include "game/sweep_data/fn_8008FE64.h"
#include "game/sweep_data/fn_800901FC.h"
#include "game/UpdateStrokePlayDialogPhase.h"
#include "game/AdvanceStrokePlayTurn.h"
#include "game/sweep_data/fn_80091460.h"
#include "game/UpdateStrokePlayPowerPhase.h"
#include "game/sweep_data/fn_80092EF0.h"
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
extern void fn_8008A4CC(void);
extern void fn_8008A130(void);
extern void fn_80089CF4(void);
extern void fn_80089840(void);
extern void fn_80089390(void);
extern void fn_80088ED8(void);
extern void fn_80088B34(void);
extern void fn_800886B0(void);
extern void fn_80088B04(void);
extern void fn_80088680(void);
extern void fn_80092000(void);
extern void SetupBallisticPowerTurnState(void);
extern void SetupAimTurnState(void);
extern void UpdateAttractModePowerPhase(void);
extern void DispatchAttractModeAimReaction(void);
extern void UpdateAttractModeRetryPhase(void);
extern void UpdateAttractModeDialogPhase(void);
extern void fn_80094F40(void);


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
    (void*)((u8*)fn_80071E98 + 0x778),
    (void*)((u8*)fn_80071E98 + 0xC0),
    (void*)((u8*)fn_80071E98 + 0x16C),
    (void*)((u8*)fn_80071E98 + 0x1E8),
    (void*)((u8*)fn_80071E98 + 0x6F4),
    (void*)((u8*)fn_80071E98 + 0x220),
    (void*)((u8*)fn_80071E98 + 0x260),
    (void*)((u8*)fn_80071E98 + 0x2B0),
    (void*)((u8*)fn_80071E98 + 0x3EC),
    (void*)((u8*)fn_80071E98 + 0x454),
    (void*)((u8*)fn_80071E98 + 0x508),
    (void*)((u8*)fn_80071E98 + 0x618)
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
 * window. Left opaque. */
u8 lbl_8016C9B0[0x320] = {
    0x00,0x00,0x00,0x00,0x00,0x80,0x00,0x40,0x20,0x00,0x2E,0x00,0x30,0x00,0x3E,0x00,
    0x00,0x00,0x00,0x00,0x00,0x80,0x00,0x40,0x20,0x00,0x1F,0x00,0x30,0x00,0x27,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x00,0x00,0x00,0x00,0x0A,0x00,0x09,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x0A,0x00,0x00,0x00,0x14,0x00,0x09,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x14,0x00,0x00,0x00,0x1E,0x00,0x09,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x1E,0x00,0x00,0x00,0x28,0x00,0x09,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x28,0x00,0x00,0x00,0x32,0x00,0x09,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x32,0x00,0x00,0x00,0x3C,0x00,0x09,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x00,0x00,0x09,0x00,0x0A,0x00,0x12,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x0A,0x00,0x09,0x00,0x14,0x00,0x12,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x14,0x00,0x09,0x00,0x1E,0x00,0x12,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x1E,0x00,0x09,0x00,0x28,0x00,0x12,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x28,0x00,0x09,0x00,0x32,0x00,0x12,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x32,0x00,0x09,0x00,0x3C,0x00,0x12,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x32,0x00,0x12,0x00,0x3C,0x00,0x1B,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x00,0x00,0x12,0x00,0x0A,0x00,0x1B,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x0A,0x00,0x12,0x00,0x14,0x00,0x1B,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x14,0x00,0x12,0x00,0x1E,0x00,0x1B,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x1E,0x00,0x12,0x00,0x28,0x00,0x1B,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x28,0x00,0x12,0x00,0x32,0x00,0x1B,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x00,0x00,0x1B,0x00,0x0A,0x00,0x24,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x0A,0x00,0x1B,0x00,0x14,0x00,0x24,0x00,
    0x00,0x00,0x00,0x00,0x01,0xA0,0x00,0xF8,0x00,0x00,0x00,0x00,0x34,0x00,0x3E,0x00,
    0x00,0x00,0x00,0x00,0x00,0xF8,0x00,0x40,0x00,0x00,0x1E,0x00,0x1F,0x00,0x26,0x00,
    0x00,0x00,0x00,0x00,0x01,0x48,0x00,0x38,0x00,0x00,0x28,0x00,0x29,0x00,0x2F,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x50,0x33,0x00,0x00,0x00,0x3D,0x00,0x0A,0x00,
    0x00,0x00,0x00,0x00,0x01,0x98,0x00,0xF0,0x00,0x00,0x00,0x00,0x33,0x00,0x1E,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x33,0x00,0x10,0x00,0x39,0x00,0x16,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x39,0x00,0x0A,0x00,0x3F,0x00,0x10,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x33,0x00,0x0A,0x00,0x39,0x00,0x10,0x00,
    0x00,0x00,0x00,0x00,0x01,0xC0,0x00,0x60,0x00,0x00,0x00,0x00,0x38,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x48,0x00,0x00,0x00,0x00,0x0A,0x00,0x12,0x00,
    0x00,0x00,0x00,0x00,0x00,0xF8,0x00,0x40,0x00,0x00,0x20,0x00,0x1F,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x50,0x36,0x00,0x20,0x00,0x40,0x00,0x34,0x00,
    0x00,0x00,0x00,0x00,0x01,0xB8,0x00,0x50,0x00,0x00,0x0C,0x00,0x37,0x00,0x20,0x00,
    0x00,0x00,0x00,0x00,0x00,0x28,0x00,0x30,0x1F,0x00,0x20,0x00,0x24,0x00,0x2C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x28,0x00,0x30,0x24,0x00,0x20,0x00,0x29,0x00,0x2C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x28,0x00,0x30,0x29,0x00,0x20,0x00,0x2E,0x00,0x2C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x28,0x00,0x30,0x2E,0x00,0x20,0x00,0x33,0x00,0x2C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x36,0x00,0x00,0x00,0x3C,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x00,0x00,0x00,0x00,0x06,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x06,0x00,0x00,0x00,0x0C,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x0C,0x00,0x00,0x00,0x12,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x12,0x00,0x00,0x00,0x18,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x18,0x00,0x00,0x00,0x1E,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x1E,0x00,0x00,0x00,0x24,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x24,0x00,0x00,0x00,0x2A,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x2A,0x00,0x00,0x00,0x30,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x30,0x00,0x00,0x00,0x36,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x00,0xC8,0x00,0xC8,0x00,0x00,0x00,0x00,0x19,0x00,0x32,0x00,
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
    (void*)((u8*)fn_80076B50 + 0x3B8),
    (void*)((u8*)fn_80076B50 + 0x68),
    (void*)((u8*)fn_80076B50 + 0xA0),
    (void*)((u8*)fn_80076B50 + 0xAC),
    (void*)((u8*)fn_80076B50 + 0xC8),
    (void*)((u8*)fn_80076B50 + 0x154),
    (void*)((u8*)fn_80076B50 + 0x160),
    (void*)((u8*)fn_80076B50 + 0x28C),
    (void*)((u8*)fn_80076B50 + 0x2B0)
};

u8 gap_05_8016CD14_data[0x4] = {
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
    void* p10;
    void* p11;
    void* p12;
} jumptable_8016CD18 = {
    (void*)((u8*)fn_80078E10 + 0x50),
    (void*)((u8*)fn_80078E10 + 0x17C),
    (void*)((u8*)fn_80078E10 + 0x1B4),
    (void*)((u8*)fn_80078E10 + 0x21C),
    (void*)((u8*)fn_80078E10 + 0x29C),
    (void*)((u8*)fn_80078E10 + 0x38C),
    (void*)((u8*)fn_80078E10 + 0x3D4),
    (void*)((u8*)fn_80078E10 + 0x52C),
    (void*)((u8*)fn_80078E10 + 0x558),
    (void*)((u8*)fn_80078E10 + 0x5B8),
    (void*)((u8*)fn_80078E10 + 0x610),
    (void*)((u8*)fn_80078E10 + 0x64C)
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
} jumptable_8016CD48 = {
    (void*)((u8*)fn_800794F0 + 0x6C),
    (void*)((u8*)fn_800794F0 + 0x6C),
    (void*)((u8*)fn_800794F0 + 0x6C),
    (void*)((u8*)fn_800794F0 + 0x2BC),
    (void*)((u8*)fn_800794F0 + 0x2BC),
    (void*)((u8*)fn_800794F0 + 0x150),
    (void*)((u8*)fn_800794F0 + 0x2BC),
    (void*)((u8*)fn_800794F0 + 0x6C),
    (void*)((u8*)fn_800794F0 + 0x6C),
    (void*)((u8*)fn_800794F0 + 0x6C),
    (void*)((u8*)fn_800794F0 + 0x2BC)
};

u8 gap_05_8016CD74_data[0x4] = {
    0x00,0x00,0x00,0x00,
};

/* The THP player's volume curve: the attenuation (Q1.15) for each of
 * the 128 volume levels. */
u16 VolumeTable[0x80] = {
    0x0000, 0x0002, 0x0008, 0x0012, 0x0020, 0x0032, 0x0049, 0x0063,
    0x0082, 0x00A4, 0x00CB, 0x00F5, 0x0124, 0x0157, 0x018E, 0x01C9,
    0x0208, 0x024B, 0x0292, 0x02DD, 0x032C, 0x037F, 0x03D7, 0x0432,
    0x0492, 0x04F5, 0x055D, 0x05C9, 0x0638, 0x06AC, 0x0724, 0x07A0,
    0x0820, 0x08A4, 0x092C, 0x09B8, 0x0A48, 0x0ADD, 0x0B75, 0x0C12,
    0x0CB2, 0x0D57, 0x0DFF, 0x0EAC, 0x0F5D, 0x1012, 0x10CA, 0x1187,
    0x1248, 0x130D, 0x13D7, 0x14A4, 0x1575, 0x164A, 0x1724, 0x1801,
    0x18E3, 0x19C8, 0x1AB2, 0x1BA0, 0x1C91, 0x1D87, 0x1E81, 0x1F7F,
    0x2081, 0x2187, 0x2291, 0x239F, 0x24B2, 0x25C8, 0x26E2, 0x2801,
    0x2923, 0x2A4A, 0x2B75, 0x2CA3, 0x2DD6, 0x2F0D, 0x3048, 0x3187,
    0x32CA, 0x3411, 0x355C, 0x36AB, 0x37FF, 0x3956, 0x3AB1, 0x3C11,
    0x3D74, 0x3EDC, 0x4048, 0x41B7, 0x432B, 0x44A3, 0x461F, 0x479F,
    0x4923, 0x4AAB, 0x4C37, 0x4DC7, 0x4F5C, 0x50F4, 0x5290, 0x5431,
    0x55D6, 0x577E, 0x592B, 0x5ADC, 0x5C90, 0x5E49, 0x6006, 0x61C7,
    0x638C, 0x6555, 0x6722, 0x68F4, 0x6AC9, 0x6CA2, 0x6E80, 0x7061,
    0x7247, 0x7430, 0x761E, 0x7810, 0x7A06, 0x7C00, 0x7DFE, 0x8000,
};

/* Accessor search done: real callers found (disasm) - fn_8008A7D0,
 * ComputeNormalizedDelta; a real 4-byte pointer/word field at offset 16 (both read
 * and written) - remaining bytes have no confirmed reader. Left opaque. */
u8 lbl_8016CE78[0xD8] = {
    0x00,0x00,0x00,0x00,0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3E,0x99,0x99,0x9A,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3D,0xCC,0xCC,0xCD,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3D,0xCC,0xCC,0xCD,0x00,0x00,0x00,0x00,
    0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3D,0xCC,0xCC,0xCD,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xBD,0xCC,0xCC,0xCD,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0xBD,0xCC,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xBE,0x4C,0xCC,0xCD,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0xBD,0xCC,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0xBE,0xCC,0xCC,0xCD,0x00,0x00,0x00,0x00,
};

/* Accessor search done: real callers found (disasm) - DCFlushRange,
 * GXBegin, FlushChannelState - consistent with a small GX vertex/
 * buffer descriptor flushed before use, but no confirmed fixed-offset
 * field pattern recovered. Left opaque. */
u8 lbl_8016CF50[0x10] = {
    0x03,0x00,0x00,0x00,0x04,0x00,0x00,0x00,0x04,0x00,0x04,0x00,0x03,0x00,0x04,0x00,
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
} jumptable_8016CF60 = {
    (void*)((u8*)fn_8007CD00 + 0x54),
    (void*)((u8*)fn_8007CD00 + 0x174),
    (void*)((u8*)fn_8007CD00 + 0x1C8),
    (void*)((u8*)fn_8007CD00 + 0x200),
    (void*)((u8*)fn_8007CD00 + 0x324),
    (void*)((u8*)fn_8007CD00 + 0x3C4),
    (void*)((u8*)fn_8007CD00 + 0x3D8),
    (void*)((u8*)fn_8007CD00 + 0x420),
    (void*)((u8*)fn_8007CD00 + 0x434),
    (void*)((u8*)fn_8007CD00 + 0x47C),
    (void*)((u8*)fn_8007CD00 + 0x49C)
};

u8 gap_05_8016CF8C_data[0x4] = {
    0x00,0x00,0x00,0x00,
};

/* Accessor search done: real callers found (disasm) - BindTextTexture,
 * DrawQuadOffsetXY, fn_800A4FA8 (DrawQuadAtCorners), ResetRenderState,
 * SetTextRenderState - same text/window render family as this file's
 * lbl_8016C9B0 above, but no confirmed fixed-offset field pattern recovered
 * for this specific object. Left opaque. */
u8 lbl_8016CF90[0x5C] = {
    0x00,0x01,0x02,0x03,0x03,0x04,0x04,0x05,0x05,0x06,0x06,0x07,0x07,0x08,0x08,0x09,
    0x09,0x0A,0x00,0x00,0x01,0x02,0x03,0x05,0x05,0x07,0x07,0x09,0x09,0x0B,0x0B,0x0D,
    0x0D,0x0F,0x0F,0x11,0x11,0x00,0x00,0x00,0x03,0x01,0x01,0x01,0x01,0x01,0x01,0x01,
    0x01,0x01,0x01,0x01,0x01,0x01,0x00,0x01,0x01,0x00,0x00,0x00,0x00,0xE4,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x4C,0x00,0xE4,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x4C,
    0x00,0x98,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

/* struct { u16 x, y; }[0x59]: field-level shape RECOVERED via a fresh
 * full-.text accessor search - game/GameStates.c's InitVsSetupState
 * (still asm, not yet decompiled to C, but a real symbols.txt name)
 * materializes this object's address into r4 (0x80081af8-0x80081afc), then
 * `mtctr r0` with r0 previously set to `li r0,0x59` (89 - the exact record
 * count) drives a loop that does `lhz r0,0(r4)` / `lhz r0,2(r4)` /
 * `addi r4,r4,4` per iteration (0x80081bec-0x80081c1c): a real 4-byte
 * stride, u16 pair, loop-bound-confirmed array of exactly 89 entries. Both
 * u16s are converted float via the classic 0x4330_0000-bias int-to-double
 * trick and written into a destination rect's fields - a real (x,y) grid
 * position table. The raw values confirm this reading: two back-to-back
 * 5-column x 4-row grids (x steps of 0x66=102 across 5 columns, y steps of
 * 0x2B=43 across 4 rows for the first 80; x steps of 0x3D=61 across 5
 * columns, constant y=0x80=128 for the next 20), plus one trailing entry -
 * a real VS-setup slot-position layout grid. */
struct {
    u16 x, y;
} lbl_8016CFEC[0x59] = {
    { 0x006B, 0x00D0 }, { 0x00D1, 0x00D0 }, { 0x0137, 0x00D0 }, { 0x019D, 0x00D0 },
    { 0x0203, 0x00D0 }, { 0x006B, 0x00FB }, { 0x00D1, 0x00FB }, { 0x0137, 0x00FB },
    { 0x019D, 0x00FB }, { 0x0203, 0x00FB }, { 0x006B, 0x0126 }, { 0x00D1, 0x0126 },
    { 0x0137, 0x0126 }, { 0x019D, 0x0126 }, { 0x0203, 0x0126 }, { 0x006B, 0x0151 },
    { 0x00D1, 0x0151 }, { 0x006B, 0x00D0 }, { 0x00D1, 0x00D0 }, { 0x0137, 0x00D0 },
    { 0x019D, 0x00D0 }, { 0x0203, 0x00D0 }, { 0x006B, 0x00FB }, { 0x00D1, 0x00FB },
    { 0x0137, 0x00FB }, { 0x019D, 0x00FB }, { 0x0203, 0x00FB }, { 0x006B, 0x0126 },
    { 0x00D1, 0x0126 }, { 0x0137, 0x0126 }, { 0x019D, 0x0126 }, { 0x0203, 0x0126 },
    { 0x006B, 0x0151 }, { 0x00D1, 0x0151 }, { 0x006B, 0x00D0 }, { 0x00D1, 0x00D0 },
    { 0x0137, 0x00D0 }, { 0x019D, 0x00D0 }, { 0x0203, 0x00D0 }, { 0x006B, 0x00FB },
    { 0x00D1, 0x00FB }, { 0x0137, 0x00FB }, { 0x019D, 0x00FB }, { 0x0203, 0x00FB },
    { 0x006B, 0x0126 }, { 0x00D1, 0x0126 }, { 0x0137, 0x0126 }, { 0x019D, 0x0126 },
    { 0x0203, 0x0126 }, { 0x006B, 0x0151 }, { 0x00D1, 0x0151 }, { 0x006B, 0x00D0 },
    { 0x00D1, 0x00D0 }, { 0x0137, 0x00D0 }, { 0x019D, 0x00D0 }, { 0x0203, 0x00D0 },
    { 0x006B, 0x00FB }, { 0x00D1, 0x00FB }, { 0x0137, 0x00FB }, { 0x019D, 0x00FB },
    { 0x0203, 0x00FB }, { 0x006B, 0x0126 }, { 0x00D1, 0x0126 }, { 0x0137, 0x0126 },
    { 0x019D, 0x0126 }, { 0x0203, 0x0126 }, { 0x006B, 0x0151 }, { 0x00D1, 0x0151 },
    { 0x0130, 0x0080 }, { 0x016D, 0x0080 }, { 0x01AA, 0x0080 }, { 0x01E7, 0x0080 },
    { 0x0224, 0x0080 }, { 0x0130, 0x0080 }, { 0x016D, 0x0080 }, { 0x01AA, 0x0080 },
    { 0x01E7, 0x0080 }, { 0x0224, 0x0080 }, { 0x0130, 0x0080 }, { 0x016D, 0x0080 },
    { 0x01AA, 0x0080 }, { 0x01E7, 0x0080 }, { 0x0224, 0x0080 }, { 0x0130, 0x0080 },
    { 0x016D, 0x0080 }, { 0x01AA, 0x0080 }, { 0x01E7, 0x0080 }, { 0x0224, 0x0080 },
    { 0x0226, 0x00FB },
};

/* TexturedRect[0x51]: disasm across DrawVsSetupWizardItemTrackPanel (0x8007E94C-0x8007F544)
 * confirms a real 0x10-byte-stride table (12 distinct offsets observed:
 * 0x60,0x70,...0xE0, 0x200, 0x260, 0x270), each entry passed directly to
 * DrawQuadAtCorners (fn_800A4FA8/0x800A4FA8) as its `uvRect` arg - the
 * u0/v0/u1/v1 fields are read, x0/y0/x1/y1 overwritten by the 4 explicit
 * corner args on every call.
 */
TexturedRect lbl_8016D150[0x51] = {
    { 0, 0, 128, 64, 11904, 4096, 13952, 5120 },
    { 0, 0, 320, 56, 2432, 1280, 7552, 2176 },
    { 0, 0, 184, 48, 8192, 2944, 11136, 3712 },
    { 0, 0, 216, 48, 8192, 3712, 11648, 4480 },
    { 0, 0, 176, 48, 2432, 2944, 5248, 3712 },
    { 0, 0, 208, 48, 2432, 3712, 5760, 4480 },
    { 0, 0, 16, 16, 8704, 1664, 8960, 1920 },
    { 0, 0, 16, 32, 8704, 1152, 8960, 1664 },
    { 0, 0, 32, 32, 8960, 1152, 9472, 1664 },
    { 0, 0, 32, 16, 8960, 1664, 9472, 1920 },
    { 0, 0, 32, 32, 8960, 1920, 9472, 2432 },
    { 0, 0, 16, 32, 8704, 1920, 8960, 2432 },
    { 0, 0, 32, 32, 8192, 1920, 8704, 2432 },
    { 0, 0, 32, 16, 8192, 1664, 8704, 1920 },
    { 0, 0, 32, 32, 8192, 1152, 8704, 1664 },
    { 0, 0, 176, 48, 9472, 1152, 12288, 1920 },
    { 0, 0, 208, 48, 9472, 1920, 12800, 2688 },
    { 0, 0, 200, 48, 2432, 2176, 5632, 2944 },
    { 0, 0, 112, 32, 2432, 4480, 4224, 4992 },
    { 0, 0, 112, 32, 4224, 4480, 6016, 4992 },
    { 0, 0, 112, 32, 2432, 4992, 4224, 5504 },
    { 0, 0, 112, 32, 4224, 4992, 6016, 5504 },
    { 0, 0, 40, 48, 5632, 2176, 6272, 2944 },
    { 0, 0, 40, 48, 6272, 2176, 6912, 2944 },
    { 0, 0, 40, 48, 6912, 2176, 7552, 2944 },
    { 0, 0, 40, 48, 7552, 2176, 8192, 2944 },
    { 0, 0, 96, 80, 12416, 2688, 13952, 3968 },
    { 0, 0, 88, 72, 8192, 0, 9600, 1152 },
    { 0, 0, 88, 72, 9600, 0, 11008, 1152 },
    { 0, 0, 88, 72, 11008, 0, 12416, 1152 },
    { 0, 0, 88, 72, 12416, 0, 13824, 1152 },
    { 0, 0, 88, 72, 13824, 0, 15232, 1152 },
    { 0, 0, 400, 40, 0, 0, 6400, 640 },
    { 0, 0, 56, 40, 6400, 0, 7296, 640 },
    { 0, 0, 56, 40, 7296, 0, 8192, 640 },
    { 0, 0, 56, 40, 6016, 4992, 6912, 5632 },
    { 0, 0, 56, 40, 6912, 4992, 7808, 5632 },
    { 0, 0, 96, 80, 12416, 2688, 13952, 3968 },
    { 0, 0, 40, 24, 7552, 640, 8192, 1024 },
    { 0, 0, 40, 24, 7552, 1024, 8192, 1408 },
    { 0, 0, 472, 40, 0, 640, 7552, 1280 },
    { 0, 0, 152, 272, 13952, 1152, 16384, 5504 },
    { 0, 0, 152, 272, 0, 1280, 2432, 5632 },
    { 0, 0, 64, 64, 6016, 2944, 7040, 3968 },
    { 0, 0, 64, 64, 7040, 2944, 8064, 3968 },
    { 0, 0, 64, 64, 6016, 3968, 7040, 4992 },
    { 0, 0, 64, 64, 7040, 3968, 8064, 4992 },
    { 0, 0, 80, 64, 11136, 2688, 12416, 3712 },
    { 0, 0, 304, 32, 9344, 7040, 14208, 7552 },
    { 0, 0, 384, 88, 9344, 5632, 15488, 7040 },
    { 0, 0, 584, 248, 0, 5632, 9344, 9600 },
    { 0, 0, 584, 64, 0, 8960, 9344, 9984 },
    { 0, 0, 200, 32, 9344, 7552, 12544, 8064 },
    { 0, 0, 12, 20, 9344, 8192, 9536, 8512 },
    { 0, 0, 12, 20, 9600, 8192, 9792, 8512 },
    { 0, 0, 12, 20, 9856, 8192, 10048, 8512 },
    { 0, 0, 12, 20, 10112, 8192, 10304, 8512 },
    { 0, 0, 12, 20, 10368, 8192, 10560, 8512 },
    { 0, 0, 12, 20, 10624, 8192, 10816, 8512 },
    { 0, 0, 12, 20, 10880, 8192, 11072, 8512 },
    { 0, 0, 12, 20, 11136, 8192, 11328, 8512 },
    { 0, 0, 12, 20, 11392, 8192, 11584, 8512 },
    { 0, 0, 12, 20, 11648, 8192, 11840, 8512 },
    { 0, 0, 160, 160, 0, 0, 2560, 2560 },
    { 0, 0, 160, 160, 2560, 0, 5120, 2560 },
    { 0, 0, 160, 160, 5120, 0, 7680, 2560 },
    { 0, 0, 160, 160, 7680, 0, 10240, 2560 },
    { 0, 0, 160, 160, 10240, 0, 12800, 2560 },
    { 0, 0, 160, 160, 12800, 0, 15360, 2560 },
    { 0, 0, 160, 160, 0, 2560, 2560, 5120 },
    { 0, 0, 160, 160, 2560, 2560, 5120, 5120 },
    { 0, 0, 160, 160, 5120, 2560, 7680, 5120 },
    { 0, 0, 160, 160, 7680, 2560, 10240, 5120 },
    { 0, 0, 160, 160, 10240, 2560, 12800, 5120 },
    { 0, 0, 160, 160, 12800, 2560, 15360, 5120 },
    { 0, 0, 160, 160, 0, 5120, 2560, 7680 },
    { 0, 0, 160, 160, 2560, 5120, 5120, 7680 },
    { 0, 0, 160, 160, 5120, 5120, 7680, 7680 },
    { 0, 0, 160, 160, 7680, 5120, 10240, 7680 },
    { 0, 0, 160, 160, 10240, 5120, 12800, 7680 },
    { 0, 0, 160, 160, 12800, 5120, 15360, 7680 },
};


struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
} jumptable_8016D660 = {
    (void*)((u8*)UpdateVsSetupWizard + 0x1B04),
    (void*)((u8*)UpdateVsSetupWizard + 0x178),
    (void*)((u8*)UpdateVsSetupWizard + 0x3DC),
    (void*)((u8*)UpdateVsSetupWizard + 0x6EC),
    (void*)((u8*)UpdateVsSetupWizard + 0xB20),
    (void*)((u8*)UpdateVsSetupWizard + 0xF14),
    (void*)((u8*)UpdateVsSetupWizard + 0x109C)
};

u8 gap_05_8016D67C_data[0x4] = {
    0x00,0x00,0x00,0x00,
};

struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
} g_jpTitlePhaseHandlers = {
    (void*)((u8*)UpdateJpTitleMenuPhase),
    (void*)((u8*)UpdateJpTitleFadeToHubPhase),
    (void*)((u8*)UpdateJpTitleMoviePhase),
    (void*)((u8*)UpdateJpTitleMoviePhase),
    (void*)((u8*)UpdateJpTitleFadeToVsSetupPhase),
    (void*)((u8*)UpdateJpTitleOptionsPhase)
};

struct {
    void* p1;
    void* p2;
    void* p3;
} g_jpTitleMenuTexts = {
    (void*)((u8*)lbl_8014A8D0),
    (void*)((u8*)lbl_8014A908),
    (void*)((u8*)lbl_8014A944)
};

/* TexturedRect[0xB]: disasm at 0x80081E2C-0x80082034 loads this table with a
 * clean 0x10-byte stride (0,0x10,0x80,0xA0) and passes each entry to
 * DrawQuad / game/DrawTiledScrollBackground.c's DrawTiledScrollBackground
 * (both take a TexturedRect* as their first arg).
 */
TexturedRect g_jpTitleMenuRects[0xb] = {
    { 0, 0, 128, 64, 11008, 512, 15104, 4608 },
    { 168, 73, 472, 129, 0, 0, 9728, 3584 },
    { 192, 161, 448, 209, 0, 3584, 8192, 6656 },
    { 240, 216, 400, 256, 0, 9728, 5120, 12288 },
    { 238, 265, 406, 313, 5120, 9728, 10496, 12800 },
    { 192, 161, 448, 209, 0, 6656, 8192, 9728 },
    { 240, 216, 400, 256, 0, 12288, 5120, 14848 },
    { 238, 265, 406, 313, 5120, 12800, 10496, 15872 },
    { 96, 336, 128, 416, 8192, 3584, 9216, 8704 },
    { 128, 336, 144, 416, 9216, 3584, 9728, 8704 },
    { 512, 336, 544, 416, 9728, 3584, 10752, 8704 },
};


/* TexturedRect[0x17] + a trailing 4-byte field: disasm at 0x80082040-
 * 0x8008212C directly confirms entries 0 and 1 (offset 0, 0x10) passed to
 * DrawTiledScrollBackground/DrawQuad, then a loop starting at entry
 * index+2 (base offset 0x20, stride 0x10) - matching the same TexturedRect
 * convention as this file's many sibling atlas tables. Object size (0x174)
 * is exactly 0x17 TexturedRect entries (0x170 bytes) plus 4 leftover
 * trailing bytes with no confirmed accessor found - left opaque. */
struct {
    TexturedRect entries[0x17];
    u8 trailer[4]; /* accessor search done, no confirmed reader found */
} g_jpTitleOptionsRects = {
    {
        { 0, 0, 112, 56, 8192, 9898, 15360, 12288 },
        { 208, 65, 432, 129, 0, 0, 14336, 2730 },
        { 84, 166, 204, 206, 0, 6144, 7680, 7850 },
        { 103, 208, 183, 248, 8192, 7850, 13312, 9557 },
        { 84, 250, 204, 290, 7680, 6144, 15360, 7850 },
        { 288, 166, 408, 206, 0, 2730, 7680, 4437 },
        { 288, 166, 408, 206, 7680, 2730, 15360, 4437 },
        { 438, 166, 558, 206, 0, 4437, 7680, 6144 },
        { 438, 166, 558, 206, 7680, 4437, 15360, 6144 },
        { 315, 208, 379, 248, 0, 9557, 4096, 11264 },
        { 315, 208, 379, 248, 0, 7850, 4096, 9557 },
        { 467, 208, 531, 248, 4096, 9557, 8192, 11264 },
        { 467, 208, 531, 248, 4096, 7850, 8192, 9557 },
        { 315, 250, 379, 290, 0, 9557, 4096, 11264 },
        { 315, 250, 379, 290, 0, 7850, 4096, 9557 },
        { 467, 250, 531, 290, 4096, 9557, 8192, 11264 },
        { 467, 250, 531, 290, 4096, 7850, 8192, 9557 },
        { 96, 313, 128, 393, 8192, 12629, 10240, 16042 },
        { 128, 313, 144, 393, 10240, 12629, 11264, 16042 },
        { 512, 313, 544, 393, 11264, 12629, 13312, 16042 },
        { 40, 160, 88, 216, 13312, 12629, 16384, 15018 },
        { 0, 0, 128, 40, 0, 12970, 8192, 14677 },
        { 255, 398, 383, 438, 0, 11264, 8192, 12970 },
    },
    { 0x00, 0x00, 0x00, 0x00 },
};


CornerShot g_cornerShot = {
    0,
    { 0, 0, 0 },
    8.0f,
    6.0f,
    { 0.0f, 0.0f, 0.0f },
};


/* TexturedRect[4]: disasm at 0x80084CA4-0x80084CF4 loads this table with a
 * clean 0x10-byte stride (0,0x10,0x20,0x30) and passes each entry to
 * DrawColoredQuad/DrawQuad.
 */
TexturedRect lbl_8016D8E0[0x4] = {
    { 424, 43, 624, 107, 0, 0, 12800, 8192 },
    { 424, 43, 624, 107, 0, 8192, 12800, 16384 },
    { 499, 27, 547, 51, 12800, 0, 15872, 3072 },
    { 499, 107, 547, 131, 12800, 3072, 15872, 6144 },
};


/* TexturedRect: disasm at 0x80084D50-0x80084D5C passes this object directly
 * (no stride) to DrawQuad as its rect arg; size is exactly one
 * TexturedRect (0x10 bytes).
 */
TexturedRect lbl_8016D920 = { 81, 59, 177, 91, 0, 12288, 12288, 16384 };


/* FloatUvRect[5]: real ARRAY SHAPE recovered via
 * a fresh full-.text accessor search at the CALLER, fn_80088198 (two sites,
 * 0x80088198+0x11C and +0x134): `mulli r4,r0,0x18` (24-byte stride,
 * confirmed - not guessed) computes `base + index*0x18` before calling the
 * landed DrawFloatUvRectQuad(record, depth); 0x78/0x18 = 5 records
 * exactly. The first 16 bytes of each record read as 4 consistent f32
 * screen-space corners (records 1-4 share IDENTICAL values, only record 0
 * differs); the trailing 8 bytes are the 4 s16 texture-UV corners
 * DrawFloatUvRectQuad feeds GXTexCoord2s16 (they read as implausible
 * denormal floats as f32 - consistent with s16 halfwords, values 0x1800-0x4000.
 * Same 0x18 shape as the caller's own extern (game/fn_80088198.c). */
FloatUvRect lbl_8016D930[5] = {
    { -0.5f, 1.0f, 0.5f, 0.0f, { 0x2200, 0x0000, 0x3200, 0x4000 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3200, 0x0000, 0x3800, 0x1800 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3800, 0x0000, 0x3E00, 0x1800 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3200, 0x1800, 0x3800, 0x3000 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3800, 0x1800, 0x3E00, 0x3000 } },
};

/* Real per-entry field meaning, confirmed via direct disasm at 0x80088300-
 * 0x80088368 (the only accessor, indexed `base + index*0xC` with index
 * scaled by `mulli r31, r4, 0xc` - confirming the 0xC-byte stride): entry
 * `tickFn` (old `ptr1`, offset 4) and `userData` (old `data2`, offset 8,
 * loaded as a single 4-byte word not 4 raw bytes) are passed as-is to
 * game/AllocTask.c's real `AllocTask(count, initVec, tick, userData,
 * stride)` (include/game/AllocTask.h) as its `tick`/`userData` args (with
 * `stride` hardcoded to 0x70 at the call site, not read from this table);
 * entry `initCallback` (old `ptr0`, offset 0) is then called via a raw
 * `bctrl` on the just-returned task pointer (still resident in r3, never
 * explicitly reloaded) if non-NULL - a real "run once right after alloc"
 * task-init hook, real signature unconfirmed (never called with any
 * argument beyond the implicit task pointer already in r3). `userData` is
 * 0 in all 10 current entries. */
struct {
    struct {
        void (*initCallback)(void *task);
        s32 (*tickFn)(void *, f32);
        s32 userData;
    } entries[10];
} lbl_8016D9A8 = {
    {
        { (void (*)(void *))((u8*)fn_8008A4CC), (s32 (*)(void *, f32))((u8*)fn_8008A218), 0 },
        { (void (*)(void *))((u8*)fn_8008A130), (s32 (*)(void *, f32))((u8*)fn_80089E84), 0 },
        { (void (*)(void *))((u8*)fn_80089CF4), (s32 (*)(void *, f32))((u8*)fn_800899C8), 0 },
        { (void (*)(void *))((u8*)fn_80089840), (s32 (*)(void *, f32))((u8*)fn_8008951C), 0 },
        { (void (*)(void *))((u8*)fn_80089390), (s32 (*)(void *, f32))((u8*)fn_80089068), 0 },
        { (void (*)(void *))((u8*)fn_80088ED8), (s32 (*)(void *, f32))((u8*)fn_80088C90), 0 },
        { (void (*)(void *))((u8*)fn_80088B34), (s32 (*)(void *, f32))((u8*)fn_8008880C), 0 },
        { (void (*)(void *))((u8*)fn_800886B0), (s32 (*)(void *, f32))((u8*)fn_80088388), 0 },
        { (void (*)(void *))((u8*)fn_80088B04), (s32 (*)(void *, f32))((u8*)fn_8008880C), 0 },
        { (void (*)(void *))((u8*)fn_80088680), (s32 (*)(void *, f32))((u8*)fn_80088388), 0 },
    },
};

/* TexturedRect[0x7C]: disasm at 0x8008BA50-0x8008BAC8 and 0x8008BF10-
 * 0x8008BF80 confirms entries 0 and 1 (offset 0, 0x10) passed directly to
 * DrawQuad/DrawColoredQuad; the object's total size is an exact 0x10-byte
 * multiple, and the surrounding function's other callees (BindTextTexture,
 * SetTevPresetA/B, SetRenderOption) are the same texture/render-state
 * setup this game always pairs with drawing a TexturedRect-driven panel.
 */
TexturedRect lbl_8016DA20[0x7c] = {
    { 0, 0, 512, 480, 0, 0, 16384, 15360 },
    { 0, 0, 640, 480, 0, 0, 20480, 15360 },
    { 512, 0, 640, 480, 0, 0, 4096, 15360 },
    { 43, 32, 82, 96, 4128, 0, 5376, 2048 },
    { 99, 31, 131, 95, 5376, 0, 6400, 2048 },
    { 150, 26, 198, 90, 6400, 0, 7936, 2048 },
    { 212, 26, 252, 90, 7936, 0, 9216, 2048 },
    { 278, 30, 309, 102, 4128, 2048, 5120, 4352 },
    { 327, 25, 366, 105, 4128, 4352, 5376, 6912 },
    { 386, 28, 426, 100, 5120, 2048, 6400, 4352 },
    { 446, 26, 478, 98, 6400, 2048, 7424, 4352 },
    { 500, 28, 540, 108, 5376, 4352, 6656, 6912 },
    { 554, 28, 594, 108, 6656, 4352, 7936, 6912 },
    { 41, 104, 81, 168, 9216, 0, 10496, 2048 },
    { 99, 99, 139, 171, 7424, 2048, 8704, 4352 },
    { 148, 91, 211, 187, 4128, 6912, 6144, 9984 },
    { 215, 97, 279, 169, 8704, 2048, 10752, 4352 },
    { 297, 108, 329, 156, 11264, 6912, 12288, 8448 },
    { 346, 108, 378, 188, 7936, 4352, 8960, 6912 },
    { 394, 104, 434, 176, 10752, 2048, 12032, 4352 },
    { 452, 106, 492, 170, 10496, 0, 11776, 2048 },
    { 507, 113, 539, 161, 12288, 6912, 13312, 8448 },
    { 552, 114, 600, 178, 11776, 0, 13312, 2048 },
    { 44, 169, 76, 241, 12032, 2048, 13056, 4352 },
    { 84, 178, 148, 234, 7168, 8704, 9216, 10496 },
    { 162, 187, 194, 227, 8192, 10496, 9216, 11776 },
    { 215, 171, 263, 227, 11264, 8448, 12800, 10240 },
    { 272, 162, 336, 242, 8960, 4352, 11008, 6912 },
    { 344, 193, 376, 233, 7168, 10496, 8192, 11776 },
    { 392, 181, 432, 237, 12800, 8448, 14080, 10240 },
    { 447, 173, 495, 245, 13056, 2048, 14592, 4352 },
    { 503, 162, 551, 242, 11008, 4352, 12544, 6912 },
    { 566, 180, 598, 244, 13312, 0, 14336, 2048 },
    { 43, 244, 75, 300, 14080, 8448, 15104, 10240 },
    { 92, 238, 140, 310, 14592, 2048, 16128, 4352 },
    { 157, 226, 189, 314, 9216, 6912, 10240, 9728 },
    { 209, 230, 256, 302, 4128, 9984, 5632, 12288 },
    { 268, 250, 324, 314, 14336, 0, 16128, 2048 },
    { 338, 237, 370, 325, 10240, 6912, 11264, 9728 },
    { 388, 238, 436, 318, 12544, 4352, 14080, 6912 },
    { 440, 247, 504, 303, 7168, 6912, 9216, 8704 },
    { 507, 240, 539, 296, 6144, 8192, 7168, 9984 },
    { 554, 246, 601, 310, 4128, 12288, 5632, 14336 },
    { 38, 301, 86, 381, 14080, 4352, 15616, 6912 },
    { 91, 310, 139, 382, 5632, 9984, 7168, 12288 },
    { 150, 316, 198, 380, 5632, 12288, 7168, 14336 },
    { 209, 303, 257, 383, 9216, 9728, 10752, 12288 },
    { 263, 320, 343, 384, 7168, 12288, 9728, 14336 },
    { 348, 340, 380, 380, 6144, 6912, 7168, 8192 },
    { 394, 319, 442, 383, 9728, 12288, 11264, 14336 },
    { 451, 308, 491, 380, 11264, 10240, 12544, 12544 },
    { 497, 294, 553, 382, 14080, 10240, 15872, 13056 },
    { 555, 312, 603, 384, 12544, 10240, 14080, 12544 },
    { 38, 28, 86, 100, 0, 0, 1536, 2304 },
    { 95, 27, 135, 99, 1536, 0, 2816, 2304 },
    { 146, 22, 202, 94, 2816, 0, 4608, 2304 },
    { 208, 22, 256, 94, 4608, 0, 6144, 2304 },
    { 273, 26, 313, 106, 0, 2304, 1280, 4864 },
    { 322, 21, 370, 109, 0, 13568, 1536, 16384 },
    { 382, 24, 430, 104, 1280, 2304, 2816, 4864 },
    { 442, 22, 482, 102, 2816, 2304, 4096, 4864 },
    { 496, 24, 544, 112, 1536, 13568, 3072, 16384 },
    { 550, 24, 598, 112, 3072, 13568, 4608, 16384 },
    { 37, 100, 85, 172, 6144, 0, 7680, 2304 },
    { 95, 95, 143, 175, 4096, 2304, 5632, 4864 },
    { 143, 87, 215, 191, 0, 4864, 2304, 8192 },
    { 211, 93, 283, 173, 5632, 2304, 7936, 4864 },
    { 293, 104, 333, 160, 8448, 4864, 9728, 6656 },
    { 342, 104, 382, 192, 4608, 13568, 5888, 16384 },
    { 390, 100, 438, 180, 7936, 2304, 9472, 4864 },
    { 448, 102, 496, 174, 7680, 0, 9216, 2304 },
    { 503, 109, 543, 165, 9728, 4864, 11008, 6656 },
    { 548, 110, 604, 182, 9216, 0, 11008, 2304 },
    { 40, 165, 80, 245, 9472, 2304, 10752, 4864 },
    { 80, 174, 152, 238, 3584, 6912, 5888, 8960 },
    { 158, 183, 198, 231, 4864, 8960, 6144, 10496 },
    { 211, 167, 267, 231, 8448, 6656, 10240, 8704 },
    { 268, 158, 340, 246, 5888, 13568, 8192, 16384 },
    { 340, 189, 380, 237, 3584, 8960, 4864, 10496 },
    { 388, 177, 436, 241, 10240, 6656, 11776, 8704 },
    { 443, 169, 499, 249, 10752, 2304, 12544, 4864 },
    { 499, 158, 555, 246, 8192, 13568, 9984, 16384 },
    { 562, 176, 602, 248, 11008, 0, 12288, 2304 },
    { 39, 240, 79, 304, 11776, 6656, 13056, 8704 },
    { 88, 234, 144, 314, 12544, 2304, 14336, 4864 },
    { 153, 222, 193, 318, 5888, 4864, 7168, 7936 },
    { 204, 226, 260, 306, 0, 8448, 1792, 11008 },
    { 264, 246, 328, 318, 12288, 0, 14336, 2304 },
    { 334, 233, 374, 329, 7168, 4864, 8448, 7936 },
    { 384, 234, 440, 322, 9984, 13568, 11776, 16384 },
    { 436, 243, 508, 307, 3584, 4864, 5888, 6912 },
    { 503, 236, 543, 300, 2304, 6400, 3584, 8448 },
    { 549, 242, 605, 314, 0, 11008, 1792, 13312 },
    { 34, 297, 90, 385, 11776, 13568, 13568, 16384 },
    { 87, 306, 143, 386, 1792, 8448, 3584, 11008 },
    { 146, 312, 202, 384, 1792, 11008, 3584, 13312 },
    { 205, 299, 261, 387, 6144, 7936, 7936, 10752 },
    { 259, 316, 347, 388, 3584, 11008, 6400, 13312 },
    { 344, 336, 384, 384, 2304, 4864, 3584, 6400 },
    { 390, 315, 446, 387, 6400, 11008, 8192, 13312 },
    { 447, 304, 495, 384, 10240, 8704, 11776, 11264 },
    { 493, 290, 557, 386, 11776, 8704, 13824, 11776 },
    { 551, 308, 607, 388, 8448, 8704, 10240, 11264 },
    { 0, 0, 128, 128, 0, 0, 16384, 16384 },
    { 0, 0, 64, 64, 0, 0, 8192, 16384 },
    { 0, 0, 64, 64, 8192, 0, 16384, 16384 },
    { 0, 0, 32, 56, 0, 0, 4096, 7168 },
    { 0, 0, 32, 8, 0, 7168, 4096, 8192 },
    { 0, 0, 32, 32, 0, 8192, 4096, 12288 },
    { 0, 0, 8, 56, 4096, 0, 5120, 7168 },
    { 0, 0, 8, 8, 4096, 7168, 5120, 8192 },
    { 0, 0, 8, 32, 4096, 8192, 5120, 12288 },
    { 0, 0, 32, 56, 5120, 0, 9216, 7168 },
    { 0, 0, 32, 8, 5120, 7168, 9216, 8192 },
    { 0, 0, 32, 32, 5120, 8192, 9216, 12288 },
    { 0, 0, 64, 32, 4096, 12288, 12288, 16384 },
    { 0, 0, 32, 32, 12288, 3072, 16384, 7168 },
    { 0, 0, 32, 32, 12288, 7168, 16384, 11264 },
    { 0, 0, 24, 24, 9216, 0, 12288, 3072 },
    { 0, 0, 24, 24, 9216, 3072, 12288, 6144 },
    { 0, 0, 24, 24, 9216, 6144, 12288, 9216 },
    { 0, 0, 24, 24, 9216, 9216, 12288, 12288 },
    { 0, 0, 32, 24, 12288, 0, 16384, 3072 },
    { 0, 0, 96, 32, 0, 12288, 12288, 16384 },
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
} jumptable_8016E1E0 = {
    (void*)((u8*)fn_8008CB1C + 0x16C),
    (void*)((u8*)fn_8008CB1C + 0x2A4),
    (void*)((u8*)fn_8008CB1C + 0x790),
    (void*)((u8*)fn_8008CB1C + 0x44C),
    (void*)((u8*)fn_8008CB1C + 0x460),
    (void*)((u8*)fn_8008CB1C + 0x790),
    (void*)((u8*)fn_8008CB1C + 0x644),
    (void*)((u8*)fn_8008CB1C + 0x790),
    (void*)((u8*)fn_8008CB1C + 0x658),
    (void*)((u8*)fn_8008CB1C + 0x690)
};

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
    (void*)((u8*)fn_8008DF74 + 0x44),
    (void*)((u8*)fn_8008DF74 + 0x50),
    (void*)((u8*)fn_8008DF74 + 0x138),
    (void*)((u8*)fn_8008DF74 + 0x284),
    (void*)((u8*)fn_8008DF74 + 0x2F0),
    (void*)((u8*)fn_8008DF74 + 0x2FC),
    (void*)((u8*)fn_8008DF74 + 0x33C),
    (void*)((u8*)fn_8008DF74 + 0x384)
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
    (void*)((u8*)fn_8008EEF4 + 0x424),
    (void*)((u8*)fn_8008EEF4 + 0x84),
    (void*)((u8*)fn_8008EEF4 + 0xC8),
    (void*)((u8*)fn_8008EEF4 + 0x1A8),
    (void*)((u8*)fn_8008EEF4 + 0x204),
    (void*)((u8*)fn_8008EEF4 + 0x2D8),
    (void*)((u8*)fn_8008EEF4 + 0x310),
    (void*)((u8*)fn_8008EEF4 + 0x33C),
    (void*)((u8*)fn_8008EEF4 + 0x424)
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
    (void*)((u8*)fn_80092EF0),
    (void*)((u8*)fn_80092000),
    (void*)((u8*)UpdateStrokePlayPowerPhase),
    (void*)((u8*)fn_80091460),
    (void*)((u8*)AdvanceStrokePlayTurn),
    (void*)((u8*)UpdateStrokePlayDialogPhase),
    (void*)((u8*)fn_800901FC),
    (void*)((u8*)AutoAdvanceStrokePlayThrowResult),
    (void*)((u8*)TryClaimFlaggedSlot),
    (void*)((u8*)fn_8008FE64)
};

/* u8[4][3]: row/column shape RECOVERED via a fresh full-.text accessor
 * search on top of the existing ResolveRelOffsetEntry finding below -
 * fn_8008FE64 materializes this object's address into r4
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
    void* p15;
    void* p16;
    void* p17;
    void* p18;
    void* p19;
    void* p20;
    void* p21;
    void* p22;
    void* p23;
    void* p24;
    void* p25;
    void* p26;
    void* p27;
    void* p28;
    void* p29;
    void* p30;
    void* p31;
} jumptable_8016E510 = {
    (void*)((u8*)fn_80091460 + 0x998),
    (void*)((u8*)fn_80091460 + 0x4B8),
    (void*)((u8*)fn_80091460 + 0x9A0),
    (void*)((u8*)fn_80091460 + 0x9A0),
    (void*)((u8*)fn_80091460 + 0x998),
    (void*)((u8*)fn_80091460 + 0x9A0),
    (void*)((u8*)fn_80091460 + 0x600),
    (void*)((u8*)fn_80091460 + 0x9A0),
    (void*)((u8*)fn_80091460 + 0x834),
    (void*)((u8*)fn_80091460 + 0x9A0),
    (void*)((u8*)fn_80091460 + 0x834),
    (void*)((u8*)fn_80091460 + 0x9A0),
    (void*)((u8*)fn_80091460 + 0x9A0),
    (void*)((u8*)fn_80091460 + 0x85C),
    (void*)((u8*)fn_80091460 + 0x8BC),
    (void*)((u8*)fn_80091460 + 0x8BC),
    (void*)((u8*)fn_80091460 + 0x8BC),
    (void*)((u8*)fn_80091460 + 0x8BC),
    (void*)((u8*)fn_80091460 + 0x9A0),
    (void*)((u8*)fn_80091460 + 0x818),
    (void*)((u8*)fn_80091460 + 0x834),
    (void*)((u8*)fn_80091460 + 0x834),
    (void*)((u8*)fn_80091460 + 0x9A0),
    (void*)((u8*)fn_80091460 + 0x9A0),
    (void*)((u8*)fn_80091460 + 0x818),
    (void*)((u8*)fn_80091460 + 0x834),
    (void*)((u8*)fn_80091460 + 0x9A0),
    (void*)((u8*)fn_80091460 + 0x9A0),
    (void*)((u8*)fn_80091460 + 0x9A0),
    (void*)((u8*)fn_80091460 + 0x9A0),
    (void*)((u8*)fn_80091460 + 0x93C)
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
    void* p15;
    void* p16;
    void* p17;
    void* p18;
    void* p19;
    void* p20;
    void* p21;
    void* p22;
} jumptable_8016E58C = {
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0xDC),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0xE4),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0x104),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0xF4),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0xFC),
    (void*)((u8*)UpdateStrokePlayPowerPhase + 0xEC)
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
    void* p15;
    void* p16;
} jumptable_8016E5E4 = {
    (void*)((u8*)fn_80092000 + 0x308),
    (void*)((u8*)fn_80092000 + 0x384),
    (void*)((u8*)fn_80092000 + 0x4B0),
    (void*)((u8*)fn_80092000 + 0x65C),
    (void*)((u8*)fn_80092000 + 0x65C),
    (void*)((u8*)fn_80092000 + 0x65C),
    (void*)((u8*)fn_80092000 + 0x65C),
    (void*)((u8*)fn_80092000 + 0x4E4),
    (void*)((u8*)fn_80092000 + 0x530),
    (void*)((u8*)fn_80092000 + 0x57C),
    (void*)((u8*)fn_80092000 + 0x614),
    (void*)((u8*)fn_80092000 + 0x65C),
    (void*)((u8*)fn_80092000 + 0x65C),
    (void*)((u8*)fn_80092000 + 0x65C),
    (void*)((u8*)fn_80092000 + 0x65C),
    (void*)((u8*)fn_80092000 + 0x5C8)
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
    void* p15;
    void* p16;
    void* p17;
    void* p18;
    void* p19;
    void* p20;
    void* p21;
    void* p22;
} jumptable_8016E624 = {
    (void*)((u8*)fn_80092000 + 0x260),
    (void*)((u8*)fn_80092000 + 0x294),
    (void*)((u8*)fn_80092000 + 0x2E0),
    (void*)((u8*)fn_80092000 + 0x2E0),
    (void*)((u8*)fn_80092000 + 0x2E0),
    (void*)((u8*)fn_80092000 + 0x2E0),
    (void*)((u8*)fn_80092000 + 0x294),
    (void*)((u8*)fn_80092000 + 0x294),
    (void*)((u8*)fn_80092000 + 0x2E0),
    (void*)((u8*)fn_80092000 + 0x2E0),
    (void*)((u8*)fn_80092000 + 0x2E0),
    (void*)((u8*)fn_80092000 + 0x2E0),
    (void*)((u8*)fn_80092000 + 0x2E0),
    (void*)((u8*)fn_80092000 + 0x2E0),
    (void*)((u8*)fn_80092000 + 0x2C0),
    (void*)((u8*)fn_80092000 + 0x2E0),
    (void*)((u8*)fn_80092000 + 0x2E0),
    (void*)((u8*)fn_80092000 + 0x2D0),
    (void*)((u8*)fn_80092000 + 0x2E0),
    (void*)((u8*)fn_80092000 + 0x294),
    (void*)((u8*)fn_80092000 + 0x294),
    (void*)((u8*)fn_80092000 + 0x294)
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
    void* p15;
    void* p16;
    void* p17;
    void* p18;
    void* p19;
    void* p20;
    void* p21;
} jumptable_8016E67C = {
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xA90),
    (void*)((u8*)fn_80092EF0 + 0xA9C),
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xAA8),
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xAC8),
    (void*)((u8*)fn_80092EF0 + 0xAB4),
    (void*)((u8*)fn_80092EF0 + 0xAC0)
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
    void* p15;
    void* p16;
    void* p17;
    void* p18;
    void* p19;
    void* p20;
    void* p21;
} jumptable_8016E6D0 = {
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x724),
    (void*)((u8*)fn_80092EF0 + 0x7A8),
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x82C),
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x9B4),
    (void*)((u8*)fn_80092EF0 + 0x8B0),
    (void*)((u8*)fn_80092EF0 + 0x934)
};

u8 gap_05_8016E724_data[0x4] = {
    0x00,0x00,0x00,0x00,
};

/* Accessor search done: no `bl` call or direct load/store found referencing
 * this object directly, but it is byte-identical to this file's own
 * lbl_8016E4A8 above (see that table's comment, and the neighboring
 * lbl_8016E77C dispatch-table comment) - real evidence this is the same
 * per-"kind" dispatch-slot-selector table shape reused verbatim. Left
 * opaque - no further field shape confirmed. */
u8 lbl_8016E728[0x14] = {
    0x08,0x09,0x13,0x0A,0x0A,0x0B,0x0B,0x0E,0x0E,0x0C,0x0D,0x10,0x10,0x11,0x11,0x0F,
    0x0F,0x12,0x16,0x17,
};

/* 28-entry flat byte lookup: REAL, independently confirmed via already-
 * decompiled project source - game/NewGameSetup.c declares
 * `extern u8 lbl_8016E73C[0x1C];` and indexes it with
 * `MTRandomSmall() % 0x1B` (mod 27) to pick a "start hole" - indices 0-10
 * are 0, indices 11-26 ramp 1..16 (index 27 exists but is unreachable).
 * A real weighted-random-pick table, not a day-of-year table (that file's
 * own comment documents an earlier, wrong name for this same object). No
 * further struct shape - genuinely a flat table. */
u8 lbl_8016E73C[0x1C] = {
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0x02,0x03,0x04,0x05,
    0x06,0x07,0x08,0x09,0x0A,0x0B,0x0C,0x0D,0x0E,0x0F,0x10,0x00,
};

/* 20-entry flat byte lookup: REAL, independently confirmed via already-
 * decompiled project source - game/NewGameSetup.c declares
 * `extern u8 lbl_8016E758[0x14];` and indexes it with the "start hole"
 * value from lbl_8016E73C above, storing the result into
 * `g_levelTransitionParams[6]`. A monotonic many-to-one grouping (indices
 * 0-2 map identically, 3-16 pair up 2-to-1); indices 17-19 are unused
 * padding since startHole tops out at 16. No further struct shape -
 * genuinely a flat table. */
u8 lbl_8016E758[0x14] = {
    0x00,0x01,0x02,0x03,0x03,0x04,0x04,0x05,0x05,0x06,0x06,0x07,0x07,0x08,0x08,0x09,
    0x09,0x0A,0x00,0x00,
};

/* TexturedRect: disasm at 0x80097D48-0x80097DB0 confirms this object (never
 * re-loaded after its address is first materialized, still resident in r3)
 * is passed as the `uvRect` arg to DrawQuadAtCorners (fn_800A4FA8) with 4
 * computed corner coordinates; size is exactly one TexturedRect (0x10
 * bytes).
 */
TexturedRect lbl_8016E76C = { 0, 0, 128, 64, 0, 0, 16384, 16384 };


/* Real 10-slot per-kind dispatch table, same shape/role as lbl_8016E4BC
   above (see that table's own comment): slot 8 (0-based) is again the one
   independently confirmed entry, this kind's own TryClaimFlaggedSlot2
   (s32 (void*)). The other 9 slots are unresolved fn_ addresses; left
   `void*`-typed for the same reason.

   This is THE table game/LevelStateUpdateAttractMode.c's own
   UpdateLevelStateAttractMode dispatches through every elapsed frame
   (its own `lbl_8016E77C` extern, called with the `(ctx, activePad, dt)`
   shape documented there) - RESOLVED 2026-09-05: a project investigation
   into whether Attract Mode's real hole-by-hole win-tracking rule
   ("first player to win one hole wins the game") hides in this table's 10
   entries found NO such logic anywhere in them (ground-truth disasm of all
   10 real targets) - every entry is this same generic per-"kind"
   claim/aim/resolve mini state machine, not match-level scoring. See
   game/LevelStateUpdateAttractMode.c's own updated extern comment and
   include/game/GameState.h's GAME_STATE_ATTRACT_MODE enum comment for the
   full per-slot writeup (slot 7/0x80069BE0's 14-way caption+SFX outcome
   dispatch, slot 4/0x80095B94's StartNewGameSetup re-invocation, etc). */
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
} lbl_8016E77C = {
    (void*)((u8*)SetupBallisticPowerTurnState),
    (void*)((u8*)SetupAimTurnState),
    (void*)((u8*)UpdateAttractModePowerPhase),
    (void*)((u8*)DispatchAttractModeAimReaction),
    (void*)((u8*)UpdateAttractModeRetryPhase),
    (void*)((u8*)UpdateAttractModeDialogPhase),
    (void*)((u8*)fn_80094F40),
    (void*)((u8*)UpdateSuddenDeathThrowResult),
    (void*)((u8*)TryClaimFlaggedSlot2),
    (void*)((u8*)UpdateAttractModeTransitionPhase)
};

/* u8[4][3]: same real row/column shape as lbl_8016E4E4 above (see that
 * table's own comment) - UpdateAttractModeTransitionPhase (this "kind"'s own Update
 * handler, per lbl_8016E77C's slot-9 entry two tables up) reproduces the
 * IDENTICAL disasm shape at 0x80094d1c-0x80094d40 (`mulli r5,r0,3` row
 * stride, `lbzx` row+col byte read, forwarded into
 * game/ResolveRelOffsetEntry.c's `ResolveRelOffsetEntry`) - and the byte
 * content is byte-for-byte identical to lbl_8016E4E4 too, confirming this
 * is the same shared table shape reused per "kind", not a coincidence. */
u8 lbl_8016E7A4[4][3] = {
    { 0x00, 0x00, 0x01 },
    { 0x02, 0x00, 0x03 },
    { 0x04, 0x05, 0x00 },
    { 0x00, 0x00, 0x00 },
};

/* struct { u8 r, g, b, a; }[8]: RE-DERIVED via a fresh full-.text accessor
 * search (the old "no accessor found" verdict above was wrong - narrower
 * window missed it). SetupBallisticPowerTurnState (per lbl_8016E77C's own slot-0 entry two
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
} lbl_8016E7B0[8] = {
    { 0xFF, 0xFF, 0xFF, 0xFF },
    { 0x00, 0x00, 0xFF, 0xFF },
    { 0xFF, 0x00, 0x00, 0xFF },
    { 0x00, 0xFF, 0x00, 0xFF },
    { 0xFA, 0x66, 0x40, 0xFF },
    { 0x80, 0xE6, 0xF5, 0xFF },
    { 0xF0, 0xF0, 0x80, 0xFF },
    { 0xE8, 0x80, 0xF0, 0xFF },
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
    void* p15;
    void* p16;
    void* p17;
    void* p18;
    void* p19;
    void* p20;
    void* p21;
    void* p22;
    void* p23;
    void* p24;
    void* p25;
    void* p26;
    void* p27;
    void* p28;
    void* p29;
    void* p30;
    void* p31;
} jumptable_8016E7D0 = {
    (void*)((u8*)DispatchAttractModeAimReaction + 0x900),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x4AC),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x908),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x908),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x900),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x908),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x5F4),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x908),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x7F4),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x908),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x7F4),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x908),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x908),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x81C),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x87C),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x87C),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x87C),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x87C),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x908),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x7D8),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x7F4),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x7F4),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x908),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x908),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x7D8),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x7F4),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x908),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x908),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x908),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x908),
    (void*)((u8*)DispatchAttractModeAimReaction + 0x8A4)
};

u8 gap_05_8016E84C_data[0x4] = {
    0x00,0x00,0x00,0x00,
};

/* struct { u8 stateId, unk1, unk2, pad3; f32 fieldA, heightTarget; u8 rest[0x20]; }[40]:
 * REAL, independently confirmed via already-decompiled project source -
 * game/NewGameSetup.c declares `extern u8 g_levelTable[40 * 0x2C];` with
 * the comment "Real 40-entry course/level table (0x6E0 / 0x2C == 40
 * exactly)" and reads, per entry: byte 0 into `g_pendingStageIndex`/
 * `g_levelTransitionParams[1]` (course/state index - named `stateId`
 * here), bytes 1/2 into `g_levelTransitionParams[0x95]`/`[0x94]`, and
 * f32s at 4/8 into a level-data struct's `+0x38`/`+0x40` fields (the
 * second one held in a local named `heightTarget` in that file's own
 * source). Fields beyond offset 0xC (0x20 bytes/entry) have no confirmed
 * reader anywhere in the project - left opaque, per that file's own
 * comment ("layout beyond offsets 0,1,2,4,8...is not determined"). */
struct {
    u8 stateId;
    u8 unk1;
    u8 unk2;
    u8 pad3;
    f32 fieldA;
    f32 heightTarget;
    u8 rest[0x20]; /* accessor search done, no confirmed reader found */
} g_levelTable[40] = {
    { 0x08, 0x01, 0x02, 0x00, 11.8271465f, 12.4691715f, { 0x3F, 0x3B, 0x72, 0x2E, 0x3F, 0x2E, 0x5B, 0x21, 0x41, 0xD4, 0x2F, 0xBE, 0x41, 0xD1, 0x1C, 0x40, 0x40, 0xC6, 0x70, 0x72, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x6E, 0xEE, 0xFA } },
    { 0x08, 0x01, 0x02, 0x00, 23.8821182f, 16.6211414f, { 0x3F, 0x46, 0xA5, 0x1E, 0x3F, 0x21, 0x7B, 0x31, 0x42, 0x1B, 0xF2, 0xE3, 0x41, 0xE7, 0x33, 0x70, 0x40, 0xC8, 0x74, 0x32, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00 } },
    { 0x08, 0x01, 0x02, 0x00, 29.6685486f, 33.9660912f, { 0xBD, 0x81, 0xD4, 0xB7, 0xBF, 0x7F, 0x7C, 0x35, 0x41, 0xE1, 0xAA, 0xC2, 0x41, 0x2F, 0x9E, 0x3E, 0x40, 0xD2, 0x7A, 0x03, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x6E, 0xEE, 0xE9 } },
    { 0x08, 0x01, 0x02, 0x00, 46.1301613f, 19.473711f, { 0xBE, 0xD2, 0x44, 0xE9, 0x3F, 0x69, 0x6A, 0x59, 0x42, 0x16, 0x12, 0x5E, 0x42, 0x1A, 0x60, 0x3E, 0x40, 0xC6, 0x70, 0x72, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00 } },
    { 0x08, 0x01, 0x02, 0x00, 21.9918804f, 22.0114861f, { 0x3F, 0x5F, 0x0F, 0x39, 0x3E, 0xFB, 0x3D, 0xB0, 0x42, 0x22, 0x5A, 0xE4, 0x42, 0x01, 0xF0, 0x1C, 0x40, 0xD0, 0x5C, 0x77, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x6E, 0xEE, 0xFA } },
    { 0x08, 0x01, 0x02, 0x00, 11.6601f, 12.9404411f, { 0x3F, 0x32, 0x7F, 0xE5, 0xBF, 0x37, 0x81, 0x1F, 0x42, 0x16, 0x87, 0x76, 0x40, 0xBB, 0x72, 0xC3, 0x40, 0xC8, 0x74, 0x32, 0xBF, 0x49, 0x0F, 0xD8, 0xBF, 0x80, 0x00, 0x00, 0x3F, 0x77, 0x77, 0x7D } },
    { 0x08, 0x01, 0x02, 0x00, 17.8447304f, 33.7136192f, { 0x3F, 0x7B, 0xF3, 0xBF, 0xBE, 0x35, 0x60, 0x85, 0x42, 0x1D, 0x53, 0x4A, 0x41, 0xEE, 0xC5, 0x5E, 0x40, 0xD2, 0x7A, 0x03, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x66, 0x66, 0x66 } },
    { 0x08, 0x01, 0x02, 0x00, 43.528614f, 8.25999737f, { 0x3E, 0xAE, 0x2D, 0x1F, 0x3F, 0x70, 0xBB, 0x4D, 0x42, 0x48, 0xDA, 0x1C, 0x41, 0xD5, 0xEA, 0xB2, 0x40, 0xC8, 0x74, 0x32, 0xBF, 0x4C, 0xA2, 0xEC, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00 } },
    { 0x0E, 0x02, 0x00, 0x00, 13.7225323f, 28.5857792f, { 0x3F, 0x5E, 0x8A, 0xB5, 0x3E, 0xFD, 0x12, 0x02, 0x41, 0xA6, 0xA1, 0x6C, 0x42, 0x04, 0x0F, 0x70, 0x40, 0x75, 0x1A, 0x93, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x7C, 0xCB, 0xF3 } },
    { 0x0E, 0x02, 0x00, 0x00, 37.1280823f, 7.25285721f, { 0xBF, 0x46, 0xA7, 0x05, 0x3F, 0x21, 0x78, 0xE6, 0x41, 0xC8, 0x67, 0x56, 0x41, 0x92, 0xCC, 0xD3, 0x40, 0xAA, 0x9F, 0xEB, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x7C, 0x8D, 0x3B } },
    { 0x0E, 0x02, 0x00, 0x00, 38.6955528f, 12.8930979f, { 0x3F, 0x7F, 0x58, 0x3A, 0xBD, 0x92, 0x71, 0x37, 0x42, 0x23, 0x46, 0x1F, 0x41, 0x4B, 0x48, 0xAF, 0x40, 0x32, 0xFD, 0x54, 0xBF, 0xA0, 0xB3, 0x4E, 0xBC, 0xA3, 0xD7, 0x0A, 0x3F, 0x77, 0x77, 0x7D } },
    { 0x0E, 0x02, 0x00, 0x01, 24.4939995f, 32.0709229f, { 0xBD, 0xA7, 0x32, 0x59, 0x3F, 0x7F, 0x25, 0x3E, 0x41, 0xC0, 0x36, 0x44, 0x42, 0x33, 0xF1, 0xE5, 0x40, 0xC9, 0x6B, 0x2F, 0xBF, 0x98, 0xF4, 0xB6, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x79, 0x42, 0x5F } },
    { 0x0E, 0x02, 0x00, 0x00, 21.1509705f, 51.8041496f, { 0x3F, 0x09, 0x00, 0x93, 0x3F, 0x58, 0x41, 0x68, 0x42, 0x00, 0x6F, 0x98, 0x42, 0x8B, 0x73, 0x36, 0x40, 0xC8, 0x16, 0x33, 0xBF, 0x62, 0x15, 0x44, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x77, 0x03, 0x9F } },
    { 0x0E, 0x02, 0x00, 0x00, 28.6181889f, 53.1300049f, { 0x3F, 0x00, 0xA4, 0x2B, 0x3F, 0x5D, 0x54, 0xFC, 0x42, 0x18, 0xCA, 0x17, 0x42, 0x8B, 0x68, 0x40, 0x40, 0xAE, 0xCE, 0xDD, 0xBF, 0x49, 0x0F, 0xD8, 0xBE, 0x31, 0x7E, 0x35, 0x3F, 0x80, 0x00, 0x00 } },
    { 0x0E, 0x02, 0x00, 0x00, 50.4431725f, 38.0594978f, { 0xBE, 0xBB, 0x01, 0xEB, 0x3F, 0x6E, 0x50, 0x1E, 0x42, 0x41, 0x40, 0x07, 0x42, 0x3D, 0xBE, 0xAB, 0x40, 0x9C, 0x7A, 0x98, 0xBD, 0xCC, 0xCC, 0xCD, 0x3F, 0x79, 0x35, 0x76, 0x00, 0x00, 0x00, 0x00 } },
    { 0x0E, 0x02, 0x00, 0x00, 45.8519783f, 86.6331863f, { 0x3E, 0x7A, 0x26, 0x1C, 0xBF, 0x78, 0x3E, 0x75, 0x42, 0x26, 0x96, 0xC9, 0x42, 0x96, 0xDF, 0x29, 0x40, 0xB1, 0xE1, 0xDD, 0xBF, 0x98, 0xF4, 0xB6, 0x3F, 0x51, 0xEB, 0x74, 0x3F, 0x80, 0x00, 0x00 } },
    { 0x11, 0x01, 0x00, 0x00, 20.0f, 10.0f, { 0x3F, 0x4E, 0xF0, 0xAE, 0x3F, 0x17, 0x0E, 0x1B, 0x42, 0x02, 0x8C, 0xA0, 0x41, 0x99, 0xE3, 0x3C, 0x40, 0xAD, 0x82, 0x47, 0xBF, 0x66, 0xD9, 0x5A, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x78, 0x3B, 0x92 } },
    { 0x11, 0x01, 0x00, 0x00, 53.1478462f, 54.6395416f, { 0x3F, 0x7D, 0x33, 0xE3, 0xBE, 0x16, 0xF7, 0x1A, 0x42, 0x8C, 0x10, 0x3E, 0x42, 0x50, 0x7E, 0x9A, 0x40, 0xC8, 0x1A, 0xBD, 0xBF, 0x83, 0x82, 0x6F, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x7F, 0xAE, 0x79 } },
    { 0x11, 0x01, 0x00, 0x00, 41.4416771f, 18.1778049f, { 0x3E, 0x07, 0x8D, 0x50, 0x3F, 0x7D, 0xBF, 0x48, 0x42, 0x30, 0xD4, 0xEE, 0x42, 0x1B, 0x8E, 0x74, 0x40, 0xC8, 0x74, 0x32, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x6E, 0xEE, 0xB7 } },
    { 0x11, 0x01, 0x00, 0x00, 7.0953722f, 30.4326859f, { 0x3E, 0xB6, 0xD5, 0x49, 0x3F, 0x6F, 0x1F, 0x15, 0x41, 0x63, 0x8C, 0x9A, 0x42, 0x44, 0x4B, 0xD1, 0x40, 0xC8, 0x74, 0x32, 0xBF, 0x5D, 0x51, 0x2F, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x6E, 0xEE, 0xB7 } },
    { 0x11, 0x01, 0x00, 0x00, 44.0823898f, 58.5378647f, { 0xBF, 0x7D, 0x84, 0x3C, 0xBE, 0x0E, 0x49, 0x6F, 0x42, 0x01, 0xA8, 0x39, 0x42, 0x63, 0x9A, 0xD7, 0x40, 0x9E, 0x8B, 0x24, 0xBF, 0x87, 0xAD, 0xFB, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x7D, 0x3F, 0x3A } },
    { 0x11, 0x01, 0x00, 0x00, 20.0f, 10.0f, { 0x3B, 0x9E, 0x5E, 0x24, 0x3F, 0x7F, 0xFF, 0x37, 0x41, 0xA0, 0xBF, 0x98, 0x41, 0xEA, 0x07, 0xBB, 0x40, 0xC8, 0x64, 0x47, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00 } },
    { 0x11, 0x01, 0x00, 0x00, 45.9372826f, 34.1490059f, { 0xBE, 0xFD, 0x10, 0x4D, 0x3F, 0x5E, 0x8B, 0x2A, 0x42, 0x11, 0x03, 0x9E, 0x42, 0x4C, 0xBA, 0x90, 0x40, 0xF0, 0x8B, 0x72, 0xBF, 0x9C, 0x87, 0xC2, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00 } },
    { 0x11, 0x01, 0x00, 0x00, 54.390873f, 45.5505409f, { 0xBF, 0x78, 0x1E, 0x79, 0x3E, 0x7C, 0x1F, 0x86, 0x42, 0x09, 0xC2, 0x26, 0x42, 0x4A, 0x79, 0x6E, 0x40, 0xC0, 0xAF, 0x51, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x77, 0xC8, 0xF3 } },
    { 0x17, 0x02, 0x00, 0x00, 22.0326653f, 13.7465677f, { 0xBC, 0xB3, 0x4E, 0x77, 0x3F, 0x7F, 0xF0, 0x56, 0x41, 0xAC, 0xF1, 0x55, 0x42, 0x02, 0xD7, 0x27, 0x40, 0xC8, 0x74, 0x32, 0xBF, 0x06, 0x56, 0xBD, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x66, 0x66, 0x66 } },
    { 0x17, 0x02, 0x00, 0x00, 46.897541f, 30.5755424f, { 0xBD, 0x49, 0xE7, 0x75, 0x3F, 0x7F, 0xB0, 0x4F, 0x42, 0x38, 0x58, 0x24, 0x42, 0x3C, 0x1B, 0x51, 0x40, 0x98, 0x36, 0xA4, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00 } },
    { 0x17, 0x02, 0x00, 0x00, 56.2642403f, 39.7132797f, { 0xBF, 0x69, 0xD2, 0x9E, 0x3E, 0xD0, 0x73, 0x79, 0x42, 0x35, 0x09, 0x93, 0x42, 0x32, 0x79, 0xD2, 0x40, 0x8C, 0x51, 0x57, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x77, 0x77, 0x7D } },
    { 0x17, 0x02, 0x00, 0x00, 24.2451172f, 49.2047653f, { 0xBF, 0x7F, 0xFF, 0x26, 0xBB, 0xA9, 0x9B, 0x6F, 0x41, 0x47, 0x2B, 0x1F, 0x42, 0x44, 0x93, 0xB6, 0x40, 0x99, 0x77, 0x66, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00 } },
    { 0x17, 0x02, 0x00, 0x00, 36.8893776f, 57.4576187f, { 0xBF, 0x7E, 0x87, 0xA0, 0xBD, 0xDB, 0x2A, 0xAE, 0x41, 0x8C, 0xFA, 0x13, 0x42, 0x5D, 0x89, 0xC9, 0x40, 0xC8, 0x74, 0x32, 0xBF, 0x14, 0xA2, 0xFD, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x77, 0x77, 0x7D } },
    { 0x17, 0x02, 0x00, 0x00, 22.3948956f, 26.7364349f, { 0x3D, 0x89, 0x32, 0x94, 0x3F, 0x7F, 0x6C, 0xCE, 0x41, 0xC1, 0x6D, 0x80, 0x42, 0x55, 0x3B, 0xE8, 0x40, 0xD1, 0x6B, 0xEC, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00 } },
    { 0x17, 0x02, 0x00, 0x00, 36.2516174f, 50.6072693f, { 0xBF, 0x63, 0x74, 0x04, 0x3E, 0xEA, 0xF4, 0xCF, 0x41, 0x93, 0x4A, 0xE9, 0x42, 0x6F, 0x48, 0x35, 0x40, 0xC8, 0x74, 0x32, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x77, 0x77, 0x7D } },
    { 0x17, 0x02, 0x00, 0x00, 22.0326653f, 13.7465677f, { 0xBF, 0x78, 0xFF, 0xDA, 0x3E, 0x6D, 0xD5, 0x4E, 0x40, 0xDB, 0x98, 0x9C, 0x41, 0xAB, 0xF7, 0x95, 0x40, 0x9A, 0xE2, 0x19, 0xBF, 0x47, 0xDE, 0xD7, 0x3E, 0xB1, 0x7E, 0x35, 0x3F, 0x80, 0x00, 0x00 } },
    { 0x1A, 0x00, 0x02, 0x00, 44.5f, 67.0f, { 0xBF, 0x1F, 0x2E, 0x9D, 0xBF, 0x48, 0x7D, 0xF6, 0x41, 0xE5, 0x83, 0x71, 0x42, 0x3C, 0x5A, 0xE2, 0x40, 0x8D, 0xBE, 0x08, 0xBF, 0x4B, 0x71, 0xEB, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00 } },
    { 0x1A, 0x00, 0x02, 0x00, 33.6272888f, 49.2930412f, { 0x3F, 0x04, 0x3B, 0xF7, 0xBF, 0x5B, 0x34, 0x0D, 0x42, 0x19, 0x0C, 0x79, 0x42, 0x26, 0x70, 0x14, 0x40, 0x3D, 0x65, 0xAA, 0xBF, 0x49, 0x0F, 0xD8, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x6D, 0x0E, 0x34 } },
    { 0x1A, 0x00, 0x02, 0x00, 44.5f, 67.0f, { 0x3F, 0x7E, 0x42, 0x5B, 0x3D, 0xEE, 0x49, 0x6F, 0x42, 0x75, 0xE9, 0x97, 0x42, 0x4B, 0xAF, 0xDE, 0x40, 0x55, 0x56, 0x97, 0xBF, 0x49, 0x0F, 0xD8, 0x3F, 0x5C, 0x28, 0xE5, 0x3F, 0x7D, 0x1A, 0xB9 } },
    { 0x1A, 0x00, 0x02, 0x00, 22.5584297f, 33.7615814f, { 0xBF, 0x17, 0xE7, 0x19, 0xBF, 0x4E, 0x0F, 0xE4, 0x41, 0xB3, 0x44, 0x69, 0x41, 0xEE, 0xE5, 0x33, 0x3F, 0xD2, 0xD5, 0x06, 0xBF, 0x89, 0x77, 0x7D, 0xBE, 0x85, 0x1E, 0xB8, 0x3F, 0x7B, 0x93, 0x47 } },
    { 0x1A, 0x00, 0x02, 0x00, 6.91257286f, 29.6816292f, { 0x3F, 0x78, 0x68, 0xA9, 0x3E, 0x77, 0x84, 0xA9, 0x41, 0x12, 0x67, 0x52, 0x42, 0x23, 0xD2, 0x9D, 0x40, 0x6C, 0x57, 0x60, 0xBF, 0xA7, 0xD9, 0x66, 0xBF, 0x47, 0xAE, 0x04, 0x3F, 0x80, 0x00, 0x00 } },
    { 0x1A, 0x00, 0x02, 0x00, 42.2626038f, 30.9209728f, { 0xBF, 0x5E, 0x76, 0x32, 0x3E, 0xFD, 0x5A, 0x18, 0x42, 0x15, 0x1D, 0x94, 0x42, 0x07, 0x09, 0x28, 0x40, 0x82, 0xE0, 0xF0, 0xBF, 0xB3, 0x2B, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00 } },
    { 0x1A, 0x00, 0x02, 0x00, 21.1293602f, 33.162014f, { 0x3E, 0x56, 0xB1, 0xA3, 0xBF, 0x7A, 0x4F, 0x66, 0x41, 0xB0, 0x2E, 0x2A, 0x41, 0xE7, 0xF8, 0x3A, 0x3F, 0xE6, 0xC2, 0xC6, 0xBF, 0x6A, 0x6C, 0x6E, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x76, 0x69, 0x9C } },
    { 0x1A, 0x00, 0x02, 0x00, 27.5281982f, 28.8273945f, { 0xBF, 0x75, 0x44, 0x56, 0x3E, 0x92, 0xB2, 0xE1, 0x41, 0xA0, 0x70, 0xF5, 0x41, 0xF8, 0x80, 0x85, 0x40, 0x2A, 0x6E, 0x16, 0xBF, 0x7C, 0x4B, 0xB2, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x69, 0x25, 0x68 } },
};


TexturedRect g_strokePlayHudRects[0xc] = {
    { 41, 20, 169, 148, 0, 10752, 4096, 14848 },
    { 169, 28, 225, 140, 4096, 10752, 5888, 14336 },
    { 561, 28, 593, 140, 6144, 10752, 7168, 14336 },
    { 0, 0, 8, 112, 5888, 10752, 6144, 14336 },
    { 555, 100, 579, 124, 10240, 10752, 11008, 11520 },
    { 80, 72, 560, 408, 0, 0, 15360, 10752 },
    { 0, 0, 64, 48, 7168, 10752, 9216, 12288 },
    { 0, 0, 24, 48, 9472, 10752, 10240, 12288 },
    { 0, 0, 8, 48, 9216, 10752, 9472, 12288 },
    { 0, 0, 64, 48, 7168, 12288, 9216, 13824 },
    { 0, 0, 24, 48, 9472, 12288, 10240, 13824 },
    { 0, 0, 8, 48, 9216, 12288, 9472, 13824 },
};

