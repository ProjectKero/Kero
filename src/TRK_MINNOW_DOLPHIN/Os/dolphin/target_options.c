#include "PowerPC_EABI_Support/MetroTRK/trk.h"

static u8 bUseSerialIO;

/**
 * @note Match: 100%
 */
void SetUseSerialIO(u8 sio) {
    bUseSerialIO = sio;
}

/**
 * @note Match: 100%
 */
u8 GetUseSerialIO(void) {
    return bUseSerialIO;
}
