#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

extern u8 g_useSerialIO;

/**
 * @note Address: 0x800F73EC
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Trivial setter storing `value` into g_useSerialIO (was lbl_8026FA30,
 * paired getter: GetUseSerialIO.c).
 */
void SetUseSerialIO(u8 value) {
    g_useSerialIO = value;
}
