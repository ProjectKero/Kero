#ifndef _GAME_VIEWFRUSTUM
#define _GAME_VIEWFRUSTUM

#include <dolphin/types.h>
#include "game/PlaneOutcode.h"

/* The view whose six clip planes CollectOctreeLeavesInFrustum tests the
 * octree against. Only the plane array is confirmed. */
typedef struct ViewFrustum {
    u8 unk00[0x30];
    Plane planes[6]; /* 0x30 */
} ViewFrustum;

#endif
