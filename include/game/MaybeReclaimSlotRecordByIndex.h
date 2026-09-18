#ifndef GAME_MAYBERECLAIMSLOTRECORDBYINDEX
#define GAME_MAYBERECLAIMSLOTRECORDBYINDEX

#include <dolphin/types.h>

/* Real 1-arg signature ground-truth-confirmed via this function's own
 * sole real caller (0x8010b0d8, in a still-unclaimed gap): `lwz
 * r3,0x4c(r31); bl fn_80112cfc` - r3 freshly loaded immediately before
 * the call, no narrowing. Same 16-bit -1 sentinel-skip convention as
 * fn_80111D34/AllocAndInitSlotRecord (a no-op when `index` is the sentinel). */
void MaybeReclaimSlotRecordByIndex(s32 index);

#endif
