#ifndef GAME_GADGETSTATEEXTRADATA_H
#define GAME_GADGETSTATEEXTRADATA_H

#include <dolphin/types.h>

struct Actor;

/* Actor.extraData of the gadget state machine fn_800628AC steps. Only the
 * fields the state machine touches are named. */
typedef struct GadgetStateExtraData {
    u8 pad00[0x1C];
    struct Actor *carried;  /* 0x1C */
    f32 unk20;              /* 0x20 */
    u8 state;               /* 0x24: 0-7 */
    u8 pad25;
    u16 flags;              /* 0x26: 4 set once let go */
    u8 pad28[0x4C - 0x28];
    struct Actor *trigger;  /* 0x4C: its event runs at the state changes */
    s32 event;              /* 0x50: the last event it started */
} GadgetStateExtraData;

#endif
