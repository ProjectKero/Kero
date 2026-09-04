/* fn_800A2114: real accessor/initializer for the game's "44-byte curve/range
 * record family" (SweepCurveSample, see game/sweep_data/sweep_data_8017BC5C.c)
 * - the first CONFIRMED code consumer of that data found across this whole
 * project's standing cross-file investigation into who reads those records.
 *
 * Builds a small (0x88-byte) output record at *arg0 given a "record type"
 * selector (arg1, 0-25, dispatched via jumptable_8024F954) and a per-language
 * variant (from MaybeGetLanguage()) plus a boolean-ish arg2 used by a few
 * record types to pick between two variant sub-tables. For most types it
 * zero-fills *arg0, seeds unk4/unk8 (both f32) with kScaleOne, then hands a
 * fixed, per-(type,language[,arg2]) list of SweepCurveSample-family array
 * element addresses to fn_800A20D8 (still undecompiled, not yet independently
 * claimed) one at a time - probably "evaluate/accumulate a curve sample into
 * the output record". Every one of those addresses is computed here as
 * lbl_8017E218 + a large literal byte offset (up to ~0xD8000, far past
 * lbl_8017E218's own declared 0x134-byte SweepCurveSample[7] size) - this is
 * a genuine MWCC optimization (confirmed via ground-truth disasm): a single
 * `lis`/`addi` pair materializes lbl_8017E218's own address once, then many
 * `addis` off that SAME base register reach dozens of OTHER, much later
 * SweepCurveSample-family blobs (lbl_8018xxxx, lbl_8019xxxx, ... one roughly
 * every 0x10000 bytes, i.e. per-course/version data groups), each addressed
 * by a further small immediate displacement - not real indexing "inside"
 * lbl_8017E218's own object. 687 distinct such addresses are referenced by
 * this one function; a sample of them (verified against config/GKREB2/
 * symbols.txt + orig/GKREB2/sys/main.dol) all land inside other already-
 * landed lbl_ blobs from the sibling game/sweep_data/sweep_data_*.c files
 * that share the exact same "FOLLOW-UP PASS 2" 44-byte SweepCurveSample
 * record shape - i.e. this really is a genuine consumer of that whole
 * project-wide record family, just reached via shared-base-register
 * addressing instead of by-name references, which is why no earlier grep
 * for "lbl_8017Exxxx" as an argument ever turned it up.
 *
 * lbl_8014C9A0 (declared `f32[12]` in game/sweep_data/sweep_data_80143640.c)
 * is a flat array of 6 (x,y) f32 pairs - one per MaybeGetLanguage() value
 * 0-5 - always copied onto the stack unconditionally at the top of this
 * function (matching retail's own 12 individual lwz/stw pairs, not a
 * memcpy), then used as a `local[language*2]`/`local[language*2+1]`
 * fallback (x,y) pair for the couple of record types that don't have a
 * fixed lbl_8029ECxx constant for unk4/unk8. Confirmed via a real DOL byte
 * dump: every pair's two floats are always identical to each other
 * (72,72 / 57.6,57.6 / 50.4,50.4 x4) - a genuine per-language scalar
 * default duplicated into both fields, not independently-varying data.
 *
 * NonMatching, but close: 96.6% fuzzy-matched (objdiff) after replacing
 * m2c's raw per-call `lbl_8017E218 + literal` expressions with 14 explicit
 * `row0`..`row13` locals (one per real `addis`/register in the ground-truth
 * disasm - row9/row10 are computed later than the rest, right around the
 * lbl_8014C9A0 copy below, matching retail's own real reuse of r26/r27
 * right after their first job finishes) - this let MWCC rediscover the
 * same per-64KB-region shared-base-register addressing retail uses,
 * instead of recomputing a fresh address for all 687 calls independently
 * (which had produced a completely different, much smaller stack frame
 * and only ~16% match). The remaining gap is almost entirely
 * DIFF_ARG_MISMATCH on register names: MWCC allocates row0..row13 to
 * r30..r17 here (descending) instead of retail's r17..r30 (ascending), and
 * a couple of parameters land in swapped registers (r14/r16) - tried
 * reordering both the row declarations and their assignment order without
 * effect, so this is a real register-allocator tie-break for a live-range
 * pattern this large, not a logic gap (see kero_register_tiebreak_playbook
 * memory) - not chased further. A handful of real DIFF_REPLACE spots
 * remain too: retail copies lbl_8014C9A0's 12 words via integer lwz/stw
 * into a real stack buffer, then reads them back as floats later (the
 * memory round-trip IS the int->float bit-reinterpretation); our
 * equivalent `f32 local[12]` copy is faithful in VALUE but -O4 keeps it
 * entirely in FPRs (f5-f11) instead of round-tripping through memory,
 * since nothing here forces a spill - functionally identical, not
 * byte-identical. fn_800A20D8 (called 687 times here) is a separate,
 * smaller, still-undecompiled function - a strong next candidate for
 * anyone continuing this investigation. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GetLanguage.h"

extern const f32 kScaleOne;
extern const f32 lbl_8029EC68;
extern const f32 lbl_8029EC6C;
extern const f32 lbl_8029EC70;
extern const f32 lbl_8029EC74;
extern const f32 lbl_8029EC78;
extern const f32 lbl_8029EC7C;
extern const f32 lbl_8029EC80;
extern const f32 lbl_8029EC84;
extern const f32 lbl_8029EC88;
extern const f32 lbl_8029EC8C;
extern const f32 lbl_8029EC90;
extern const f32 lbl_8029EC94;
extern const f32 lbl_8029EC98;
extern u8 lbl_8017E218[0x134];
extern f32 lbl_8014C9A0[12];

extern void fn_800A20D8(void *dest, void *src); /* still undecompiled */

void fn_800A2114(void *arg0, u16 arg1, s32 arg2) {
    /* real ground-truth disasm: one lis/addi pair materializes row0's
     * address once, then 13 more `addis` off that SAME register reach
     * row1..row13 (each exactly 0x10000 further than the last) - genuine
     * MWCC shared-base-register reuse, not real indexing inside
     * lbl_8017E218's own declared 0x134-byte object. Declared here as 14
     * separate locals (matching retail's real r17-r30 register usage,
     * skipping r14/r15/r16/r31 which hold arg2/arg0/arg1/language) so
     * every fn_800A20D8() call site below can reference the SAME base
     * pointer retail's own addi/subi immediate was relative to. */
    u8 *row0;
    u8 *row1;
    u8 *row2;
    u8 *row3;
    u8 *row4;
    u8 *row5;
    u8 *row6;
    u8 *row7;
    u8 *row8;
    u8 *row9;
    u8 *row10;
    u8 *row11;
    u8 *row12;
    u8 *row13;
    f32 local[12];
    s32 language;

    /* retail computes row0..row8 and row11..row13 first, then does the
     * 12-word lbl_8014C9A0 copy below, then row9/row10 last - reusing the
     * same 2 registers that briefly held lbl_8014C9A0's own address and
     * the first loaded word, right after their last use. */
    row0 = lbl_8017E218;
    row1 = lbl_8017E218 + 0x10000;
    row2 = lbl_8017E218 + 0x20000;
    row3 = lbl_8017E218 + 0x30000;
    row4 = lbl_8017E218 + 0x40000;
    row5 = lbl_8017E218 + 0x50000;
    row6 = lbl_8017E218 + 0x60000;
    row7 = lbl_8017E218 + 0x70000;
    row8 = lbl_8017E218 + 0x80000;
    row11 = lbl_8017E218 + 0xB0000;
    row12 = lbl_8017E218 + 0xC0000;
    row13 = lbl_8017E218 + 0xD0000;
    local[0] = lbl_8014C9A0[0];
    local[1] = lbl_8014C9A0[1];
    local[2] = lbl_8014C9A0[2];
    local[3] = lbl_8014C9A0[3];
    local[4] = lbl_8014C9A0[4];
    local[5] = lbl_8014C9A0[5];
    local[6] = lbl_8014C9A0[6];
    local[7] = lbl_8014C9A0[7];
    local[8] = lbl_8014C9A0[8];
    local[9] = lbl_8014C9A0[9];
    local[10] = lbl_8014C9A0[10];
    local[11] = lbl_8014C9A0[11];
    row9 = lbl_8017E218 + 0x90000;
    row10 = lbl_8017E218 + 0xA0000;
    language = MaybeGetLanguage(0);
    switch (arg1) {                                 /* switch 1 */
    case 1:                                         /* switch 1 */
        memset(arg0, 0, 0x88U);
        M2C_FIELD(arg0, u16 *, 0x18) = 0x19;
        M2C_FIELD(arg0, f32 *, 0x8) = kScaleOne;
        M2C_FIELD(arg0, f32 *, 0x4) = kScaleOne;
        switch (language) {                         /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            fn_800A20D8(arg0, row0 + 0x2e50);
            fn_800A20D8(arg0, row0 + 0x2e00);
            fn_800A20D8(arg0, row0 + 0x2ea0);
            fn_800A20D8(arg0, row0 + 0x2e28);
            fn_800A20D8(arg0, row0 + 0x2dd8);
            fn_800A20D8(arg0, row0 + 0x2e78);
            break;
        case 1:                                     /* switch 2 */
            fn_800A20D8(arg0, row0 + 0x55c0);
            fn_800A20D8(arg0, row0 + 0x5570);
            fn_800A20D8(arg0, row0 + 0x5610);
            fn_800A20D8(arg0, row0 + 0x5598);
            fn_800A20D8(arg0, row0 + 0x5548);
            fn_800A20D8(arg0, row0 + 0x55e8);
            fn_800A20D8(arg0, row0 + 0x5638);
            fn_800A20D8(arg0, row0 + 0x5660);
            break;
        case 2:                                     /* switch 2 */
            fn_800A20D8(arg0, row1 - 0x7370);
            fn_800A20D8(arg0, row1 - 0x7410);
            fn_800A20D8(arg0, row1 - 0x7460);
            fn_800A20D8(arg0, row1 - 0x73c0);
            fn_800A20D8(arg0, row1 - 0x7438);
            fn_800A20D8(arg0, row1 - 0x7488);
            fn_800A20D8(arg0, row1 - 0x73e8);
            fn_800A20D8(arg0, row1 - 0x7398);
            fn_800A20D8(arg0, row1 - 0x7348);
            fn_800A20D8(arg0, row1 - 0x7320);
            fn_800A20D8(arg0, row1 - 0x72f8);
            break;
        case 3:                                     /* switch 2 */
            fn_800A20D8(arg0, row1 - 0x5fc0);
            fn_800A20D8(arg0, row1 - 0x5f70);
            fn_800A20D8(arg0, row1 - 0x5f98);
            fn_800A20D8(arg0, row1 - 0x5fe8);
            break;
        case 4:                                     /* switch 2 */
            fn_800A20D8(arg0, row1 - 0x3380);
            fn_800A20D8(arg0, row1 - 0x33d0);
            fn_800A20D8(arg0, row1 - 0x3330);
            fn_800A20D8(arg0, row1 - 0x33a8);
            fn_800A20D8(arg0, row1 - 0x33f8);
            fn_800A20D8(arg0, row1 - 0x3358);
            fn_800A20D8(arg0, row1 - 0x3308);
            fn_800A20D8(arg0, row1 - 0x32e0);
            fn_800A20D8(arg0, row1 - 0x32b8);
            break;
        case 5:                                     /* switch 2 */
            fn_800A20D8(arg0, row1 - 0x1f80);
            fn_800A20D8(arg0, row1 - 0x1f30);
            fn_800A20D8(arg0, row1 - 0x1f58);
            fn_800A20D8(arg0, row1 - 0x1fa8);
            break;
        }
        M2C_FIELD(arg0, f32 *, 0x4) = local[language * 2];
        M2C_FIELD(arg0, f32 *, 0x8) = local[language * 2 + 1];
        M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
        M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
        break;
    case 2:                                         /* switch 1 */
        memset(arg0, 0, 0x88U);
        M2C_FIELD(arg0, u16 *, 0x18) = 0x19;
        M2C_FIELD(arg0, f32 *, 0x8) = kScaleOne;
        M2C_FIELD(arg0, f32 *, 0x4) = kScaleOne;
        switch (language) {                         /* switch 3; irregular */
        case 0:                                     /* switch 3 */
            fn_800A20D8(arg0, row1 + 0x189c);
            fn_800A20D8(arg0, row1 + 0x184c);
            fn_800A20D8(arg0, row1 + 0x1914);
            fn_800A20D8(arg0, row1 + 0x1874);
            fn_800A20D8(arg0, row1 + 0x18ec);
            fn_800A20D8(arg0, row1 + 0x1824);
            fn_800A20D8(arg0, row1 + 0x193c);
            fn_800A20D8(arg0, row1 + 0x18c4);
            break;
        case 1:                                     /* switch 3 */
            fn_800A20D8(arg0, row1 + 0x6a4c);
            fn_800A20D8(arg0, row1 + 0x69fc);
            fn_800A20D8(arg0, row1 + 0x6ac4);
            fn_800A20D8(arg0, row1 + 0x6a24);
            fn_800A20D8(arg0, row1 + 0x6a9c);
            fn_800A20D8(arg0, row1 + 0x6aec);
            fn_800A20D8(arg0, row1 + 0x6a74);
            fn_800A20D8(arg0, row1 + 0x69d4);
            fn_800A20D8(arg0, row1 + 0x6b14);
            fn_800A20D8(arg0, row1 + 0x6b3c);
            fn_800A20D8(arg0, row1 + 0x6b64);
            fn_800A20D8(arg0, row1 + 0x6b8c);
            break;
        case 2:                                     /* switch 3 */
            fn_800A20D8(arg0, row2 - 0x3b74);
            fn_800A20D8(arg0, row2 - 0x3d2c);
            fn_800A20D8(arg0, row2 - 0x3c64);
            fn_800A20D8(arg0, row2 - 0x3d04);
            fn_800A20D8(arg0, row2 - 0x3c8c);
            fn_800A20D8(arg0, row2 - 0x3c3c);
            fn_800A20D8(arg0, row2 - 0x3cb4);
            fn_800A20D8(arg0, row2 - 0x3d54);
            fn_800A20D8(arg0, row2 - 0x3c14);
            fn_800A20D8(arg0, row2 - 0x3bec);
            fn_800A20D8(arg0, row2 - 0x3bc4);
            fn_800A20D8(arg0, row2 - 0x3b9c);
            fn_800A20D8(arg0, row2 - 0x3cdc);
            break;
        case 3:                                     /* switch 3 */
            fn_800A20D8(arg0, row2 + 0xf40);
            fn_800A20D8(arg0, row2 + 0xef0);
            fn_800A20D8(arg0, row2 + 0xfb8);
            fn_800A20D8(arg0, row2 + 0xf18);
            fn_800A20D8(arg0, row2 + 0xf90);
            fn_800A20D8(arg0, row2 + 0xfe0);
            fn_800A20D8(arg0, row2 + 0xf68);
            fn_800A20D8(arg0, row2 + 0xec8);
            fn_800A20D8(arg0, row2 + 0x1008);
            fn_800A20D8(arg0, row2 + 0x1030);
            fn_800A20D8(arg0, row2 + 0x1058);
            break;
        case 4:                                     /* switch 3 */
            fn_800A20D8(arg0, row3 - 0x7920);
            fn_800A20D8(arg0, row3 - 0x7970);
            fn_800A20D8(arg0, row3 - 0x78a8);
            fn_800A20D8(arg0, row3 - 0x7948);
            fn_800A20D8(arg0, row3 - 0x78d0);
            fn_800A20D8(arg0, row3 - 0x7880);
            fn_800A20D8(arg0, row3 - 0x78f8);
            fn_800A20D8(arg0, row3 - 0x7998);
            fn_800A20D8(arg0, row3 - 0x7858);
            fn_800A20D8(arg0, row3 - 0x7830);
            fn_800A20D8(arg0, row3 - 0x7808);
            fn_800A20D8(arg0, row3 - 0x77e0);
            fn_800A20D8(arg0, row3 - 0x77b8);
            fn_800A20D8(arg0, row3 - 0x7790);
            fn_800A20D8(arg0, row3 - 0x7768);
            fn_800A20D8(arg0, row3 - 0x7740);
            break;
        case 5:                                     /* switch 3 */
            fn_800A20D8(arg0, row3 - 0x33c0);
            fn_800A20D8(arg0, row3 - 0x3410);
            fn_800A20D8(arg0, row3 - 0x3370);
            fn_800A20D8(arg0, row3 - 0x33e8);
            fn_800A20D8(arg0, row3 - 0x3348);
            fn_800A20D8(arg0, row3 - 0x3398);
            fn_800A20D8(arg0, row3 - 0x3320);
            fn_800A20D8(arg0, row3 - 0x32f8);
            fn_800A20D8(arg0, row3 - 0x32d0);
            fn_800A20D8(arg0, row3 - 0x32a8);
            break;
        }
        M2C_FIELD(arg0, f32 *, 0x4) = local[language * 2];
        M2C_FIELD(arg0, f32 *, 0x8) = local[language * 2 + 1];
        M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
        M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
        break;
    case 4:                                         /* switch 1 */
        memset(arg0, 0, 0x88U);
        M2C_FIELD(arg0, u16 *, 0x18) = 0x19;
        M2C_FIELD(arg0, f32 *, 0x8) = kScaleOne;
        M2C_FIELD(arg0, f32 *, 0x4) = kScaleOne;
        switch (language) {                         /* switch 4; irregular */
        case 0:                                     /* switch 4 */
            fn_800A20D8(arg0, row3 - 0xd4);
            fn_800A20D8(arg0, row3 - 0xac);
            fn_800A20D8(arg0, row3 - 0x84);
            fn_800A20D8(arg0, row3 - 0x5c);
            fn_800A20D8(arg0, row3 - 0x34);
            M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC70;
            M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC70;
            M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
            M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
            break;
        case 1:                                     /* switch 4 */
            fn_800A20D8(arg0, row3 + 0x3bc4);
            fn_800A20D8(arg0, row3 + 0x3bec);
            fn_800A20D8(arg0, row3 + 0x3c14);
            fn_800A20D8(arg0, row3 + 0x3c3c);
            fn_800A20D8(arg0, row3 + 0x3c64);
            fn_800A20D8(arg0, row3 + 0x3c8c);
            M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC70;
            M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC70;
            M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
            M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
            break;
        case 2:                                     /* switch 4 */
            fn_800A20D8(arg0, row4 - 0x7334);
            fn_800A20D8(arg0, row4 - 0x730c);
            fn_800A20D8(arg0, row4 - 0x72e4);
            fn_800A20D8(arg0, row4 - 0x72bc);
            fn_800A20D8(arg0, row4 - 0x7294);
            fn_800A20D8(arg0, row4 - 0x726c);
            fn_800A20D8(arg0, row4 - 0x7244);
            fn_800A20D8(arg0, row4 - 0x721c);
            M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC70;
            M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC70;
            M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
            M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
            break;
        case 3:                                     /* switch 4 */
            fn_800A20D8(arg0, row4 - 0xd94);
            fn_800A20D8(arg0, row4 - 0xd6c);
            fn_800A20D8(arg0, row4 - 0xd44);
            fn_800A20D8(arg0, row4 - 0xd1c);
            fn_800A20D8(arg0, row4 - 0xcf4);
            fn_800A20D8(arg0, row4 - 0xccc);
            fn_800A20D8(arg0, row4 - 0xca4);
            fn_800A20D8(arg0, row4 - 0xc7c);
            fn_800A20D8(arg0, row4 - 0xc54);
            fn_800A20D8(arg0, row4 - 0xc2c);
            M2C_FIELD(arg0, f32 *, 0x4) = local[language * 2];
            M2C_FIELD(arg0, f32 *, 0x8) = local[language * 2 + 1];
            M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
            M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
            break;
        case 4:                                     /* switch 4 */
            fn_800A20D8(arg0, row4 + 0x4414);
            fn_800A20D8(arg0, row4 + 0x443c);
            fn_800A20D8(arg0, row4 + 0x4464);
            fn_800A20D8(arg0, row4 + 0x448c);
            fn_800A20D8(arg0, row4 + 0x44b4);
            fn_800A20D8(arg0, row4 + 0x44dc);
            fn_800A20D8(arg0, row4 + 0x4504);
            fn_800A20D8(arg0, row4 + 0x452c);
            M2C_FIELD(arg0, f32 *, 0x4) = local[language * 2];
            M2C_FIELD(arg0, f32 *, 0x8) = local[language * 2 + 1];
            M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
            M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
            break;
        case 5:                                     /* switch 4 */
            fn_800A20D8(arg0, row5 - 0x6a94);
            fn_800A20D8(arg0, row5 - 0x6a6c);
            fn_800A20D8(arg0, row5 - 0x6a44);
            fn_800A20D8(arg0, row5 - 0x6a1c);
            fn_800A20D8(arg0, row5 - 0x69f4);
            fn_800A20D8(arg0, row5 - 0x69cc);
            fn_800A20D8(arg0, row5 - 0x69a4);
            fn_800A20D8(arg0, row5 - 0x697c);
            M2C_FIELD(arg0, f32 *, 0x4) = local[language * 2];
            M2C_FIELD(arg0, f32 *, 0x8) = local[language * 2 + 1];
            M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
            M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
            break;
        }
        break;
    case 3:                                         /* switch 1 */
        if (language != 2) {
            if (language < 2) {
                if (language < 0) {

                } else {
                    goto block_54;
                }
            } else if (language < 6) {
block_54:
                memset(arg0, 0, 0x88U);
                M2C_FIELD(arg0, u16 *, 0x18) = 0x19;
                M2C_FIELD(arg0, f32 *, 0x8) = kScaleOne;
                M2C_FIELD(arg0, f32 *, 0x4) = kScaleOne;
                fn_800A20D8(arg0, row0 + 0xb2c);
                fn_800A20D8(arg0, row0 + 0xb54);
                M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC74;
                M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC78;
                M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
                M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
            }
        } else {
            memset(arg0, 0, 0x88U);
            M2C_FIELD(arg0, u16 *, 0x18) = 0x19;
            M2C_FIELD(arg0, f32 *, 0x8) = kScaleOne;
            M2C_FIELD(arg0, f32 *, 0x4) = kScaleOne;
            fn_800A20D8(arg0, row0 + 0x1128);
            M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC74;
            M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC78;
            M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
            M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC7C;
        }
        break;
    case 10:                                        /* switch 1 */
    case 11:                                        /* switch 1 */
    case 12:                                        /* switch 1 */
    case 13:                                        /* switch 1 */
    case 14:                                        /* switch 1 */
        memset(arg0, 0, 0x88U);
        M2C_FIELD(arg0, u16 *, 0x18) = 0x19;
        M2C_FIELD(arg0, f32 *, 0x8) = kScaleOne;
        M2C_FIELD(arg0, f32 *, 0x4) = kScaleOne;
        switch (language) {                         /* switch 5; irregular */
        case 0:                                     /* switch 5 */
            fn_800A20D8(arg0, row5 + 0x2e5c);
            fn_800A20D8(arg0, row5 + 0x2e84);
            fn_800A20D8(arg0, row5 + 0x2eac);
            fn_800A20D8(arg0, row5 + 0x2ed4);
            break;
        case 1:                                     /* switch 5 */
            if (arg2 != 0) {
                fn_800A20D8(arg0, row5 + 0xfc8);
                fn_800A20D8(arg0, row5 + 0xfa0);
                fn_800A20D8(arg0, row5 + 0xf78);
                fn_800A20D8(arg0, row5 + 0xed8);
                fn_800A20D8(arg0, row5 + 0xf00);
                fn_800A20D8(arg0, row5 + 0xf28);
                fn_800A20D8(arg0, row5 + 0xf50);
            } else {
                fn_800A20D8(arg0, row5 - 0x750);
                fn_800A20D8(arg0, row5 - 0x7f0);
                fn_800A20D8(arg0, row5 - 0x7c8);
                fn_800A20D8(arg0, row5 - 0x7a0);
                fn_800A20D8(arg0, row5 - 0x778);
            }
            break;
        case 2:                                     /* switch 5 */
            if (arg2 != 0) {
                fn_800A20D8(arg0, row6 - 0xacc);
                fn_800A20D8(arg0, row6 - 0xaf4);
                fn_800A20D8(arg0, row6 - 0xb1c);
                fn_800A20D8(arg0, row6 - 0xb44);
                fn_800A20D8(arg0, row6 - 0xbe4);
                fn_800A20D8(arg0, row6 - 0xbbc);
                fn_800A20D8(arg0, row6 - 0xb94);
                fn_800A20D8(arg0, row6 - 0xb6c);
            } else {
                fn_800A20D8(arg0, row6 + 0x808);
                fn_800A20D8(arg0, row6 + 0x768);
                fn_800A20D8(arg0, row6 + 0x790);
                fn_800A20D8(arg0, row6 + 0x7b8);
                fn_800A20D8(arg0, row6 + 0x7e0);
            }
            break;
        case 3:                                     /* switch 5 */
            if (arg2 != 0) {
                fn_800A20D8(arg0, row6 + 0x7088);
                fn_800A20D8(arg0, row6 + 0x7060);
                fn_800A20D8(arg0, row6 + 0x7038);
                fn_800A20D8(arg0, row6 + 0x7010);
                fn_800A20D8(arg0, row6 + 0x6fe8);
                fn_800A20D8(arg0, row6 + 0x6f48);
                fn_800A20D8(arg0, row6 + 0x6f70);
                fn_800A20D8(arg0, row6 + 0x6f98);
                fn_800A20D8(arg0, row6 + 0x6fc0);
            } else {
                fn_800A20D8(arg0, row6 + 0x4efc);
                fn_800A20D8(arg0, row6 + 0x4e5c);
                fn_800A20D8(arg0, row6 + 0x4e84);
                fn_800A20D8(arg0, row6 + 0x4eac);
                fn_800A20D8(arg0, row6 + 0x4ed4);
            }
            break;
        case 4:                                     /* switch 5 */
            if (arg2 != 0) {
                fn_800A20D8(arg0, row7 - 0x78e0);
                fn_800A20D8(arg0, row7 - 0x7908);
                fn_800A20D8(arg0, row7 - 0x79a8);
                fn_800A20D8(arg0, row7 - 0x7980);
                fn_800A20D8(arg0, row7 - 0x7958);
                fn_800A20D8(arg0, row7 - 0x7930);
            } else {
                fn_800A20D8(arg0, row7 - 0x660c);
                fn_800A20D8(arg0, row7 - 0x66ac);
                fn_800A20D8(arg0, row7 - 0x6684);
                fn_800A20D8(arg0, row7 - 0x665c);
                fn_800A20D8(arg0, row7 - 0x6634);
            }
            break;
        case 5:                                     /* switch 5 */
            if (arg2 != 0) {
                fn_800A20D8(arg0, row7 + 0x900);
                fn_800A20D8(arg0, row7 + 0x8d8);
                fn_800A20D8(arg0, row7 + 0x838);
                fn_800A20D8(arg0, row7 + 0x860);
                fn_800A20D8(arg0, row7 + 0x888);
                fn_800A20D8(arg0, row7 + 0x8b0);
            } else {
                fn_800A20D8(arg0, row5 - 0x750);
                fn_800A20D8(arg0, row5 - 0x7f0);
                fn_800A20D8(arg0, row5 - 0x7c8);
                fn_800A20D8(arg0, row5 - 0x7a0);
                fn_800A20D8(arg0, row5 - 0x778);
            }
            break;
        }
        switch ((s32) arg1) {                       /* switch 6; irregular */
        case 10:                                    /* switch 6 */
            if (language == 0) {
                fn_800A20D8(arg0, row5 - 0x5328);
                fn_800A20D8(arg0, row5 - 0x5300);
                fn_800A20D8(arg0, row5 - 0x52d8);
                fn_800A20D8(arg0, row5 - 0x52b0);
                fn_800A20D8(arg0, row5 - 0x5288);
            } else if (language > 0 && language < 6) {
                fn_800A20D8(arg0, row5 - 0x12f8);
                fn_800A20D8(arg0, row5 - 0x1320);
                fn_800A20D8(arg0, row5 - 0x12d0);
                fn_800A20D8(arg0, row5 - 0x12a8);
                fn_800A20D8(arg0, row5 - 0x1280);
                fn_800A20D8(arg0, row5 - 0x1258);
                fn_800A20D8(arg0, row5 - 0x1230);
                fn_800A20D8(arg0, row5 - 0x1208);
                fn_800A20D8(arg0, row5 - 0x11e0);
                fn_800A20D8(arg0, row5 - 0x11b8);
            }
            break;
        case 11:                                    /* switch 6 */
            switch (language) {                     /* switch 7; irregular */
            case 0:                                 /* switch 7 */
                fn_800A20D8(arg0, row5 + 0x2efc);
                fn_800A20D8(arg0, row5 + 0x2f24);
                fn_800A20D8(arg0, row5 + 0x2f4c);
                fn_800A20D8(arg0, row5 + 0x2f74);
                fn_800A20D8(arg0, row5 + 0x2f9c);
                break;
            case 4:                                 /* switch 7 */
            case 1:                                 /* switch 7 */
                fn_800A20D8(arg0, row6 - 0x7f4c);
                fn_800A20D8(arg0, row6 - 0x7f74);
                fn_800A20D8(arg0, row6 - 0x7f24);
                fn_800A20D8(arg0, row6 - 0x7efc);
                fn_800A20D8(arg0, row6 - 0x7ed4);
                fn_800A20D8(arg0, row6 - 0x7eac);
                fn_800A20D8(arg0, row6 - 0x7e84);
                fn_800A20D8(arg0, row6 - 0x7e5c);
                fn_800A20D8(arg0, row6 - 0x7e34);
                fn_800A20D8(arg0, row6 - 0x7e0c);
                fn_800A20D8(arg0, row6 - 0x7de4);
                fn_800A20D8(arg0, row6 - 0x7dbc);
                fn_800A20D8(arg0, row6 - 0x7d94);
                fn_800A20D8(arg0, row6 - 0x7d6c);
                break;
            case 2:                                 /* switch 7 */
                fn_800A20D8(arg0, row6 - 0x2700);
                fn_800A20D8(arg0, row6 - 0x2728);
                fn_800A20D8(arg0, row6 - 0x26d8);
                fn_800A20D8(arg0, row6 - 0x26b0);
                fn_800A20D8(arg0, row6 - 0x2688);
                fn_800A20D8(arg0, row6 - 0x2660);
                fn_800A20D8(arg0, row6 - 0x2638);
                fn_800A20D8(arg0, row6 - 0x2610);
                fn_800A20D8(arg0, row6 - 0x25e8);
                fn_800A20D8(arg0, row6 - 0x25c0);
                fn_800A20D8(arg0, row6 - 0x2598);
                fn_800A20D8(arg0, row6 - 0x2570);
                fn_800A20D8(arg0, row6 - 0x2548);
                fn_800A20D8(arg0, row6 - 0x2520);
                fn_800A20D8(arg0, row6 - 0x24f8);
                break;
            case 3:                                 /* switch 7 */
                fn_800A20D8(arg0, row6 + 0x3a60);
                fn_800A20D8(arg0, row6 + 0x3a88);
                fn_800A20D8(arg0, row6 + 0x3ab0);
                fn_800A20D8(arg0, row6 + 0x3ad8);
                fn_800A20D8(arg0, row6 + 0x3b00);
                fn_800A20D8(arg0, row6 + 0x3b28);
                fn_800A20D8(arg0, row6 + 0x3b50);
                fn_800A20D8(arg0, row6 + 0x3b78);
                break;
            case 5:                                 /* switch 7 */
                fn_800A20D8(arg0, row7 - 0xfa0);
                fn_800A20D8(arg0, row7 - 0xfc8);
                fn_800A20D8(arg0, row7 - 0xf78);
                fn_800A20D8(arg0, row7 - 0xf50);
                fn_800A20D8(arg0, row7 - 0xf28);
                fn_800A20D8(arg0, row7 - 0xf00);
                fn_800A20D8(arg0, row7 - 0xed8);
                fn_800A20D8(arg0, row7 - 0xeb0);
                fn_800A20D8(arg0, row7 - 0xe88);
                fn_800A20D8(arg0, row7 - 0xe60);
                fn_800A20D8(arg0, row7 - 0xe38);
                fn_800A20D8(arg0, row7 - 0xe10);
                fn_800A20D8(arg0, row7 - 0xde8);
                fn_800A20D8(arg0, row7 - 0xdc0);
                fn_800A20D8(arg0, row7 - 0xd98);
                break;
            }
            break;
        case 13:                                    /* switch 6 */
            switch (language) {                     /* switch 8; irregular */
            case 0:                                 /* switch 8 */
                fn_800A20D8(arg0, row7 + 0x23a0);
                fn_800A20D8(arg0, row7 + 0x23c8);
                fn_800A20D8(arg0, row7 + 0x23f0);
                fn_800A20D8(arg0, row7 + 0x2418);
                fn_800A20D8(arg0, row7 + 0x2440);
                fn_800A20D8(arg0, row7 + 0x2468);
                break;
            case 4:                                 /* switch 8 */
            case 1:                                 /* switch 8 */
                fn_800A20D8(arg0, row7 + 0x7ad4);
                fn_800A20D8(arg0, row7 + 0x7aac);
                fn_800A20D8(arg0, row7 + 0x7afc);
                fn_800A20D8(arg0, row7 + 0x7b24);
                fn_800A20D8(arg0, row7 + 0x7b4c);
                fn_800A20D8(arg0, row7 + 0x7b74);
                fn_800A20D8(arg0, row7 + 0x7b9c);
                fn_800A20D8(arg0, row7 + 0x7bc4);
                fn_800A20D8(arg0, row7 + 0x7bec);
                fn_800A20D8(arg0, row7 + 0x7c14);
                fn_800A20D8(arg0, row7 + 0x7c3c);
                fn_800A20D8(arg0, row7 + 0x7c64);
                fn_800A20D8(arg0, row7 + 0x7c8c);
                fn_800A20D8(arg0, row7 + 0x7cb4);
                fn_800A20D8(arg0, row7 + 0x7cdc);
                break;
            case 2:                                 /* switch 8 */
                fn_800A20D8(arg0, row8 - 0x26e0);
                fn_800A20D8(arg0, row8 - 0x2708);
                fn_800A20D8(arg0, row8 - 0x26b8);
                fn_800A20D8(arg0, row8 - 0x2690);
                fn_800A20D8(arg0, row8 - 0x2668);
                fn_800A20D8(arg0, row8 - 0x2640);
                fn_800A20D8(arg0, row8 - 0x2618);
                fn_800A20D8(arg0, row8 - 0x25f0);
                fn_800A20D8(arg0, row8 - 0x24b0);
                fn_800A20D8(arg0, row8 - 0x25c8);
                fn_800A20D8(arg0, row8 - 0x25a0);
                fn_800A20D8(arg0, row8 - 0x2578);
                fn_800A20D8(arg0, row8 - 0x2550);
                fn_800A20D8(arg0, row8 - 0x2528);
                fn_800A20D8(arg0, row8 - 0x2500);
                fn_800A20D8(arg0, row8 - 0x24d8);
                break;
            case 3:                                 /* switch 8 */
                fn_800A20D8(arg0, row8 + 0x1458);
                fn_800A20D8(arg0, row8 + 0x1430);
                fn_800A20D8(arg0, row8 + 0x1480);
                fn_800A20D8(arg0, row8 + 0x14a8);
                fn_800A20D8(arg0, row8 + 0x14d0);
                fn_800A20D8(arg0, row8 + 0x14f8);
                fn_800A20D8(arg0, row8 + 0x1520);
                fn_800A20D8(arg0, row8 + 0x1548);
                fn_800A20D8(arg0, row8 + 0x1570);
                break;
            case 5:                                 /* switch 8 */
                fn_800A20D8(arg0, row8 + 0x639c);
                fn_800A20D8(arg0, row8 + 0x6374);
                fn_800A20D8(arg0, row8 + 0x63c4);
                fn_800A20D8(arg0, row8 + 0x63ec);
                fn_800A20D8(arg0, row8 + 0x6414);
                fn_800A20D8(arg0, row8 + 0x643c);
                fn_800A20D8(arg0, row8 + 0x6464);
                fn_800A20D8(arg0, row8 + 0x648c);
                fn_800A20D8(arg0, row8 + 0x65cc);
                fn_800A20D8(arg0, row8 + 0x64b4);
                fn_800A20D8(arg0, row8 + 0x64dc);
                fn_800A20D8(arg0, row8 + 0x6504);
                fn_800A20D8(arg0, row8 + 0x652c);
                fn_800A20D8(arg0, row8 + 0x6554);
                fn_800A20D8(arg0, row8 + 0x657c);
                fn_800A20D8(arg0, row8 + 0x65a4);
                fn_800A20D8(arg0, row8 + 0x65f4);
                fn_800A20D8(arg0, row8 + 0x661c);
                fn_800A20D8(arg0, row8 + 0x6644);
                break;
            }
            break;
        case 12:                                    /* switch 6 */
            switch (language) {                     /* switch 9; irregular */
            case 0:                                 /* switch 9 */
                fn_800A20D8(arg0, row9 - 0x75a8);
                fn_800A20D8(arg0, row9 - 0x7580);
                fn_800A20D8(arg0, row9 - 0x7558);
                fn_800A20D8(arg0, row9 - 0x7530);
                fn_800A20D8(arg0, row9 - 0x7508);
                fn_800A20D8(arg0, row9 - 0x74e0);
                fn_800A20D8(arg0, row9 - 0x74b8);
                fn_800A20D8(arg0, row9 - 0x7490);
                break;
            case 4:                                 /* switch 9 */
            case 1:                                 /* switch 9 */
                fn_800A20D8(arg0, row9 - 0x2378);
                fn_800A20D8(arg0, row9 - 0x23a0);
                fn_800A20D8(arg0, row9 - 0x2350);
                fn_800A20D8(arg0, row9 - 0x2328);
                fn_800A20D8(arg0, row9 - 0x2300);
                fn_800A20D8(arg0, row9 - 0x22d8);
                fn_800A20D8(arg0, row9 - 0x22b0);
                fn_800A20D8(arg0, row9 - 0x2288);
                fn_800A20D8(arg0, row9 - 0x2260);
                fn_800A20D8(arg0, row9 - 0x2238);
                fn_800A20D8(arg0, row9 - 0x2210);
                fn_800A20D8(arg0, row9 - 0x21e8);
                fn_800A20D8(arg0, row9 - 0x21c0);
                fn_800A20D8(arg0, row9 - 0x2198);
                break;
            case 2:                                 /* switch 9 */
                fn_800A20D8(arg0, row9 + 0x34d4);
                fn_800A20D8(arg0, row9 + 0x34ac);
                fn_800A20D8(arg0, row9 + 0x34fc);
                fn_800A20D8(arg0, row9 + 0x3524);
                fn_800A20D8(arg0, row9 + 0x354c);
                fn_800A20D8(arg0, row9 + 0x3574);
                fn_800A20D8(arg0, row9 + 0x359c);
                fn_800A20D8(arg0, row9 + 0x35c4);
                fn_800A20D8(arg0, row9 + 0x35ec);
                fn_800A20D8(arg0, row9 + 0x3614);
                fn_800A20D8(arg0, row9 + 0x363c);
                fn_800A20D8(arg0, row9 + 0x3664);
                fn_800A20D8(arg0, row9 + 0x368c);
                fn_800A20D8(arg0, row9 + 0x36b4);
                fn_800A20D8(arg0, row9 + 0x36dc);
                break;
            case 3:                                 /* switch 9 */
                fn_800A20D8(arg0, row9 + 0x6934);
                fn_800A20D8(arg0, row9 + 0x695c);
                fn_800A20D8(arg0, row9 + 0x6984);
                fn_800A20D8(arg0, row9 + 0x69ac);
                fn_800A20D8(arg0, row9 + 0x69d4);
                fn_800A20D8(arg0, row9 + 0x69fc);
                fn_800A20D8(arg0, row9 + 0x6a24);
                fn_800A20D8(arg0, row9 + 0x6a4c);
                break;
            case 5:                                 /* switch 9 */
                fn_800A20D8(arg0, row10 - 0x3e08);
                fn_800A20D8(arg0, row10 - 0x3e30);
                fn_800A20D8(arg0, row10 - 0x3de0);
                fn_800A20D8(arg0, row10 - 0x3db8);
                fn_800A20D8(arg0, row10 - 0x3d90);
                fn_800A20D8(arg0, row10 - 0x3d68);
                fn_800A20D8(arg0, row10 - 0x3d40);
                fn_800A20D8(arg0, row10 - 0x3f70);
                fn_800A20D8(arg0, row10 - 0x3f48);
                fn_800A20D8(arg0, row10 - 0x3f20);
                fn_800A20D8(arg0, row10 - 0x3ef8);
                fn_800A20D8(arg0, row10 - 0x3ed0);
                fn_800A20D8(arg0, row10 - 0x3ea8);
                fn_800A20D8(arg0, row10 - 0x3e80);
                fn_800A20D8(arg0, row10 - 0x3e58);
                break;
            }
            break;
        case 14:                                    /* switch 6 */
            switch (language) {                     /* switch 10; irregular */
            case 0:                                 /* switch 10 */
                fn_800A20D8(arg0, row10 - 0x1430);
                fn_800A20D8(arg0, row10 - 0x1408);
                fn_800A20D8(arg0, row10 - 0x13e0);
                fn_800A20D8(arg0, row10 - 0x13b8);
                fn_800A20D8(arg0, row10 - 0x1390);
                fn_800A20D8(arg0, row10 - 0x1368);
                fn_800A20D8(arg0, row10 - 0x1340);
                fn_800A20D8(arg0, row10 - 0x1318);
                fn_800A20D8(arg0, row10 - 0x12f0);
                break;
            default:                                /* switch 10 */
                fn_800A20D8(arg0, row10 + 0x2618);
                fn_800A20D8(arg0, row10 + 0x25f0);
                fn_800A20D8(arg0, row10 + 0x2640);
                fn_800A20D8(arg0, row10 + 0x2668);
                fn_800A20D8(arg0, row10 + 0x2690);
                fn_800A20D8(arg0, row10 + 0x26b8);
                fn_800A20D8(arg0, row10 + 0x26e0);
                fn_800A20D8(arg0, row10 + 0x2708);
                fn_800A20D8(arg0, row10 + 0x2730);
                break;
            case 5:                                 /* switch 10 */
                fn_800A20D8(arg0, row10 + 0x5988);
                fn_800A20D8(arg0, row10 + 0x59b0);
                fn_800A20D8(arg0, row10 + 0x59d8);
                fn_800A20D8(arg0, row10 + 0x5a00);
                fn_800A20D8(arg0, row10 + 0x5a28);
                fn_800A20D8(arg0, row10 + 0x5a50);
                fn_800A20D8(arg0, row10 + 0x5a78);
                fn_800A20D8(arg0, row10 + 0x5aa0);
                break;
            }
            break;
        }
        M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC80;
        M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC80;
        M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
        M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
        break;
    case 15:                                        /* switch 1 */
        memset(arg0, 0, 0x88U);
        M2C_FIELD(arg0, u16 *, 0x18) = 0x19;
        M2C_FIELD(arg0, f32 *, 0x8) = kScaleOne;
        M2C_FIELD(arg0, f32 *, 0x4) = kScaleOne;
        fn_800A20D8(arg0, row10 + 0x5d30);
        M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC84;
        M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC70;
        M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC88;
        M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC88;
        break;
    case 16:                                        /* switch 1 */
        memset(arg0, 0, 0x88U);
        M2C_FIELD(arg0, u16 *, 0x18) = 0x19;
        M2C_FIELD(arg0, f32 *, 0x8) = kScaleOne;
        M2C_FIELD(arg0, f32 *, 0x4) = kScaleOne;
        fn_800A20D8(arg0, row10 + 0x6070);
        M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC8C;
        M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC70;
        M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC88;
        M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC88;
        break;
    case 17:                                        /* switch 1 */
        memset(arg0, 0, 0x88U);
        M2C_FIELD(arg0, u16 *, 0x18) = 0x19;
        M2C_FIELD(arg0, f32 *, 0x8) = kScaleOne;
        M2C_FIELD(arg0, f32 *, 0x4) = kScaleOne;
        fn_800A20D8(arg0, row10 + 0x63dc);
        M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC90;
        M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC70;
        M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC88;
        M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC88;
        break;
    case 18:                                        /* switch 1 */
        memset(arg0, 0, 0x88U);
        M2C_FIELD(arg0, u16 *, 0x18) = 0x19;
        M2C_FIELD(arg0, f32 *, 0x8) = kScaleOne;
        M2C_FIELD(arg0, f32 *, 0x4) = kScaleOne;
        fn_800A20D8(arg0, row10 + 0x63dc);
        M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC94;
        M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC70;
        M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC88;
        M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC88;
        break;
    case 19:                                        /* switch 1 */
        memset(arg0, 0, 0x88U);
        M2C_FIELD(arg0, u16 *, 0x18) = 0x19;
        M2C_FIELD(arg0, f32 *, 0x8) = kScaleOne;
        M2C_FIELD(arg0, f32 *, 0x4) = kScaleOne;
        fn_800A20D8(arg0, row10 + 0x63dc);
        M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC98;
        M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC70;
        M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC88;
        M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC88;
        break;
    case 20:                                        /* switch 1 */
        memset(arg0, 0, 0x88U);
        M2C_FIELD(arg0, u16 *, 0x18) = 0x19;
        M2C_FIELD(arg0, f32 *, 0x8) = kScaleOne;
        M2C_FIELD(arg0, f32 *, 0x4) = kScaleOne;
        fn_800A20D8(arg0, row10 + 0x63dc);
        M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC98;
        M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC70;
        M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC88;
        M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC88;
        break;
    case 21:                                        /* switch 1 */
    case 22:                                        /* switch 1 */
    case 23:                                        /* switch 1 */
    case 24:                                        /* switch 1 */
    case 25:                                        /* switch 1 */
        memset(arg0, 0, 0x88U);
        M2C_FIELD(arg0, u16 *, 0x18) = 0x19;
        M2C_FIELD(arg0, f32 *, 0x8) = kScaleOne;
        M2C_FIELD(arg0, f32 *, 0x4) = kScaleOne;
        switch ((s32) arg1) {                       /* switch 11; irregular */
        case 21:                                    /* switch 11 */
            switch (language) {                     /* switch 12; irregular */
            case 0:                                 /* switch 12 */
                fn_800A20D8(arg0, row11 - 0x32bc);
                fn_800A20D8(arg0, row11 - 0x3294);
                fn_800A20D8(arg0, row11 - 0x326c);
                fn_800A20D8(arg0, row11 - 0x3244);
                fn_800A20D8(arg0, row11 - 0x321c);
                break;
            default:                                /* switch 12 */
                fn_800A20D8(arg0, row11 - 0x14bc);
                fn_800A20D8(arg0, row11 - 0x1494);
                fn_800A20D8(arg0, row11 - 0x146c);
                fn_800A20D8(arg0, row11 - 0x1444);
                fn_800A20D8(arg0, row11 - 0x141c);
                fn_800A20D8(arg0, row11 - 0x13f4);
                fn_800A20D8(arg0, row11 - 0x13cc);
                fn_800A20D8(arg0, row11 - 0x13a4);
                fn_800A20D8(arg0, row11 - 0x137c);
                fn_800A20D8(arg0, row11 - 0x1354);
                break;
            case 5:                                 /* switch 12 */
                fn_800A20D8(arg0, row11 - 0x14bc);
                fn_800A20D8(arg0, row11 - 0x1494);
                fn_800A20D8(arg0, row11 - 0x146c);
                fn_800A20D8(arg0, row11 - 0x1444);
                fn_800A20D8(arg0, row11 - 0x141c);
                fn_800A20D8(arg0, row11 - 0x13f4);
                fn_800A20D8(arg0, row11 - 0x13cc);
                fn_800A20D8(arg0, row11 - 0x13a4);
                fn_800A20D8(arg0, row11 - 0x137c);
                fn_800A20D8(arg0, row11 - 0x1354);
                break;
            }
            break;
        case 22:                                    /* switch 11 */
            switch (language) {                     /* switch 13; irregular */
            case 0:                                 /* switch 13 */
                fn_800A20D8(arg0, row11 - 0x4220);
                fn_800A20D8(arg0, row11 - 0x41f8);
                fn_800A20D8(arg0, row11 - 0x41d0);
                fn_800A20D8(arg0, row11 - 0x41a8);
                fn_800A20D8(arg0, row11 - 0x4180);
                break;
            case 4:                                 /* switch 13 */
            case 1:                                 /* switch 13 */
                fn_800A20D8(arg0, row11 + 0x174c);
                fn_800A20D8(arg0, row11 + 0x17c4);
                fn_800A20D8(arg0, row11 + 0x15bc);
                fn_800A20D8(arg0, row11 + 0x15e4);
                fn_800A20D8(arg0, row11 + 0x160c);
                fn_800A20D8(arg0, row11 + 0x1634);
                fn_800A20D8(arg0, row11 + 0x165c);
                fn_800A20D8(arg0, row11 + 0x1684);
                fn_800A20D8(arg0, row11 + 0x16ac);
                fn_800A20D8(arg0, row11 + 0x16d4);
                fn_800A20D8(arg0, row11 + 0x16fc);
                fn_800A20D8(arg0, row11 + 0x1724);
                fn_800A20D8(arg0, row11 + 0x1774);
                fn_800A20D8(arg0, row11 + 0x179c);
                break;
            case 2:                                 /* switch 13 */
                fn_800A20D8(arg0, row12 - 0x45b8);
                fn_800A20D8(arg0, row12 - 0x4590);
                fn_800A20D8(arg0, row12 - 0x4518);
                fn_800A20D8(arg0, row12 - 0x4748);
                fn_800A20D8(arg0, row12 - 0x4720);
                fn_800A20D8(arg0, row12 - 0x46f8);
                fn_800A20D8(arg0, row12 - 0x4680);
                fn_800A20D8(arg0, row12 - 0x46a8);
                fn_800A20D8(arg0, row12 - 0x4630);
                fn_800A20D8(arg0, row12 - 0x4658);
                fn_800A20D8(arg0, row12 - 0x46d0);
                fn_800A20D8(arg0, row12 - 0x4608);
                fn_800A20D8(arg0, row12 - 0x45e0);
                fn_800A20D8(arg0, row12 - 0x4568);
                fn_800A20D8(arg0, row12 - 0x4540);
                break;
            case 3:                                 /* switch 13 */
                fn_800A20D8(arg0, row12 + 0x31dc);
                fn_800A20D8(arg0, row12 + 0x3204);
                fn_800A20D8(arg0, row12 + 0x322c);
                fn_800A20D8(arg0, row12 + 0x3254);
                fn_800A20D8(arg0, row12 + 0x327c);
                fn_800A20D8(arg0, row12 + 0x32a4);
                fn_800A20D8(arg0, row12 + 0x32cc);
                fn_800A20D8(arg0, row12 + 0x32f4);
                break;
            case 5:                                 /* switch 13 */
                fn_800A20D8(arg0, row13 - 0x6b00);
                fn_800A20D8(arg0, row13 - 0x6ad8);
                fn_800A20D8(arg0, row13 - 0x6a60);
                fn_800A20D8(arg0, row13 - 0x6c90);
                fn_800A20D8(arg0, row13 - 0x6c68);
                fn_800A20D8(arg0, row13 - 0x6c40);
                fn_800A20D8(arg0, row13 - 0x6bc8);
                fn_800A20D8(arg0, row13 - 0x6bf0);
                fn_800A20D8(arg0, row13 - 0x6b78);
                fn_800A20D8(arg0, row13 - 0x6ba0);
                fn_800A20D8(arg0, row13 - 0x6c18);
                fn_800A20D8(arg0, row13 - 0x6b50);
                fn_800A20D8(arg0, row13 - 0x6b28);
                fn_800A20D8(arg0, row13 - 0x6ab0);
                fn_800A20D8(arg0, row13 - 0x6a88);
                break;
            }
            break;
        case 23:                                    /* switch 11 */
            switch (language) {                     /* switch 14; irregular */
            case 0:                                 /* switch 14 */
                fn_800A20D8(arg0, row11 - 0x6db0);
                fn_800A20D8(arg0, row11 - 0x6d88);
                fn_800A20D8(arg0, row11 - 0x6d60);
                fn_800A20D8(arg0, row11 - 0x6d38);
                fn_800A20D8(arg0, row11 - 0x6d10);
                fn_800A20D8(arg0, row11 - 0x6ce8);
                fn_800A20D8(arg0, row11 - 0x6cc0);
                fn_800A20D8(arg0, row11 - 0x6c98);
                break;
            case 4:                                 /* switch 14 */
            case 1:                                 /* switch 14 */
                fn_800A20D8(arg0, row12 - 0x73bc);
                fn_800A20D8(arg0, row12 - 0x7344);
                fn_800A20D8(arg0, row12 - 0x754c);
                fn_800A20D8(arg0, row12 - 0x7524);
                fn_800A20D8(arg0, row12 - 0x74fc);
                fn_800A20D8(arg0, row12 - 0x74d4);
                fn_800A20D8(arg0, row12 - 0x74ac);
                fn_800A20D8(arg0, row12 - 0x7484);
                fn_800A20D8(arg0, row12 - 0x745c);
                fn_800A20D8(arg0, row12 - 0x7434);
                fn_800A20D8(arg0, row12 - 0x740c);
                fn_800A20D8(arg0, row12 - 0x73e4);
                fn_800A20D8(arg0, row12 - 0x7394);
                fn_800A20D8(arg0, row12 - 0x736c);
                break;
            case 2:                                 /* switch 14 */
                fn_800A20D8(arg0, row12 + 0x19b4);
                fn_800A20D8(arg0, row12 + 0x19dc);
                fn_800A20D8(arg0, row12 + 0x1a54);
                fn_800A20D8(arg0, row12 + 0x1824);
                fn_800A20D8(arg0, row12 + 0x184c);
                fn_800A20D8(arg0, row12 + 0x1874);
                fn_800A20D8(arg0, row12 + 0x189c);
                fn_800A20D8(arg0, row12 + 0x18c4);
                fn_800A20D8(arg0, row12 + 0x18ec);
                fn_800A20D8(arg0, row12 + 0x1914);
                fn_800A20D8(arg0, row12 + 0x193c);
                fn_800A20D8(arg0, row12 + 0x1964);
                fn_800A20D8(arg0, row12 + 0x198c);
                fn_800A20D8(arg0, row12 + 0x1a04);
                fn_800A20D8(arg0, row12 + 0x1a2c);
                break;
            case 3:                                 /* switch 14 */
                fn_800A20D8(arg0, row12 + 0x6630);
                fn_800A20D8(arg0, row12 + 0x6658);
                fn_800A20D8(arg0, row12 + 0x6680);
                fn_800A20D8(arg0, row12 + 0x66a8);
                fn_800A20D8(arg0, row12 + 0x66d0);
                fn_800A20D8(arg0, row12 + 0x66f8);
                fn_800A20D8(arg0, row12 + 0x6720);
                fn_800A20D8(arg0, row12 + 0x6748);
                break;
            case 5:                                 /* switch 14 */
                fn_800A20D8(arg0, row13 - 0x3ca8);
                fn_800A20D8(arg0, row13 - 0x3c80);
                fn_800A20D8(arg0, row13 - 0x3c08);
                fn_800A20D8(arg0, row13 - 0x3e38);
                fn_800A20D8(arg0, row13 - 0x3e10);
                fn_800A20D8(arg0, row13 - 0x3de8);
                fn_800A20D8(arg0, row13 - 0x3dc0);
                fn_800A20D8(arg0, row13 - 0x3d98);
                fn_800A20D8(arg0, row13 - 0x3d70);
                fn_800A20D8(arg0, row13 - 0x3d48);
                fn_800A20D8(arg0, row13 - 0x3d20);
                fn_800A20D8(arg0, row13 - 0x3cf8);
                fn_800A20D8(arg0, row13 - 0x3cd0);
                fn_800A20D8(arg0, row13 - 0x3c58);
                fn_800A20D8(arg0, row13 - 0x3c30);
                break;
            }
            break;
        case 24:                                    /* switch 11 */
            switch (language) {                     /* switch 15; irregular */
            case 0:                                 /* switch 15 */
                fn_800A20D8(arg0, row10 + 0x7a00);
                fn_800A20D8(arg0, row10 + 0x7a28);
                fn_800A20D8(arg0, row10 + 0x7a50);
                fn_800A20D8(arg0, row10 + 0x7a78);
                fn_800A20D8(arg0, row10 + 0x7aa0);
                fn_800A20D8(arg0, row10 + 0x7ac8);
                break;
            case 4:                                 /* switch 15 */
            case 1:                                 /* switch 15 */
                fn_800A20D8(arg0, row11 + 0x4550);
                fn_800A20D8(arg0, row11 + 0x4578);
                fn_800A20D8(arg0, row11 + 0x45f0);
                fn_800A20D8(arg0, row11 + 0x43c0);
                fn_800A20D8(arg0, row11 + 0x43e8);
                fn_800A20D8(arg0, row11 + 0x4410);
                fn_800A20D8(arg0, row11 + 0x4438);
                fn_800A20D8(arg0, row11 + 0x4460);
                fn_800A20D8(arg0, row11 + 0x4488);
                fn_800A20D8(arg0, row11 + 0x44b0);
                fn_800A20D8(arg0, row11 + 0x44d8);
                fn_800A20D8(arg0, row11 + 0x4500);
                fn_800A20D8(arg0, row11 + 0x4528);
                fn_800A20D8(arg0, row11 + 0x45a0);
                fn_800A20D8(arg0, row11 + 0x45c8);
                break;
            case 2:                                 /* switch 15 */
                fn_800A20D8(arg0, row12 - 0x14a0);
                fn_800A20D8(arg0, row12 - 0x1478);
                fn_800A20D8(arg0, row12 - 0x1400);
                fn_800A20D8(arg0, row12 - 0x1630);
                fn_800A20D8(arg0, row12 - 0x1608);
                fn_800A20D8(arg0, row12 - 0x15e0);
                fn_800A20D8(arg0, row12 - 0x15b8);
                fn_800A20D8(arg0, row12 - 0x1590);
                fn_800A20D8(arg0, row12 - 0x1568);
                fn_800A20D8(arg0, row12 - 0x1540);
                fn_800A20D8(arg0, row12 - 0x1518);
                fn_800A20D8(arg0, row12 - 0x14f0);
                fn_800A20D8(arg0, row12 - 0x14c8);
                fn_800A20D8(arg0, row12 - 0x1450);
                fn_800A20D8(arg0, row12 - 0x1428);
                fn_800A20D8(arg0, row12 - 0x13d8);
                break;
            case 3:                                 /* switch 15 */
                fn_800A20D8(arg0, row12 + 0x4d68);
                fn_800A20D8(arg0, row12 + 0x4d90);
                fn_800A20D8(arg0, row12 + 0x4db8);
                fn_800A20D8(arg0, row12 + 0x4de0);
                fn_800A20D8(arg0, row12 + 0x4e08);
                fn_800A20D8(arg0, row12 + 0x4e30);
                fn_800A20D8(arg0, row12 + 0x4e58);
                fn_800A20D8(arg0, row12 + 0x4e80);
                fn_800A20D8(arg0, row12 + 0x4ea8);
                break;
            case 5:                                 /* switch 15 */
                fn_800A20D8(arg0, row13 - 0x2cc);
                fn_800A20D8(arg0, row13 - 0x2a4);
                fn_800A20D8(arg0, row13 - 0x22c);
                fn_800A20D8(arg0, row13 - 0x45c);
                fn_800A20D8(arg0, row13 - 0x434);
                fn_800A20D8(arg0, row13 - 0x40c);
                fn_800A20D8(arg0, row13 - 0x3e4);
                fn_800A20D8(arg0, row13 - 0x3bc);
                fn_800A20D8(arg0, row13 - 0x394);
                fn_800A20D8(arg0, row13 - 0x36c);
                fn_800A20D8(arg0, row13 - 0x344);
                fn_800A20D8(arg0, row13 - 0x31c);
                fn_800A20D8(arg0, row13 - 0x2f4);
                fn_800A20D8(arg0, row13 - 0x27c);
                fn_800A20D8(arg0, row13 - 0x254);
                fn_800A20D8(arg0, row13 - 0x204);
                fn_800A20D8(arg0, row13 - 0x1dc);
                fn_800A20D8(arg0, row13 - 0x1b4);
                fn_800A20D8(arg0, row13 - 0x18c);
                break;
            }
            break;
        case 25:                                    /* switch 11 */
            switch (language) {                     /* switch 16; irregular */
            case 0:                                 /* switch 16 */
                fn_800A20D8(arg0, row11 - 0x5224);
                fn_800A20D8(arg0, row11 - 0x51fc);
                fn_800A20D8(arg0, row11 - 0x51d4);
                fn_800A20D8(arg0, row11 - 0x51ac);
                fn_800A20D8(arg0, row11 - 0x5184);
                fn_800A20D8(arg0, row11 - 0x515c);
                fn_800A20D8(arg0, row11 - 0x5134);
                fn_800A20D8(arg0, row11 - 0x510c);
                fn_800A20D8(arg0, row11 - 0x50e4);
                break;
            default:                                /* switch 16 */
                fn_800A20D8(arg0, row11 + 0x6064);
                fn_800A20D8(arg0, row11 + 0x608c);
                fn_800A20D8(arg0, row11 + 0x60b4);
                fn_800A20D8(arg0, row11 + 0x60dc);
                fn_800A20D8(arg0, row11 + 0x6104);
                fn_800A20D8(arg0, row11 + 0x612c);
                fn_800A20D8(arg0, row11 + 0x6154);
                fn_800A20D8(arg0, row11 + 0x617c);
                fn_800A20D8(arg0, row11 + 0x61a4);
                break;
            case 5:                                 /* switch 16 */
                fn_800A20D8(arg0, row13 + 0x15fc);
                fn_800A20D8(arg0, row13 + 0x1624);
                fn_800A20D8(arg0, row13 + 0x164c);
                fn_800A20D8(arg0, row13 + 0x1674);
                fn_800A20D8(arg0, row13 + 0x169c);
                fn_800A20D8(arg0, row13 + 0x16c4);
                fn_800A20D8(arg0, row13 + 0x16ec);
                fn_800A20D8(arg0, row13 + 0x1714);
                break;
            }
            break;
        }
        M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC80;
        M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC80;
        M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
        M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
        break;
    }
    M2C_FIELD(arg0, u16 *, 0x1C) = arg1;
}
