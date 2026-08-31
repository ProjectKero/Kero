#include <dolphin/types.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSThread.h>

extern void TRKLoadContext(OSContext *ctx, u32 r4);

void TRKEXICallBack(s16 chan, OSContext *ctx) {
    OSEnableScheduler();
    TRKLoadContext(ctx, 0x500);
}
