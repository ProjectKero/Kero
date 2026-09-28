/* Landed 2026-09 (13-entry callback-table investigation): confirmed
 * TRUE 100% via disasm-verified compile (not m2c's raw guess - m2c
 * mis-guessed a 1-argument signature and landed at 83%/1-instruction-off
 * because it never saw arg0 used; the real function takes 2 pointer
 * args and reads its flag word out of the SECOND one (r4), not the
 * first (r3) - a real signature bug, not a register-alloc tie-break).
 *
 * This is table entry index 6 (0-based) of the 13-entry function-pointer
 * table at .data:0x8016F000-0x8016F034 documented in sweep_8009AA3C.c's
 * comment (that file is entry 7, fn_8009B514 in sweep_8009B50C.c is
 * entry 12 - see that file's own corrected comment). Every entry in
 * this table that has been decompiled so far (this one, plus raw m2c
 * reads of the 10 still-undecompiled entries done during this same
 * pass) shares the same "one-time init via a byte flag, then dispatch
 * on GetCardWorkerResult()" shape OR, like this one, a tiny stateless
 * predicate - consistent with a per-phase "is enabled"/"should run"
 * gate function called alongside the real per-phase update handler
 * (arg0 = the shared phase/dispatch context every entry receives per
 * the table's own calling convention, arg1 = a second pointer this
 * particular entry happens to use, likely the same "per-index parameter"
 * role the immediately-following float/int table at 0x8016F038 plays
 * for other entries - not confirmed for this specific slot). */
#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "m2c_macros.h"

s32 fn_8009B8AC(SaveSlotSelectState *arg0, void *arg1) {
    return -(((M2C_FIELD(arg1, s32 *, 8) & 0x300) == 0) & 1);
}
