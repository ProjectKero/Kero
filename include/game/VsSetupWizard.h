#ifndef GAME_VSSETUPWIZARD_H
#define GAME_VSSETUPWIZARD_H

#include <dolphin/types.h>
#include "game/LevelTransitionParams.h"
#include "game/VsSetupWizardState.h"

void DrawVsSetupWizard(struct VsSetupWizard *wizard);
void DrawVsSetupWizardPlayerOrderPanel(struct VsSetupWizard *wizard);

/**
 * @note Address: 0x8007F544
 * @note Size: 0x1BAC
 *
 * The per-frame update of the VS mode setup wizard (GAME_STATE_VS_SETUP,
 * state 13), run by UpdateVsSetupState. Its phase byte drives every screen
 * of the setup: the ruleset picker (choice 0 Stroke, kVsRuleStrokePlayDescEn;
 * choice 1 Match Play, kVsRuleMatchPlayDescEn; a second page may skip to
 * character select), ASSIGN PLAYERS, SELECT A CHARACTER AND FROG (18
 * characters, 11 frogs, none shared), a transition tick that fills
 * g_levelTransitionParams, and GET READY's item shop ("Need more C's",
 * "You have 99 of these items and can't hold anymore.").
 *
 * VS mode flows SELECT MODE -> GAME_STATE_VS_SETUP (this wizard, once) ->
 * GAME_STATE_PLANET_SELECT (14; the planet picked is which of the five
 * course groups the round draws its four courses from) ->
 * GAME_STATE_NOW_LOADING (1), probably on to GAME_STATE_HOLE_PREVIEW (19)
 * between holes, whose VS mode byte leads to GAME_STATE_VS_ARENA (20,
 * UpdateVsArenaSetupState's per-hole setup of the same screens); cancelling
 * there returns to 19. The wizard's only exits go to
 * GAME_STATE_PLANET_SELECT.
 */
void UpdateVsSetupWizard(struct VsSetupWizard *wizard, s32 catchUpFrames);

void BuildVsPlayerOrder(struct VsSetupWizard *wizard);
void FillVsPickList(LevelTransitionPlayerRecord *player);
s32 StickToDpad(struct VsSetupWizard *wizard, s32 slot);
void UpdateVsWizardCursorWidgetPos(struct VsSetupWizard *wizard);
void ExitVsSetupState(void);
void InitVsSetupState(void);
void ResetVsWizardItemScales(struct VsSetupWizard *wizard, s32 playerIndex);

void UpdateVsSetupState(s32 elapsedFrames);

#endif
