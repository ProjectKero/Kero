/* Sets GQR6, then culls the octree. The asm block names r7 for the scratch
 * value, as retail does. */
#include <dolphin/types.h>
#include "game/CullOctreeMeshFaces.h"
#include "game/fn_800C98C0.h"

void fn_800C98C0(OctreeNode *root, s32 planeCount, Plane *planes, void *out) {
    asm {
        lis r7, 0x0e07
        addi r0, r7, 0x0e07
        mtspr GQR6, r0
    }
    CullOctreeMeshFaces(root, planeCount, planes, out);
}
