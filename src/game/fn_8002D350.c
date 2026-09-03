#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern f32 lbl_8029CFE8;
extern f32 lbl_8029CFEC;
extern void fn_8008A8B4(void);

/**
 * @note Address: 0x8002D350
 * @note Size: 0x4C
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * If list[-3] is NULL, no-op. Otherwise looks up a task pointer at
 * list[-3]'s own +0x68 array (indexed by list[-2]); if that's NULL,
 * no-op. Otherwise stores list[-1] (degrees, DEG2RAD-converted via
 * lbl_8029CFE8/lbl_8029CFEC) into the task's own +0x78 float field,
 * and stores the address of fn_8008A8B4 (not called here, just its
 * address - target not independently landed) into the task's own
 * +0x14 field.
 */
void fn_8002D350(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void **iterBase = (void **) args[-3];
    u8 *task;

    if (iterBase == NULL) {
        return;
    }

    task = (u8 *) iterBase[args[-2] + 0x1A];
    if (task == NULL) {
        return;
    }

    *(f32 *) (task + 0x78) = lbl_8029CFE8 * *(f32 *) &args[-1] / lbl_8029CFEC;
    *(void **) (task + 0x14) = (void *) fn_8008A8B4;
}
