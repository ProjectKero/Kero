#ifndef _GAME_SHOTPARAMS
#define _GAME_SHOTPARAMS

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* A golf mode's current shot setup, at ctx+0x300 of the level-state
 * context: what the aim inputs adjust and fn_80040FEC traces. Only the
 * fields below are confirmed. */
typedef struct ShotParams {
    f32 power;          /* 0x00 */
    f32 maxPower;       /* 0x04 */
    u8 unk08[0xC - 0x8];
    f32 pitch;          /* 0x0C: kept within -85 to -10 degrees */
    u8 unk10[0x24 - 0x10];
    Vec direction;      /* 0x24: unit aim direction */
    u8 unk30[0x54 - 0x30];
    u8 path[0x160 - 0x54]; /* 0x54: filled by fn_80040FEC */
} ShotParams;

#endif
