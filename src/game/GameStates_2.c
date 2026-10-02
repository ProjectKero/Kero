#include <dolphin/types.h>
#include "game/DispatchActorMovementState.h"
#include "game/sweep_data/StepActorTrailTasks.h"
#include "game/sweep_data/UpdateRenderSlotNode.h"
#include "game/sweep_data/UpdateMotionNode.h"
#include "game/sweep_data/DispatchActorTick.h"
#include "game/sweep_data/fn_80052798.h"
#include "game/sweep_data/TickPositionedSoundEmitter.h"
#include "game/TickCollisionTreeSiblings.h"
#include "game/TickActorTrailPools.h"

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

extern void CheckObjectTrigger(void);
extern void FireActorMovementEvent(void);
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
    (void*)((u8*)FireActorMovementEvent + 0x78),
    (void*)((u8*)FireActorMovementEvent + 0x1dc),
    (void*)((u8*)FireActorMovementEvent + 0x1d8),
    (void*)((u8*)FireActorMovementEvent + 0x1cc),
    (void*)((u8*)FireActorMovementEvent + 0x78),
    (void*)((u8*)FireActorMovementEvent + 0x1f0),
    (void*)((u8*)FireActorMovementEvent + 0x70),
    (void*)((u8*)FireActorMovementEvent + 0x1f0),
    (void*)((u8*)FireActorMovementEvent + 0xb0),
    (void*)((u8*)FireActorMovementEvent + 0x80),
    (void*)((u8*)FireActorMovementEvent + 0x124),
    (void*)((u8*)FireActorMovementEvent + 0x10c),
    (void*)((u8*)FireActorMovementEvent + 0xa0),
    (void*)((u8*)FireActorMovementEvent + 0xa8),
    (void*)((u8*)FireActorMovementEvent + 0xf4),
    (void*)((u8*)FireActorMovementEvent + 0xdc),
    (void*)((u8*)FireActorMovementEvent + 0x15c),
    (void*)((u8*)FireActorMovementEvent + 0x168),
    (void*)((u8*)FireActorMovementEvent + 0x17c),
    (void*)((u8*)FireActorMovementEvent + 0x184),
    (void*)((u8*)FireActorMovementEvent + 0x190),
    (void*)((u8*)FireActorMovementEvent + 0x1a0),
    (void*)((u8*)FireActorMovementEvent + 0x1b8),
    (void*)((u8*)FireActorMovementEvent + 0x1c0),
    (void*)((u8*)FireActorMovementEvent + 0x78),
    (void*)((u8*)FireActorMovementEvent + 0x14c),
    (void*)((u8*)FireActorMovementEvent + 0x154),
    (void*)((u8*)FireActorMovementEvent + 0x154),
    (void*)((u8*)FireActorMovementEvent + 0x154),
    (void*)((u8*)FireActorMovementEvent + 0x154),
    (void*)((u8*)FireActorMovementEvent + 0xb0),
    (void*)((u8*)FireActorMovementEvent + 0x78),
    (void*)((u8*)FireActorMovementEvent + 0x70),
    (void*)((u8*)FireActorMovementEvent + 0x1e8),
};

void *lbl_801665A8[13] = {
    (void*)0x00000000,
    (void*)fn_80022850,
    (void*)fn_80022848,
    (void*)UpdateRenderSlotNode,
    (void*)TickActorTrailPools,
    (void*)StepActorTrailTasks,
    (void*)0x00000000,
    (void*)UpdateMotionNode,
    (void*)0x00000000,
    (void*)fn_80052798,
    (void*)CheckObjectTrigger,
    (void*)DispatchActorTick,
    (void*)TickPositionedSoundEmitter,
};

void *jumptable_801665DC[14] = {
    (void*)((u8*)TickCollisionTreeSiblings + 0x94),
    (void*)((u8*)TickCollisionTreeSiblings + 0x94),
    (void*)((u8*)TickCollisionTreeSiblings + 0x44),
    (void*)((u8*)TickCollisionTreeSiblings + 0x50),
    (void*)((u8*)TickCollisionTreeSiblings + 0x44),
    (void*)((u8*)TickCollisionTreeSiblings + 0x5c),
    (void*)((u8*)TickCollisionTreeSiblings + 0x5c),
    (void*)((u8*)TickCollisionTreeSiblings + 0x94),
    (void*)((u8*)TickCollisionTreeSiblings + 0x5c),
    (void*)((u8*)TickCollisionTreeSiblings + 0x50),
    (void*)((u8*)TickCollisionTreeSiblings + 0x5c),
    (void*)((u8*)TickCollisionTreeSiblings + 0x5c),
    (void*)((u8*)TickCollisionTreeSiblings + 0x50),
    (void*)((u8*)TickCollisionTreeSiblings + 0x5c),
};
