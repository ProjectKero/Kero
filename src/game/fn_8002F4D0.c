#include <dolphin/types.h>
#include "game/AllocActor.h"
#include "game/Actor.h"
#include "game/ActorType8ExtraData.h"

extern f32 lbl_8029D010;
extern f32 lbl_8029D014;

/**
 * @note Address: 0x8002F4D0
 * @note Size: 0x68
 * @note Match: 81.92%
 *
 * Same AllocActor(8, initData, -1) shape as the already-landed
 * game/AllocActorWithBytes.c, but hardcoding a fixed
 * `ActorType8Kind12Data` (kind=0x12) into the new actor's own extraData
 * instead of taking the fields as parameters. No `actor != NULL` guard
 * in the real disasm (matches AllocActorWithBytes.c's own re-fetch
 * idiom otherwise: `actor->extraData` is read twice, not cached across
 * all 8 stores). No caller found yet; function name and the meaning of
 * kind 0x12 are unconfirmed.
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
    Actor *actor = (Actor *) AllocActor(8, initData, -1);
    ActorType8Kind12Data *extra;
    f32 a, b;

    extra = (ActorType8Kind12Data *) actor->extraData;
    extra->kind = 0x12;
    a = lbl_8029D010;
    b = lbl_8029D014;
    extra = (ActorType8Kind12Data *) actor->extraData;
    extra->unk5 = 0;
    extra->unk8 = a;
    extra->unkC = b;
    extra->unk6 = 0x2000;
    extra->unk2A = 0;
    ((u8 *) extra)[0x29] = 0;
    ((u8 *) extra)[0x28] = 0;
}
