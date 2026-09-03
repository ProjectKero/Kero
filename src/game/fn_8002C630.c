#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"

extern f32 lbl_8029CFE4;
extern s32 fn_80038044(void *, f32);
extern void *AllocTask(s32 count, void *initVec, s32 (*tick)(void *, f32), s32 userData, s32 stride);
extern void ApplySpawnTemplateToTask(void *task, void *tmpl);

typedef struct {
    s32 words[12];
} Block0x30;

/**
 * @note Address: 0x8002C630
 * @note Size: 0x13C
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Confirmed as one of
 * the two real callers of ApplySpawnTemplateToTask (see that file's
 * own doc comment). `base` = list[-4] is a struct with a pointer array
 * at +0x68 (indexed by list[-3]) and an "initVec" Vec3 at +0x38.
 * Allocates a task via AllocTask(count=list[-2], initVec=base+0x38,
 * tick=fn_80038044, userData=0, stride=0x70), stores it into
 * base's own +0x68 array slot, and if allocation succeeded, resolves
 * a spawn template via ResolveRelOffsetEntry(record->ownerPtr,
 * list[-1]) and applies it to the task (ApplySpawnTemplateToTask),
 * then stores `base` into the task's own +0x0 field.
 *
 * Separately (unconditional on the AllocTask result - runs even if
 * task ended up NULL, matching retail exactly), if list[-5] (a source
 * struct pointer) is non-NULL: computes 2 rate-of-change floats from
 * its own +0x20/+0x28/+0x2c/+0x34/+0x68/+0x70 fields and writes them
 * plus a constant (lbl_8029CFE4) into the task's own +0x7C/+0x80/+0x84
 * fields, then raw-copies a 0x30-byte (12-word) block from the source
 * struct's own +0x38 into `base`'s own +0x38.
 *
 * NOT byte-matched (24/85 words differ, complex function): the
 * AllocTask/ResolveRelOffsetEntry/ApplySpawnTemplateToTask setup and
 * most of the 12-word struct copy (0x38-0x64) already match retail
 * byte-for-byte. The remaining diff is (a) the 2 rate-of-change float
 * computations get scheduled differently around the lbl_8029CFE4
 * constant load - a pure MWCC -O4 scheduling tie-break - and (b) the
 * 12-word copy's own load/store pairing groups differently (retail
 * groups words in 3s: pair+single repeating; this compile's `struct
 * { s32 words[12]; }` whole-struct-assignment groups them in plain
 * pairs of 2 instead) - tried a {s32,s32,s32}[4] struct shape too,
 * same result; the real source struct's field layout for this block
 * isn't recoverable from this call site alone.
 */
void fn_8002C630(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *base = (u8 *) args[-4];
    s32 index = args[-3];
    void *task = AllocTask(args[-2], base + 0x38, fn_80038044, 0, 0x70);
    void *src;

    *(void **) (base + 0x68 + index * 4) = task;

    if (task != NULL) {
        ApplySpawnTemplateToTask(task, (void *) ResolveRelOffsetEntry((s32) record->ownerPtr, args[-1]));
        *(void **) task = base;
    }

    src = (void *) args[-5];
    if (src != NULL) {
        u8 *s = (u8 *) src;
        f32 v2c = *(f32 *) (s + 0x2C);
        f32 v20 = *(f32 *) (s + 0x20);
        f32 v68 = *(f32 *) (s + 0x68);
        f32 diff1 = v2c - v20;
        f32 v34 = *(f32 *) (s + 0x34);
        f32 v28 = *(f32 *) (s + 0x28);
        f32 v70 = *(f32 *) (s + 0x70);
        f32 rate1 = v68 * diff1;
        f32 c = lbl_8029CFE4;
        f32 diff2 = v34 - v28;

        *(f32 *) ((u8 *) task + 0x7C) = rate1;

        {
            f32 rate2 = v70 * diff2;

            *(f32 *) ((u8 *) task + 0x80) = c;
            *(f32 *) ((u8 *) task + 0x84) = rate2;
        }

        *(Block0x30 *) (base + 0x38) = *(Block0x30 *) (s + 0x38);
    }
}
