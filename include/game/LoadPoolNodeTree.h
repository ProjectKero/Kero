#ifndef _GAME_LOADPOOLNODETREE
#define _GAME_LOADPOOLNODETREE

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/StreamBuffer.h"
#include "game/CloseStreamBufferSlot.h"
#include "game/OpenDvdAudioStream.h"
#include "game/SeekStreamBufferSlot.h"

struct ActorPool;

/* PoolNodeInitRecord::flags bit: the node is a branch (its type becomes
 * 2) rather than a leaf (3). Never copied into the node's own flags. */
#define POOL_NODE_INIT_BRANCH 0x8000

/**
 * One node of a course's pool-node tree, as stored in the course .db file
 * (0x44 bytes each). Records are in depth-first order: `depth` says how far
 * below the root the node sits, so a deeper record starts a new child list
 * under the previous record and a shallower one climbs back up.
 */
typedef struct PoolNodeInitRecord {
    /* +0x00 */ u16 shapeIndex : 12; /* shape-table index, before the loaded-course bias */
    /* +0x00 */ u16 depth : 4;
    /* +0x02 */ u16 flags;           /* Actor::flags, plus POOL_NODE_INIT_BRANCH */
    /* +0x04 */ s16 eventIndex;      /* Actor::eventIndex; negative for none */
    /* +0x06 */ u16 actorSlot;       /* 1-based g_actorTable slot, 0 for none */
    /* +0x08 */ Vec pos;
    /* +0x14 */ Vec basis[3];        /* orientation basis rows */
    /* +0x38 */ Vec scale;
} PoolNodeInitRecord; /* size 0x44 */

Actor *LoadPoolNodeTree(struct ActorPool *actorPool, StreamBuffer *stream, s32 count, PoolNodeInitRecord *records, u32 size, u32 shapeIndexBias);

#endif
