#ifndef _GAME_FN_800CCDE4
#define _GAME_FN_800CCDE4

#include <dolphin/types.h>

/* Real signature confirmed via ground-truth disasm at 0x800CCDE4: the
 * input register (r3) is only ever compared directly against a fixed
 * table of s32 constants (`cmpw r3, r0`), never dereferenced as an
 * address - a plain s32 value classifier (a "costume/finisher slot" id,
 * per game/LevelStateAttractMode.c's own comment), not a pointer.
 * game/LevelStateAttractMode.c/game/LevelStateStrokePlay.c both already
 * dereference `lbl_801677F8[...*8]` before calling this; see
 * game/ResultsState.c's own call site for a caller that was passing the
 * raw record address instead - fixed to match. */
s32 fn_800CCDE4(s32 a);

#endif
