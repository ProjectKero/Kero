#include <dolphin/types.h>
#include "game/AllocActor.h"

extern void *AllocTask(s32 count, void *initVec, s32 (*tick)(void *, f32), s32 userData, s32 stride);
extern s32 fn_800690C0(void *self, f32 delta);

/**
 * @note Address: 0x800698DC
 * @note Size: 0x98
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80066540_text.s).
 * Allocates an actor via AllocActor(5, 0, -1); on success, registers a
 * task via AllocTask(0x40, 0, fn_800690C0, 0, 0x70) - a fade-out
 * countdown tick (fn_800690C0 decrements a float field toward a floor
 * value each frame). Links the 2 objects together, sets a few default
 * fields on the task, and clears flag bit 0x20000000 on the outer object.
 * True 100%.
 */
void *MaybeCreateFadeTask(void) {
    void *obj = AllocActor(5, 0, -1);

    if (obj != NULL) {
        void *task = AllocTask(0x40, 0, fn_800690C0, 0, 0x70);

        if (task != NULL) {
            *(void **) task = obj;
            *(s16 *) ((u8 *) task + 0x18) = 4;
            *(s32 *) ((u8 *) task + 0x38) = 0;
            *(s16 *) ((u8 *) task + 0xC) = 0xB;
        }
        *(void **) ((u8 *) obj + 0x68) = task;
        *(s32 *) ((u8 *) obj + 0x10) &= 0xDFFFFFBF;
    }
    return obj;
}
