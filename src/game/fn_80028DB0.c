#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80140DE4(void *dest, f32 *vec3);
extern f32 lbl_8029CFAC; /* angle/scale ratio constant, see ForwardLevelDataParams.c */
extern f32 lbl_8029CFB0;

/**
 * @note Address: 0x80028DB0
 * @note Size: 0x74
 *
 * Entry 206 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `inner = ((void*)list[-5])->
 * unk74`; forwards `{list[-4],list[-3],list[-2]}` as a Vec3 to
 * `fn_80140DE4(inner+0x10, vec3)`, then writes `(lbl_8029CFAC *
 * list[-1]) / lbl_8029CFB0` into `inner->unk1c` - the same
 * angle/scale-ratio formula used by ForwardLevelDataParams.c. True 100%.
 */
void fn_80028DB0(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *outer = (void *) args[-5];
    u8 *inner = (u8 *) *(void **) ((u8 *) outer + 0x74);
    f32 vec3[3];

    vec3[0] = *(f32 *) &args[-4];
    vec3[1] = *(f32 *) &args[-3];
    vec3[2] = *(f32 *) &args[-2];
    fn_80140DE4(inner + 0x10, vec3);

    *(f32 *) (inner + 0x1c) = (lbl_8029CFAC * *(f32 *) &args[-1]) / lbl_8029CFB0;
}
