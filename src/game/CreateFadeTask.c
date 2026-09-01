#include <dolphin/types.h>

extern void *fn_800B19FC(s32 a, s32 b, s32 c);
extern void *fn_80136270(s32 headerSize, s32 a, s32 (*tick)(void *, f32), s32 b, s32 bodySize);
extern s32 fn_800690C0(void *self, f32 delta);

/**
 * @note Address: 0x800698DC
 * @note Size: 0x98
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80066540_text.s).
 * Allocates an object via fn_800B19FC(5, 0, -1); on success, registers a
 * task via fn_80136270(0x40, 0, fn_800690C0, 0, 0x70) - a fade-out
 * countdown tick (fn_800690C0 decrements a float field toward a floor
 * value each frame). Links the 2 objects together, sets a few default
 * fields on the task, and clears flag bit 0x20000000 on the outer object.
 * True 100%.
 */
void *MaybeCreateFadeTask(void) {
    void *obj = fn_800B19FC(5, 0, -1);

    if (obj != NULL) {
        void *task = fn_80136270(0x40, 0, fn_800690C0, 0, 0x70);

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
