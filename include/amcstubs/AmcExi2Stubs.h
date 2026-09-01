#ifndef _AMCSTUBS_AMCEXI2STUBS
#define _AMCSTUBS_AMCEXI2STUBS

#include <dolphin/types.h>

void EXI2_Init(void);
void EXI2_EnableInterrupts(void);
s32 EXI2_Poll(void);
s32 EXI2_ReadN(void);
s32 EXI2_WriteN(void);
void EXI2_Reserve(void);
void EXI2_Unreserve(void);
s32 AMC_IsStub(void);

#endif
