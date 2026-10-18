#ifndef GAME_SPINSWITCHCONFIG_H
#define GAME_SPINSWITCHCONFIG_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Set up by InitSpinSwitchConfig; read by InitSpinSwitch and the unclaimed code at
 * 0x8004EAE8-0x8004F478. */
typedef struct SpinSwitchConfig {
    f32 unk00[4];     /* 0x00: indexed by (i & 3); [0..2] start at pi/2 */
    f32 unk10;        /* 0x10 */
    f32 unk14;        /* 0x14 */
    f32 unk18;        /* 0x18 */
    Actor *actors[5]; /* 0x1C: each actor's shapeIndex is a marker kind for InitSpinSwitch */
    f32 unk30;        /* 0x30 */
    f32 scale;        /* 0x34: base scale InitSpinSwitch passes to AppendTextureKeyframe */
} SpinSwitchConfig;


#endif
