#include <dolphin/types.h>
#include "game/fn_8002E708.h"

extern const f32 lbl_8029CFE0; /* 0.0f */
extern const f32 lbl_8029CFE8; /* pi */
extern const f32 lbl_8029CFEC; /* 180.0f */
extern const f32 lbl_8029D000; /* -1.0f */

/**
 * @note Address: 0x8002E708
 * @note Size: 0x1A8
 * @note Match: 82.12% (fuzzy)
 *
 * Initializes the task OpSpawnTaskWithResolvedOffset just allocated from
 * the resolved spawn template `offset`: copies the template's parameters
 * into the task, converting its three angles (template +0x10/+0x14/+0x18)
 * from degrees to radians, and sets each of the task's `task+0xE`
 * sub-records' +0x110 field to -1.
 */
void InitTaskFromSpawnTemplate(void *task, s32 offset) {
    u8 *t = (u8 *) task;
    u8 *s = (u8 *) offset;
    s32 i;

    *(s16 *) (t + 0xA) = *(s32 *) (s + 0x98);
    *(s16 *) (t + 0xC) = 2;
    *(s16 *) (t + 0x18) = 0;
    *(s16 *) (t + 0x1A) = 0x70;
    *(s32 *) (t + 0x34) = *(s32 *) (s + 0x4);
    *(s32 *) (t + 0x38) = 0;
    *(f32 *) (t + 0x3C) = *(f32 *) (s + 0x1C);
    *(f32 *) (t + 0x40) = *(f32 *) (s + 0x20);
    *(f32 *) (t + 0x44) = lbl_8029CFE0;
    *(f32 *) (t + 0x48) = lbl_8029CFE0;
    *(f32 *) (t + 0x4C) = lbl_8029CFE0;
    *(f32 *) (t + 0x6C) = *(f32 *) (s + 0x94);
    *(f32 *) (t + 0x54) = *(f32 *) (s + 0x8);
    *(f32 *) (t + 0x58) = *(f32 *) (s + 0xC);
    *(f32 *) (t + 0x5C) = *(f32 *) (s + 0x24);
    *(f32 *) (t + 0x60) = *(f32 *) (s + 0x28);
    *(f32 *) (t + 0x64) = *(f32 *) (s + 0x2C);
    *(f32 *) (t + 0x70) = *(f32 *) (s + 0x30);
    *(f32 *) (t + 0x50) = (lbl_8029CFE8 * *(f32 *) (s + 0x10)) / lbl_8029CFEC;
    *(f32 *) (t + 0xD0) = (lbl_8029CFE8 * *(f32 *) (s + 0x14)) / lbl_8029CFEC;
    *(f32 *) (t + 0x68) = (lbl_8029CFE8 * *(f32 *) (s + 0x18)) / lbl_8029CFEC;
    *(f32 *) (t + 0xE0) = *(f32 *) (s + 0x34);
    *(f32 *) (t + 0xE4) = *(f32 *) (s + 0x38);
    *(f32 *) (t + 0xE8) = *(f32 *) (s + 0x3C);
    *(f32 *) (t + 0xEC) = *(f32 *) (s + 0x40);
    *(f32 *) (t + 0xF0) = *(f32 *) (s + 0x44);
    *(f32 *) (t + 0xF4) = *(f32 *) (s + 0x48);
    *(f32 *) (t + 0xF8) = *(f32 *) (s + 0x4C);
    *(f32 *) (t + 0xFC) = *(f32 *) (s + 0x50);
    *(f32 *) (t + 0x100) = *(f32 *) (s + 0x54);
    *(f32 *) (t + 0x104) = *(f32 *) (s + 0x58);
    *(f32 *) (t + 0x108) = *(f32 *) (s + 0x5C);
    *(f32 *) (t + 0x10C) = *(f32 *) (s + 0x60);
    *(f32 *) (t + 0xA0) = *(f32 *) (s + 0x64);
    *(f32 *) (t + 0xA4) = *(f32 *) (s + 0x68);
    *(f32 *) (t + 0xA8) = *(f32 *) (s + 0x6C);
    *(f32 *) (t + 0xAC) = *(f32 *) (s + 0x70);
    *(f32 *) (t + 0xB0) = *(f32 *) (s + 0x74);
    *(f32 *) (t + 0xB4) = *(f32 *) (s + 0x78);
    *(f32 *) (t + 0xB8) = *(f32 *) (s + 0x7C);
    *(f32 *) (t + 0xBC) = *(f32 *) (s + 0x80);
    *(f32 *) (t + 0xC0) = *(f32 *) (s + 0x84);
    *(f32 *) (t + 0xC4) = *(f32 *) (s + 0x88);
    *(f32 *) (t + 0xC8) = *(f32 *) (s + 0x8C);
    *(f32 *) (t + 0xCC) = *(f32 *) (s + 0x90);

    for (i = 0; i < *(s16 *) (t + 0xE); i++) {
        *(f32 *) (t + i * 0x70 + 0x110) = lbl_8029D000;
    }
}
