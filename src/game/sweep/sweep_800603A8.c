/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
/* INVESTIGATED, not graduated (2026-09 address-taken-scan pass): both
 * functions here are event/state CALLBACKS, never `bl`-called directly
 * - found via a whole-.text `lis`/`addi` pair scan for each function's
 * own address (see tools/elfutil.py's find_address_taken_refs). Each
 * has TWO real reference sites, always the same shape: the callback's
 * address is loaded into r5 immediately before `bl fn_80032930`
 * (.text:0x80032930, size 0x130, still undecompiled) alongside an
 * object pointer (r3) and a small integer (r4, seen as 1 and 2 across
 * the 4 sites) - i.e. `fn_80032930(obj, eventOrSlotId, callback)`, a
 * generic event-handler/callback REGISTRATION function (structurally
 * consistent with this project's other ActorEventRecord-style dispatch
 * tables - see kero_actor_event_record_retrofit memory). fn_800603A8
 * sites: 0x800609CC/0x800609D0 and 0x80060B18/0x80060B20. fn_800603DC
 * sites: 0x8005FF78/0x8005FF88 and 0x80060324/0x8006032C. Both
 * callbacks clear/set flag bits on a shared nested struct chain
 * (arg0+0x10, then +0x74, then +0x40) - consistent with a matched
 * enter/exit or show/hide pair of hooks on the same object, but not
 * confirmed. Not graduated: fn_80032930 and every one of its 4 real
 * call sites are still undecompiled - decompiling fn_80032930 would
 * likely settle the exact registration convention (and the `r4`
 * 1-vs-2 meaning) for this whole cluster. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 fn_800603A8(void *arg0) {

    void *temp_r4;

    void *temp_r4_2;



    temp_r4 = M2C_FIELD(arg0, void **, 0x10);

    M2C_FIELD(temp_r4, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x10) & 0xFFFFFFFB);

    temp_r4_2 = M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), void **, 0x74), void **, 0x40), void **, 0x74);

    M2C_FIELD(temp_r4_2, u16 *, 0x24) = (u16) (M2C_FIELD(temp_r4_2, u16 *, 0x24) | 4);

    return 0;

}

s32 fn_800603DC(void *arg0) {

    void *temp_r4;



    temp_r4 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), void **, 0x74), void **, 0x40);

    M2C_FIELD(temp_r4, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x10) & 0xFFFFFFBF);

    return 0;

}

#include <dolphin/types.h>
#include "game/fn_800603FC.h"
#include "game/ConfigureActorSubStateEffect.h"
#include "game/InvokeMarkerCallbackA.h"

/* Real signature confirmed via game/sweep/sweep_80032930.c's own m2c-derived
 * definition - not yet split into its own canonical header. */
extern s32 fn_80032930(void *arg0, u8 arg1, s32 (*arg2)(void *));

extern const f32 lbl_8029DC00; /* 1.0f */
extern const f32 lbl_8029DC04; /* 15.0f */

/**
 * @note Address: 0x800603FC
 * @note Size: 0x94
 * @note Match: 99.86% (fuzzy)
 *
 * NonMatching: bge-vs-blt redundant branch condition MWCC quirk
 * (1/37-instruction residual, same class as fn_80047A00), accepted
 * as honest.
 *
 * Given `a`'s own +0x74 substruct (`tr`): calls
 * ConfigureActorSubStateEffect(tr->0x44, a, 2, 1.0f), then
 * fn_80032930(tr->0x44, 2, NULL), then PlaySfxAtPositionB(0xff,
 * a+0x38, 15.0f). Increments `tr`'s own +0x27 counter byte; sets
 * `tr`'s own +0x26 byte to 8 if the counter is now >= 4, else 9. Real
 * caller confirmed (game/ActorEventHandlerCluster_8002DC24.c).
 */
void fn_800603FC(s32 a) {
    u8 *tr = *(void **) ((u8 *) a + 0x74);

    ConfigureActorSubStateEffect(*(void **) (tr + 0x44), (void *) a, 2, lbl_8029DC00);
    fn_80032930(*(void **) (tr + 0x44), 2, NULL);
    PlaySfxAtPositionB(0xff, (u8 *) a + 0x38, lbl_8029DC04);

    tr[0x27] = tr[0x27] + 1;

    if (tr[0x27] >= 4) {
        tr[0x26] = 8;
    } else {
        tr[0x26] = 9;
    }
}
