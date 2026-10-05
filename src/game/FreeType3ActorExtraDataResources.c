#include <dolphin/types.h>
#include "doom/z_zone.h"
#include "game/Actor.h"
#include "game/AllocExtraBuffer.h"
#include "game/AllocSpawnRangesFromTemplate.h"
#include "game/FreeType3ActorExtraDataResources.h"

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

/* The script resource AllocSpawnRangesFromTemplate reads. */
typedef struct SpawnRangeTemplate {
    s32 templateId; /* 0x00 */
    f32 min[6];     /* 0x04 */
    f32 max[6];     /* 0x1C */
} SpawnRangeTemplate;

/**
 * @note Address: 0x800638D4
 * @note Size: 0x78
 * @note Match: 100% (fuzzy)
 *
 * Walks an actor pool-node list starting at `actor` (+0x4 next
 * sibling, +0x10 flags, +0x16 type byte). For each node whose type is
 * 3 and whose flags word has neither of bits 0x40/0x80 set, frees its
 * extra-data buffer's (+0x74) own +0x34 resource pointer via
 * Z_Free if non-NULL, then zeroes it.
 */
void FreeType3ActorExtraDataResources(void *actor) {
    Actor *node = actor;

    do {
        if (node->type == 3 && !(node->flags & 0xC0)) {
            /* the +0x34 heap pointer of whichever extra data the node has */
            void *extraData = node->extraData;
            if (*(u32 *) ((u8 *) extraData + 0x34) != 0) {
                Z_Free(*(void **) ((u8 *) extraData + 0x34));
                *(u32 *) ((u8 *) extraData + 0x34) = 0;
            }
        }
        node = node->next;
    } while (node != NULL);
}

/**
 * @note Address: 0x8006394C
 * @note Size: 0xBC
 * @note Match: 100% (fuzzy)
 *
 * Allocates a 0x38-byte "extra buffer" on `node` via AllocExtraBuffer
 * and populates it from `template`: builds 6 (min,max) range pairs by
 * zipping 2 separate runs of 6 consecutive floats from `template`
 * (+0x4..+0x18 as every range's min, +0x1C..+0x30 as every range's
 * max), plus `dst->templateId = template->0x0` and `dst->unk34 = 0`.
 * Stores the new buffer at `node->0x74` on success; does nothing if
 * allocation fails.
 */
void AllocSpawnRangesFromTemplate(void *node, void *tmpl) {
    SpawnRanges *dst = (SpawnRanges *) AllocExtraBuffer(node, 0x38, 0);
    SpawnRangeTemplate *src = tmpl;

    if (dst != NULL) {
        dst->templateId = src->templateId;
        dst->ranges[0].min = src->min[0];
        dst->ranges[1].min = src->min[1];
        dst->ranges[2].min = src->min[2];
        dst->ranges[3].min = src->min[3];
        dst->ranges[4].min = src->min[4];
        dst->ranges[5].min = src->min[5];
        dst->ranges[0].max = src->max[0];
        dst->ranges[1].max = src->max[1];
        dst->ranges[2].max = src->max[2];
        dst->ranges[3].max = src->max[3];
        dst->ranges[4].max = src->max[4];
        dst->ranges[5].max = src->max[5];
        dst->unk34 = 0;
        ((Actor *) node)->extraData = dst;
    }
}
