#ifndef _GAME_FN_80086658
#define _GAME_FN_80086658

#include <dolphin/types.h>

/* Real signature confirmed via ground-truth disasm (still auto-blob
 * passthrough, build/GKREB2/asm/auto_01_80086658_text.s @ 0x80086658):
 * r3 is an actor pointer (its own +0x14/+0x2c/+0x30/... fields are read/
 * written directly), f1/f2 are the 2 float args. See game/
 * SetActorField0x17AndExtraDataShortField0x56.c for a verified-matching
 * caller that legitimately declares this 0-arg instead - its own single
 * `actor` parameter is already sitting in r3 and no float op precedes
 * the call, so the 3 real args arrive "for free" via register reuse
 * without any explicit C-level argument (same dead-argument-setup
 * pattern as game/ReleasePoolNode.c's callers); not reconciled onto
 * this header there since doing so would add real register setup
 * instructions retail's own call site never has. */
void fn_80086658(void *actor, f32 b, f32 c);

#endif
