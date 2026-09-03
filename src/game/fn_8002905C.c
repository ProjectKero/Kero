#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80141890(f32 *dest, void *src);

/**
 * @note Address: 0x8002905C
 * @note Size: 0x84
 *
 * Entry 45 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `inner = ((void*)list[-1])->
 * unk74`. Calls `fn_80141890` twice into a stack Vec3 temp, once with
 * `inner+0x10` and once with `inner+0x20`, copying each result back
 * into `inner+0x10..0x18` / `inner+0x20..0x28` respectively. True 100%.
 */
void fn_8002905C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) args[-1] + 0x74);
    f32 vec[3] __attribute__((aligned(16)));

    fn_80141890(vec, inner + 0x10);
    *(f32 *) (inner + 0x10) = vec[0];
    *(f32 *) (inner + 0x14) = vec[1];
    *(f32 *) (inner + 0x18) = vec[2];

    fn_80141890(vec, inner + 0x20);
    *(f32 *) (inner + 0x20) = vec[0];
    *(f32 *) (inner + 0x24) = vec[1];
    *(f32 *) (inner + 0x28) = vec[2];
}
