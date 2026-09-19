#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>

/* AlarmForWA is only reached as CommandList+0x40 (dvdlow.c), never by name. */
#pragma force_active on

/* Real backing storage for a 0x168-byte .bss region (0x8026AC70-
 * 0x8026ADD8), previously an unclaimed auto blob despite all its
 * non-placeholder objects already being declared (as extern) elsewhere in
 * the DVD driver sources (dvdlow.c/dvd_1.c/dvd_2.c/dvd_3.c). Claiming
 * the range here doesn't change any
 * behavior, just gives dtk a real owner for the storage - .bss is
 * zero-initialized so this is byte-exact by construction as long as
 * sizes/types are correct. ResetAlarm's real type is inferred as OSAlarm
 * from its size (0x28, matching AlarmForTimeout exactly) - not
 * independently confirmed via any extern reference yet. */
/* Reverse of retail address order: MWCC emits .bss in reverse declaration order. */
OSAlarm ResetAlarm;
DVDCommandBlock DummyCommandBlock;
DVDDiskID CurrDiskID;
DVDBB2 BB2;
u8 AlarmForBreak[0x40];
OSAlarm AlarmForTimeout;
OSAlarm AlarmForWA; /* real name/address confirmed via dolphin/dvd/dvdlow.c's own WaitBeforeRead - real retail addresses it as CommandList+0x40, not its own relocation, same class of addressing as Prev/Curr (see dolphin/dvd/dvdlow.c) */
DVDCommand CommandList[3];
