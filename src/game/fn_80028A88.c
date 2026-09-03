#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80030964(void *a, s32 b, s32 c, f32 d);

/**
 * @note Address: 0x80028A88
 * @note Size: 0x38
 *
 * Entry 399 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` (dispatcher's first arg) is dead - the
 * classic K&R shape. Forwards `list[-4]->unk74` (a pointer field one
 * more indirection out), `list[-3]`, `list[-2]` and `list[-1]` (as a
 * float) straight through to fn_80030964. True 100%.
 */
void fn_80028A88(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *base = (void *) args[-4];

    fn_80030964(*(void **) ((u8 *) base + 0x74), args[-3], args[-2], *(f32 *) &args[-1]);
}
