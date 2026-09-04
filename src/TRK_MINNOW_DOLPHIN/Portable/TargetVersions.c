#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/**
 * @note Address: 0x800F5F74
 * @note Size: 0x24
 *
 * RENAMED 2026-09-04 from the raw m2c-sweep placeholder "fn_800F5F74": this
 * is the real TRKTargetVersions - fills the 4-byte kernel/protocol version
 * quad appended by TRK_MINNOW_DOLPHIN/Portable/msghndlr.c's TRKDoVersions
 * (fn_800F3FF8), matching ac-decomp/pikmin2's real `DSError
 * TRKTargetVersions(DSVersions*)` shape exactly (both real reference
 * decomps report a fixed kernel 0.0xA / protocol 1.0xA version quad here
 * too). True 100% (originally landed via m2c_sweep as a raw s8*-taking
 * fn_, since confirmed and retyped to the real DSVersions* signature).
 */
DSError TRKTargetVersions(DSVersions *versions) {
    versions->kernelMajor = 0;
    versions->kernelMinor = 0xA;
    versions->protocolMajor = 1;
    versions->protocolMinor = 0xA;

    return DS_NoError;
}
