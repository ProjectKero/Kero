#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_800B21B4(void *a, s32 b);
extern f32 lbl_8029CFC4;
extern f32 lbl_8029CFC8;

/**
 * @note Address: 0x800298F0
 * @note Size: 0x60
 *
 * Entry 97 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `obj = ((void*)list[-1])->
 * unk0`. If `obj` is non-NULL and `obj->unk16` (a byte) equals 2:
 * fills `obj->unk20/24/28` with `lbl_8029CFC4` and `obj->unk2c/30/34`
 * with `lbl_8029CFC8`, then calls `fn_800B21B4(obj, obj->unk8)`.
 *
 * TRUE 100%. The straightforward translation left f0/f1 swapped for the
 * 2 constants versus retail (a register tie-break no amount of plain
 * declaration/store reordering could resolve - every reordering tried
 * either left the tie-break in place or flipped BOTH the register
 * assignment and the instruction order together, never just the
 * register). A decomp-permuter search (tools/permuter_work/fn_800298F0)
 * found the real fix: relaying `b` through an extra local between the
 * 0x24 and 0x28 stores (`bRelay`/`bRelay2` below) perturbs MWCC's
 * register allocator into picking f1/f0 the way retail's real source
 * apparently also did - relaying a value through a second local right
 * before its last use, not just declaration order, is what breaks this
 * tie. Hoisting `obj->unk8` into its own pointer before the branch was
 * also needed by the same search; ported verbatim since it's harmless
 * and both changes together are what the permuter proved reproduces the
 * exact retail encoding.
 */
void fn_800298F0(ActorEventRecord *record, void *list) {
    f32 bRelay;
    s32 *args = (s32 *) list;
    s32 *unk8Ptr;
    f32 bRelay2;
    u8 *obj = *(u8 **) ((u8 *) (void *) args[-1] + 0x0);

    unk8Ptr = (s32 *) (obj + 0x8);
    if (obj != NULL && obj[0x16] == 2) {
        f32 a = lbl_8029CFC4;
        f32 b = lbl_8029CFC8;

        bRelay = b;
        *(f32 *) (obj + 0x20) = a;
        *(f32 *) (obj + 0x24) = a;
        bRelay2 = bRelay;
        *(f32 *) (obj + 0x28) = a;
        *(f32 *) (obj + 0x2c) = b;
        *(f32 *) (obj + 0x30) = b;
        *(f32 *) (obj + 0x34) = bRelay2;
        fn_800B21B4(obj, *unk8Ptr);
    }
}
