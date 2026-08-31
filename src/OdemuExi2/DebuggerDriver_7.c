#include <dolphin/types.h>
#include <dolphin/os.h>

#define ROUND_UP(x, align) (((x) + (align)-1) & (-(align)))

extern u32 SendMailData;
extern s32 RecvDataLeng;
extern u8 EXIInputFlag;
extern BOOL DBGRead(u32 count, u32 *buffer, s32 param3);

BOOL DBRead(u32 *buffer, s32 count) {
    u32 interrupts = OSDisableInterrupts();
    u32 v = SendMailData & 0x10000 ? 0x1000 : 0;

    DBGRead(v + 0x1e000, buffer, ROUND_UP(count, 4));

    RecvDataLeng = 0;
    EXIInputFlag = 0;

    OSRestoreInterrupts(interrupts);

    return 0;
}
