#include <dolphin/types.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/dvd/dvdlow.h>

/* left extern (not claimed via splits.txt) - matching the same link-order
 * cycle risk as CommandList/NextCommandNumber in dvdlow_1.c, not tested
 * further since the safe fallback is well-established at this point. */
extern u32 WorkAroundType;
extern u32 WorkAroundSeekLocation;

void __DVDLowSetWAType(u32 type, u32 location) {
    BOOL enabled;
    enabled = OSDisableInterrupts();
    WorkAroundType = type;
    WorkAroundSeekLocation = location;
    OSRestoreInterrupts(enabled);
}
