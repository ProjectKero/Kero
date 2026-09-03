#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *AllocTask(s32 count, void *initVec, s32 (*tick)(void *, f32), s32 userData, s32 stride);
extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);

/**
 * @note Address: 0x80027F54
 * @note Size: 0x100
 *
 * Entry 87 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: allocates a task via AllocTask(list[-2],
 * list[-4]+0x38, NULL, 0, 0x70) (same fixed stride=0x70 shape
 * game/ApplySpawnTemplateToTask.c's own comment documents, but with a
 * NULL tick callback here), stores it into list[-4]'s own
 * `list[-3]`-indexed (stride 4) +0x68 table slot. If the allocation
 * succeeded, resolves a template via ResolveRelOffsetEntry(record->
 * ownerPtr, list[-1]) and copies its fields into the new task - the
 * exact same 18-field mapping game/ApplySpawnTemplateToTask.c
 * implements, inlined here rather than called (retail's own machine
 * code for this caller has the copies inline, not a `bl`), then stores
 * `list[-4]` into the new task's own +0x0 back-pointer field.
 */
void fn_80027F54(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *owner = (u8 *) listI[-4];
    s32 slotIdx = listI[-3];
    void *task = AllocTask(listI[-2], owner + 0x38, NULL, 0, 0x70);

    *(void **) (owner + slotIdx * 4 + 0x68) = task;

    if (task != NULL) {
        u8 *tmpl = (u8 *) ResolveRelOffsetEntry((s32) record->ownerPtr, listI[-1]);

        *(s32 *) ((u8 *) task + 0x34) = *(s32 *) (tmpl + 0x4);
        *(f32 *) ((u8 *) task + 0x54) = *(f32 *) (tmpl + 0x8);
        *(f32 *) ((u8 *) task + 0x58) = *(f32 *) (tmpl + 0xC);
        *(f32 *) ((u8 *) task + 0x50) = *(f32 *) (tmpl + 0x10);
        *(f32 *) ((u8 *) task + 0x3C) = *(f32 *) (tmpl + 0x14);
        *(f32 *) ((u8 *) task + 0x5C) = *(f32 *) (tmpl + 0x18);
        *(f32 *) ((u8 *) task + 0x64) = *(f32 *) (tmpl + 0x1C);
        *(f32 *) ((u8 *) task + 0x68) = *(f32 *) (tmpl + 0x20);
        *(f32 *) ((u8 *) task + 0x70) = *(f32 *) (tmpl + 0x24);
        *(f32 *) ((u8 *) task + 0xE0) = *(f32 *) (tmpl + 0x28);
        *(f32 *) ((u8 *) task + 0xE4) = *(f32 *) (tmpl + 0x2C);
        *(f32 *) ((u8 *) task + 0xE8) = *(f32 *) (tmpl + 0x30);
        *(f32 *) ((u8 *) task + 0xEC) = *(f32 *) (tmpl + 0x34);
        *(f32 *) ((u8 *) task + 0x100) = *(f32 *) (tmpl + 0x38);
        *(f32 *) ((u8 *) task + 0x104) = *(f32 *) (tmpl + 0x3C);
        *(f32 *) ((u8 *) task + 0x108) = *(f32 *) (tmpl + 0x40);
        *(f32 *) ((u8 *) task + 0x10C) = *(f32 *) (tmpl + 0x44);
        *(s16 *) ((u8 *) task + 0xA) = (s16) *(s32 *) (tmpl + 0x48);

        *(void **) task = owner;
    }
}
