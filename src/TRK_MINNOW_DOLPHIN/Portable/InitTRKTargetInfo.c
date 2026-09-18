#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/**
 * @note Address: 0x800F5E70
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Real TRKTargetCPUType: fills the 7-field DSCPUType struct (cpuMajor =
 * 0, cpuMinor = TRKTargetCPUMinorType(), bigEndian = gTRKBigEndian,
 * defaultTypeSize/extended1TypeSize = 4, fpTypeSize/extended2TypeSize =
 * 8) and always returns DS_NoError.
 */
DSError TRKTargetCPUType(DSCPUType *cpuType) {
    cpuType->cpuMajor = 0;
    cpuType->cpuMinor = TRKTargetCPUMinorType();
    cpuType->bigEndian = gTRKBigEndian;
    cpuType->defaultTypeSize = 4;
    cpuType->fpTypeSize = 8;
    cpuType->extended1TypeSize = 4;
    cpuType->extended2TypeSize = 8;
    return DS_NoError;
}
