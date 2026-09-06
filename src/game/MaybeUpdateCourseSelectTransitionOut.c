#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/CourseSelectState.h"
#include "game/GameSystem.h"
#include "game/GameState.h"
#include "game/sweep_8013F710.h"

extern u8 lbl_802624E0[0x40]; /* shared fade-state widget, see game/CharacterSelectState.c's own extern comment */
extern f32 lbl_8029D380; /* fade rate/duration constant, real value TBD - passed to fn_8013F718 */
extern f32 lbl_8029D390; /* 0.0 */
extern f32 lbl_8029D3E0; /* fade target constant, real value TBD - passed to fn_8013F718 */

extern void fn_8013F718(void *ctx, s32 mode, f32 a, f32 b, f32 c, f32 d); /* already-headered (game/fn_8013F718.h) but with generic arg names - this call site confirms `ctx=lbl_802624E0`, `mode=2` (a fade-start variant distinct from game/ActorEventHandlerCluster_80029FFC.c's own `MaybeStartFadeOut`-style single-arg use elsewhere) */

/**
 * @note Address: 0x80045E18
 * @note Size: 0x138
 *
 * GAME_STATE_COURSE_SELECT (3)'s substep-4 handler (lbl_8016850C[3+4]) -
 * was fn_80045E18. THE REAL TRANSITION-OUT STEP for this screen's own
 * hint-menu family (game/MaybeUpdateCourseSelectHintMenu.c and its 2
 * siblings): one-time phase-entry setup starts the shared fade widget
 * (`lbl_802624E0`, same global CharacterSelectState/HubTransitionUpdate/etc
 * all share) via `fn_8013F718(lbl_802624E0, 2, ...)` then
 * `fn_8013F710(lbl_802624E0, 1)`.
 *
 * Every frame, polls the fade widget's own progress (`+4 >= +8`, the same
 * "fade reached its target" test this project's other fade-consumers use)
 * and, once true, reads `state->pendingTransitionKind` to pick the real
 * destination game state (value 3 is a genuine no-op here: the entire
 * dispatch below is skipped that frame, real retail dead-looking but
 * reproduced as-is): 0 -> GAME_STATE_LOGO, 1 -> GAME_STATE_SAVE_SLOT_SELECT,
 * 2 -> GAME_STATE_MOVIE, 5 -> GAME_STATE_BOTTLE_CAP, any other value
 * (including the one CONFIRMED real caller, 4) -> GAME_STATE_LOADING -
 * each sets `g_nextGameStateIndex` and ORs `g_gameStateFlags`'s real 0x1000
 * "transition pending" bit (see include/game/GameState.h's own writeup).
 * `state->pendingTransitionKind` is only ever confirmed SET to 4 within
 * this hint-menu cluster (by game/MaybeUpdateCourseSelectHintSubmenu.c's
 * own "line 1" choice, which not coincidentally also picks substep 4 as
 * the next phase) - the other real values (0/1/2/5) must come from
 * whichever caller/trigger enters this flow in the first place, not found
 * in substeps 0-6 (unconfirmed).
 *
 * This substep never returns a new phase index (always -1) - the actual
 * screen change happens through the g_nextGameStateIndex/g_gameStateFlags
 * mechanism MainLoop itself consumes, same as every other GAME_STATE_*'s
 * own exit path.
 *
 * NonMatching: every field offset, fade-widget call, and destination-state
 * mapping confirmed via full ground-truth disasm cross-check; not
 * byte-tuned against retail (honest first-cut landing, same bar as
 * game/UpdateVsArenaSetupState.c).
 */
s32 MaybeUpdateCourseSelectTransitionOut(CourseSelectState *state, PadSlot *pad, f32 dt) {
    if (state->phaseEntered == 0) {
        state->phaseEntered = 1;
        fn_8013F718(lbl_802624E0, 2, lbl_8029D380, lbl_8029D390, lbl_8029D390, lbl_8029D3E0);
        fn_8013F710((s8 *) lbl_802624E0, 1);
    }

    if (*(f32 *) (lbl_802624E0 + 4) >= *(f32 *) (lbl_802624E0 + 8)) {
        if (state->pendingTransitionKind != 3) {
            switch (state->pendingTransitionKind) {
            case 0:
                g_nextGameStateIndex = GAME_STATE_LOGO; /* real literal 1 */
                g_gameStateFlags |= 0x1000;
                break;
            case 1:
                g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_SELECT;
                g_gameStateFlags |= 0x1000;
                break;
            case 2:
                g_nextGameStateIndex = GAME_STATE_MOVIE;
                g_gameStateFlags |= 0x1000;
                break;
            default:
                g_nextGameStateIndex = GAME_STATE_LOADING;
                g_gameStateFlags |= 0x1000;
                break;
            case 5:
                g_nextGameStateIndex = GAME_STATE_BOTTLE_CAP;
                g_gameStateFlags |= 0x1000;
                break;
            }
        }
    }
    return -1;
}
