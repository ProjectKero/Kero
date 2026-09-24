#include <dolphin/types.h>

/**
 * @note Address: 0x80140E6C
 * @note Size: 0x74 (116 bytes)
 * 
 * Placeholder - calls fn_8013E34C (8-arg routine) with structural arguments.
 * Full body to be determined via m2c/ground-truth cross-check.
 * Called from multiple movement-state helpers.
 */
f32 fn_80140E6C(void *dir) {
    extern f32 fn_8013E34C(s32 a, s32 b, void *c, void *d, void *e, void *f, void *g, void *h);
    
    return fn_8013E34C(0, 0, dir, dir, dir, dir, dir, dir);
}
