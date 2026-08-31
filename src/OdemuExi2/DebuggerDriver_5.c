#include <dolphin/types.h>
#include <dolphin/os.h>

extern u8 EXIInputFlag;
extern s32 RecvDataLeng;
extern u32 SendMailData;
extern BOOL _DBGReadStatus(u32 *p1);
extern BOOL DBGReadMailbox(u32 *p1);
/* CheckMailBox (pikmin2, Address: N/A) has no real address of its own -
 * retail's -O4/-inline auto fully inlines it here, confirmed via disasm
 * before writing. */
static void CheckMailBox(void) {
    u32 v;
    _DBGReadStatus(&v);
    if (v & 1) {
        DBGReadMailbox(&v);
        v &= 0x1fffffff;

        if ((v & 0x1f000000) == 0x1f000000) {
            SendMailData = v;
            RecvDataLeng = v & 0x7fff;
            EXIInputFlag = 1;
        }
    }
}

u32 DBQueryData(void) {
    EXIInputFlag = 0;
    if (!RecvDataLeng) {
        BOOL interrupts = OSDisableInterrupts();
        CheckMailBox();
        OSRestoreInterrupts(interrupts);
    }
    return RecvDataLeng;
}
