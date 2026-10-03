#ifndef _GAME_INITACTORCODE11CONFIG
#define _GAME_INITACTORCODE11CONFIG

#include <dolphin/types.h>
#include "game/Actor.h"

/* Set up by InitActorCode11Config; read by LinkActorPair and the unclaimed code at
 * 0x8004EAE8-0x8004F478. */
typedef struct ActorCode11Config {
    f32 unk00[4];     /* 0x00: indexed by (i & 3); [0..2] start at pi/2 */
    f32 unk10;        /* 0x10 */
    f32 unk14;        /* 0x14 */
    f32 unk18;        /* 0x18 */
    Actor *actors[5]; /* 0x1C: each actor's param2 is a marker kind for LinkActorPair */
    f32 unk30;        /* 0x30 */
    f32 scale;        /* 0x34: base scale LinkActorPair passes to AppendTextureKeyframe */
} ActorCode11Config;

extern ActorCode11Config g_actorCode11Config;

void InitActorCode11Config(Actor *a, Actor *b, f32 f, Actor *c, Actor *d, Actor *e, f32 g);

#endif
