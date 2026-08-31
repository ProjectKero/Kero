/* Auto-integrated by tools/m2c_sweep.py: byte-exact match confirmed by
 * objdiff against the retail DOL.
 *
 * real name/signature confirmed via pikmin2's DVDGetCurrentDiskID
 * (DVDDiskID* DVDGetCurrentDiskID() { return (DVDDiskID*)OSPhysicalToCached(0); })
 * - the constant 0x80000000 below is that macro's compile-time result.
 * Landed as a dependency of __OSReboot. */
#include <dolphin/types.h>
#include <dolphin/dvd.h>

DVDDiskID* DVDGetCurrentDiskID(void) {
    return (DVDDiskID*)OSPhysicalToCached(0);
}

