#ifndef GAME_ACTOREVENTFIELDOPCLUSTER_8010FAB4
#define GAME_ACTOREVENTFIELDOPCLUSTER_8010FAB4

#include <dolphin/types.h>

void mcmdVarCalculation(void *arg0, void *arg1, u8 arg2);
void mcmdIfVarCompare(void *arg0, void *arg1, u8 arg2);
void mcmdSendMessage(void *arg0, void *arg1);
void mcmdGetVID(void *arg0, u32 *arg1);
void mcmdSetKeyGroup(void *arg0, u32 *arg1);

/* inpSetExCtrl: still unclaimed (no .c definition yet, not actually
 * defined in this file - declared here only because
 * game/ActorEventFieldOpCluster_8010FAB4.c's own GetIndexedField/
 * SetIndexedField already established this real 3-arg (ctx, index,
 * value) signature, paired with inpGetExCtrl for the same ctx+0xAC/
 * synthGlobalVariable indexed-field family; game/macHandleActive.c (cases 0x2B/
 * 0x65) independently confirmed the same signature via its own disasm
 * audit dropping 2 args m2c's raw guess missed). */
void inpSetExCtrl(void *ctx, s32 index, s16 value);

#endif
