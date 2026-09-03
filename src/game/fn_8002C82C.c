#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"

extern void *g_actorManager;
extern f32 lbl_8029CFE8;
extern f32 lbl_8029CFEC;
extern s32 fn_80038910(void *, f32);
extern s32 fn_80038DF8(void *, f32);
extern void *AllocTask(s32 count, void *initVec, s32 (*tick)(void *, f32), s32 userData, s32 stride);

typedef struct {
    void *ptr;
    u8 pad_0x4[4];
} ManagerArrayEntry;

/**
 * @note Address: 0x8002C82C
 * @note Size: 0x164
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same overall family
 * as game/fn_8002C630.c: if list[-1] (actor) is non-NULL, allocates a
 * task via AllocTask(count=list[-3], initVec=base+0x38 where
 * base=list[-5], tick=fn_80038910, userData=(address of)fn_80038DF8,
 * stride=0x5C), stores it into base's own +0x68 array slot (indexed by
 * list[-4]). On success, sets fixed +0x100/+0x104/+0x106 u16 constants,
 * resolves a spawn template via ResolveRelOffsetEntry(record->ownerPtr,
 * list[-2]), copies a run of its fields into the task at various
 * offsets (2 of them scaled by lbl_8029CFE8/lbl_8029CFEC), stores
 * `base` into the task's own +0x0, looks up a u16 via
 * g_actorManager's own +0x4C array (indexed by actor's own +0x14,
 * stride 8) into the task's own +0x8, and finally sets +0xC to a
 * fixed 0x10 constant.
 *
 * 2026-09 follow-up: applied the same fix a decomp-permuter search
 * found for sibling game/fn_8002CA48.c (identical k1/k2 shape) -
 * hoisting `k2`'s DECLARATION (not its assignment) out one block level
 * to the same scope as `task`, while `k1` stays declared in its
 * original inner scope. This closed the whole f1/f2 register swap,
 * taking the function down to 2/90 raw instruction mismatches.
 *
 * KNOWN RESIDUAL: retail materializes the `*(u16*)(task+0xC)=0x10`
 * statement's constant (`li r0,0x10`) far ahead of its actual use,
 * interleaved between the two k1/k2 sda21 loads; this compile keeps it
 * at its natural position right before the eventual store - see
 * fn_8002CA48.c's own comment for the fuller writeup of what was tried
 * on this exact residual (same shape, not chased further here either).
 */
void fn_8002C82C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *base = (u8 *) args[-5];
    s32 index = args[-4];
    u8 *actor = (u8 *) args[-1];

    if (actor != NULL) {
        f32 k2;
        u8 *task = (u8 *) AllocTask(args[-3], base + 0x38, fn_80038910, (s32) fn_80038DF8, 0x5C);

        *(void **) (base + 0x68 + index * 4) = task;

        if (task != NULL) {
            u8 *tmpl;
            f32 k1;

            *(u16 *) (task + 0x100) = 3;
            *(u16 *) (task + 0x104) = 6;
            *(u16 *) (task + 0x106) = 2;

            tmpl = (u8 *) ResolveRelOffsetEntry((s32) record->ownerPtr, args[-2]);

            *(s32 *) (task + 0x34) = *(s32 *) (tmpl + 4);
            k1 = lbl_8029CFE8;
            k2 = lbl_8029CFEC;
            *(f32 *) (task + 0x5C) = *(f32 *) (tmpl + 8);
            *(f32 *) (task + 0x60) = *(f32 *) (tmpl + 0xC);
            *(f32 *) (task + 0x54) = *(f32 *) (tmpl + 0x10);
            *(f32 *) (task + 0x58) = *(f32 *) (tmpl + 0x14);
            *(f32 *) (task + 0x3C) = *(f32 *) (tmpl + 0x18);
            *(f32 *) (task + 0x44) = *(f32 *) (tmpl + 0x1C);
            *(f32 *) (task + 0x64) = *(f32 *) (tmpl + 0x20);
            *(f32 *) (task + 0x6C) = *(f32 *) (tmpl + 0x24);
            *(f32 *) (task + 0x70) = *(f32 *) (tmpl + 0x28);
            *(f32 *) (task + 0x78) = *(f32 *) (tmpl + 0x2C);
            *(f32 *) (task + 0x84) = k1 * *(f32 *) (tmpl + 0x30) / k2;
            *(f32 *) (task + 0x88) = k1 * *(f32 *) (tmpl + 0x34) / k2;
            *(f32 *) (task + 0xF0) = *(f32 *) (tmpl + 0x40);
            *(f32 *) (task + 0xF4) = *(f32 *) (tmpl + 0x44);
            *(f32 *) (task + 0xF8) = *(f32 *) (tmpl + 0x48);
            *(u16 *) (task + 0xA) = (u16) *(s32 *) (tmpl + 0x4C);
            *(void **) task = base;

            {
                u16 idx = *(u16 *) (actor + 0x14);
                ManagerArrayEntry *arr = *(ManagerArrayEntry **) ((u8 *) g_actorManager + 0x4C);
                void *ptr = arr[idx + 1].ptr;

                *(u16 *) (task + 8) = *(u16 *) ((u8 *) ptr + 0x2E);
            }
            *(u16 *) (task + 0xC) = 0x10;
        }
    }
}
