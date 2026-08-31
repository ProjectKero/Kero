#include <dolphin/types.h>
#include <dolphin/os/OSAlarm.h>
#include <dolphin/dvd/dvdlow.h>

/* left extern (not claimed via splits.txt) - claiming their storage
 * produced a real link-order cycle with the interleaved dvdlow.c's own
 * claimed ranges; same safe fallback as __piReg/gTRKState elsewhere. */
extern s32 NextCommandNumber;
extern DVDCommand CommandList[3];

void __DVDInitWA(void) {
    NextCommandNumber = 0;
    CommandList[0].cmd = -1;
    __DVDLowSetWAType(0, 0);
    OSInitAlarm();
}
