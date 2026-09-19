#ifndef GAME_DEBUGMARKERRECORD_H
#define GAME_DEBUGMARKERRECORD_H

#include <dolphin/types.h>

/* The record fn_80119718 builds/consumes - either a caller-owned buffer
 * (e.g. ActorType13ExtraData's own marker+4 region) or the single shared
 * default instance `lbl_8028D4A0` (.bss, 0x50 bytes) used by every
 * MaybeInvokeMarker-style one-shot call. `next`/`prev` are a real
 * intrusive doubly-linked list (see game/ResetDebugMarkerEventState.c's
 * own list-head lbl_8029C6D8 and game/DebugMarkerEventUtils.c's
 * UnlinkDebugMarkerEventNode) - `next` points away from the list head
 * (toward older entries), `prev` points back toward the head (NULL when
 * this record currently IS the head). Only fields fn_80119718 itself
 * reads/writes are named; `someRef`/`commandList`'s own pointee types are
 * still genuinely unconfirmed - every currently-known caller passes NULL
 * for both. */
typedef struct DebugMarkerRecord {
    struct DebugMarkerRecord *next; /* +0x00 */
    struct DebugMarkerRecord *prev; /* +0x04 */
    void *someRef;    /* +0x08: unconfirmed - checked via ((u8*)someRef)[0x1c] == 0xFF to bail out early when set */
    void *commandList; /* +0x0C: unconfirmed - a count-prefixed array ({u8 count; ...; then count * {u8 kind; u8 pad; u16 value}}), only ever populated via the caller-supplied path */
    s32 flags;        /* +0x10 */
    s32 posX;         /* +0x14: raw word copy of the caller's pos[0], not reinterpreted as float here */
    s32 posY;         /* +0x18 */
    s32 posZ;         /* +0x1C */
    s32 copy0;        /* +0x20 */
    s32 copy1;        /* +0x24 */
    s32 copy2;        /* +0x28 */
    f32 extraFloat;   /* +0x2C */
    f32 volumeParam;  /* +0x30 */
    f32 volumeParam2; /* +0x34 */
    f32 unk38;        /* +0x38 */
    s32 channelHandle; /* +0x3C */
    u32 taggedFlags16; /* +0x40 */
    u16 flags16;      /* +0x44 */
    u8 unk46;
    u8 unk47;
    s32 unk48;
    f32 volumeScale;  /* +0x4C: never written by fn_80119718 itself - only meaningful on the shared default record `lbl_8028D4A0`, which is .bss (zero-initialized); real initializer still unfound */
} DebugMarkerRecord; /* size 0x50, matches lbl_8028D4A0 exactly */

#endif
