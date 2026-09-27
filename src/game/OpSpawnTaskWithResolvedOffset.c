#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"
#include "game/AllocTask.h"
#include "game/fn_8002E708.h"
#include "game/fn_80039784.h"
#include "game/fn_80039BAC.h"
#include "game/OpSpawnTaskWithResolvedOffset.h"


/**
 * @note Address: 0x8002E66C
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * Allocates a task via AllocTask(count=stack[-2], initVec=stack[-4]
 * +0x38, tick=fn_80039784, userData=(s32)fn_80039BAC, stride=0x70),
 * stores the result into *(stack[-4]+stack[-3]*4+0x68), and if
 * non-NULL resolves an owner-relative offset via
 * ResolveRelOffsetEntry(dest->ownerPtr, stack[-1]) inlined directly
 * as InitTaskFromSpawnTemplate's 2nd argument (not a named local - avoids a
 * register-conflict extra move), then stores stack[-4] into the
 * task's own first field.
 */
void OpSpawnTaskWithResolvedOffset(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *owner = (u8 *) stack[-4];
    s32 idx3 = stack[-3];
    void *task;

    task = AllocTask(stack[-2], owner + 0x38, fn_80039784, (s32) fn_80039BAC, 0x70);
    *(void **) (owner + idx3 * 4 + 0x68) = task;

    if (task != NULL) {
        InitTaskFromSpawnTemplate(task, ResolveRelOffsetEntry((s32) dest->ownerPtr, stack[-1]));
        *(void **) task = owner;
    }
}
