#include <dolphin/types.h>
#include "game/HubTransition.h"

/**
 * @note Address: 0x80024850
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * HUB_PHASE_FORWARD_TO_CONFIRM of g_hubTransitionHandlers - see
 * game/HubTransition.c's own top comment for the full phases 1/4/5
 * identification writeup. Trivial: always forwards straight to
 * HUB_PHASE_TITLE_SCREEN (UpdateTitleScreenState's post-confirm delay). No
 * confirmed entry point into this phase has been found yet.
 */
s32 MaybeHubTransitionForwardToConfirm(void) {
    return HUB_PHASE_TITLE_SCREEN;
}
