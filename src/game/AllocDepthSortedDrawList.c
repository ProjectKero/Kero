#include <string.h>

#include "doom/z_zone.h"
#include "game/AllocDepthSortedDrawList.h"
#include "game/DepthSortedDrawList.h"

/**
 * @note Address: 0x8012E504
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Allocates an empty list, or returns NULL when out of memory.
 */
DepthSortedDrawList *AllocDepthSortedDrawList(void) {
    DepthSortedDrawList *list;

    list = Z_Malloc(sizeof(DepthSortedDrawList));
    if (list != NULL) {
        memset(list, 0, sizeof(DepthSortedDrawList));
    }
    return list;
}
