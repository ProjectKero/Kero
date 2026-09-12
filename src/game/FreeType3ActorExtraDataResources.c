#include <dolphin/types.h>
#include "game/GameHeap.h"
#include "game/AllocExtraBuffer.h"
#include "game/AllocSpawnRangesFromTemplate.h"

/* NOT a transform matrix, despite the old m2c-derived name this function
 * still carries: the destination's 12 floats are written in min,max
 * pairs (dst[2k]/dst[2k+1] for k=0..5), zipped from 2 SEPARATE runs of 6
 * consecutive floats in `template` (+0x4..+0x18, then +0x1C..+0x30) - the
 * shape of a "6 properties, each with a (min,max) range" table, not a
 * row-major matrix (confirmed structurally by the read order itself; the
 * real per-range meaning, e.g. position/rotation, is not confirmed). */
typedef struct MinMaxPair {
    f32 min;
    f32 max;
} MinMaxPair;

/* Real 0x38-byte layout of the buffer AllocExtraBuffer(node, 0x38, 0)
 * returns (exact size match, not a guess). */
typedef struct SpawnRanges {
    MinMaxPair ranges[6];
    s32 templateId; /* = template->0x0 */
    u32 unk34;      /* always zeroed */
} SpawnRanges;

/**
 * @note Address: 0x800638D4
 * @note Size: 0x78
 *
 * Walks an actor pool-node list starting at `actor` (same node shape as
 * game/PoolNodeList.c/game/AllocActor.c: +0x4 next sibling, +0x10 flags,
 * +0x16 type byte). For each node whose type is 3 and whose flags word
 * has neither of bits 0x40/0x80 set, frees its extra-data buffer's
 * (+0x74) own +0x34 resource pointer via GameHeapFree if non-NULL, then
 * zeroes it - the standard "GameHeapFree(ptr); ptr = 0;" idiom (see
 * include/game/GameHeap.h). Real struct/field names beyond the ones
 * already confirmed by the sibling files above are unconfirmed.
 *
 * TRUE 100% - confirmed via raw_bytes_match, 0/30 instructions differ.
 */
void MaybeFreeType3ActorExtraDataResources(void *actor) {
    void *node = actor;

    do {
        if (*(u8 *) ((u8 *) node + 0x16) == 3 && !(*(s32 *) ((u8 *) node + 0x10) & 0xC0)) {
            void *extraData = *(void **) ((u8 *) node + 0x74);
            if (*(u32 *) ((u8 *) extraData + 0x34) != 0) {
                GameHeapFree(*(void **) ((u8 *) extraData + 0x34));
                *(u32 *) ((u8 *) extraData + 0x34) = 0;
            }
        }
        node = *(void **) ((u8 *) node + 4);
    } while (node != NULL);
}

/**
 * @note Address: 0x8006394C
 * @note Size: 0xBC
 *
 * Allocates a 0x38-byte "extra buffer" on `node` (via AllocExtraBuffer
 * - real 3-arg call confirmed via disasm: `node`, this function's own
 * 1st param, is still live in r3 at the call site, a K&R dead-register
 * case m2c's own decompile missed) and populates it from `template`
 * (whose real pointer type was previously assumed to be a plain `s32`
 * at every call site - a real bug, since it's genuinely a struct
 * pointer, not an integer). Builds 6 (min,max) range pairs by zipping 2
 * separate runs of 6 consecutive floats from `template` (+0x4..+0x18 as
 * every range's min, +0x1C..+0x30 as every range's max - see
 * SpawnRanges' own comment; NOT a transform matrix despite this
 * function's own m2c-derived name, kept for now since the real per-range
 * meaning, e.g. position/rotation, isn't confirmed), plus
 * `dst->templateId = template->0x0` and `dst->unk34 = 0`. Stores the
 * new buffer at `node->0x74` (the same "extra buffer" slot
 * game/AllocExtraBuffer.c's own callers use) on success; does nothing
 * if allocation fails. Confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_8006312C_text.s). Called from
 * game/ActorSpawnQueue.c/ActorSpawnQueueB.c, both passing
 * `ResolveRelOffsetEntry(...) + 4` as `template` - i.e. a resolved
 * table-entry address, offset by 4 (skipping its own leading field).
 * Address-contiguous with MaybeFreeType3ActorExtraDataResources above,
 * fused into this file. TRUE 100%, confirmed via raw_bytes_match.
 */
void AllocSpawnRangesFromTemplate(void *node, void *tmpl) {
    SpawnRanges *dst = (SpawnRanges *) AllocExtraBuffer(node, 0x38, 0);
    u8 *src = (u8 *) tmpl;

    if (dst != NULL) {
        dst->templateId = *(s32 *) (src + 0x0);
        dst->ranges[0].min = *(f32 *) (src + 0x4);
        dst->ranges[1].min = *(f32 *) (src + 0x8);
        dst->ranges[2].min = *(f32 *) (src + 0xC);
        dst->ranges[3].min = *(f32 *) (src + 0x10);
        dst->ranges[4].min = *(f32 *) (src + 0x14);
        dst->ranges[5].min = *(f32 *) (src + 0x18);
        dst->ranges[0].max = *(f32 *) (src + 0x1C);
        dst->ranges[1].max = *(f32 *) (src + 0x20);
        dst->ranges[2].max = *(f32 *) (src + 0x24);
        dst->ranges[3].max = *(f32 *) (src + 0x28);
        dst->ranges[4].max = *(f32 *) (src + 0x2C);
        dst->ranges[5].max = *(f32 *) (src + 0x30);
        dst->unk34 = 0;
        *(void **) ((u8 *) node + 0x74) = dst;
    }
}
