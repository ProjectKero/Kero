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
