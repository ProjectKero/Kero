#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/CourseSelectState.h"

extern void *g_currentSaveSlot;
extern s16 lbl_8029C070; /* real role/type unconfirmed */
extern void *lbl_8029C0A8; /* the real CourseSelectState blob pointer, see game/CourseSelectStateInit.c's own comment */

/**
 * @note Address: 0x80045D9C
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * The real external trigger for CourseSelectState entering its own
 * onboarding/hint flow - CourseSelectState's own `pendingTransitionKind`
 * (+0x3) is read by `MaybeUpdateCourseSelectTransitionOut` (substep 4) to
 * pick which real GAME_STATE to transition to once fading out finishes.
 * Sets `g_levelTransitionParams[1] = 0xFF` unconditionally; if `kind` is
 * 0, stores `ctxOrId + 8` into `lbl_8029C070` and clears
 * `g_currentSaveSlot`'s own +0x41 byte; if `kind` is 3, forces a
 * transition to GAME_STATE index 10 via `g_nextGameStateIndex`/
 * `g_gameStateFlags`'s own GAME_STATE_FLAG_TRANSITION_PENDING bit (the
 * same "RequestXxxTransition" mechanism documented at
 * `g_gameStateFlags`'s own declaration). Either way, latches
 * CourseSelectState's own `pendingTransitionKind` to `kind`, `prevPhase`
 * to the current `phase`, `phase` to 4, and resets `phaseEntered` to 0 -
 * genuinely entering the hint flow. Real struct/field names for
 * `lbl_8029C070`, `g_currentSaveSlot`'s own +0x41 byte, and this
 * function's own 2nd parameter meaning are unconfirmed. Called from
 * `OpForwardTwoValues23` (game/ActorEventHandlerCluster_80027300.c,
 * 0x80027378) as a 2-value forwarder reached through
 * `g_actorEventOpcodeTable`'s own actor-init dispatch - `kind`/`ctxOrId`
 * come straight from that dispatcher's own argSlots, so which real
 * `kind` values (0-5) get passed in practice is still unconfirmed.
 */
void RequestCourseSelectTransitionOut(s32 kind, s32 ctxOrId) {
    g_levelTransitionParams.courseIndex = 0xFF;
    if (kind == 0) {
        lbl_8029C070 = (s16) (ctxOrId + 8);
        *((u8 *) g_currentSaveSlot + 0x41) = 0;
    } else if (kind == 3) {
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = 0xA;
    }
    ((CourseSelectState *) lbl_8029C0A8)->pendingTransitionKind = kind;
    ((CourseSelectState *) lbl_8029C0A8)->prevPhase = ((CourseSelectState *) lbl_8029C0A8)->phase;
    ((CourseSelectState *) lbl_8029C0A8)->phase = 4;
    ((CourseSelectState *) lbl_8029C0A8)->phaseEntered = 0;
}
