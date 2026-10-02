#ifndef _GAME_FN_8004EA90
#define _GAME_FN_8004EA90

#include <dolphin/types.h>
#include "game/Actor.h"

/* Set up by fn_8004EA90; read by LinkActorPair and the unclaimed code at
 * 0x8004EAE8-0x8004F478. */
typedef struct fn_8004EA90_Params {
    f32 unk00[4];     /* 0x00: indexed by (i & 3); [0..2] start at pi/2 */
    f32 unk10;        /* 0x10 */
    f32 unk14;        /* 0x14 */
    f32 unk18;        /* 0x18 */
    Actor *actors[5]; /* 0x1C: each actor's param2 is a marker kind for LinkActorPair */
    f32 unk30;        /* 0x30 */
    f32 scale;        /* 0x34: base scale LinkActorPair passes to AppendTextureKeyframe */
} fn_8004EA90_Params;

extern fn_8004EA90_Params lbl_80263AF0;

void fn_8004EA90(Actor *a, Actor *b, Actor *c, Actor *d, Actor *e, f32 f, f32 g);

#endif
