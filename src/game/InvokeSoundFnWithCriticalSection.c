#include <dolphin/types.h>
#include "game/SoundCriticalSection.h"
#include "game/InvokeSoundFnWithCriticalSection.h"

extern s32 fn_80108F34(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern u8 lbl_8027E604[0x100];

/**
 * @note Address: 0x8010A154
 * @note Size: 0x84
 * @note Match: 98.79% (fuzzy)
 *
 * Sound-critical-section-guarded wrapper around fn_80108F34, passing its
 * own 4 arguments straight through plus a 5th byte pulled from the shared
 * lbl_8027E604 lookup table (same table/indexing shape as
 * src/dsp/fn_80104F48.c's own `lbl_8027E604[(phase*2)&0x1FE]` read - here
 * offset by +1 instead of +0). 2 known callers (game/ForwardToInvokeSoundFnWithCriticalSectionCategory0x40.c's
 * ForwardToInvokeSoundFnWithCriticalSection and game/LevelExitSoundCategoryThunks.c's ForwardToInvokeSoundFnWithCriticalSection)
 * already mask their own args to u16/u8/u8 before calling, but the real
 * fn_80108F34 call here needs plain, unmasked s32 register values to avoid
 * emitting extra `clrlwi` truncation instructions retail doesn't have, so
 * this function's own 4 parameters are kept untyped-width (s32) - real
 * per-parameter widths, if any, are still unconfirmed. NonMatching: real
 * logic/field/call-argument shape confirmed via disasm cross-check
 * (fn_80108F34(arg0, arg1, arg2, arg3, lbl_8027E604[...]) exactly, m2c's
 * own first-cut guess had wrongly dropped 4 of the 5 args), but retail
 * schedules the 4 independent register-to-register call-argument `mr`s in
 * a different order (r6 first, then r3/r4/r5) than every source-level
 * variation tried here (always r3/r4/r5 then r6) - an accepted
 * register-tiebreak/scheduling residual, not resolved further.
 */
s32 InvokeSoundFnWithCriticalSection(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 result;

    EnterSoundCriticalSection();
    result = fn_80108F34(arg0, arg1, arg2, arg3, *(&lbl_8027E604[(arg3 * 2) & 0x1FE] + 1));
    ExitSoundCriticalSection();
    return result;
}
