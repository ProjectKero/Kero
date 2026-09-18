#ifndef GAME_RESETSLOTRESOURCECLAIMTABLES
#define GAME_RESETSLOTRESOURCECLAIMTABLES

#include <dolphin/types.h>

/* No caller found project-wide (0x80109e04's own bl site passes a stale
 * struct pointer in r3 left over from an unrelated field-zeroing loop
 * immediately before it, but this function's own body clobbers r3 on its
 * very first instruction - `lis r3, lbl_8028BDF0@ha` - without ever
 * reading the incoming value, confirming genuine 0 real arguments). */
void ResetSlotResourceClaimTables(void);

#endif
