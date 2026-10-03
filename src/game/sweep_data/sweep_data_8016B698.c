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
