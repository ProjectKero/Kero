#include <dolphin/types.h>
#include <string.h>
#include "game/ResetSpawnParamRecordCluster.h"

extern u8 lbl_80263DEC[0x2C]; /* real backing storage - see game/AppendSquaredValueCluster_800748C0.c's own extern comment */
extern u8 lbl_80263DC8[0x24]; /* real backing storage - see game/AppendSquaredValueCluster_800748C0.c's own extern comment */

/**
 * @note Address: 0x8007487C
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Zeroes the first 0x28 bytes of both lbl_80263DEC (0x2C real bytes)
 * and lbl_80263DC8 (0x24 real bytes) - a reset for the shared "append
 * b^2"/spawn-param record cluster in game/AppendSquaredValueCluster_800748C0.c.
 */
void ResetSpawnParamRecordCluster(void) {
    memset(lbl_80263DEC, 0, 0x28);
    memset(lbl_80263DC8, 0, 0x28);
}
