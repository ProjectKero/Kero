#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/SoundEngineState.h"
#include "game/AmbientSoundChannel.h"
#include "game/Message.h"
#include "game/game.h"
#include "game/fn_8012D2B4.h"
#include "game/fn_8012ED64.h"
#include "game/MaybeResetActorManager.h"
#include "game/fn_801400A0.h"
#include "game/fn_800AD458.h"
#include "game/fn_800BDC50.h"
#include "game/fn_800C5A74.h"

/* Exit handler for game state 4, a 3-tab FROGS/ITEMS/OPTIONS management
 * screen shown by the hub-world companion character "Basket-kun"
 * (English localization: Picwick, whose avatar appears in the screen's
 * own corner) - CORRECTED, was misidentified as a "basketball minigame"
 * from the basket%s.db asset filename alone; confirmed via a real
 * screenshot of the menu. Real logic confirmed via disasm; init not
 * yet ported to real C. */
void MaybeExitPicwickState(void) {
    M2C_UNK fn_8013FC14(s32, s32);                      /* extern */

    M2C_UNK MaybeResetActorManager(s32);                /* static */

    extern s32 lbl_8029C068;

    extern s32 g_actorManager;

    extern void *lbl_8029C0C0;

    M2C_FIELD(g_soundEngineState, s8 *, 4) = (s8) (M2C_FIELD(g_soundEngineState, u8 *, 6) - 1);

    ClearPadSlotFlags(1U);

    MaybeResetActorManager(g_actorManager);

    fn_8013FC14(lbl_8029C068, ((u16) M2C_FIELD(g_soundEngineState, u16 *, 0x3E) >> 2U) & 1);

    GameHeapFree(lbl_8029C0C0);

    lbl_8029C0C0 = 0;

}

/**
 * @note Address: 0x8005F200
 * @note Size: 0x9EC
 *
 * Real init handler for game state 4 (see MaybeExitPicwickState above and
 * GAME_STATE_PICWICK in include/game/GameState.h) - allocates and
 * zero-fills a 0x7F4-byte UI/gameplay-parameter block (stashed in
 * lbl_8029C0C0, freed by MaybeExitPicwickState), derives two small
 * course/save-data-driven selector values from g_soundEngineState's own
 * save-data flag bytes (+0x19..+0x1D picks 0-5, +6..+8 picks 0-3 - real
 * meaning of either selector not independently confirmed) and stores them
 * at +0x7E6/+0x7E7, then fills a large run of 4-float (likely Vec4)
 * records at +0xCC..+0x7DC with 2 shared constants (probably a default
 * scale/identity pair - real semantics unconfirmed), before layering
 * per-slot float values pulled from a real course/item table
 * (lbl_8016A868, a real 0xC4-byte .data object - exact field layout not
 * independently confirmed) on top of parts of that same block. Finishes
 * by resetting the actor manager/font atlases, switching to the async
 * DVD-read+disc-error-polling mode for its own asset load (via
 * SetDvdReadMode(1)/SetSyncDvdRead - see game/DvdReadMode.c's own extern
 * comment for the confirmed polarity: this is NOT "force sync", the old
 * function names had it backwards), priming the first actor's
 * (`g_actorManager`'s own `+0xC` sub-object) render/sound parameters, and
 * driving the shared progress-bar widget (lbl_80262520, see
 * game/SetProgressBarWidgetMode.c) through fn_801400A0/fn_80140098 into
 * its "Picwick loading" state.
 *
 * Real logic + control flow confirmed via disasm cross-check
 * (build/GKREB2/asm/auto_01_8005F200_text.s) and tools/m2c first-cut; 2
 * real m2c argument-count bugs fixed by hand: memset's dropped
 * destination-pointer argument, and fn_800C5A74's spurious 2nd pointer
 * argument (real disasm shows r4 dead - holding an unrelated
 * magic-double conversion constant, not a real argument - at every one of
 * its 3 call sites here; same class of m2c misattribution already
 * confirmed for fn_8012ED64's spurious 5th argument in
 * game/OptionsLanguageSetting.c, so the 4-arg-only call below matches
 * that established real signature too).
 *
 * NonMatching: the repeating-record fill loops' exact MWCC -O4 unroll
 * shape (7x16 + remainder for the first array, 2x6 + remainder for the
 * third) was not reproduced instruction-for-instruction this pass -
 * logic and addressing confirmed correct via disasm, not the codegen
 * shape. UPDATE 2026-09-05: the first array's mtctr-count claim above was
 * WRONG - re-verified via a real side-by-side disasm (tools/elfutil.py's
 * diff_symbol/raw_bytes_match, not fuzzy_match_percent), both real retail
 * AND this file's own prior compile already used the SAME mtctr(7)/
 * 16-unrolled-body/1-record-tail shape (the earlier "0xE-count ctr loop"
 * note was a misread, not a real measurement). The 2 real remaining gaps
 * closed this pass, found by comparing raw instruction addresses word-
 * for-word: (1) the loop's own body stored `rec[-1]` before `rec[0]`
 * (matching this file's source statement order) where retail stores
 * `rec[0]` first - reordering the 4 per-record assignments so the "main"
 * slot (`rec[0]`) is written before the `-1`/`+1`/`+2` neighbors, AND
 * swapping which of the 2 cached constants (`k1`/`k2`) is declared first
 * (`k2` before `k1`), now reproduces retail's exact per-record store
 * order AND its f0/f1 register roles simultaneously - both were coupled
 * to the same 2 source-order choices, not independent tie-breaks.
 * (2) A more consequential structural bug: this loop's index (`i`, `s32`)
 * being SIGNED made MWCC emit an extra, unnecessary `cmpwi`/`bge` guard
 * before the main 7x16 loop that real retail does NOT have (retail's
 * mtctr(7) main loop runs unconditionally - only its 1-record tail loop
 * is runtime-guarded, since the tail's remaining count is a real
 * register value, not a compile-time constant, even though the main
 * loop's own trip count IS one). Declaring the loop index `u32` (a
 * loop-local `j`, since the shared function-top `i` is still `s32` and
 * reused by 2 unrelated loops below) removes that extra guard entirely -
 * MWCC can prove an unsigned literal-bounded loop's main-unrolled portion
 * always runs without a runtime check, the same way it already could for
 * retail's own (evidently also `u32`-indexed) real loop. Combined,
 * raw_bytes_match went from 455 to 388 real word-diffs (fuzzy_match_percent
 * 60.5%->62.2%, no display-artifact discrepancy this time - both metrics
 * agree). The loop's own compiled bytes (mtctr setup through the 1-record
 * tail) are now BYTE-IDENTICAL to retail; the remaining diffs are 2 small,
 * separate, pre-existing residuals - a `subVariant` register tie-break
 * (retail keeps it in r4, this compile reuses r3 right after
 * `courseVariant`'s own r3 lifetime ends; tried `u32`-typing and
 * reordering its declaration relative to `courseVariant`, neither moved
 * it - a genuine tie-break, not chased further) and everything from the
 * table-driven-overrides section onward (the "2x6 + remainder for the
 * third [array]" 13-slot loop below still fully unrolls regardless of
 * `u32`-typing its own index - tried, zero byte change, reverted to keep
 * the source minimal). A future pass should try the SAME "unsigned
 * literal-bounded loop index" lever on that 13-slot loop's real blocker
 * once its own guard/shape is disassembled the same way this one was.
 */
void MaybeInitPicwickState(void) {

    extern void *g_actorManager;
    extern u16 lbl_8016A868[0x62]; /* .data, size 0xC4 - real table layout unconfirmed */
    extern s32 lbl_80149EE0[4];    /* .rodata, size 0x10 */
    extern s32 lbl_80149EF0[4];    /* .rodata, size 0x10 */
    extern u8 lbl_80167448[0xD0];  /* .data */
    extern void *lbl_8029C0C0;
    extern void *lbl_80262520; /* shared progress-bar widget, see game/SetProgressBarWidgetMode.c */
    extern s8 lbl_802624E0;
    extern f32 lbl_8029DBA8;
    extern f32 lbl_8029DBB0;
    extern f32 lbl_8029DBD4;
    extern f32 lbl_8029DBD8;
    extern f32 lbl_8029DBDC;
    extern f32 lbl_8029DBE0;
    extern f32 lbl_8029DBE4;
    extern f32 lbl_8029DBE8;

    void *actorManager;
    void *state;
    void *soundState;
    void *player;
    s32 courseVariant;
    s32 subVariant;
    s32 i;
    f32 *rec;
    u8 *dstA;
    u8 *dstB;
    u8 *dstC;
    u8 *row;
    f32 v;
    s32 rectA[4] __attribute__((aligned(16)));
    s32 rectB[4] __attribute__((aligned(16)));

    actorManager = g_actorManager;
    soundState = g_soundEngineState;

    state = GameHeapAlloc(0x7F4);
    lbl_8029C0C0 = state;
    memset(state, 0, 0x7F4);

    M2C_FIELD(state, s8 *, 0x7DD) = 1;
    M2C_FIELD(state, s8 *, 0x7DE) = 1;
    M2C_FIELD(state, s8 *, 0x7DF) = 1;

    courseVariant = 0;
    if (M2C_FIELD(soundState, u8 *, 0x19) != 0) {
        courseVariant = 1;
        if (M2C_FIELD(soundState, u8 *, 0x1A) != 0) {
            courseVariant = 2;
            if (M2C_FIELD(soundState, u8 *, 0x1B) != 0) {
                courseVariant = 3;
                if (M2C_FIELD(soundState, u8 *, 0x1C) != 0) {
                    courseVariant = 4;
                    if (M2C_FIELD(soundState, u8 *, 0x1D) != 0) {
                        courseVariant = 5;
                    }
                }
            }
        }
    }
    M2C_FIELD(state, s8 *, 0x7E6) = courseVariant;

    subVariant = 0;
    if (M2C_FIELD(soundState, u8 *, 6) != 0) {
        subVariant = 1;
        if (M2C_FIELD(soundState, u8 *, 7) != 0) {
            subVariant = 2;
            if (M2C_FIELD(soundState, u8 *, 8) != 0) {
                subVariant = 3;
            }
        }
    }
    M2C_FIELD(state, s8 *, 0x7E7) = subVariant;

    /* 0x71 (113) repeating 4-float records at +0xCC..+0x7DC: {K1, K1, K1, K2}. */
    {
        f32 k2 = lbl_8029DBD4;
        f32 k1 = lbl_8029DBB0;
        u32 j;

        for (j = 0; j < 0x71; j++) {
            rec = (f32 *) ((u8 *) state + 0xD0 + j * 0x10);
            rec[0] = k1;
            rec[-1] = k1;
            rec[1] = k1;
            rec[2] = k2;
        }
    }

    /* Table-driven overrides on top of the first 2 records above. */
    M2C_FIELD(state, f32 *, 0xD0) = (f32) (lbl_8016A868[0x30] + 0x1A); /* table u16 @ 0x60 */
    M2C_FIELD(state, f32 *, 0xCC) = (f32) (lbl_8016A868[0x30] + 0x1A);
    M2C_FIELD(state, f32 *, 0xE0) = (f32) (lbl_8016A868[0x31] + 0x10); /* table u16 @ 0x62 */
    M2C_FIELD(state, f32 *, 0xDC) = (f32) (lbl_8016A868[0x31] + 0x10);
    M2C_FIELD(state, f32 *, 0xF0) = lbl_8029DBD8;
    M2C_FIELD(state, f32 *, 0xEC) = lbl_8029DBD8;
    M2C_FIELD(state, f32 *, 0x100) = lbl_8029DBDC;
    M2C_FIELD(state, f32 *, 0xFC) = lbl_8029DBDC;

    /* 3 table rows (0x18 bytes/row, 6 u16 pairs each) drive 3 parallel
     * record arrays at +0x110/+0x380/+0x5F0 (6 slots/row, 0x60 stride
     * between rows). */
    for (i = 0; i < 3; i++) {
        row = (u8 *) lbl_8016A868 + i * 0x18;
        dstA = (u8 *) state + 0x110 + i * 0x60;
        dstB = (u8 *) state + 0x380 + i * 0x60;
        dstC = (u8 *) state + 0x5F0 + i * 0x60;

        v = (f32) M2C_FIELD(row, u16 *, 0x0);
        M2C_FIELD(dstA, f32 *, 0) = v;
        M2C_FIELD(dstA, f32 *, -4) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0x2);
        M2C_FIELD(dstB, f32 *, 0) = v;
        M2C_FIELD(dstB, f32 *, -4) = v;
        M2C_FIELD(dstC, f32 *, 0) = lbl_8029DBA8;
        M2C_FIELD(dstC, f32 *, -4) = lbl_8029DBA8;

        v = (f32) M2C_FIELD(row, u16 *, 0x4);
        M2C_FIELD(dstA, f32 *, 0x10) = v;
        M2C_FIELD(dstA, f32 *, 0xC) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0x6);
        M2C_FIELD(dstB, f32 *, 0x10) = v;
        M2C_FIELD(dstB, f32 *, 0xC) = v;
        M2C_FIELD(dstC, f32 *, 0x10) = lbl_8029DBA8;
        M2C_FIELD(dstC, f32 *, 0xC) = lbl_8029DBA8;

        v = (f32) M2C_FIELD(row, u16 *, 0x8);
        M2C_FIELD(dstA, f32 *, 0x20) = v;
        M2C_FIELD(dstA, f32 *, 0x1C) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0xA);
        M2C_FIELD(dstB, f32 *, 0x20) = v;
        M2C_FIELD(dstB, f32 *, 0x1C) = v;
        M2C_FIELD(dstC, f32 *, 0x20) = lbl_8029DBA8;
        M2C_FIELD(dstC, f32 *, 0x1C) = lbl_8029DBA8;

        v = (f32) M2C_FIELD(row, u16 *, 0xC);
        M2C_FIELD(dstA, f32 *, 0x30) = v;
        M2C_FIELD(dstA, f32 *, 0x2C) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0xE);
        M2C_FIELD(dstB, f32 *, 0x30) = v;
        M2C_FIELD(dstB, f32 *, 0x2C) = v;
        M2C_FIELD(dstC, f32 *, 0x30) = lbl_8029DBA8;
        M2C_FIELD(dstC, f32 *, 0x2C) = lbl_8029DBA8;

        v = (f32) M2C_FIELD(row, u16 *, 0x10);
        M2C_FIELD(dstA, f32 *, 0x40) = v;
        M2C_FIELD(dstA, f32 *, 0x3C) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0x12);
        M2C_FIELD(dstB, f32 *, 0x40) = v;
        M2C_FIELD(dstB, f32 *, 0x3C) = v;
        M2C_FIELD(dstC, f32 *, 0x40) = lbl_8029DBA8;
        M2C_FIELD(dstC, f32 *, 0x3C) = lbl_8029DBA8;

        v = (f32) M2C_FIELD(row, u16 *, 0x14);
        M2C_FIELD(dstA, f32 *, 0x50) = v;
        M2C_FIELD(dstA, f32 *, 0x4C) = v;
        v = (f32) M2C_FIELD(row, u16 *, 0x16);
        M2C_FIELD(dstB, f32 *, 0x50) = v;
        M2C_FIELD(dstB, f32 *, 0x4C) = v;
        M2C_FIELD(dstC, f32 *, 0x50) = lbl_8029DBA8;
        M2C_FIELD(dstC, f32 *, 0x4C) = lbl_8029DBA8;
    }

    /* 13 slots (0xD) driven by table bytes starting at row-relative +0x74,
     * same row/stride shape as the loop above, into a 2nd pair of
     * parallel arrays at +0x280/+0x4F0 (+0x710 gets the shared constant
     * again). */
    for (i = 0; i < 13; i++) {
        dstA = (u8 *) state + 0x280 + i * 0x10;
        dstB = (u8 *) state + 0x4F0 + i * 0x10;
        dstC = (u8 *) state + 0x710 + i * 0x10;

        v = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x74 + i * 4);
        M2C_FIELD(dstA, f32 *, 0) = v;
        M2C_FIELD(dstA, f32 *, -4) = v;
        v = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x76 + i * 4);
        M2C_FIELD(dstB, f32 *, 0) = v;
        M2C_FIELD(dstB, f32 *, -4) = v;
        M2C_FIELD(dstC, f32 *, 0) = lbl_8029DBA8;
        M2C_FIELD(dstC, f32 *, -4) = lbl_8029DBA8;
    }

    /* 3 more slots continuing the same +0x280/+0x710 arrays (but not
     * +0x4F0) from a separate, fixed table region (+0x68..+0x72) - real
     * retail code does this as flat sequential stores, not a loop. */
    M2C_FIELD(state, f32 *, 0x350) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x68);
    M2C_FIELD(state, f32 *, 0x34C) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x68);
    M2C_FIELD(state, f32 *, 0x5C0) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x6A);
    M2C_FIELD(state, f32 *, 0x5BC) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x6A);
    M2C_FIELD(state, f32 *, 0x360) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x6C);
    M2C_FIELD(state, f32 *, 0x35C) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x6C);
    M2C_FIELD(state, f32 *, 0x5D0) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x6E);
    M2C_FIELD(state, f32 *, 0x5CC) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x6E);
    M2C_FIELD(state, f32 *, 0x370) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x70);
    M2C_FIELD(state, f32 *, 0x36C) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x70);
    M2C_FIELD(state, f32 *, 0x5E0) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x72);
    M2C_FIELD(state, f32 *, 0x5DC) = (f32) M2C_FIELD(lbl_8016A868, u16 *, 0x72);

    fn_800C5A74((u8 *) state + 0x24, lbl_8029DBA8);
    fn_800C5A74((u8 *) state + 0x3C, lbl_8029DBA8);
    fn_800C5A74((u8 *) state + 0x4C, lbl_8029DBA8);

    MaybeResetActorManager(actorManager);
    ResetFontAtlases();
    SetDvdReadMode(1);
    fn_800AD458(actorManager, lbl_80167448 + 4, 0, 0);
    SetSyncDvdRead();

    player = M2C_FIELD(actorManager, void **, 0xC);
    M2C_FIELD(player, s8 *, 0x2F0) = 0;
    fn_800BDC50(player, lbl_8029DBB0, lbl_8029DBE0, lbl_8029DBE4);
    M2C_FIELD(player, f32 *, 0x164) = lbl_8029DBE8;
    fn_8012D2B4(player);
    M2C_FIELD(player, f32 *, 0xC) = lbl_8029DBA8;
    M2C_FIELD(player, f32 *, 0x10) = lbl_8029DBB0;
    M2C_FIELD(player, f32 *, 0x14) = lbl_8029DBB0;
    M2C_FIELD(player, f32 *, 0x18) = lbl_8029DBB0;
    M2C_FIELD(player, f32 *, 0x1C) = lbl_8029DBA8;
    M2C_FIELD(player, f32 *, 0x20) = lbl_8029DBB0;
    M2C_FIELD(player, f32 *, 0x24) = lbl_8029DBB0;
    M2C_FIELD(player, f32 *, 0x28) = lbl_8029DBB0;
    M2C_FIELD(player, f32 *, 0x2C) = lbl_8029DBA8;
    fn_8012ED64(1, 0xF, 8, 4);

    rectA[0] = lbl_80149EE0[0];
    rectA[1] = lbl_80149EE0[1];
    rectA[2] = lbl_80149EE0[2];
    rectA[3] = lbl_80149EE0[3];
    rectB[0] = lbl_80149EF0[0];
    rectB[1] = lbl_80149EF0[1];
    rectB[2] = lbl_80149EF0[2];
    rectB[3] = lbl_80149EF0[3];
    fn_801400A0(lbl_80262520, 1, rectA, rectB, lbl_80149EF0[2], lbl_80149EF0[1], lbl_80149EF0[0],
                lbl_80149EF0, lbl_8029DBA8, lbl_8029DBE0);
    M2C_FIELD(lbl_80262520, u8 *, 3) = (u8) (M2C_FIELD(lbl_80262520, u8 *, 3) | 1);
    fn_80140098(lbl_80262520, 1);

    lbl_802624E0 = 0;
    MaybeSetAmbientSoundChannel(0, 6);
}
