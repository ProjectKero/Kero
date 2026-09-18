#ifndef GAME_TRACKEDOBJ_H
#define GAME_TRACKEDOBJ_H

#include <dolphin/types.h>

/* ActorManager.trackedObj's real pointee - a separate 0xC0-byte heap
 * object (GameHeapAlloc(0xC0), confirmed via game/fn_8013B24C.c's own
 * constructor disasm), NOT embedded in ActorManager itself. Real name
 * still unconfirmed (working name only) - fields confirmed so far come
 * from game/fn_8013AFCC.c (+0x24), game/GetActorManagerVec3Field.c/
 * game/OpSetActorManagerVec3Field.c (+0x78/+0x7c/+0x80), and this
 * object's own destructor game/fn_8013AFD4.c (+0x27/+0x50/+0x54..+0x64/
 * +0x68/+0xB4/+0xB8). Everything else is unconfirmed and kept as
 * explicit pad. Working hypothesis (not confirmed): a shared
 * tracked-entity HUD marker manager - the 5 message-texture-cache-slot
 * indices would back up to 5 simultaneously-displayed on-screen labels/
 * icons, the Vec3 a world-space placement position, and the 2 heap
 * buffers dynamically-sized layout/geometry data for whatever's drawn.
 * The constructor/setup functions (game/fn_8013B24C.c/fn_8013B0A4.c/
 * fn_8013A4D4.c) are the next step to confirm or kill this theory. */
typedef struct TrackedObj {
    u8 pad00[0x24];
    s8 unk24;          /* 0x24: flag byte, game/fn_8013AFCC.c */
    u8 pad25[0x2];
    u8 unk27;          /* 0x27: flag byte, reset to 0 in the destructor */
    u8 pad28[0x28];
    s32 unk50;         /* 0x50: reset to 0 in the destructor */
    s32 texCacheSlots[5]; /* 0x54..0x64: GetMessageTexCacheSlot indices, sentinel -1 =
                            * unused - confirmed a real array (not 5 distinct fields) by
                            * game/fn_8013AFD4.c's own +=4 byte-stride loop over them */
    s32 unk68;         /* 0x68: reset to -1 in the destructor */
    u8 pad6c[0xC];
    f32 posX;          /* 0x78 */
    f32 posY;          /* 0x7C */
    f32 posZ;          /* 0x80: Vec3, reset to 0,0,0 in the destructor - confirmed real
                         * via game/GetActorManagerVec3Field.c/OpSetActorManagerVec3Field.c */
    u8 pad84[0x30];
    void *buffer0;     /* 0xB4: heap-allocated, freed in the destructor */
    void *buffer1;     /* 0xB8: heap-allocated, freed in the destructor */
    u8 padbc[0x4];
} TrackedObj; /* size 0xC0 */

#endif
