#include <dolphin/types.h>
#include "game/ActorCode2AExtraData.h"
#include "game/AppendActorCode2ABox.h"
#include "game/AppendSquaredValueToSecondList.h"
#include "game/AppendSquaredValueToFirstList.h"

extern u8 lbl_80263DEC[0x2C]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 lbl_80263DEC[0x2C]` - address-contiguous right after g_actorCode2ABoxes, but a SEPARATE, independently-declared symbol (dtk's own boundary detection draws the line here) - holds 2 independent counter+f32[4] mini-structures, one each for AppendSquaredValueToFirstList/AppendSquaredValueToSecondList below. game/ActorEventHandlerCluster_8002DC24.c's own OpForwardTwoValuesSwitch1 picks between those 2 functions (passing the SAME 2 arguments to whichever one) based on a caller-side mode switch - confirming they're alternate categories of the same "append b^2" operation, not 2 fields of one shared struct. */

/**
 * @note Address: 0x800748C0
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Adds a box of half extents `halfX`/`halfZ` as entry `index` of box set
 * `table` (g_actorCode2ABoxes) and counts it. Called by the
 * OpForwardSpawnParams8 script op.
 */
void AppendActorCode2ABox(s32 table, s32 index, f32 halfX, f32 halfZ) {
    ActorCode2ABoxes *boxes = &g_actorCode2ABoxes[table];

    boxes->halfX[index] = halfX;
    boxes->halfZ[index] = halfZ;
    boxes->count++;
}

/**
 * @note Address: 0x800748F0
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Confirmed via ground-truth disasm. Category 1 of the shared "append
 * b^2" operation (see this file's own top comment) - own counter+array
 * mini-structure at lbl_80263DEC's own `+0x14`. `a` is unused. Reached
 * via game/ActorEventHandlerCluster_8002DC24.c's own
 * OpForwardTwoValuesSwitch1 (mode 1).
 *
 * The array is indexed from a base with its offset added,
 * `((f32 *) (base + 0x4))[count]`, which is what gives retail's add then
 * displacement store.
 */
void AppendSquaredValueToSecondList(s32 a, f32 b) {
    f32 sq = b * b;
    u8 *base = lbl_80263DEC + 0x14;

    ((f32 *) (base + 0x4))[*(s32 *) base] = sq;
    *(s32 *) base = *(s32 *) base + 1;
}

/**
 * @note Address: 0x80074920
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Category 0 of the shared "append b^2" operation (see this file's own
 * top comment) - own counter+array mini-structure at lbl_80263DEC's own
 * `+0x0`. `a` is unused.
 */
void AppendSquaredValueToFirstList(s32 a, f32 b) {
    u8 *entry = lbl_80263DEC + *(s32 *) lbl_80263DEC * 4;

    *(f32 *) (entry + 0x4) = b * b;
    *(s32 *) lbl_80263DEC = *(s32 *) lbl_80263DEC + 1;
}
