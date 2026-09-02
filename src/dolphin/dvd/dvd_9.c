#include <dolphin/types.h>
#include <dolphin/dvd.h>

/* Real name/signature confirmed via pikmin2's DVDGetCurrentDiskID
 * (DVDDiskID* DVDGetCurrentDiskID() { return (DVDDiskID*)OSPhysicalToCached(0); })
 * - the constant 0x80000000 folded in below is that macro's compile-time
 * result. Landed as a dependency of __OSReboot. Own file (not merged into
 * dvd_5.c/dvd_1.c) since its address range (0x800DAE88-0x800DAE90) isn't
 * contiguous with either - same non-contiguous-range constraint as the
 * rest of this cluster, see kero_cyclic_link_order_gap_merge memory. */
DVDDiskID* DVDGetCurrentDiskID(void) {
    return (DVDDiskID*)OSPhysicalToCached(0);
}
