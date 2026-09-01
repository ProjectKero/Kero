#ifndef _DOLPHIN_AI
#define _DOLPHIN_AI

#include <dolphin/types.h>

typedef void (*AISCallback)(u32 count);
typedef void (*AIDCallback)(void);

AIDCallback AIRegisterDMACallback(AIDCallback callback); /* real body not yet ported */
void AIInitDMA(u32 start_addr, u32 length); /* real body not yet ported */
BOOL AIGetDMAEnableFlag(void); /* real body not yet ported */
void AIStartDMA(void); /* real body not yet ported */
void AIStopDMA(void); /* real body not yet ported */
u32 AIGetDMABytesLeft(void); /* real body not yet ported */
u32 AIGetDMAStartAddr(void); /* real body not yet ported */
u32 AIGetDMALength(void); /* real body not yet ported */
u32 AIGetDSPSampleRate(void); /* real body not yet ported */
void AISetDSPSampleRate(u32 rate); /* real body not yet ported */
AISCallback AIRegisterStreamCallback(AISCallback callback); /* real body not yet ported */
u32 AIGetStreamSampleCount(void); /* real body not yet ported */
void AIResetStreamSampleCount(void); /* real body not yet ported */
void AISetStreamTrigger(u32 trigger); /* real body not yet ported */
u32 AIGetStreamTrigger(void); /* real body not yet ported */
void AISetStreamPlayState(u32 state);
u32 AIGetStreamPlayState(void); /* real body not yet ported */
void AISetStreamSampleRate(u32 rate); /* real body not yet ported */
u32 AIGetStreamSampleRate(void);
void AISetStreamVolLeft(u8 vol);
void AISetStreamVolRight(u8 vol);
u8 AIGetStreamVolLeft(void);
u8 AIGetStreamVolRight(void);
void AIInit(u8* stack); /* real body not yet ported */
BOOL AICheckInit(void); /* real body not yet ported */
void AIReset(void); /* real body not yet ported */

#endif
