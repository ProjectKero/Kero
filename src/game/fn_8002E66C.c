#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"

extern void *AllocTask(s32 count, void *initVec, s32 (*tick)(void *, f32), s32 userData, s32 stride);
extern s32 fn_80039784(void *a, f32 b);
extern s32 fn_80039BAC(void *a, f32 b);
extern void fn_8002E708(void *task, s32 offset);

/**
 * @note Address: 0x8002E66C
 * @note Size: 0x9C
 *
 * Allocates a task via AllocTask(count=list[-2], initVec=list[-4]+0x38,
 * tick=fn_80039784, userData=(s32)fn_80039BAC, stride=0x70), stores the
 * result into *(list[-4] + list[-3]*4 + 0x68), and if non-NULL resolves
 * an owner-relative offset via ResolveRelOffsetEntry(record->ownerPtr,
 * list[-1]) and forwards it plus the task to fn_8002E708, then stores
 * list[-4] into the task's own first field.
 *
 * NOT byte-matched (13 words, down from 20 once list[-3] was hoisted
 * before the AllocTask call to match retail's load order): retail's
 * 2nd call swaps its (task, offset) argument registers in 2 `mr`s,
 * this compile takes 3 (an extra round-trip through r0) - a register-
 * allocation residual, same class as game/fn_8002D880.c.
 */
void fn_8002E66C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *owner = (u8 *) args[-4];
    s32 idx3 = args[-3];
    void *task;

    task = AllocTask(args[-2], owner + 0x38, fn_80039784, (s32) fn_80039BAC, 0x70);
    *(void **) (owner + idx3 * 4 + 0x68) = task;

    if (task != NULL) {
        s32 resolved = ResolveRelOffsetEntry((s32) record->ownerPtr, args[-1]);

        fn_8002E708(task, resolved);
        *(void **) task = owner;
    }
}
