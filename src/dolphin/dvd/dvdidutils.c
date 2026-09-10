#include <string.h>
#include <dolphin/dvd.h>

/* TRUE 100% (raw_bytes_match confirmed). RELEASE build - the DEBUG-only
 * ASSERTMSGLINE preamble present in both pikmin2's and tww's real
 * dvdidutils.c (tww's is the only one with a real, non-stub body) is absent
 * here. Real Kero link order places this immediately before the dvdFatal.c
 * cluster (fn_800DB564/SetDVDCallback/Maybe__DVDPrintFatalMessage, own
 * files - splitting them out let this one function be individually flagged
 * Matching instead of the whole address-contiguous run staying NonMatching
 * for fn_800DB564's sake). */
BOOL DVDCompareDiskID(DVDDiskID* id1, DVDDiskID* id2) {
    if (id1->game_name[0] != 0 && id2->game_name[0] != 0 && strncmp(id1->game_name, id2->game_name, 4) != 0) {
        return FALSE;
    }
    if (id1->company[0] == 0 || id2->company[0] == 0 || strncmp(id1->company, id2->company, 2) != 0) {
        return FALSE;
    }
    if (id1->disk_number != 0xFF && id2->disk_number != 0xFF && id1->disk_number != id2->disk_number) {
        return FALSE;
    }
    if (id1->game_version != 0xFF && id2->game_version != 0xFF && id1->game_version != id2->game_version) {
        return FALSE;
    }
    return TRUE;
}
