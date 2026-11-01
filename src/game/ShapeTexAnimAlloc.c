#include <dolphin/types.h>
#include <stddef.h>

#include "doom/z_zone.h"
#include "game/Actor.h"
#include "game/AllocExtraBuffer.h"
#include "game/ShapeTexAnimAlloc.h"
#include "game/DrawTimedShapeNode.h"

/* One texture axis's animation parameters, as they appear in the script resource (ShapeTexAnim holds
 * the same six values as pairs, u then v). */
typedef struct TexAnimAxis {
    f32 waveFreq;
    f32 wavePhase;
    f32 waveAmp;
    f32 scrollRate;
    f32 noiseFreq;
    f32 noiseAmp;
} TexAnimAxis;

/* The script resource AllocShapeTexAnimFromTemplate reads: a timed shape node's texture animation. */
typedef struct ShapeTexAnimTemplate {
    s32 texGenMask; /* 0x00 */
    TexAnimAxis u;  /* 0x04 */
    TexAnimAxis v;  /* 0x1C */
} ShapeTexAnimTemplate;

/**
 * @note Address: 0x8006394C
 * @note Size: 0xBC
 * @note Match: 100%
 *
 * Gives timed shape node `node` its texture animation, read from `tmpl`. The
 * jittered texture coordinates are not allocated yet. Does nothing if the
 * allocation fails.
 */
void AllocShapeTexAnimFromTemplate(Actor *node, ShapeTexAnimTemplate *tmpl) {
    ShapeTexAnim *dst = AllocExtraBuffer(node, sizeof(ShapeTexAnim), 0);

    if (dst != NULL) {
        dst->texGenMask = tmpl->texGenMask;
        dst->waveFreq[0] = tmpl->u.waveFreq;
        dst->wavePhase[0] = tmpl->u.wavePhase;
        dst->waveAmp[0] = tmpl->u.waveAmp;
        dst->scrollRate[0] = tmpl->u.scrollRate;
        dst->noiseFreq[0] = tmpl->u.noiseFreq;
        dst->noiseAmp[0] = tmpl->u.noiseAmp;
        dst->waveFreq[1] = tmpl->v.waveFreq;
        dst->wavePhase[1] = tmpl->v.wavePhase;
        dst->waveAmp[1] = tmpl->v.waveAmp;
        dst->scrollRate[1] = tmpl->v.scrollRate;
        dst->noiseFreq[1] = tmpl->v.noiseFreq;
        dst->noiseAmp[1] = tmpl->v.noiseAmp;
        dst->noisyUVs = NULL;
        node->extraData = dst;
    }
}

/**
 * @note Address: 0x800638D4
 * @note Size: 0x78
 * @note Match: 100%
 *
 * Walks the sibling list starting at `node`. For each shape node that is
 * neither a face nor hidden, frees its jittered texture coordinates (if any)
 * and clears them. Used by ResetScene on the queued spawn lists.
 */
void FreeShapeTexAnimNoisyUVs(Actor *node) {

    do {
        if (node->type == ACTOR_TYPE_SHAPE && !(node->flags & (ACTOR_FLAG_FACE | ACTOR_FLAG_HIDDEN))) {
            ShapeTexAnim *anim = node->extraData;

            if (anim->noisyUVs != NULL) {
                Z_Free(anim->noisyUVs);
                anim->noisyUVs = NULL;
            }
        }
        node = node->next;
    } while (node != NULL);
}
