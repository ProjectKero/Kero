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

#include "game/sweep_data/sweep_data_8016A5F8.h"
#include "game/UpdateVsSetupWizard.h"
#include "game/SetupStrokePlayAimTurnState.h"
#include "game/AttractMode.h"

CornerShot g_cornerShot = {
    0,
    { 0, 0, 0 },
    8.0f,
    6.0f,
    { 0.0f, 0.0f, 0.0f },
};
