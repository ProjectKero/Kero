#ifndef GAME_ACTORTYPE13EXTRADATA_H
#define GAME_ACTORTYPE13EXTRADATA_H

#include <dolphin/types.h>

/* Actor.extraData's real shape for Actor.type == 13, allocated via
 * AllocActor(0xD, ...) -> AllocExtraBuffer(actor, fn_800CC688(), 0)
 * (fn_800CC688 always returns the constant 0x84 in this build). Only
 * game/SpawnActorMarker.c is a confirmed consumer so far - a "debug
 * marker" actor. AllocActor.c itself only zeroes this record's own
 * first s32 word at allocation time (`*(s32*)extra = 0;`), not the
 * whole buffer - every other byte's initial content comes from
 * whatever the pool slot previously held. Most of the record is
 * forwarded untouched as an opaque scratch handle (marker+4) all the
 * way through game/fn_800CD290.c into InvokeDebugMarkerWrapper and the
 * still-undecompiled fn_80119718 - none of them dereference it, so only
 * the 2 fields SpawnActorMarker.c itself writes are named here - the
 * rest is kept as explicit pad, not guessed at. */
typedef struct ActorType13ExtraData {
    s32 unk0;      /* 0x0: zeroed at alloc time; game/SpawnActorMarker.c overwrites with (s32)(lbl_8029F140 * farg0) before spawning */
    u8 pad4[0x5C];
    u8 priority;   /* 0x60: game/SpawnActorMarker.c always sets this to 0x7F just before forwarding to fn_800CD290 */
    u8 pad61[0x23];
} ActorType13ExtraData; /* size 0x84 */

#endif
