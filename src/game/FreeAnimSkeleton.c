#include <dolphin/types.h>
#include "game/GameHeap.h"
#include "game/AnimSkeleton.h"

/* Indexing the bones through an inline call (not `&bones[i]` in place) is
 * what reproduces retail's register assignment. */
static inline AnimBone *GetAnimBone(AnimBone *bones, s32 index) {
    return bones + index;
}

/**
 * @note Address: 0x8012AC68
 * @note Size: 0xC0
 * @note Match: 100% (fuzzy)
 *
 * Tears down a skeleton BuildAnimSkeleton built: clears every bone and
 * frees the heap-owned bone and track arrays, then zeroes the counts and
 * the pointers into the skeleton data. `tracks` is cleared twice per bone
 * in retail.
 *
 * Callers: game/PoolNodeReleaseHook.c (a render slot model's second
 * skeleton) and game/ResetRenderSlotLookupTable.c (each record-chain
 * node's skeleton).
 */
void FreeAnimSkeleton(AnimSkeleton *skeleton) {
    AnimBone *bone;
    s32 i;

    if (skeleton->bones != NULL) {
        for (i = 0; i < skeleton->boneCount; i++) {
            bone = GetAnimBone(skeleton->bones, i);
            bone->trackCount = 0;
            bone->tracks = NULL;
            bone->childCount = 0;
            bone->parent = NULL;
            bone->children = NULL;
            bone->tracks = NULL;
        }
        GameHeapFree(skeleton->bones);
    }

    if (skeleton->tracks != NULL) {
        GameHeapFree(skeleton->tracks);
        skeleton->tracks = NULL;
    }

    skeleton->boneCount = 0;
    skeleton->bones = NULL;
    skeleton->animCount = 0;
    skeleton->anims = NULL;
}
