#ifndef GAME_ACTOREVENTFIELDOPCLUSTER_8010FAB4
#define GAME_ACTOREVENTFIELDOPCLUSTER_8010FAB4

#include <dolphin/types.h>

void fn_8010FAB4(void *arg0, void *arg1, u8 arg2);
void fn_8010FCD4(void *arg0, void *arg1, u8 arg2);
void fn_8010FE20(void *arg0, void *arg1);
void fn_80110064(void *arg0, u32 *arg1);
void fn_801100E4(void *arg0, u32 *arg1);

/* inpSetExCtrl: still unclaimed (no .c definition yet, not actually
 * defined in this file - declared here only because
 * game/ActorEventFieldOpCluster_8010FAB4.c's own GetIndexedField/
 * SetIndexedField already established this real 3-arg (ctx, index,
 * value) signature, paired with inpGetExCtrl for the same ctx+0xAC/
 * lbl_8027E614 indexed-field family; game/fn_801101C0.c (cases 0x2B/
 * 0x65) independently confirmed the same signature via its own disasm
 * audit dropping 2 args m2c's raw guess missed). */
void inpSetExCtrl(void *ctx, s32 index, s16 value);

#endif
