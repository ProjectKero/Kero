#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80141AB8(void *a, void *b, f32 *vec3, f32 *axis);

typedef struct {
    f32 x, y, z;
} Vec3Table;
extern Vec3Table lbl_80166450[];

/**
 * @note Address: 0x800296E8
 * @note Size: 0x54
 *
 * Entry 192 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `base = list[-4]`. Forwards
 * `{list[-3],list[-2],list[-1]}` as a Vec3 to `fn_80141AB8(base+0x44,
 * base+0x38, vec3, &lbl_80166450[1])` - the same fixed axis table used
 * elsewhere in this cluster, here at a constant index rather than one
 * selected by an argSlot. True 100%.
 */
void fn_800296E8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *base = (u8 *) args[-4];
    f32 vec3[3];

    vec3[0] = *(f32 *) &args[-3];
    vec3[1] = *(f32 *) &args[-2];
    vec3[2] = *(f32 *) &args[-1];
    fn_80141AB8(base + 0x44, base + 0x38, vec3, (f32 *) &lbl_80166450[1]);
}
