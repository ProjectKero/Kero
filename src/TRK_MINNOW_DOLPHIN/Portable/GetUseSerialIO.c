#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

extern u8 g_useSerialIO;

/**
 * @note Address: 0x800F73DC
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Trivial getter for g_useSerialIO (was lbl_8026FA30), the same .bss
 * byte set by SetUseSerialIO (TRK_MINNOW_DOLPHIN/Portable/SetUseSerialIO.c),
 * sitting immediately before it in retail.
 */
u8 GetUseSerialIO(void) {
    return g_useSerialIO;
}
