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
 * element addresses to MaybeAppendCurveSampleRef (was fn_800A20D8, now
 * landed TRUE 100% - see game/fn_800A20D8.c) one at a time - NOT a copy or
 * evaluation of each record's contents, but a bounds-checked append of the
 * raw record POINTER into *arg0's own capped (up to 25) pointer array, so
 * *arg0 ends up as a small reference list of SweepCurveSample-family
 * records for some still-unidentified later consumer to walk. Every one of
 * those addresses is computed here as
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
 * byte-identical. MaybeAppendCurveSampleRef (called 687 times here) is a
 * separate, smaller function - landed TRUE 100%, see game/fn_800A20D8.c's
 * own header for the full writeup. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GetLanguage.h"
#include "game/fn_800A20D8.h"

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

/* MaybeAppendCurveSampleRef (was fn_800A20D8): landed 2026-09-04, TRUE
 * 100% - see game/fn_800A20D8.c's own header for the full disasm-confirmed
 * writeup. Bounds-checked, order-preserving "append a pointer": stores
 * `src` itself (not a copy of the 44-byte record it points at) into
 * dest's own capped pointer array at +0x20 if dest's count (+0x1A) is
 * still below its capacity (+0x18, always 0x19==25 here), returns
 * TRUE/FALSE accordingly. Every call site below discards the return
 * value - none of these per-(type,language) lists ever reach 25 entries.
 * Real declaration: game/fn_800A20D8.h. */

void fn_800A2114(void *arg0, u16 arg1, s32 arg2) {
    /* real ground-truth disasm: one lis/addi pair materializes row0's
     * address once, then 13 more `addis` off that SAME register reach
     * row1..row13 (each exactly 0x10000 further than the last) - genuine
     * MWCC shared-base-register reuse, not real indexing inside
     * lbl_8017E218's own declared 0x134-byte object. Declared here as 14
     * separate locals (matching retail's real r17-r30 register usage,
     * skipping r14/r15/r16/r31 which hold arg2/arg0/arg1/language) so
     * every MaybeAppendCurveSampleRef() call site below can reference the SAME base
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
            MaybeAppendCurveSampleRef(arg0, row0 + 0x2e50);
            MaybeAppendCurveSampleRef(arg0, row0 + 0x2e00);
            MaybeAppendCurveSampleRef(arg0, row0 + 0x2ea0);
            MaybeAppendCurveSampleRef(arg0, row0 + 0x2e28);
            MaybeAppendCurveSampleRef(arg0, row0 + 0x2dd8);
            MaybeAppendCurveSampleRef(arg0, row0 + 0x2e78);
            break;
        case 1:                                     /* switch 2 */
            MaybeAppendCurveSampleRef(arg0, row0 + 0x55c0);
            MaybeAppendCurveSampleRef(arg0, row0 + 0x5570);
            MaybeAppendCurveSampleRef(arg0, row0 + 0x5610);
            MaybeAppendCurveSampleRef(arg0, row0 + 0x5598);
            MaybeAppendCurveSampleRef(arg0, row0 + 0x5548);
            MaybeAppendCurveSampleRef(arg0, row0 + 0x55e8);
            MaybeAppendCurveSampleRef(arg0, row0 + 0x5638);
            MaybeAppendCurveSampleRef(arg0, row0 + 0x5660);
            break;
        case 2:                                     /* switch 2 */
            MaybeAppendCurveSampleRef(arg0, row1 - 0x7370);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x7410);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x7460);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x73c0);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x7438);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x7488);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x73e8);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x7398);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x7348);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x7320);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x72f8);
            break;
        case 3:                                     /* switch 2 */
            MaybeAppendCurveSampleRef(arg0, row1 - 0x5fc0);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x5f70);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x5f98);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x5fe8);
            break;
        case 4:                                     /* switch 2 */
            MaybeAppendCurveSampleRef(arg0, row1 - 0x3380);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x33d0);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x3330);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x33a8);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x33f8);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x3358);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x3308);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x32e0);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x32b8);
            break;
        case 5:                                     /* switch 2 */
            MaybeAppendCurveSampleRef(arg0, row1 - 0x1f80);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x1f30);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x1f58);
            MaybeAppendCurveSampleRef(arg0, row1 - 0x1fa8);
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
            MaybeAppendCurveSampleRef(arg0, row1 + 0x189c);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x184c);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x1914);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x1874);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x18ec);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x1824);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x193c);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x18c4);
            break;
        case 1:                                     /* switch 3 */
            MaybeAppendCurveSampleRef(arg0, row1 + 0x6a4c);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x69fc);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x6ac4);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x6a24);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x6a9c);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x6aec);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x6a74);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x69d4);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x6b14);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x6b3c);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x6b64);
            MaybeAppendCurveSampleRef(arg0, row1 + 0x6b8c);
            break;
        case 2:                                     /* switch 3 */
            MaybeAppendCurveSampleRef(arg0, row2 - 0x3b74);
            MaybeAppendCurveSampleRef(arg0, row2 - 0x3d2c);
            MaybeAppendCurveSampleRef(arg0, row2 - 0x3c64);
            MaybeAppendCurveSampleRef(arg0, row2 - 0x3d04);
            MaybeAppendCurveSampleRef(arg0, row2 - 0x3c8c);
            MaybeAppendCurveSampleRef(arg0, row2 - 0x3c3c);
            MaybeAppendCurveSampleRef(arg0, row2 - 0x3cb4);
            MaybeAppendCurveSampleRef(arg0, row2 - 0x3d54);
            MaybeAppendCurveSampleRef(arg0, row2 - 0x3c14);
            MaybeAppendCurveSampleRef(arg0, row2 - 0x3bec);
            MaybeAppendCurveSampleRef(arg0, row2 - 0x3bc4);
            MaybeAppendCurveSampleRef(arg0, row2 - 0x3b9c);
            MaybeAppendCurveSampleRef(arg0, row2 - 0x3cdc);
            break;
        case 3:                                     /* switch 3 */
            MaybeAppendCurveSampleRef(arg0, row2 + 0xf40);
            MaybeAppendCurveSampleRef(arg0, row2 + 0xef0);
            MaybeAppendCurveSampleRef(arg0, row2 + 0xfb8);
            MaybeAppendCurveSampleRef(arg0, row2 + 0xf18);
            MaybeAppendCurveSampleRef(arg0, row2 + 0xf90);
            MaybeAppendCurveSampleRef(arg0, row2 + 0xfe0);
            MaybeAppendCurveSampleRef(arg0, row2 + 0xf68);
            MaybeAppendCurveSampleRef(arg0, row2 + 0xec8);
            MaybeAppendCurveSampleRef(arg0, row2 + 0x1008);
            MaybeAppendCurveSampleRef(arg0, row2 + 0x1030);
            MaybeAppendCurveSampleRef(arg0, row2 + 0x1058);
            break;
        case 4:                                     /* switch 3 */
            MaybeAppendCurveSampleRef(arg0, row3 - 0x7920);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x7970);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x78a8);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x7948);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x78d0);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x7880);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x78f8);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x7998);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x7858);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x7830);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x7808);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x77e0);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x77b8);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x7790);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x7768);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x7740);
            break;
        case 5:                                     /* switch 3 */
            MaybeAppendCurveSampleRef(arg0, row3 - 0x33c0);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x3410);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x3370);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x33e8);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x3348);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x3398);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x3320);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x32f8);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x32d0);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x32a8);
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
            MaybeAppendCurveSampleRef(arg0, row3 - 0xd4);
            MaybeAppendCurveSampleRef(arg0, row3 - 0xac);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x84);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x5c);
            MaybeAppendCurveSampleRef(arg0, row3 - 0x34);
            M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC70;
            M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC70;
            M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
            M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
            break;
        case 1:                                     /* switch 4 */
            MaybeAppendCurveSampleRef(arg0, row3 + 0x3bc4);
            MaybeAppendCurveSampleRef(arg0, row3 + 0x3bec);
            MaybeAppendCurveSampleRef(arg0, row3 + 0x3c14);
            MaybeAppendCurveSampleRef(arg0, row3 + 0x3c3c);
            MaybeAppendCurveSampleRef(arg0, row3 + 0x3c64);
            MaybeAppendCurveSampleRef(arg0, row3 + 0x3c8c);
            M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC70;
            M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC70;
            M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
            M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
            break;
        case 2:                                     /* switch 4 */
            MaybeAppendCurveSampleRef(arg0, row4 - 0x7334);
            MaybeAppendCurveSampleRef(arg0, row4 - 0x730c);
            MaybeAppendCurveSampleRef(arg0, row4 - 0x72e4);
            MaybeAppendCurveSampleRef(arg0, row4 - 0x72bc);
            MaybeAppendCurveSampleRef(arg0, row4 - 0x7294);
            MaybeAppendCurveSampleRef(arg0, row4 - 0x726c);
            MaybeAppendCurveSampleRef(arg0, row4 - 0x7244);
            MaybeAppendCurveSampleRef(arg0, row4 - 0x721c);
            M2C_FIELD(arg0, f32 *, 0x4) = lbl_8029EC70;
            M2C_FIELD(arg0, f32 *, 0x8) = lbl_8029EC70;
            M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
            M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
            break;
        case 3:                                     /* switch 4 */
            MaybeAppendCurveSampleRef(arg0, row4 - 0xd94);
            MaybeAppendCurveSampleRef(arg0, row4 - 0xd6c);
            MaybeAppendCurveSampleRef(arg0, row4 - 0xd44);
            MaybeAppendCurveSampleRef(arg0, row4 - 0xd1c);
            MaybeAppendCurveSampleRef(arg0, row4 - 0xcf4);
            MaybeAppendCurveSampleRef(arg0, row4 - 0xccc);
            MaybeAppendCurveSampleRef(arg0, row4 - 0xca4);
            MaybeAppendCurveSampleRef(arg0, row4 - 0xc7c);
            MaybeAppendCurveSampleRef(arg0, row4 - 0xc54);
            MaybeAppendCurveSampleRef(arg0, row4 - 0xc2c);
            M2C_FIELD(arg0, f32 *, 0x4) = local[language * 2];
            M2C_FIELD(arg0, f32 *, 0x8) = local[language * 2 + 1];
            M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
            M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
            break;
        case 4:                                     /* switch 4 */
            MaybeAppendCurveSampleRef(arg0, row4 + 0x4414);
            MaybeAppendCurveSampleRef(arg0, row4 + 0x443c);
            MaybeAppendCurveSampleRef(arg0, row4 + 0x4464);
            MaybeAppendCurveSampleRef(arg0, row4 + 0x448c);
            MaybeAppendCurveSampleRef(arg0, row4 + 0x44b4);
            MaybeAppendCurveSampleRef(arg0, row4 + 0x44dc);
            MaybeAppendCurveSampleRef(arg0, row4 + 0x4504);
            MaybeAppendCurveSampleRef(arg0, row4 + 0x452c);
            M2C_FIELD(arg0, f32 *, 0x4) = local[language * 2];
            M2C_FIELD(arg0, f32 *, 0x8) = local[language * 2 + 1];
            M2C_FIELD(arg0, f32 *, 0x10) = lbl_8029EC68;
            M2C_FIELD(arg0, f32 *, 0x14) = lbl_8029EC6C;
            break;
        case 5:                                     /* switch 4 */
            MaybeAppendCurveSampleRef(arg0, row5 - 0x6a94);
            MaybeAppendCurveSampleRef(arg0, row5 - 0x6a6c);
            MaybeAppendCurveSampleRef(arg0, row5 - 0x6a44);
            MaybeAppendCurveSampleRef(arg0, row5 - 0x6a1c);
            MaybeAppendCurveSampleRef(arg0, row5 - 0x69f4);
            MaybeAppendCurveSampleRef(arg0, row5 - 0x69cc);
            MaybeAppendCurveSampleRef(arg0, row5 - 0x69a4);
            MaybeAppendCurveSampleRef(arg0, row5 - 0x697c);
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
                MaybeAppendCurveSampleRef(arg0, row0 + 0xb2c);
                MaybeAppendCurveSampleRef(arg0, row0 + 0xb54);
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
            MaybeAppendCurveSampleRef(arg0, row0 + 0x1128);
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
            MaybeAppendCurveSampleRef(arg0, row5 + 0x2e5c);
            MaybeAppendCurveSampleRef(arg0, row5 + 0x2e84);
            MaybeAppendCurveSampleRef(arg0, row5 + 0x2eac);
            MaybeAppendCurveSampleRef(arg0, row5 + 0x2ed4);
            break;
        case 1:                                     /* switch 5 */
            if (arg2 != 0) {
                MaybeAppendCurveSampleRef(arg0, row5 + 0xfc8);
                MaybeAppendCurveSampleRef(arg0, row5 + 0xfa0);
                MaybeAppendCurveSampleRef(arg0, row5 + 0xf78);
                MaybeAppendCurveSampleRef(arg0, row5 + 0xed8);
                MaybeAppendCurveSampleRef(arg0, row5 + 0xf00);
                MaybeAppendCurveSampleRef(arg0, row5 + 0xf28);
                MaybeAppendCurveSampleRef(arg0, row5 + 0xf50);
            } else {
                MaybeAppendCurveSampleRef(arg0, row5 - 0x750);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x7f0);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x7c8);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x7a0);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x778);
            }
            break;
        case 2:                                     /* switch 5 */
            if (arg2 != 0) {
                MaybeAppendCurveSampleRef(arg0, row6 - 0xacc);
                MaybeAppendCurveSampleRef(arg0, row6 - 0xaf4);
                MaybeAppendCurveSampleRef(arg0, row6 - 0xb1c);
                MaybeAppendCurveSampleRef(arg0, row6 - 0xb44);
                MaybeAppendCurveSampleRef(arg0, row6 - 0xbe4);
                MaybeAppendCurveSampleRef(arg0, row6 - 0xbbc);
                MaybeAppendCurveSampleRef(arg0, row6 - 0xb94);
                MaybeAppendCurveSampleRef(arg0, row6 - 0xb6c);
            } else {
                MaybeAppendCurveSampleRef(arg0, row6 + 0x808);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x768);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x790);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x7b8);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x7e0);
            }
            break;
        case 3:                                     /* switch 5 */
            if (arg2 != 0) {
                MaybeAppendCurveSampleRef(arg0, row6 + 0x7088);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x7060);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x7038);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x7010);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x6fe8);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x6f48);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x6f70);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x6f98);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x6fc0);
            } else {
                MaybeAppendCurveSampleRef(arg0, row6 + 0x4efc);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x4e5c);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x4e84);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x4eac);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x4ed4);
            }
            break;
        case 4:                                     /* switch 5 */
            if (arg2 != 0) {
                MaybeAppendCurveSampleRef(arg0, row7 - 0x78e0);
                MaybeAppendCurveSampleRef(arg0, row7 - 0x7908);
                MaybeAppendCurveSampleRef(arg0, row7 - 0x79a8);
                MaybeAppendCurveSampleRef(arg0, row7 - 0x7980);
                MaybeAppendCurveSampleRef(arg0, row7 - 0x7958);
                MaybeAppendCurveSampleRef(arg0, row7 - 0x7930);
            } else {
                MaybeAppendCurveSampleRef(arg0, row7 - 0x660c);
                MaybeAppendCurveSampleRef(arg0, row7 - 0x66ac);
                MaybeAppendCurveSampleRef(arg0, row7 - 0x6684);
                MaybeAppendCurveSampleRef(arg0, row7 - 0x665c);
                MaybeAppendCurveSampleRef(arg0, row7 - 0x6634);
            }
            break;
        case 5:                                     /* switch 5 */
            if (arg2 != 0) {
                MaybeAppendCurveSampleRef(arg0, row7 + 0x900);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x8d8);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x838);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x860);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x888);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x8b0);
            } else {
                MaybeAppendCurveSampleRef(arg0, row5 - 0x750);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x7f0);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x7c8);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x7a0);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x778);
            }
            break;
        }
        switch ((s32) arg1) {                       /* switch 6; irregular */
        case 10:                                    /* switch 6 */
            if (language == 0) {
                MaybeAppendCurveSampleRef(arg0, row5 - 0x5328);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x5300);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x52d8);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x52b0);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x5288);
            } else if (language > 0 && language < 6) {
                MaybeAppendCurveSampleRef(arg0, row5 - 0x12f8);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x1320);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x12d0);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x12a8);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x1280);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x1258);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x1230);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x1208);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x11e0);
                MaybeAppendCurveSampleRef(arg0, row5 - 0x11b8);
            }
            break;
        case 11:                                    /* switch 6 */
            switch (language) {                     /* switch 7; irregular */
            case 0:                                 /* switch 7 */
                MaybeAppendCurveSampleRef(arg0, row5 + 0x2efc);
                MaybeAppendCurveSampleRef(arg0, row5 + 0x2f24);
                MaybeAppendCurveSampleRef(arg0, row5 + 0x2f4c);
                MaybeAppendCurveSampleRef(arg0, row5 + 0x2f74);
                MaybeAppendCurveSampleRef(arg0, row5 + 0x2f9c);
                break;
            case 4:                                 /* switch 7 */
            case 1:                                 /* switch 7 */
                MaybeAppendCurveSampleRef(arg0, row6 - 0x7f4c);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x7f74);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x7f24);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x7efc);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x7ed4);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x7eac);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x7e84);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x7e5c);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x7e34);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x7e0c);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x7de4);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x7dbc);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x7d94);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x7d6c);
                break;
            case 2:                                 /* switch 7 */
                MaybeAppendCurveSampleRef(arg0, row6 - 0x2700);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x2728);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x26d8);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x26b0);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x2688);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x2660);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x2638);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x2610);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x25e8);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x25c0);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x2598);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x2570);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x2548);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x2520);
                MaybeAppendCurveSampleRef(arg0, row6 - 0x24f8);
                break;
            case 3:                                 /* switch 7 */
                MaybeAppendCurveSampleRef(arg0, row6 + 0x3a60);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x3a88);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x3ab0);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x3ad8);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x3b00);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x3b28);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x3b50);
                MaybeAppendCurveSampleRef(arg0, row6 + 0x3b78);
                break;
            case 5:                                 /* switch 7 */
                MaybeAppendCurveSampleRef(arg0, row7 - 0xfa0);
                MaybeAppendCurveSampleRef(arg0, row7 - 0xfc8);
                MaybeAppendCurveSampleRef(arg0, row7 - 0xf78);
                MaybeAppendCurveSampleRef(arg0, row7 - 0xf50);
                MaybeAppendCurveSampleRef(arg0, row7 - 0xf28);
                MaybeAppendCurveSampleRef(arg0, row7 - 0xf00);
                MaybeAppendCurveSampleRef(arg0, row7 - 0xed8);
                MaybeAppendCurveSampleRef(arg0, row7 - 0xeb0);
                MaybeAppendCurveSampleRef(arg0, row7 - 0xe88);
                MaybeAppendCurveSampleRef(arg0, row7 - 0xe60);
                MaybeAppendCurveSampleRef(arg0, row7 - 0xe38);
                MaybeAppendCurveSampleRef(arg0, row7 - 0xe10);
                MaybeAppendCurveSampleRef(arg0, row7 - 0xde8);
                MaybeAppendCurveSampleRef(arg0, row7 - 0xdc0);
                MaybeAppendCurveSampleRef(arg0, row7 - 0xd98);
                break;
            }
            break;
        case 13:                                    /* switch 6 */
            switch (language) {                     /* switch 8; irregular */
            case 0:                                 /* switch 8 */
                MaybeAppendCurveSampleRef(arg0, row7 + 0x23a0);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x23c8);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x23f0);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x2418);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x2440);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x2468);
                break;
            case 4:                                 /* switch 8 */
            case 1:                                 /* switch 8 */
                MaybeAppendCurveSampleRef(arg0, row7 + 0x7ad4);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x7aac);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x7afc);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x7b24);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x7b4c);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x7b74);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x7b9c);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x7bc4);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x7bec);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x7c14);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x7c3c);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x7c64);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x7c8c);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x7cb4);
                MaybeAppendCurveSampleRef(arg0, row7 + 0x7cdc);
                break;
            case 2:                                 /* switch 8 */
                MaybeAppendCurveSampleRef(arg0, row8 - 0x26e0);
                MaybeAppendCurveSampleRef(arg0, row8 - 0x2708);
                MaybeAppendCurveSampleRef(arg0, row8 - 0x26b8);
                MaybeAppendCurveSampleRef(arg0, row8 - 0x2690);
                MaybeAppendCurveSampleRef(arg0, row8 - 0x2668);
                MaybeAppendCurveSampleRef(arg0, row8 - 0x2640);
                MaybeAppendCurveSampleRef(arg0, row8 - 0x2618);
                MaybeAppendCurveSampleRef(arg0, row8 - 0x25f0);
                MaybeAppendCurveSampleRef(arg0, row8 - 0x24b0);
                MaybeAppendCurveSampleRef(arg0, row8 - 0x25c8);
                MaybeAppendCurveSampleRef(arg0, row8 - 0x25a0);
                MaybeAppendCurveSampleRef(arg0, row8 - 0x2578);
                MaybeAppendCurveSampleRef(arg0, row8 - 0x2550);
                MaybeAppendCurveSampleRef(arg0, row8 - 0x2528);
                MaybeAppendCurveSampleRef(arg0, row8 - 0x2500);
                MaybeAppendCurveSampleRef(arg0, row8 - 0x24d8);
                break;
            case 3:                                 /* switch 8 */
                MaybeAppendCurveSampleRef(arg0, row8 + 0x1458);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x1430);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x1480);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x14a8);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x14d0);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x14f8);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x1520);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x1548);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x1570);
                break;
            case 5:                                 /* switch 8 */
                MaybeAppendCurveSampleRef(arg0, row8 + 0x639c);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x6374);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x63c4);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x63ec);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x6414);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x643c);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x6464);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x648c);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x65cc);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x64b4);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x64dc);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x6504);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x652c);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x6554);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x657c);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x65a4);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x65f4);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x661c);
                MaybeAppendCurveSampleRef(arg0, row8 + 0x6644);
                break;
            }
            break;
        case 12:                                    /* switch 6 */
            switch (language) {                     /* switch 9; irregular */
            case 0:                                 /* switch 9 */
                MaybeAppendCurveSampleRef(arg0, row9 - 0x75a8);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x7580);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x7558);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x7530);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x7508);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x74e0);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x74b8);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x7490);
                break;
            case 4:                                 /* switch 9 */
            case 1:                                 /* switch 9 */
                MaybeAppendCurveSampleRef(arg0, row9 - 0x2378);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x23a0);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x2350);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x2328);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x2300);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x22d8);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x22b0);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x2288);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x2260);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x2238);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x2210);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x21e8);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x21c0);
                MaybeAppendCurveSampleRef(arg0, row9 - 0x2198);
                break;
            case 2:                                 /* switch 9 */
                MaybeAppendCurveSampleRef(arg0, row9 + 0x34d4);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x34ac);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x34fc);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x3524);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x354c);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x3574);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x359c);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x35c4);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x35ec);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x3614);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x363c);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x3664);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x368c);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x36b4);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x36dc);
                break;
            case 3:                                 /* switch 9 */
                MaybeAppendCurveSampleRef(arg0, row9 + 0x6934);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x695c);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x6984);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x69ac);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x69d4);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x69fc);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x6a24);
                MaybeAppendCurveSampleRef(arg0, row9 + 0x6a4c);
                break;
            case 5:                                 /* switch 9 */
                MaybeAppendCurveSampleRef(arg0, row10 - 0x3e08);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x3e30);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x3de0);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x3db8);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x3d90);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x3d68);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x3d40);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x3f70);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x3f48);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x3f20);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x3ef8);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x3ed0);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x3ea8);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x3e80);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x3e58);
                break;
            }
            break;
        case 14:                                    /* switch 6 */
            switch (language) {                     /* switch 10; irregular */
            case 0:                                 /* switch 10 */
                MaybeAppendCurveSampleRef(arg0, row10 - 0x1430);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x1408);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x13e0);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x13b8);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x1390);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x1368);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x1340);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x1318);
                MaybeAppendCurveSampleRef(arg0, row10 - 0x12f0);
                break;
            default:                                /* switch 10 */
                MaybeAppendCurveSampleRef(arg0, row10 + 0x2618);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x25f0);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x2640);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x2668);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x2690);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x26b8);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x26e0);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x2708);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x2730);
                break;
            case 5:                                 /* switch 10 */
                MaybeAppendCurveSampleRef(arg0, row10 + 0x5988);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x59b0);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x59d8);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x5a00);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x5a28);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x5a50);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x5a78);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x5aa0);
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
        MaybeAppendCurveSampleRef(arg0, row10 + 0x5d30);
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
        MaybeAppendCurveSampleRef(arg0, row10 + 0x6070);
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
        MaybeAppendCurveSampleRef(arg0, row10 + 0x63dc);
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
        MaybeAppendCurveSampleRef(arg0, row10 + 0x63dc);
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
        MaybeAppendCurveSampleRef(arg0, row10 + 0x63dc);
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
        MaybeAppendCurveSampleRef(arg0, row10 + 0x63dc);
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
                MaybeAppendCurveSampleRef(arg0, row11 - 0x32bc);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x3294);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x326c);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x3244);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x321c);
                break;
            default:                                /* switch 12 */
                MaybeAppendCurveSampleRef(arg0, row11 - 0x14bc);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x1494);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x146c);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x1444);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x141c);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x13f4);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x13cc);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x13a4);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x137c);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x1354);
                break;
            case 5:                                 /* switch 12 */
                MaybeAppendCurveSampleRef(arg0, row11 - 0x14bc);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x1494);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x146c);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x1444);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x141c);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x13f4);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x13cc);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x13a4);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x137c);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x1354);
                break;
            }
            break;
        case 22:                                    /* switch 11 */
            switch (language) {                     /* switch 13; irregular */
            case 0:                                 /* switch 13 */
                MaybeAppendCurveSampleRef(arg0, row11 - 0x4220);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x41f8);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x41d0);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x41a8);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x4180);
                break;
            case 4:                                 /* switch 13 */
            case 1:                                 /* switch 13 */
                MaybeAppendCurveSampleRef(arg0, row11 + 0x174c);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x17c4);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x15bc);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x15e4);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x160c);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x1634);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x165c);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x1684);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x16ac);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x16d4);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x16fc);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x1724);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x1774);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x179c);
                break;
            case 2:                                 /* switch 13 */
                MaybeAppendCurveSampleRef(arg0, row12 - 0x45b8);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x4590);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x4518);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x4748);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x4720);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x46f8);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x4680);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x46a8);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x4630);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x4658);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x46d0);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x4608);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x45e0);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x4568);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x4540);
                break;
            case 3:                                 /* switch 13 */
                MaybeAppendCurveSampleRef(arg0, row12 + 0x31dc);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x3204);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x322c);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x3254);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x327c);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x32a4);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x32cc);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x32f4);
                break;
            case 5:                                 /* switch 13 */
                MaybeAppendCurveSampleRef(arg0, row13 - 0x6b00);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x6ad8);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x6a60);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x6c90);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x6c68);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x6c40);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x6bc8);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x6bf0);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x6b78);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x6ba0);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x6c18);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x6b50);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x6b28);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x6ab0);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x6a88);
                break;
            }
            break;
        case 23:                                    /* switch 11 */
            switch (language) {                     /* switch 14; irregular */
            case 0:                                 /* switch 14 */
                MaybeAppendCurveSampleRef(arg0, row11 - 0x6db0);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x6d88);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x6d60);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x6d38);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x6d10);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x6ce8);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x6cc0);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x6c98);
                break;
            case 4:                                 /* switch 14 */
            case 1:                                 /* switch 14 */
                MaybeAppendCurveSampleRef(arg0, row12 - 0x73bc);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x7344);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x754c);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x7524);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x74fc);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x74d4);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x74ac);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x7484);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x745c);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x7434);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x740c);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x73e4);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x7394);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x736c);
                break;
            case 2:                                 /* switch 14 */
                MaybeAppendCurveSampleRef(arg0, row12 + 0x19b4);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x19dc);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x1a54);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x1824);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x184c);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x1874);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x189c);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x18c4);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x18ec);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x1914);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x193c);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x1964);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x198c);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x1a04);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x1a2c);
                break;
            case 3:                                 /* switch 14 */
                MaybeAppendCurveSampleRef(arg0, row12 + 0x6630);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x6658);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x6680);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x66a8);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x66d0);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x66f8);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x6720);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x6748);
                break;
            case 5:                                 /* switch 14 */
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3ca8);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3c80);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3c08);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3e38);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3e10);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3de8);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3dc0);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3d98);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3d70);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3d48);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3d20);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3cf8);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3cd0);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3c58);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3c30);
                break;
            }
            break;
        case 24:                                    /* switch 11 */
            switch (language) {                     /* switch 15; irregular */
            case 0:                                 /* switch 15 */
                MaybeAppendCurveSampleRef(arg0, row10 + 0x7a00);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x7a28);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x7a50);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x7a78);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x7aa0);
                MaybeAppendCurveSampleRef(arg0, row10 + 0x7ac8);
                break;
            case 4:                                 /* switch 15 */
            case 1:                                 /* switch 15 */
                MaybeAppendCurveSampleRef(arg0, row11 + 0x4550);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x4578);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x45f0);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x43c0);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x43e8);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x4410);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x4438);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x4460);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x4488);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x44b0);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x44d8);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x4500);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x4528);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x45a0);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x45c8);
                break;
            case 2:                                 /* switch 15 */
                MaybeAppendCurveSampleRef(arg0, row12 - 0x14a0);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x1478);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x1400);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x1630);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x1608);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x15e0);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x15b8);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x1590);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x1568);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x1540);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x1518);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x14f0);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x14c8);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x1450);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x1428);
                MaybeAppendCurveSampleRef(arg0, row12 - 0x13d8);
                break;
            case 3:                                 /* switch 15 */
                MaybeAppendCurveSampleRef(arg0, row12 + 0x4d68);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x4d90);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x4db8);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x4de0);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x4e08);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x4e30);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x4e58);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x4e80);
                MaybeAppendCurveSampleRef(arg0, row12 + 0x4ea8);
                break;
            case 5:                                 /* switch 15 */
                MaybeAppendCurveSampleRef(arg0, row13 - 0x2cc);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x2a4);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x22c);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x45c);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x434);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x40c);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3e4);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x3bc);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x394);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x36c);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x344);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x31c);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x2f4);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x27c);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x254);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x204);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x1dc);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x1b4);
                MaybeAppendCurveSampleRef(arg0, row13 - 0x18c);
                break;
            }
            break;
        case 25:                                    /* switch 11 */
            switch (language) {                     /* switch 16; irregular */
            case 0:                                 /* switch 16 */
                MaybeAppendCurveSampleRef(arg0, row11 - 0x5224);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x51fc);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x51d4);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x51ac);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x5184);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x515c);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x5134);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x510c);
                MaybeAppendCurveSampleRef(arg0, row11 - 0x50e4);
                break;
            default:                                /* switch 16 */
                MaybeAppendCurveSampleRef(arg0, row11 + 0x6064);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x608c);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x60b4);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x60dc);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x6104);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x612c);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x6154);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x617c);
                MaybeAppendCurveSampleRef(arg0, row11 + 0x61a4);
                break;
            case 5:                                 /* switch 16 */
                MaybeAppendCurveSampleRef(arg0, row13 + 0x15fc);
                MaybeAppendCurveSampleRef(arg0, row13 + 0x1624);
                MaybeAppendCurveSampleRef(arg0, row13 + 0x164c);
                MaybeAppendCurveSampleRef(arg0, row13 + 0x1674);
                MaybeAppendCurveSampleRef(arg0, row13 + 0x169c);
                MaybeAppendCurveSampleRef(arg0, row13 + 0x16c4);
                MaybeAppendCurveSampleRef(arg0, row13 + 0x16ec);
                MaybeAppendCurveSampleRef(arg0, row13 + 0x1714);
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
