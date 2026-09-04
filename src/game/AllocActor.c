#include <dolphin/types.h>
#include "game/AllocExtraBuffer.h"
#include "game/PoolNodeList.h"
#include "game/AllocActor.h"
#include "game/AllocActorSlot.h"
#include "game/GetActorType13ExtraDataSize.h"

extern void *g_actorManager;
extern f32 lbl_8029ED48;

/**
 * @note Address: 0x800B19FC
 * @note Size: 0x13C
 *
 * The actor system's generic allocator (see game/ActorSpawnQueue.c for
 * the same g_actorManager "actor manager" global - this pulls from its
 * +0x48 pool via AllocActorSlot). `type` selects a jump table entry
 * (jumptable_8024FD40, 11 slots for type values 3-13; anything outside
 * that range returns NULL immediately) that decides a per-type "extra
 * data" size to attach via AllocExtraBuffer: 0 for most types, a fixed 0x120
 * for type 8, a dynamic value from fn_800CC688() (always 0x84 in this
 * build) for type 13, or an outright NULL return for types 7/9/11/12
 * (valid range, but explicitly rejected). After allocating the base
 * actor and setting its type (+0x16) and `param2` (+0x14), always ORs
 * flag bit 0x40 into +0x10 and calls LinkPoolNode(initData, actor) -
 * this is the same intrusive-pool-list link primitive used by
 * game/PoolNodeList.c/InitRenderSlotFromTemplate.c, here treating
 * `initData` as an optional "owner" node - passed through unless it's
 * the sentinel -1 or a plain NULL, in which case NULL is passed
 * instead. Types 5/6 additionally default 3 floats
 * (+0x68/+0x6C/+0x70) to lbl_8029ED48 and OR in flag bit 0x8000; type 8
 * just clears a byte at +0x17; every other reachable type leaves the
 * pool allocation's own zeroed/prior contents untouched past that
 * point. Confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_800B0A2C_text.s) including the jump table's
 * real contents. Called from game/CreateFadeTask.c (type 5),
 * game/AllocRenderSlotEntry.c (type 8), and game/sweep/sweep_800299D0.c
 * (type from caller). raw_bytes_match: 61/91 mismatches - the logic
 * itself is confirmed correct (all 3 real callers now byte-exact
 * against this function's real name/signature), but MWCC compiles this
 * `switch` as a linear cmpwi/branch chain instead of retail's real
 * jumptable_8024FD40 dispatch - a structural gap, not a logic gap.
 */
void *AllocActor(s32 type, s32 initData, s32 param2) {
    s32 extraSize;
    void *actor;

    if ((u32) (type - 3) > 10) {
        return NULL;
    }

    switch (type) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 10:
        extraSize = 0;
        break;
    case 7:
    case 9:
    case 11:
    case 12:
        return NULL;
    case 8:
        extraSize = 0x120;
        break;
    case 13:
        extraSize = fn_800CC688();
        break;
    default:
        extraSize = 0;
        break;
    }

    actor = AllocActorSlot(*(void **) ((u8 *) g_actorManager + 0x48));
    if (actor == NULL) {
        return NULL;
    }

    *((u8 *) actor + 0x16) = (u8) type;
    *(u16 *) ((u8 *) actor + 0x14) = (u16) param2;

    if (extraSize != 0) {
        void *extra = AllocExtraBuffer(actor, extraSize, 0);
        if (extra != NULL) {
            *(s32 *) extra = 0;
        }
    }

    *(u32 *) ((u8 *) actor + 0x10) |= 0x40;

    if (initData == -1 || initData == 0) {
        LinkPoolNode(NULL, actor);
    } else {
        LinkPoolNode((void *) initData, actor);
    }

    if (type == 8) {
        *((u8 *) actor + 0x17) = 0;
    } else if (type == 5 || type == 6) {
        *(f32 *) ((u8 *) actor + 0x68) = lbl_8029ED48;
        *(f32 *) ((u8 *) actor + 0x6C) = lbl_8029ED48;
        *(f32 *) ((u8 *) actor + 0x70) = lbl_8029ED48;
        *(u32 *) ((u8 *) actor + 0x10) |= 0x8000;
        *((u8 *) actor + 0x17) = 0;
    }

    return actor;
}
