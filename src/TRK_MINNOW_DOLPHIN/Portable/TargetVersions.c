#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/**
 * @note Address: 0x800F5F74
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Fills the 4-byte kernel/protocol version quad (kernel 0.0xA, protocol
 * 1.0xA) appended by TRKDoVersions.
 */
DSError TRKTargetVersions(DSVersions *versions) {
    versions->kernelMajor = 0;
    versions->kernelMinor = 0xA;
    versions->protocolMajor = 1;
    versions->protocolMinor = 0xA;

    return DS_NoError;
}
