#include <dolphin/types.h>
#include "game/sweep_data/fn_80022934.h"
#include "game/sweep_data/fn_80022B8C.h"
#include "game/sweep_data/fn_8002F8D8.h"
#include "game/sweep_data/fn_8003E518.h"
#include "game/sweep_data/fn_80052798.h"
#include "game/sweep_data/fn_800CC2D4.h"
#include "game/fn_80022718.h"
#include "game/fn_8002299C.h"

/* Physically split out of game/GameStates.c (2026-09-24) so this
 * file's own .data claim could start exactly at 0x80166494,
 * leaving the jumptable_80166478 sub-range (0x80166478-0x80166494)
 * free for game/SetActorReactionKindAndSwitchAnim.c to claim - see
 * that file's own top comment. dtk's link-order resolver refuses a
 * single file's .data claim to be split by ANOTHER file's claim
 * landing in the middle of it ("Cyclic dependency encountered while
 * resolving link order"), so the sandwiched middle range genuinely
 * needs its OWN file, with the surrounding range's owner physically
 * split at the cut point too - see kero_data_graduation_link_order_constraint
 * memory. */

extern void MaybeCheckObjectTrigger(void);
extern void DispatchActorMovementState(void);
extern void fn_800224DC(void);
extern void fn_80022848(void);
extern void fn_80022850(void);

u32 gap_05_80166494_data[1] = {
    0x00000000,
};

void *jumptable_80166498[34] = {
    (void*)((u8*)DispatchActorMovementState + 0x1e4),
    (void*)((u8*)DispatchActorMovementState + 0x5b8),
    (void*)((u8*)DispatchActorMovementState + 0x5d0),
    (void*)((u8*)DispatchActorMovementState + 0x238),
    (void*)((u8*)DispatchActorMovementState + 0x1e4),
    (void*)((u8*)DispatchActorMovementState + 0x5d8),
    (void*)((u8*)DispatchActorMovementState + 0x268),
    (void*)((u8*)DispatchActorMovementState + 0x794),
    (void*)((u8*)DispatchActorMovementState + 0xa84),
    (void*)((u8*)DispatchActorMovementState + 0x220),
    (void*)((u8*)DispatchActorMovementState + 0x228),
    (void*)((u8*)DispatchActorMovementState + 0x230),
    (void*)((u8*)DispatchActorMovementState + 0x240),
    (void*)((u8*)DispatchActorMovementState + 0x240),
    (void*)((u8*)DispatchActorMovementState + 0x254),
    (void*)((u8*)DispatchActorMovementState + 0x254),
    (void*)((u8*)DispatchActorMovementState + 0x28c),
    (void*)((u8*)DispatchActorMovementState + 0x57c),
    (void*)((u8*)DispatchActorMovementState + 0x584),
    (void*)((u8*)DispatchActorMovementState + 0x58c),
    (void*)((u8*)DispatchActorMovementState + 0x594),
    (void*)((u8*)DispatchActorMovementState + 0x594),
    (void*)((u8*)DispatchActorMovementState + 0x5a8),
    (void*)((u8*)DispatchActorMovementState + 0x5b0),
    (void*)((u8*)DispatchActorMovementState + 0x778),
    (void*)((u8*)DispatchActorMovementState + 0x284),
    (void*)((u8*)DispatchActorMovementState + 0x780),
    (void*)((u8*)DispatchActorMovementState + 0x79c),
    (void*)((u8*)DispatchActorMovementState + 0x7a4),
    (void*)((u8*)DispatchActorMovementState + 0x780),
    (void*)((u8*)DispatchActorMovementState + 0xa84),
    (void*)((u8*)DispatchActorMovementState + 0x27c),
    (void*)((u8*)DispatchActorMovementState + 0x268),
    (void*)((u8*)DispatchActorMovementState + 0x7ac),
};

void *jumptable_80166520[34] = {
    (void*)((u8*)fn_800224DC + 0x78),
    (void*)((u8*)fn_800224DC + 0x1dc),
    (void*)((u8*)fn_800224DC + 0x1d8),
    (void*)((u8*)fn_800224DC + 0x1cc),
    (void*)((u8*)fn_800224DC + 0x78),
    (void*)((u8*)fn_800224DC + 0x1f0),
    (void*)((u8*)fn_800224DC + 0x70),
    (void*)((u8*)fn_800224DC + 0x1f0),
    (void*)((u8*)fn_800224DC + 0xb0),
    (void*)((u8*)fn_800224DC + 0x80),
    (void*)((u8*)fn_800224DC + 0x124),
    (void*)((u8*)fn_800224DC + 0x10c),
    (void*)((u8*)fn_800224DC + 0xa0),
    (void*)((u8*)fn_800224DC + 0xa8),
    (void*)((u8*)fn_800224DC + 0xf4),
    (void*)((u8*)fn_800224DC + 0xdc),
    (void*)((u8*)fn_800224DC + 0x15c),
    (void*)((u8*)fn_800224DC + 0x168),
    (void*)((u8*)fn_800224DC + 0x17c),
    (void*)((u8*)fn_800224DC + 0x184),
    (void*)((u8*)fn_800224DC + 0x190),
    (void*)((u8*)fn_800224DC + 0x1a0),
    (void*)((u8*)fn_800224DC + 0x1b8),
    (void*)((u8*)fn_800224DC + 0x1c0),
    (void*)((u8*)fn_800224DC + 0x78),
    (void*)((u8*)fn_800224DC + 0x14c),
    (void*)((u8*)fn_800224DC + 0x154),
    (void*)((u8*)fn_800224DC + 0x154),
    (void*)((u8*)fn_800224DC + 0x154),
    (void*)((u8*)fn_800224DC + 0x154),
    (void*)((u8*)fn_800224DC + 0xb0),
    (void*)((u8*)fn_800224DC + 0x78),
    (void*)((u8*)fn_800224DC + 0x70),
    (void*)((u8*)fn_800224DC + 0x1e8),
};

void *lbl_801665A8[13] = {
    (void*)0x00000000,
    (void*)fn_80022850,
    (void*)fn_80022848,
    (void*)fn_80022B8C,
    (void*)fn_8002299C,
    (void*)fn_80022934,
    (void*)0x00000000,
    (void*)fn_8002F8D8,
    (void*)0x00000000,
    (void*)fn_80052798,
    (void*)MaybeCheckObjectTrigger,
    (void*)fn_8003E518,
    (void*)fn_800CC2D4,
};

void *jumptable_801665DC[14] = {
    (void*)((u8*)fn_80022718 + 0x94),
    (void*)((u8*)fn_80022718 + 0x94),
    (void*)((u8*)fn_80022718 + 0x44),
    (void*)((u8*)fn_80022718 + 0x50),
    (void*)((u8*)fn_80022718 + 0x44),
    (void*)((u8*)fn_80022718 + 0x5c),
    (void*)((u8*)fn_80022718 + 0x5c),
    (void*)((u8*)fn_80022718 + 0x94),
    (void*)((u8*)fn_80022718 + 0x5c),
    (void*)((u8*)fn_80022718 + 0x50),
    (void*)((u8*)fn_80022718 + 0x5c),
    (void*)((u8*)fn_80022718 + 0x5c),
    (void*)((u8*)fn_80022718 + 0x50),
    (void*)((u8*)fn_80022718 + 0x5c),
};

void *jumptable_80166614[16] = {
    (void*)((u8*)fn_80022B8C + 0xf4),
    (void*)((u8*)fn_80022B8C + 0x54),
    (void*)((u8*)fn_80022B8C + 0x74),
    (void*)((u8*)fn_80022B8C + 0x84),
    (void*)((u8*)fn_80022B8C + 0xf4),
    (void*)((u8*)fn_80022B8C + 0x84),
    (void*)((u8*)fn_80022B8C + 0xa0),
    (void*)((u8*)fn_80022B8C + 0xa0),
    (void*)((u8*)fn_80022B8C + 0xa8),
    (void*)((u8*)fn_80022B8C + 0xb8),
    (void*)((u8*)fn_80022B8C + 0xc8),
    (void*)((u8*)fn_80022B8C + 0xd8),
    (void*)((u8*)fn_80022B8C + 0xe8),
    (void*)((u8*)fn_80022B8C + 0x64),
    (void*)((u8*)fn_80022B8C + 0x54),
    (void*)((u8*)fn_80022B8C + 0x64),
};

u32 gap_05_80166654_data[1] = {
    0x00000000,
};
