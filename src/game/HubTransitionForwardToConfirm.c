#include <dolphin/types.h>

/* Phase 1 of g_hubTransitionHandlers - see game/HubTransition.c's own top
 * comment for the full phases 1/4/5 identification writeup. Trivial: always
 * forwards straight to phase 2 (ConfirmMainMenuSelection's post-confirm
 * delay). No confirmed entry point into this phase has been found yet. */
s32 MaybeHubTransitionForwardToConfirm(void) {
    return 2;
}
