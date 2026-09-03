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
 * NonMatching, close (8/0x60 bytes: f0/f1 swapped for the 2 constants
 * versus retail) - a register tie-break not resolved by either
 * declaration-order variant tried, not chased further.
 */
void fn_800298F0(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *obj = *(u8 **) ((u8 *) (void *) args[-1] + 0x0);

    if (obj != NULL && obj[0x16] == 2) {
        f32 a = lbl_8029CFC4;
        f32 b = lbl_8029CFC8;

        *(f32 *) (obj + 0x20) = a;
        *(f32 *) (obj + 0x24) = a;
        *(f32 *) (obj + 0x28) = a;
        *(f32 *) (obj + 0x2c) = b;
        *(f32 *) (obj + 0x30) = b;
        *(f32 *) (obj + 0x34) = b;
        fn_800B21B4(obj, *(s32 *) (obj + 0x8));
    }
}
