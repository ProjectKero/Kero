#ifndef GAME_FN_80022108
#define GAME_FN_80022108

#include <dolphin/types.h>

/*
 * Not yet decompiled (still an evidenced-extern gap). Ground-truth disasm
 * (build/orig_main.dol @ 0x80022108-0x8002226C) confirms the real
 * signature reads only r3 (ctx), r4 (a 0/1-ish flag - fed through a
 * neg/or/srawi sign-mask idiom to pick between two literal IDs, 9 or 10,
 * passed on to a sub-call), f1 and f2 (2 plain floats stored verbatim into
 * the ctx record) - exactly 4 arguments, matching every one of this
 * project's landed call sites: DispatchChampionBallMarker.c's own case-6
 * call and all 4 of fn_80035650.c's own calls.
 *
 * fn_8004ADBC.c's own case-9 call site previously (wrongly) declared a
 * 6-arg superset `(ctx, arg1, void *dst, const f32 *nrCoef, f32, f32)` -
 * re-verified 2026-09-18 via disasm at that exact call site
 * (build/orig_main.dol @ 0x8004b438): the extra `dst`/`&kRsqrtNRCoeffs`
 * values do sit live in r5/r6 at the call, but only because they're
 * still-resident leftovers from the immediately preceding inline
 * rsqrt-normalize computation (dst is the store destination for that
 * computation's own result; nrCoef feeds the inline Newton-Raphson
 * `psq_l` right before it) - the real callee (per its own disasm above)
 * never reads r5 or r6 at all. Same "stale live register mistaken for a
 * real argument" class of m2c bug already fixed elsewhere in this file's
 * own FindNearestNodeAndStoreResult/fn_8002F588 calls - fixed here too by
 * trimming fn_8004ADBC.c's call down to the real 4 arguments.
 */
void fn_80022108(void *ctx, s32 flag, f32 arg2, f32 arg3);

#endif
