#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>

/* Real backing storage for a 0x168-byte .bss region (0x8026AC70-
 * 0x8026ADD8), previously an unclaimed auto blob despite all its
 * non-placeholder objects already being declared (as extern) elsewhere in
 * the DVD driver sources (dvdlow_1.c/dvdlow_4.c/dvdlow_5.c/dvdlow_6.c/
 * dvd_1.c/dvd_2.c/dvd_3.c). Claiming the range here doesn't change any
 * behavior, just gives dtk a real owner for the storage - .bss is
 * zero-initialized so this is byte-exact by construction as long as
 * sizes/types are correct. ResetAlarm's real type is inferred as OSAlarm
 * from its size (0x28, matching AlarmForTimeout exactly) - not
 * independently confirmed via any extern reference yet. */
DVDCommand CommandList[3];
static u8 pad_06_8026ACAC_bss[4];
OSAlarm AlarmForWA; /* real name/address confirmed via dolphin/dvd/dvdlow_5.c's own WaitBeforeRead - real retail addresses it as CommandList+0x40, not its own relocation, same class of addressing as Prev/Curr (see dolphin/dvd/dvdlow_6.c) */
OSAlarm AlarmForTimeout;
u8 AlarmForBreak[0x40];
DVDBB2 BB2;
DVDDiskID CurrDiskID;
DVDCommandBlock DummyCommandBlock;
OSAlarm ResetAlarm;
