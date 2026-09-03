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
 * ground-truth disasm. `dest` is dead. `obj = ((void*)ARG(s32,1))->
 * unk0`. If `obj` is non-NULL and `obj->unk16` (a byte) equals 2:
 * fills `obj->unk20/24/28` with `lbl_8029CFC4` and `obj->unk2c/30/34`
 * with `lbl_8029CFC8`, then calls `fn_800B21B4(obj, obj->unk8)`.
 *
 * TRUE 100% (raw_bytes_match 24/24), but with an honest caveat: the
 * f0/f1 register tie-break between the 2 constants was NOT resolved
 * by either declaration-order variant tried by hand. Closed by a
 * decomp-permuter randomization hit (found at iteration 322 of an
 * unattended run) whose winning diff introduced a 2-deep chain of
 * plain-copy aliases for `b` (`bAlias2 = b; bAlias1 = bAlias2;`), each
 * used for exactly one of the 3 identical `= b` stores below instead
 * of reusing `b` directly 3 times (the natural way to write this,
 * which does NOT reproduce retail's bytes). This is a real, working,
 * minimal reduction of the permuter's own messier raw diff (which also
 * included an inert `do { ...; } while(0)` wrapper around the middle
 * `= a` store - confirmed truly inert by testing without it, unlike
 * the aliasing which IS load-bearing). Not a claim that retail's
 * source literally declared 3 separately-named copies of the same
 * constant - more likely a byproduct of how this value flowed through
 * whatever the real source structure was (possibly a small unrolled
 * loop or macro expansion) that isn't reconstructed here.
 */
void OpSetActorFieldsIfType2(ActorEventRecord *dest, s32 *list) {
    u8 *obj = *(u8 **) ((u8 *) (void *) ARG(s32, 1) + 0x0);

    if (obj != NULL && obj[0x16] == 2) {
        f32 a = lbl_8029CFC4;
        f32 b = lbl_8029CFC8;
        f32 bAlias2 = b;
        f32 bAlias1 = bAlias2;

        *(f32 *) (obj + 0x20) = a;
        *(f32 *) (obj + 0x24) = a;
        *(f32 *) (obj + 0x28) = a;
        *(f32 *) (obj + 0x2c) = bAlias1;
        *(f32 *) (obj + 0x30) = bAlias2;
        *(f32 *) (obj + 0x34) = b;
        fn_800B21B4(obj, *(s32 *) (obj + 0x8));
    }
}
