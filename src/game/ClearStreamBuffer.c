#include <dolphin/types.h>
#include <string.h>
#include "game/ClearStreamBuffer.h"

/**
 * @note Address: 0x8012E4DC
 * @note Size: 0x28
 *
 * TRUE 100% - confirmed via raw_bytes_match (objdiff-cli's side-by-side
 * display shows 2 branch-offset "mismatches" that are display artifacts
 * only, since this .o isn't linked yet). Zeroes a 0x3008-byte buffer.
 * m2c's naive 2-arg `memset(0, 0x3008)` prototype guess dropped the
 * real 1st argument entirely (m2c missed that this function actually
 * takes a pointer parameter, since it's never read - only forwarded).
 * Sits right before the confirmed AllocStreamBuffer (same 0x3008 size,
 * game/AllocStreamBuffer.c) and ServiceStreamBuffer (was already named)
 * in retail address order - naming follows that family.
 */
void MaybeClearStreamBuffer(void *buffer) {
    memset(buffer, 0, 0x3008);
}
