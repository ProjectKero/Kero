#include <dolphin/types.h>
#include "game/AllocActor.h"
#include "game/fn_800CC190.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* fn_800CD290: real signature confirmed via disasm - a u16-truncated
 * selector, a caller-owned scratch record, a 3-float vector (whose Y gets
 * negated internally), a u8-truncated flags byte, and a trailing float
 * that is passed but never read (tail-forwards to the still-undecompiled
 * marker builder fn_80119B10). Still-undecompiled (0x800CD290, size
 * 0x8C) - left as an evidenced extern, outside this pass's own scope. */
extern void fn_800CD290(s32 arg0, void *dst, f32 *vec, s32 flags, f32 farg0);
extern f32 lbl_8029F140;

/**
 * @note Address: 0x800CC190
 * @note Size: 0xFC
 *
 * Allocates a type-0xD actor and spawns a marker on it. `arg1` is a real
 * parameter at this call's own ABI slot but is never read directly here -
 * it is only ever forwarded straight through as `AllocActor`'s own
 * `initData` argument. Stores `lbl_8029F140 * farg0` (truncated to s32)
 * into the new actor's `+0x74` marker record. If the actor has a "linked"
 * node (`+0x0`), the marker's position is that node's own `+0x38/+0x3c/
 * +0x40` position ADDED to the actor's own; otherwise it's just the
 * actor's own `+0x38/+0x3c/+0x40` position directly. Finally marks the
 * marker record's own `+0x60` priority byte and forwards it (plus the
 * computed position and `farg0`, itself unused by fn_800CD290) to
 * fn_800CD290.
 *
 * NonMatching, 10 real byte diffs (5 instructions): retail keeps every
 * scalar float scratch value in f0, this compile uses f4 for the same
 * values - a whole-function register-class allocation tie-break, not a
 * logic or field-offset gap (every branch, offset, and the inline-asm
 * paired-single add block are byte-identical). Every field offset and
 * branch confirmed correct via ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_800CBDD4_text.s), including the odd-looking
 * redundant `temp != NULL` double-check on the allocation result, which
 * is real retail control flow, not an invented artifact.
 */
void *fn_800CC190(s32 arg0, void *arg1, f32 farg0) {
    u8 *temp = (u8 *) AllocActor(0xD, (s32) arg1, -1);
    u8 *actor;
    u8 *node;
    u8 *marker;
    f32 vec[3];
    f32 val;

    if (temp != NULL) {
        actor = temp;
    } else {
        actor = NULL;
    }
    if (actor == NULL) {
        return NULL;
    }

    node = *(u8 **) actor;
    marker = *(u8 **) (actor + 0x74);
    val = lbl_8029F140 * farg0;
    *(s32 *) marker = (s32) val;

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
        val = *(f32 *) (actor + 0x38);
        vec[0] = val;
        val = *(f32 *) (actor + 0x3C);
        vec[1] = val;
        val = *(f32 *) (actor + 0x40);
        vec[2] = val;
    }

    *(u8 *) (marker + 0x60) = 0x7F;
    fn_800CD290(arg0, marker + 4, vec, 0x7F, farg0);

    return actor;
}
