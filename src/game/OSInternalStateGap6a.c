#include <dolphin/types.h>


/* Real backing storage for the unclaimed .sbss sub-range 0x8029C514-0x8029C558,
 * between Runtime.PPCEABI.H/global_destructor_chain.c and
 * dolphin/exi/EXIBios.c's own IDSerialPort1 claim - see
 * game/OSInternalStateGap1a.c's own top comment for why this SDK-rich
 * region is split into one file per contiguous run of not-already-owned
 * bytes. Rich in real MSL runtime / TRK EXI-comm globals (__aborting,
 * errno, MTRCallback etc.) that are only ever consumed by NonMatching
 * files linking from their own retail passthrough objects, so their
 * C-level extern names never need to resolve against a real symbol here
 * for the final linked main.dol to be correct - only the byte layout
 * matters. */

u8 lbl_8029C538[0x8] __attribute__((aligned(8))); /* 8-aligned in retail - likely an s64/double */
u8 errno[0x4];  /* was lbl_8029C530 */
