#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/fn_8008699C.h"
#include "game/OpForwardActorInitValue31.h"
#include "game/OpForwardCurrentPlayerIndex.h"


/**
 * @note Address: 0x8002D440
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to fn_8008699C (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue31(ActorEventRecord *unused, void *ctx) {
    fn_8008699C(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D464
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: reads g_levelData's own +0xE byte (the current player
 * index) into dest->result. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpForwardCurrentPlayerIndex(ActorEventRecord *dest, void *stack) {
    dest->result = *(u8 *) ((u8 *) g_levelData + 0xE);
}
