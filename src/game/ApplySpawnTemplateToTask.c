#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/ApplySpawnTemplateToTask.h"

/**
 * @note Address: 0x80028054
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * Populates a freshly-allocated spawn task's fields from a resolved
 * spawn-template resource entry. Confirmed via full ground-truth disasm
 * of both real bl callers (0x8002C6A0 inside OpAllocTaskWithRateBlockAndSpawnTemplate, 0x8002CC08
 * inside OpAllocTaskAndApplySpawnTemplate (game/ActorEventHandlerCluster_8002C040.c),
 * both in the actor spawn-queue region near game/ActorSpawnQueue.c):
 *  - `task` is always the return value of the project's own AllocTask
 *    (game/AllocTask.c), called immediately beforehand with `stride=0x70`
 *    - the exact stride AllocTask's own comment documents as triggering
 *    its per-element float-array default-init special case, and
 *    `tick=fn_80038044` (a fixed per-frame callback).
 *  - `tmpl` is always `ResolveRelOffsetEntry(templateBase->0x28,
 *    someIndex) + 0` (i.e. the SAME resolved rel-offset-table entry type
 *    game/ActorSpawnQueue.c's OpQueueActorSpawnA/B pass, offset by 4,
 *    into game/AllocSpawnRangesFromTemplate.c's own `tmpl` param). That
 *    sibling function reads the identical template's +0x4..+0x30 range
 *    (6 (min,max) pairs) plus +0x0 (templateId); this function reads
 *    +0x4..+0x48 instead (18 consecutive words, overlapping ranges 0-5's
 *    raw bit patterns plus 5 more fields beyond AllocSpawnRangesFromTemplate's
 *    own +0x38 cutoff) - i.e. this is a SECOND, independent consumer of
 *    the same per-spawn template resource, copying a different (larger,
 *    overlapping) field slice into a different destination (a live task
 *    object, not an AllocExtraBuffer-backed side buffer).
 *  - Destination offsets +0xE0/+0xE4/+0xE8/+0xEC sit immediately after
 *    AllocTask's own 4x4 identity matrix (+0xA0..+0xE0), and +0x100-
 *    +0x10C are a further 4-word block past that - both read as
 *    additional per-task vector fields living right after the matrix,
 *    consistent with a movement/homing task carrying its own scale or
 *    velocity state alongside the matrix AllocTask already zero/identity-
 *    initializes.
 * Not independently byte-diffed (no standalone `Matching` source
 * predates this comment - graduated from game/sweep/sweep_80028054.c,
 * which was already a byte-exact auto-integrated match; this rename is a
 * pure identification, not a re-derivation).
 */
void ApplySpawnTemplateToTask(Task *task, void *tmpl) {

    task->unk34 = (s32) M2C_FIELD(tmpl, s32 *, 4);

    task->unk50[1] = (f32) M2C_FIELD(tmpl, f32 *, 8);

    task->unk50[2] = (f32) M2C_FIELD(tmpl, f32 *, 0xC);

    task->unk50[0] = (f32) M2C_FIELD(tmpl, f32 *, 0x10);

    task->unk3C = (f32) M2C_FIELD(tmpl, f32 *, 0x14);

    task->unk50[3] = (f32) M2C_FIELD(tmpl, f32 *, 0x18);

    task->unk64 = (f32) M2C_FIELD(tmpl, f32 *, 0x1C);

    task->unk68 = (f32) M2C_FIELD(tmpl, f32 *, 0x20);

    task->unk70 = (f32) M2C_FIELD(tmpl, f32 *, 0x24);

    task->unkE0[0] = (f32) M2C_FIELD(tmpl, f32 *, 0x28);

    task->unkE0[1] = (f32) M2C_FIELD(tmpl, f32 *, 0x2C);

    task->unkE0[2] = (f32) M2C_FIELD(tmpl, f32 *, 0x30);

    task->unkE0[3] = (f32) M2C_FIELD(tmpl, f32 *, 0x34);

    task->unk100[0] = (f32) M2C_FIELD(tmpl, f32 *, 0x38);

    task->unk100[1] = (f32) M2C_FIELD(tmpl, f32 *, 0x3C);

    task->unk100[2] = (f32) M2C_FIELD(tmpl, f32 *, 0x40);

    task->unk100[3] = (f32) M2C_FIELD(tmpl, f32 *, 0x44);

    task->unk0A = (u16) M2C_FIELD(tmpl, s32 *, 0x48);

}
