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
 * Allocates a task via AllocTask(count=ARG(s32,2),
 * initVec=ARG(s32,4)+0x38, tick=fn_80039784, userData=(s32)fn_80039BAC,
 * stride=0x70), stores the result into *(ARG(s32,4)+ARG(s32,3)*4+0x68),
 * and if non-NULL resolves an owner-relative offset via
 * ResolveRelOffsetEntry(dest->ownerPtr, ARG(s32,1)) and forwards it
 * plus the task to fn_8002E708, then stores ARG(s32,4) into the task's
 * own first field.
 *
 * TRUE 100% (raw_bytes_match 39/39). The old residual (retail's 2nd
 * call swapping its (task, offset) args in 2 `mr`s, this compile taking
 * 3 via an extra round-trip through r0) was fixed by inlining the
 * ResolveRelOffsetEntry call directly as fn_8002E708's 2nd argument
 * instead of storing its result in a named `resolved` local first -
 * removes the register-conflict that forced the extra temp move.
 */
void OpSpawnTaskWithResolvedOffset(ActorEventRecord *dest, s32 *list) {
    u8 *owner = (u8 *) ARG(s32, 4);
    s32 idx3 = ARG(s32, 3);
    void *task;

    task = AllocTask(ARG(s32, 2), owner + 0x38, fn_80039784, (s32) fn_80039BAC, 0x70);
    *(void **) (owner + idx3 * 4 + 0x68) = task;

    if (task != NULL) {
        fn_8002E708(task, ResolveRelOffsetEntry((s32) dest->ownerPtr, ARG(s32, 1)));
        *(void **) task = owner;
    }
}
