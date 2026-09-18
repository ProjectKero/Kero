#include <dolphin/types.h>
#include "game/WriteS16RecordFields.h"

/**
 * @note Address: 0x80134AC8
 * @note Size: 0x20
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. Writes 4 s16
 * values into a stride-8 record at `base + index*8 + 0x4EC`. `unused7`
 * is confirmed dead (never read - the real 7th argument this project's
 * sole real call site, game/LevelStateStrokePlay.c, was previously found
 * missing before being added back for signature completeness).
 */
void WriteS16RecordFields(void *base, s32 index, s16 a, s16 b, s16 c, s16 d, s32 unused7) {
    u8 *record = (u8 *) base + index * 8 + 0x4ec;

    *(s16 *) (record + 0) = a;
    *(s16 *) (record + 2) = b;
    *(s16 *) (record + 4) = c;
    *(s16 *) (record + 6) = d;
}
