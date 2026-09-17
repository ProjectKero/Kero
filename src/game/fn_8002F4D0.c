#include <dolphin/types.h>
#include "game/AllocActor.h"

extern f32 lbl_8029D010;
extern f32 lbl_8029D014;

/**
 * @note Address: 0x8002F4D0
 * @note Size: 0x68
 * @note Match: 81.92%
 *
 * First-time decompile of a previously fully-unclaimed gap, same
 * AllocActor(8, initData, -1) shape as the already-landed
 * game/AllocActorWithBytes.c, but hardcoding a larger, fixed set of
 * fields into the new actor's own +0x74 sub-struct instead of taking
 * them as parameters: +4 byte = 0x12, +5 byte = 0, +6 u16 = 0x2000,
 * +8/+0xC floats = lbl_8029D010/lbl_8029D014, +0x28/+0x29 bytes = 0,
 * +0x2A u16 = 0. No `actor != NULL` guard in the real disasm (matches
 * AllocActorWithBytes.c's own re-fetch idiom otherwise: the +0x74
 * pointer is read twice, not cached across all 8 stores). No caller
 * found yet; real struct/field/function name and the meaning of
 * sub-type 0x12 are unconfirmed.
 *
 * NonMatching: real logic/control-flow/offsets confirmed via disasm
 * cross-check (branch-free, matches instruction-for-instruction in
 * shape). 14/26 real word diffs, a register-allocation tie: retail
 * keeps `actor` (r3) live across both +0x74 re-fetches and reuses the
 * SAME register (r5) for both fetches; this compile picks a fresh
 * register for the first fetch and clobbers `actor`'s own register for
 * the second. Tried hoisting the 2 float constants into named locals
 * (closed a separate, real early-vs-late-load ordering gap) but the
 * fetch-register tie itself persisted. Not chased further.
 */
void fn_8002F4D0(s32 initData) {
    void *actor = AllocActor(8, initData, -1);
    u8 *extra;
    f32 a, b;

    extra = *(void **) ((u8 *) actor + 0x74);
    extra[4] = 0x12;
    a = lbl_8029D010;
    b = lbl_8029D014;
    extra = *(void **) ((u8 *) actor + 0x74);
    extra[5] = 0;
    *(f32 *) (extra + 8) = a;
    *(f32 *) (extra + 0xC) = b;
    *(u16 *) (extra + 6) = 0x2000;
    *(u16 *) (extra + 0x2A) = 0;
    extra[0x29] = 0;
    extra[0x28] = 0;
}
