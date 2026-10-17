#include <string.h>

#include "game/ClearDepthSortedDrawList.h"
#include "game/DepthSortedDrawList.h"

/**
 * @note Address: 0x8012E4DC
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Empties the list.
 */
void ClearDepthSortedDrawList(DepthSortedDrawList *list) {
    memset(list, 0, sizeof(DepthSortedDrawList));
}
