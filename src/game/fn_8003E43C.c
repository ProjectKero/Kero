#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/fn_8003E43C.h"
#include "game/sweep_data/fn_8003E518.h"
#include "game/fn_80062350.h"
#include "game/CompareAndTriggerHeight.h"
#include "game/fn_80037204.h"
#include "game/ResetActorCounterByte0x1D.h"
#include "game/CheckAndMarkSlotFlag.h"
#include "game/SetLevelSlotStateByteAndFlag.h"
#include "game/ActorCounterByte0x1E_2.h"

/* Not yet decompiled elsewhere. Each is a hit handler taking the same
 * (target, mover, moverPos) that fn_8003E43C forwards to it untouched. */
extern s32 fn_80085AD4(void *target, void *mover, void *moverPos);
extern s32 fn_80053664(void *target, void *mover, void *moverPos);
extern s32 fn_8004ED54(void *target, void *mover, void *moverPos);
extern s32 fn_8004EAE8(void *target, void *mover, void *moverPos);
extern s32 fn_80052F14(void *target, void *mover, void *moverPos);
extern s32 fn_800676A8(void *target, void *mover, void *moverPos);
extern s32 fn_80078C4C(void *target, void *mover, void *moverPos);
extern s32 fn_80076B48(void);
extern s32 fn_80076994(void *target, void *mover, void *moverPos);
extern s32 fn_800867B0(void *target, void *mover, void *moverPos);
extern s32 fn_80087B0C(void *target, void *mover, void *moverPos);
extern s32 fn_8008EBF0(void *target, void *mover, void *moverPos);

/**
 * @note Address: 0x8003E43C
 * @note Size: 0xDC
 * @note Match: 100.00% (fuzzy)
 *
 * Runs the hit handler for `target`, a node a moving actor (`mover`) ran
 * into; `moverPos` is the mover's position (its +0x38) or a probe
 * position. Every movement state calls this as
 * `fn_8003E43C(hitNode, self, self + 0x38)`.
 *
 * Dispatches on `target->subtype` through a 67-slot jump table (most
 * slots return 0) and tail-calls the mapped handler with the same three
 * arguments, which pass through in r3-r5 without being touched. Two case
 * groups share a handler: 0x1F/0x42 call fn_80062350 and 0x28/0x2C call
 * fn_80078C4C.
 *
 * Case bodies are declared in the order of their code addresses in
 * retail, not in case-value order, to reproduce retail's layout.
 *
 * This file claims the .data range from its own jump table (0x80167EC0)
 * through fn_8003E518's jump table (0x80167FCC-0x801680D8), kept here to
 * avoid a dtk link-order cycle with game/sweep_data/sweep_data_80167448_2.c.
 */
s32 fn_8003E43C(Actor *target, void *mover, void *moverPos) {
    switch (target->subtype) {
    case 2:
        return fn_80085AD4(target, mover, moverPos);
    case 4:
        return fn_80053664(target, mover, moverPos);
    case 0x11:
        return fn_8004ED54(target, mover, moverPos);
    case 0x16:
        return fn_8004EAE8(target, mover, moverPos);
    case 0x13:
        return fn_80052F14(target, mover, moverPos);
    case 7:
        return fn_80037204(target, mover);
    case 9:
        return MaybeResetActorCounterByte0x1DToOne(target);
    case 0xC:
        return MaybeCheckAndMarkSlotFlag(target, mover, moverPos);
    case 0x12:
        return SetLevelSlotStateByteAndFlag(target, mover, moverPos);
    case 0x1C:
        return MaybeResetActorCounterByte0x1EToOne_2(target);
    case 0x1F:
    case 0x42:
        return fn_80062350(target);
    case 0x24:
        return fn_800676A8(target, mover, moverPos);
    case 0x25:
        return CompareAndTriggerHeight(target, mover);
    case 0x28:
    case 0x2C:
        return fn_80078C4C(target, mover, moverPos);
    case 0x2E:
        return fn_80076B48();
    case 0x2F:
        return fn_80076994(target, mover, moverPos);
    case 0x35:
        return fn_800867B0(target, mover, moverPos);
    case 0x37:
        return fn_80087B0C(target, mover, moverPos);
    case 0x3A:
        return fn_8008EBF0(target, mover, moverPos);
    default:
        return 0;
    }
}

/* Real jump table for the still-undecompiled fn_8003E518 (a sibling
 * subtype dispatcher at the very next .text address) - physically
 * adjacent to this file's own claimed .data range, kept here rather
 * than in game/sweep_data/sweep_data_80167448_2.c to avoid that
 * file's own .data claim having to interleave with this one (a real
 * dtk link-order cycle otherwise). Belongs to fn_8003E518, not to
 * this file's own logic. */
void *jumptable_80167FCC[67] = {
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x30),
    (void*)((u8*)fn_8003E518 + 0x38),
    (void*)((u8*)fn_8003E518 + 0x48),
    (void*)((u8*)fn_8003E518 + 0x50),
    (void*)((u8*)fn_8003E518 + 0x58),
    (void*)((u8*)fn_8003E518 + 0x60),
    (void*)((u8*)fn_8003E518 + 0x68),
    (void*)((u8*)fn_8003E518 + 0x70),
    (void*)((u8*)fn_8003E518 + 0x78),
    (void*)((u8*)fn_8003E518 + 0x80),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x88),
    (void*)((u8*)fn_8003E518 + 0x98),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x90),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0xa0),
    (void*)((u8*)fn_8003E518 + 0xa8),
    (void*)((u8*)fn_8003E518 + 0x40),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0xb0),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0xb8),
    (void*)((u8*)fn_8003E518 + 0xc0),
    (void*)((u8*)fn_8003E518 + 0xc8),
    (void*)((u8*)fn_8003E518 + 0xd0),
    (void*)((u8*)fn_8003E518 + 0xd8),
    (void*)((u8*)fn_8003E518 + 0xe0),
    (void*)((u8*)fn_8003E518 + 0xe8),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0xd0),
    (void*)((u8*)fn_8003E518 + 0xf0),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x108),
    (void*)((u8*)fn_8003E518 + 0xf8),
    (void*)((u8*)fn_8003E518 + 0x100),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x120),
    (void*)((u8*)fn_8003E518 + 0x118),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x130),
    (void*)((u8*)fn_8003E518 + 0x138),
    (void*)((u8*)fn_8003E518 + 0x128),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x140),
    (void*)((u8*)fn_8003E518 + 0x148),
    (void*)((u8*)fn_8003E518 + 0x150),
    (void*)((u8*)fn_8003E518 + 0x158),
    (void*)((u8*)fn_8003E518 + 0x160),
    (void*)((u8*)fn_8003E518 + 0x168),
    (void*)((u8*)fn_8003E518 + 0x170),
    (void*)((u8*)fn_8003E518 + 0x178),
    (void*)((u8*)fn_8003E518 + 0x110),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x18c),
    (void*)((u8*)fn_8003E518 + 0x180),
    (void*)((u8*)fn_8003E518 + 0x188),
    (void*)((u8*)fn_8003E518 + 0xd0),
};
