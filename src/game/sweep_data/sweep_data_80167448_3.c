/* The first slice of the former auto_05_80164714_data .data span left
 * after game/InitCtxSubtypeAndAllocExtraData.c and
 * game/WorldHubStateUpdate.c claimed their own ranges; the rest of the
 * span continues in game/sweep_data/sweep_data_80168768.c. */

#include <dolphin/types.h>
#include "game/sweep_data/TickActorCode08.h"

#pragma force_active on

void *jumptable_801684D8[10] = {
    (void*)((u8*)TickActorCode08 + 0x54),
    (void*)((u8*)TickActorCode08 + 0x150),
    (void*)((u8*)TickActorCode08 + 0x230),
    (void*)((u8*)TickActorCode08 + 0x274),
    (void*)((u8*)TickActorCode08 + 0x2b8),
    (void*)((u8*)TickActorCode08 + 0x2fc),
    (void*)((u8*)TickActorCode08 + 0x308),
    (void*)((u8*)TickActorCode08 + 0x388),
    (void*)((u8*)TickActorCode08 + 0x47c),
    (void*)((u8*)TickActorCode08 + 0x564),
};
