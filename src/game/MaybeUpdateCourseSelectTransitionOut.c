#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/CourseSelectState.h"
#include "game/GameSystem.h"
#include "game/GameState.h"
#include "game/sweep_8013F710.h"
#include "game/InitSmoothedRumbleValue.h"
#include "game/FadeState.h"

extern f32 lbl_8029D380; /* fade rate/duration constant, real value TBD - passed to InitSmoothedRumbleValue */
extern f32 lbl_8029D390; /* 0.0 */
extern f32 lbl_8029D3E0; /* fade target constant, real value TBD - passed to InitSmoothedRumbleValue */

/* already-headered (game/InitSmoothedRumbleValue.h) but with generic arg names - this call site confirms `ctx=g_fadeState`, `mode=2` (a fade-start variant distinct from game/ActorEventHandlerCluster_80029FFC.c's own `MaybeStartFadeOut`-style single-arg use elsewhere) */

/**
 * @note Address: 0x80045E18
 * @note Size: 0x138
 * @note Match: 94.87%
 *
 * GAME_STATE_COURSE_SELECT (3)'s substep-4 handler (lbl_8016850C[3+4]) -
 * was fn_80045E18. THE REAL TRANSITION-OUT STEP for this screen's own
 * hint-menu family (game/MaybeUpdateCourseSelectHintMenu.c and its 2
 * siblings): one-time phase-entry setup starts the shared fade-state struct
 * (`g_fadeState`, same global CharacterSelectState/HubTransitionUpdate/etc
 * all share) via `InitSmoothedRumbleValue(g_fadeState, 2, ...)` then
 * `fn_8013F710(g_fadeState, 1)`.
 *
 * Every frame, polls the fade-state struct's own progress (`+4 >= +8`, the same
 * "fade reached its target" test this project's other fade-consumers use)
 * and, once true, reads `state->pendingTransitionKind` to pick the real
 * destination game state (value 3 is a genuine no-op here: the entire
 * dispatch below is skipped that frame, real retail dead-looking but
 * reproduced as-is): 0 -> GAME_STATE_LOGO, 1 -> GAME_STATE_SAVE_SLOT_SELECT,
 * 2 -> GAME_STATE_SAVE_SCREEN, 5 -> GAME_STATE_BOTTLE_CAP, any other value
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
 * UPDATED 2026-09-10: 83.26% -> 94.87% fuzzy (4/80 instruction
 * mismatches, correct 312-byte size). 3 real bugs found via rawdiff:
 * (1) the `g_nextGameStateIndex = X; g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;`
 * statement order was backwards in every case - retail reads
 * g_gameStateFlags (for the OR) BEFORE writing g_nextGameStateIndex, so
 * the real source order is flags-then-index, not index-then-flags;
 * (2) `state->pendingTransitionKind` value 4 is NOT a generic `default:`
 * catch-all - it's its own explicit `case 4:` (confirmed: values >5 fall
 * out of the switch doing nothing, matching retail's real `bge <exit>`
 * after the `case 5` test, which a true C `default:` label could never
 * produce); folding the outer `!= 3` guard into the switch itself as an
 * empty `case 3: break;` reproduces retail's exact balanced binary
 * comparison-tree shape (this also fixed a `cmpwi`-vs-`cmplwi` signed/
 * unsigned mismatch on the value-3 test, a side effect of the merge, not
 * a separate cast); (3) hoisting the twice-used `lbl_8029D390` argument
 * into an explicit `f32 zero` local declared BEFORE `state->phaseEntered
 * = 1` reproduced retail's real early `lfs` scheduling for it. Sole
 * remaining residual: the InitSmoothedRumbleValue call's `ctx` pointer
 * materialization (`addi r3,...@l`) and `mode` (`li r4,2`) load LAST
 * (immediately before the call) in retail, but earlier (interleaved with
 * the `phaseEntered` store) here - tried hoisting all 3 float args to
 * named locals together, made it worse (6 -> 8 diffs), reverted; pure
 * call-argument scheduling, not chased further.
 */
s32 MaybeUpdateCourseSelectTransitionOut(CourseSelectState *state, PadSlot *pad, f32 dt) {
    if (state->phaseEntered == 0) {
        f32 zero = lbl_8029D390;
        state->phaseEntered = 1;
        InitSmoothedRumbleValue(&g_fadeState, 2, lbl_8029D380, zero, zero, lbl_8029D3E0);
        fn_8013F710((s8 *) &g_fadeState, 1);
    }

    if (g_fadeState.elapsed >= g_fadeState.duration) {
        switch (state->pendingTransitionKind) {
        case 3:
            break;
        case 0:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_LOGO; /* real literal 1 */
            break;
        case 1:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_SELECT;
            break;
        case 2:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_SAVE_SCREEN;
            break;
        case 4:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_LOADING;
            break;
        case 5:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_BOTTLE_CAP;
            break;
        }
    }
    return -1;
}
