#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/CourseSelectState.h"

extern u8 g_levelTransitionParams[0xAC]; /* see include/game/GameState.h's own declaration */
extern void *g_currentSaveSlot;
extern s16 lbl_8029C070; /* real role/type unconfirmed */
extern void *lbl_8029C0A8; /* the real CourseSelectState blob pointer, see game/CourseSelectStateInit.c's own comment */

/**
 * @note Address: 0x80045D9C
 * @note Size: 0x7C
 *
 * First-time decompile of a previously fully-unclaimed gap. This is
 * the real, previously-unidentified external trigger for
 * CourseSelectState entering its own onboarding/hint flow -
 * CourseSelectState.h's own `pendingTransitionKind` (+0x3) doc comment
 * flags this exact mechanism as "not found in substeps 0-6 or substep
 * 7... unconfirmed". Sets `g_levelTransitionParams[1] = 0xFF`
 * unconditionally; if `kind` is 0, stores `ctxOrId + 8` into
 * `lbl_8029C070` and clears `g_currentSaveSlot`'s own +0x41 byte; if
 * `kind` is 3, forces a transition to GAME_STATE index 10 via
 * `g_nextGameStateIndex`/`g_gameStateFlags`'s own 0x1000 bit (the same
 * MainLoop transition mechanism already confirmed elsewhere). Either
 * way, latches CourseSelectState's own `pendingTransitionKind` to
 * `kind`, `prevPhase` to the current `phase`, `phase` to 4, and resets
 * `phaseEntered` to 0 - genuinely entering the hint flow. Real
 * struct/field names for `lbl_8029C070`, `g_currentSaveSlot`'s own
 * +0x41 byte, and this function's own name/2nd parameter meaning are
 * unconfirmed. No caller found yet.
 *
 * NonMatching: real logic/control-flow/offsets confirmed via disasm
 * cross-check. Needed `kind` typed `s32` (not `s8`) to avoid a spurious
 * `extsb` retail doesn't have, and each `lbl_8029C0A8` field write
 * written as its own independent expression (not a shared cached
 * pointer local) to reproduce retail's real re-fetch-every-time
 * pattern - both real, confirmed fixes. Remaining 4/31 real word diffs
 * are a pure register-allocation tie in the `kind==3` branch (which
 * register holds `g_gameStateFlags`'s loaded value vs the literal
 * 0xA) - tried hoisting the flags read into its own named local to
 * match retail's real instruction order, no effect on the register
 * choice itself. Not chased further.
 */
void fn_80045D9C(s32 kind, s32 ctxOrId) {
    g_levelTransitionParams[1] = 0xFF;
    if (kind == 0) {
        lbl_8029C070 = (s16) (ctxOrId + 8);
        *((u8 *) g_currentSaveSlot + 0x41) = 0;
    } else if (kind == 3) {
        g_nextGameStateIndex = 0xA;
        g_gameStateFlags |= 0x1000;
    }
    ((CourseSelectState *) lbl_8029C0A8)->pendingTransitionKind = kind;
    ((CourseSelectState *) lbl_8029C0A8)->prevPhase = ((CourseSelectState *) lbl_8029C0A8)->phase;
    ((CourseSelectState *) lbl_8029C0A8)->phase = 4;
    ((CourseSelectState *) lbl_8029C0A8)->phaseEntered = 0;
}
