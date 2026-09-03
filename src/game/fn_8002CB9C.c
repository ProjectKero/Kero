#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"

extern void *g_actorManager;
extern void *AllocTask(s32 count, void *initVec, s32 (*tick)(void *, f32), s32 userData, s32 stride);
extern void ApplySpawnTemplateToTask(void *task, void *tmpl);

typedef struct {
    void *ptr;
    u8 pad_0x4[4];
} ManagerArrayEntry;

/**
 * @note Address: 0x8002CB9C
 * @note Size: 0xBC
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Confirmed as the
 * other real caller of ApplySpawnTemplateToTask (see that file's own
 * doc comment). If list[-1] (actor) is non-NULL, allocates a task via
 * AllocTask(count=list[-3], initVec=base+0x38 where base=list[-5],
 * tick=NULL, userData=0, stride=0x70), stores it into base's own
 * +0x68 array slot (indexed by list[-4]). On success, resolves a
 * spawn template via ResolveRelOffsetEntry(record->ownerPtr,
 * list[-2]), applies it (ApplySpawnTemplateToTask), stores `base`
 * into the task's own +0x0, and if the task's own +0xA field is still
 * zero, looks up a u16 via g_actorManager's own +0x4C array (indexed
 * by actor's own +0x14, stride 8) into the task's own +0x8. Finally
 * sets +0xC to a fixed 0xF constant.
 */
void fn_8002CB9C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *base = (u8 *) args[-5];
    s32 index = args[-4];
    u8 *actor = (u8 *) args[-1];

    if (actor != NULL) {
        u8 *task = (u8 *) AllocTask(args[-3], base + 0x38, NULL, 0, 0x70);

        *(void **) (base + 0x68 + index * 4) = task;

        if (task != NULL) {
            ApplySpawnTemplateToTask(task, (void *) ResolveRelOffsetEntry((s32) record->ownerPtr, args[-2]));
            *(void **) task = base;

            if (*(u16 *) (task + 0xA) == 0) {
                u16 idx = *(u16 *) (actor + 0x14);
                ManagerArrayEntry *arr = *(ManagerArrayEntry **) ((u8 *) g_actorManager + 0x4C);
                void *ptr = arr[idx + 1].ptr;

                *(u16 *) (task + 8) = *(u16 *) ((u8 *) ptr + 0x2E);
            }
            *(u16 *) (task + 0xC) = 0xF;
        }
    }
}
