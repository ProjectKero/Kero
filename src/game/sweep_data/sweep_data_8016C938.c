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
#include "game/sweep_data/sweep_data_8016A5F8.h"
#include "game/UpdateVsSetupWizard.h"
#include "game/SetupStrokePlayAimTurnState.h"
#include "game/AttractMode.h"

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
