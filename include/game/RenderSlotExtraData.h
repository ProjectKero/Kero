#ifndef GAME_RENDERSLOTEXTRADATA_H
#define GAME_RENDERSLOTEXTRADATA_H

#include <dolphin/types.h>
#include "game/ParseResourceBlobAndComputeBounds.h"

/* Actor.extraData's real shape for Actor.type == 4 ("render slot"),
 * allocated via AllocExtraBuffer(actor, 0x180, 0) in
 * game/AllocRenderSlotFromKey.c/game/InitRenderSlotFromTemplate.c (a
 * separate init path from ActorTree.c's own per-type dispatch). Only
 * the fields below are independently confirmed (both source files
 * agree exactly); the rest of the 0x180 bytes are unconfirmed and kept
 * as explicit pad ranges rather than guessed at. */
typedef struct RenderSlotExtraData {
    u8 pad00[0x18];
    f32 scale;       /* 0x18: default kRenderSlotDefaultScale, mirrored at 0xC4 */
    u8 pad1C[0xA4];
    s32 sentinel;    /* 0xC0: always -1 */
    f32 scaleMirror; /* 0xC4: same value as 0x18 */
    u8 padC8[0x8];
    ParsedBlobHeader *link; /* 0xD0: the slot's model */
    u8 padD4[0x8];
    void *vertexBuffer; /* 0xDC: AllocShapeVertexBuffer(link), only set when link != NULL */
    u16 unkE0;       /* 0xE0: copied from link->firstTexIndex */
    u16 unkE2;       /* 0xE2: copied from link->firstTexBindingIndex */
    u8 padE4[0x9C];
} RenderSlotExtraData;

#endif
