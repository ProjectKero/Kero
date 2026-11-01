#include <dolphin/types.h>
#include <stddef.h>

#include "doom/z_zone.h"
#include "game/Actor.h"
#include "game/AllocExtraBuffer.h"
#include "game/FreeCodedActorExtraDataResources.h"

/* Not a transform matrix: the destination's 12 floats are written in min,max
 * pairs (dst[2k]/dst[2k+1] for k=0..5), zipped from 2 separate runs of 6
 * consecutive floats in `template` (+0x4..+0x18, then +0x1C..+0x30) - a
 * "6 properties, each with a (min,max) range" table. */
typedef struct MinMaxPair {
    f32 min;
    f32 max;
} MinMaxPair;

/* The 0x38-byte buffer AllocExtraBuffer(node, 0x38, 0) returns. */
typedef struct SpawnRanges {
    MinMaxPair ranges[6];
    s32 templateId; /* = template->0x0 */
    void *resource; /* a heap block freed with the node; null when allocated */
} SpawnRanges;

/* The script resource AllocSpawnRangesFromTemplate reads. */
typedef struct SpawnRangeTemplate {
    s32 templateId; /* 0x00 */
    f32 min[6];     /* 0x04 */
    f32 max[6];     /* 0x1C */
} SpawnRangeTemplate;

/**
 * @note Address: 0x8006394C
 * @note Size: 0xBC
 * @note Match: 100%
 *
 * Allocates a 0x38-byte "extra buffer" on `node` via AllocExtraBuffer
 * and populates it from `tmpl`: builds 6 (min,max) range pairs by
 * zipping 2 separate runs of 6 consecutive floats from `tmpl`
 * (+0x4..+0x18 as every range's min, +0x1C..+0x30 as every range's
 * max), plus `dst->templateId = tmpl->0x0` and a null `dst->resource`.
 * Stores the new buffer at `node->0x74` on success; does nothing if
 * allocation fails.
 */
void AllocSpawnRangesFromTemplate(Actor *node, SpawnRangeTemplate *tmpl) {
    SpawnRanges *dst = AllocExtraBuffer(node, 0x38, 0);

    if (dst != NULL) {
        dst->templateId = tmpl->templateId;
        dst->ranges[0].min = tmpl->min[0];
        dst->ranges[1].min = tmpl->min[1];
        dst->ranges[2].min = tmpl->min[2];
        dst->ranges[3].min = tmpl->min[3];
        dst->ranges[4].min = tmpl->min[4];
        dst->ranges[5].min = tmpl->min[5];
        dst->ranges[0].max = tmpl->max[0];
        dst->ranges[1].max = tmpl->max[1];
        dst->ranges[2].max = tmpl->max[2];
        dst->ranges[3].max = tmpl->max[3];
        dst->ranges[4].max = tmpl->max[4];
        dst->ranges[5].max = tmpl->max[5];
        dst->resource = NULL;
        node->extraData = dst;
    }
}

/**
 * @note Address: 0x800638D4
 * @note Size: 0x78
 * @note Match: 100%
 *
 * Walks the sibling list starting at `node`. For each shape node that is
 * neither a face nor hidden, frees the heap resource its spawn ranges hold
 * (if any) and clears it. Used by ResetScene on the queued spawn lists.
 */
void FreeCodedActorExtraDataResources(Actor *node) {

    do {
        if (node->type == ACTOR_TYPE_SHAPE && !(node->flags & (ACTOR_FLAG_FACE | ACTOR_FLAG_HIDDEN))) {
            SpawnRanges *ranges = node->extraData;

            if (ranges->resource != NULL) {
                Z_Free(ranges->resource);
                ranges->resource = NULL;
            }
        }
        node = node->next;
    } while (node != NULL);
}
