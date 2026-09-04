#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSContext.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>
#include <amcstubs/AmcExi2Stubs.h>
#include "dolphin/db.h"
#include <dolphin/odenotstub.h>

extern void TRKEXICallBack(s16 chan, OSContext *ctx);

/* real Kero disasm: unconditional call through gDBCommTable, unlike
 * pikmin2's `if (!TRK_Use_BBA) { if (init_interrupts_func != nullptr) ...`
 * - this retail build's stripped comm table has no BBA path/null check. */
void EnableEXI2Interrupts(void) {
    gDBCommTable.init_interrupts_func();
}

/* real Kero disasm: only calls initialize_func, not pikmin2's subsequent
 * `gDBCommTable.open_func()` - a real divergence, not a bug. */
DSError TRKInitializeIntDrivenUART(u32 unused0, u32 unused1, u32 unused2, void *r5) {
    gDBCommTable.initialize_func(r5, (void (*)(s16, void *))TRKEXICallBack);
    return DS_NoError;
}

/* DBInitComm/DBQueryData/DBRead/DBWrite's real signatures (dolphin/db.h,
 * included above) take real arguments this file never actually calls them
 * with directly - every use below takes the bare function's address and
 * casts it to gDBCommTable's own (different) field type, so the
 * declared parameter types here never affected codegen; these local
 * `void(void)` overrides were simply stale duplicates of the real
 * header. */

/* real Kero disasm: only 2 branches (hwId==1 / else), not pikmin2's
 * literal 4-way BBA/GDEV/AMC_DDH/unknown chain - this retail build has no
 * BBA support and no "unknown hardware" fallback report; the leading
 * `OSReport("Devkit set to : %ld\n", hwId); TRK_Use_BBA = 0;` prologue is
 * also entirely absent. Confirmed via m2c/disasm before writing, not
 * assumed from pikmin2's literal source. */
int InitMetroTRKCommTable(int hwId) {
    int result = 1;

    if (hwId == 1) {
        OSReport("MetroTRK : Set to GDEV hardware\n");
        result = Hu_IsStub();
        gDBCommTable.initialize_func = (void (*)(void *, void (*)(s16, void *)))DBInitComm;
        gDBCommTable.init_interrupts_func = DBInitInterrupts;
        gDBCommTable.poll_func = (void (*)(void))DBQueryData;
        gDBCommTable.read_func = (void (*)(void))DBRead;
        gDBCommTable.write_func = (void (*)(void))DBWrite;
        gDBCommTable.post_stop_func = DBOpen;
        gDBCommTable.pre_continue_func = DBClose;
    } else {
        OSReport("MetroTRK : Set to AMC DDH hardware\n");
        result = AMC_IsStub();
        gDBCommTable.initialize_func = (void (*)(void *, void (*)(s16, void *)))EXI2_Init;
        gDBCommTable.init_interrupts_func = EXI2_EnableInterrupts;
        gDBCommTable.poll_func = (void (*)(void))EXI2_Poll;
        gDBCommTable.read_func = (void (*)(void))EXI2_ReadN;
        gDBCommTable.write_func = (void (*)(void))EXI2_WriteN;
        gDBCommTable.post_stop_func = EXI2_Reserve;
        gDBCommTable.pre_continue_func = EXI2_Unreserve;
    }

    return result;
}

/* True 100% (TRKEXICallBack itself, confirmed via diffsym), appended
 * (contiguous with InitMetroTRKCommTable above) - was its own file
 * (TRK_MINNOW_DOLPHIN/Portable/dolphin_trk_glue.c) before this contiguity
 * was confirmed. InitMetroTRKCommTable above is actually 99.69% (re-
 * verified), not the true 100% its own comment previously (wrongly)
 * claimed - the only diff is its 2 OSReport format strings resolving to
 * this TU's own string-pool label numbers (@28/@29) instead of retail's
 * (@154/@155), an inherent partial-TU-reconstruction artifact (same class
 * already documented in the kero_ansi_fp_merge memory), not a real logic
 * bug. */
extern void TRKLoadContext(OSContext *ctx, u32 r4);

void TRKEXICallBack(s16 chan, OSContext *ctx) {
    OSEnableScheduler();
    TRKLoadContext(ctx, 0x500);
}
