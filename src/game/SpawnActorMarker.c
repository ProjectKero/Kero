#include <dolphin/types.h>
#include "game/AllocActor.h"
#include "game/SpawnActorMarker.h"
#include "game/fn_800CD290.h"
#include "game/Actor.h"
#include "game/ActorType13ExtraData.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* fn_800CD290: real signature confirmed via disasm - a u16-truncated
 * selector, a caller-owned scratch record, a 3-float vector (whose Y gets
 * negated internally), a u8-truncated flags byte, and a trailing float
 * that is passed but never read (tail-forwards to the still-undecompiled
 * marker builder InvokeDebugMarkerWrapper). Still-undecompiled (0x800CD290, size
 * 0x8C) - left as an evidenced extern, outside this pass's own scope. */
extern f32 lbl_8029F140;

/**
 * @note Address: 0x800CC190
 * @note Size: 0xFC
 * @note Match: 99.05%
 *
 * Allocates a type-0xD actor and spawns a marker on it. `arg1` is a real
 * parameter at this call's own ABI slot but is never read directly here -
 * it is only ever forwarded straight through as `AllocActor`'s own
 * `initData` argument. Stores `lbl_8029F140 * farg0` (truncated to s32)
 * into the new actor's `extraData` (`ActorType13ExtraData::unk0`). If the
 * actor has a "linked" node (`actor->next`), the marker's position is
 * that node's own `posX/posY/posZ` position ADDED to the actor's own;
 * otherwise it's just the actor's own position directly. Finally marks
 * the marker record's own `priority` byte (0x7F) and forwards it (plus
 * the computed position and `farg0`, itself unused by fn_800CD290) to
 * fn_800CD290.
 *
 * NonMatching, 10 real byte diffs (5 instructions): retail keeps every
 * scalar float scratch value in f0, this compile uses f4 for the same
 * values - a whole-function register-class allocation tie-break, not a
 * logic or field-offset gap (every branch, offset, and the inline-asm
 * paired-single add block are byte-identical). Every field offset and
 * branch confirmed correct via ground-truth disasm cross-check
 * (build/GKREB2/asm/game/SpawnActorMarker.s), including the odd-looking
 * redundant `temp != NULL` double-check on the allocation result, which
 * is real retail control flow, not an invented artifact.
 *
 * 2026-09-10: re-tried and confirmed still not source-fixable. A `register
 * f32 val;` hint on the scalar temp made no difference, and neither did
 * eliminating it entirely (folding the multiply straight into the `stw`
 * target and the else-branch copies into direct `vec[i] = *(f32*)(...)`
 * assignments, both confirmed byte-identical via rawdiff before and after -
 * kept the simplification since it's a strict improvement either way).
 * The real cause: this function's own `ASM { ... }` block explicitly names
 * f0-f3 as paired-single operands, and MWCC's allocator reserves those 4
 * registers for the ASM block's own use across the WHOLE function, not just
 * its lexical extent - so the unrelated scalar temp gets pushed to f4
 * regardless of where it's computed or how it's named. Same root cause as
 * this project's own PSMathAsm.h note that extracting PS math into a real
 * function (a call boundary) breaks byte-matching elsewhere - here it's the
 * opposite direction: the asm block's presence anywhere in the function
 * leaks a register reservation onto code nowhere near it. Not fixable
 * without moving the PS-add off asm entirely, which this project has
 * already confirmed elsewhere doesn't reproduce retail's output either.
 */
void *SpawnActorMarker(s32 arg0, void *arg1, f32 farg0) {
    Actor *temp = (Actor *) AllocActor(0xD, (s32) arg1, -1);
    Actor *actor;
    Actor *node;
    ActorType13ExtraData *marker;
    f32 vec[3];

    if (temp != NULL) {
        actor = temp;
    } else {
        actor = NULL;
    }
    if (actor == NULL) {
        return NULL;
    }

    node = (Actor *) actor->next;
    marker = (ActorType13ExtraData *) actor->extraData;
    marker->unk0 = (s32) (lbl_8029F140 * farg0);

    if (node != NULL) {
        register void *a = actor;
        register void *b = node;
        register void *dst = vec;
        ASM {
            psq_l f3, 0x38(a), 0, 0
            psq_l f1, 0x38(b), 0, 0
            psq_l f2, 0x40(a), 1, 0
            psq_l f0, 0x40(b), 1, 0
            ps_add f3, f3, f1
            ps_add f2, f2, f0
            psq_st f3, 0x0(dst), 0, 0
            psq_st f2, 0x8(dst), 1, 0
        }
    } else {
        vec[0] = actor->posX;
        vec[1] = actor->posY;
        vec[2] = actor->posZ;
    }

    marker->priority = 0x7F;
    fn_800CD290(arg0, (u8 *) marker + 4, vec, 0x7F, farg0);

    return actor;
}
