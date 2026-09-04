#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

extern void fn_8008699C(s32 value);

/**
 * @note Address: 0x8002D440
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_8008699C instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue31(s32 unused, void *ctx) {
    fn_8008699C(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002D464
 * @note Size: 0x10
 *
 * Event-forwarder: reads g_levelData's own +0xE byte (the current
 * player index) into dest->result. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardCurrentPlayerIndex(ActorEventRecord *dest) {
    dest->result = *(u8 *) ((u8 *) g_levelData + 0xE);
}
