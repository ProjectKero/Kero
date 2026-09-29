#ifndef GAME_ACTORTYPE18EXTRADATA_H
#define GAME_ACTORTYPE18EXTRADATA_H

#include <dolphin/types.h>

/* Actor.extraData of the type set up by fn_80051DF4 (InitCtxSubtypeAndAllocExtraData
 * code 0x12). Only the fields that function writes are named. */
typedef struct ActorType18ExtraData {
    u8 pad00[0x1C];
    u8 unk1C;         /* 0x1C */
    u8 pad1D[2];
    u8 courseGroup;   /* 0x1F: 0-3 by the current course's index, in bands of 4 from 12 */
    u8 pad20[4];
    s32 unk24;        /* 0x24 */
    s32 unk28;        /* 0x28 */
    u8 pad2C[8];
    s32 unk34;        /* 0x34 */
    s32 unk38;        /* 0x38 */
    f32 unk3C;        /* 0x3C */
    f32 unk40;        /* 0x40 */
    u8 pad44[0x5C - 0x44];
    f32 unk5C;        /* 0x5C */
    f32 unk60;        /* 0x60 */
    u8 pad64[4];
    f32 unk68;        /* 0x68 */
    f32 unk6C;        /* 0x6C */
    f32 unk70;        /* 0x70 */
    f32 unk74;        /* 0x74 */
} ActorType18ExtraData;

#endif
