#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AppendS32RingBufferEntry.h"
#include "game/StoreIndexedRingEntryAndField.h"


extern f32 lbl_80263DB8[4]; /* real .bss object, size 0x10, real type confirmed via symbols.txt's own data:float detection - see game/DolphinRuntimeState.c's own declaration */

/**
 * @note Address: 0x80074144
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Appends `b` into a real 256-entry s32 ring buffer at `a`'s own `+0x74`
 * substruct's `+0x230` (indexed by a free-running byte counter at that
 * substruct's own `+0x22C`), then advances the counter.
 *
 * Each table is indexed from a base that already has its offset added,
 * `((T *) (sub + off))[index]`, which is what gives retail's add then
 * displacement store; `*(T *) (sub + index * size + off)` gives an indexed store.
 */
void AppendS32RingBufferEntry(s32 a, s32 b) {
    s32 index;
    u8 *sub = *(u8 **) ((u8 *) a + 0x74);

    index = sub[0x22C];
    sub[0x22C] = index + 1;
    ((s32 *) (sub + 0x230))[index & 0xFF] = b;
}

/**
 * @note Address: 0x80074164
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Stores `c`
 * into the shared lbl_80263DB8 float table at index `b`, and stores
 * `d+1` (truncated to a byte) into `a->0x74`'s own object at byte
 * offset `b+0x248`. Real object/field shapes otherwise unconfirmed -
 * part of a large batch-mined "forward 4 values to a 4-arg target"
 * opcode cluster (see this file's sole real caller, game/
 * ActorEventHandlerCluster_8002E934.c) whose targets are mostly not
 * independently landed/verified.
 *
 * Each table is indexed from a base that already has its offset added,
 * `((T *) (sub + off))[index]`, which is what gives retail's add then
 * displacement store; `*(T *) (sub + index * size + off)` gives an indexed store.
 */
void StoreIndexedRingEntryAndField(s32 a, s32 b, f32 c, s32 d) {
    u8 *obj = *(u8 **) ((u8 *) a + 0x74);
    lbl_80263DB8[b] = c;
    ((u8 *) (obj + 0x248))[b] = (u8) (d + 1);
}

#include "game/fn_80074188.h"

/**
 * @note Address: 0x80074188
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Each table is indexed from a base that already has its offset added,
 * `((T *) (sub + off))[index]`, which is what gives retail's add then
 * displacement store; `*(T *) (sub + index * size + off)` gives an indexed store.
 */
void fn_80074188(s32 a, Vec *b, f32 c) {
    u8 *sub = *(u8 **) ((u8 *) a + 0x74);

    ((Vec *) (sub + 0xC0))[sub[0x39]].x = b->x;
    ((Vec *) (sub + 0xC0))[sub[0x39]].y = b->y;
    ((Vec *) (sub + 0xC0))[sub[0x39]].z = b->z;
    ((f32 *) (sub + 0x1D4))[sub[0x39]] = c;

    sub[0x39] = sub[0x39] + 1;
}

#include "game/fn_800741E8.h"

/**
 * @note Address: 0x800741E8
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Each table is indexed from a base that already has its offset added,
 * `((T *) (sub + off))[index]`, which is what gives retail's add then
 * displacement store; `*(T *) (sub + index * size + off)` gives an indexed store.
 */
void fn_800741E8(s32 a, Vec *b, f32 c) {
    u8 *sub = *(u8 **) ((u8 *) a + 0x74);

    ((Vec *) (sub + 0x48))[sub[0x38]].x = b->x;
    ((Vec *) (sub + 0x48))[sub[0x38]].y = b->y;
    ((Vec *) (sub + 0x48))[sub[0x38]].z = b->z;
    ((f32 *) (sub + 0x1B0))[sub[0x38]] = c;

    sub[0x38] = sub[0x38] + 1;
}
