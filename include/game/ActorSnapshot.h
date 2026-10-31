#ifndef GAME_ACTORSNAPSHOT_H
#define GAME_ACTORSNAPSHOT_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"

/* One 0x40-byte entry of the ring buffer at g_levelData+0x7B0: an animated
 * actor's pose at one moment, kept so it can be put back. */
typedef struct ActorSnapshot {
    u8 pose;         /* +0x00: RenderSlotExtraData::pose */
    u8 animIndex;    /* +0x01 */
    Vec pos;         /* +0x04 */
    Quaternion rot;  /* +0x10: the actor's basis */
    Vec rootPos;     /* +0x20 */
    u32 animTime;    /* +0x2C */
    Vec rootDelta;   /* +0x30 */
    u32 flags;       /* +0x3C: RenderSlotExtraData::flags */
} ActorSnapshot;

#define ACTOR_SNAPSHOT_RING_COUNT 64 /* entries in LevelData.snapshots; a power of two so indices wrap with a mask */
#define ACTOR_SNAPSHOT_RING_MASK (ACTOR_SNAPSHOT_RING_COUNT - 1)

#endif
