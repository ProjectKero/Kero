#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/MaybeSpawnMeshParticleBurstActor.h"
#include "game/AllocActor.h"
#include "game/MTRandom.h"
#include "game/RenderSlotFlags.h"

extern void *g_actorManager;
extern s32 fn_80039CD0(void);

/* 8-byte-stride table at g_actorManager->unk4c - same idiom as
 * game/fn_8003B5FC.c and its many siblings (fn_800B2058.c,
 * AccumulateSweepAgainstFaceRecordList.c, etc): reading `+8` off a given index actually lands on
 * the NEXT slot's own first field. */
typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/**
 * @note Address: 0x80039F0C
 * @note Size: 0x16F0
 *
 * Allocates a type-3 actor (AllocActor) whose "kind" is `arg0`'s own
 * +0x14 u16 field, looked up against g_actorManager's shared +0x4C
 * kind-template table (same TableEntry8 idiom as game/fn_8003B5FC.c and
 * its siblings) to find a per-kind template. Bails out returning 0 if
 * the template's own +0xE count field is 0.
 *
 * After allocation: copies `arg0`'s own 0x20-0x64 field block onto the
 * new actor verbatim (18 words, confirmed via disasm to be inlined
 * lwz/stw pairs in retail, not a real memcpy call), sets flag bit
 * 0x02000000, calls fn_8003E6B8(actor, 1) (whose side effect populates
 * actor->0x74 - read back immediately after as a valid pointer, so it's
 * not independently landed/confirmed here), defaults actor->0x78's
 * per-actor callback slot to the no-op fn_80039CD0 (see that file's own
 * comment - this is the exact allocating function it was looking for),
 * and stores `template`, 0.0f, and 3 of this function's own float args -
 * `farg0`/`farg2`/`farg3` (`farg1`, the 2nd float arg, is never stored
 * directly - see below) - into actor->0x74's own
 * +0x20/+0x24/+0x28/+0x2C/+0x30 fields, plus the template's own count
 * into +0x1E.
 *
 * Main loop: walks a singly-linked chain of "shape entry" records
 * starting at template+0x20 (each record's own +0x20 field is the byte
 * offset to the next one), once per template->0xE count. For each shape
 * entry, reads a `flags` byte at +0xC to pick one of 3 vertex-table
 * formats (bit 0 plus bit 0x80 select between a 0x14-stride/0x18-stride
 * "face" list feeding a shared 4-byte-stride index table at +0x30+(count*
 * stride), or a direct 0x18-stride vertex list with no index indirection)
 * and copies up to 64 per-vertex particle slots (0x58 bytes each, into a
 * 0x1608-byte "group" array following an 8-byte header at
 * actor->0x74+0x34, +0x1608 per outer iteration - the same 0x1608 stride
 * game/fn_8003B5FC.c's own template->0xE lookup already documents) -
 * position/orientation fields copied straight from the vertex table, and
 * 3 more floats (+0x4/+0x8/+0xC) computed as `farg1 * (average of 3
 * summed u16 fields, cast to float) * (a +-10% MTRandom() jitter factor)`
 * per axis - i.e. `farg1` is a spread/scale factor, not a stored
 * position component. Slot index wraps to a random slot (0-63) once 64
 * have been filled in a group. Returns the new actor cast to s32, or 0
 * if the initial template count was 0.
 *
 * Structurally confirmed against ground-truth disasm
 * (build/GKREB2/asm/auto_01_80039CD8_text.s) at the top, the first
 * per-vertex jitter block (0x8003a008-0x8003a308), and the end-of-loop
 * tail (0x8003b590-0x8003b5c8) - the 3 vertex-format branches in between
 * are m2c's own reconstruction, not independently re-verified
 * instruction-by-instruction given the function's size. NonMatching:
 * retail uses 2 more persistent GPRs and 1 more persistent FPR than this
 * compile allocates (stmw r17 vs r19, 6 vs 5 saved FPRs) - a register-
 * pressure difference that cascades through the whole body, not a logic
 * gap. Called (as `MaybeSpawnMeshParticleBurstActor`) from
 * game/ActorEventHandlerCluster_8002BCB4.c's MaybeForwardSpawnParams4,
 * which is how the real (s32, f32, f32, f32, f32) signature was
 * confirmed before this function itself was decompiled.
 */
s32 MaybeSpawnMeshParticleBurstActor(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_14;
    f32 temp_f1_15;
    f32 temp_f1_16;
    f32 temp_f1_17;
    f32 temp_f1_18;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    s16 temp_r3_28;
    s16 temp_r3_31;
    s16 temp_r3_34;
    s16 var_r0;
    s16 var_r31;
    s32 temp_r31;
    s32 temp_r31_2;
    s32 temp_r31_3;
    s32 temp_r3_3;
    s32 var_ctr;
    s32 var_r20;
    s32 var_r20_2;
    s32 var_r20_3;
    s32 var_r20_4;
    s32 var_r22;
    s32 var_r22_2;
    u16 temp_r0;
    u16 temp_r21;
    u16 temp_r21_2;
    u16 temp_r22;
    u16 temp_r23;
    u16 temp_r23_2;
    u16 temp_r23_3;
    u16 temp_r29_2;
    u16 temp_r3_10;
    u16 temp_r3_11;
    u16 temp_r3_18;
    u16 temp_r3_19;
    u16 temp_r3_26;
    u16 temp_r3_27;
    u16 temp_r3_29;
    u16 temp_r3_30;
    u16 temp_r3_32;
    u16 temp_r3_33;
    u16 temp_r3_35;
    u16 temp_r3_36;
    u16 temp_r3_40;
    u16 temp_r3_41;
    u16 temp_r3_45;
    u16 temp_r3_46;
    u16 temp_r3_50;
    u16 temp_r3_51;
    u16 temp_r4;
    u16 temp_r4_10;
    u16 temp_r4_11;
    u16 temp_r4_15;
    u16 temp_r4_16;
    u16 temp_r4_20;
    u16 temp_r4_21;
    u16 temp_r4_22;
    u16 temp_r4_23;
    u16 temp_r4_24;
    u16 temp_r4_25;
    u16 temp_r4_26;
    u16 temp_r4_27;
    u16 temp_r4_2;
    u16 temp_r4_3;
    u16 temp_r4_4;
    u16 temp_r4_5;
    u16 temp_r4_6;
    u16 var_r25;
    u8 *temp_r19;
    u8 *temp_r19_2;
    u8 *temp_r20;
    u8 *temp_r21_3;
    u8 *temp_r24;
    u8 *temp_r29;
    u8 *temp_r3;
    u8 *temp_r3_12;
    u8 *temp_r3_13;
    u8 *temp_r3_14;
    u8 *temp_r3_15;
    u8 *temp_r3_16;
    u8 *temp_r3_17;
    u8 *temp_r3_20;
    u8 *temp_r3_21;
    u8 *temp_r3_22;
    u8 *temp_r3_23;
    u8 *temp_r3_24;
    u8 *temp_r3_25;
    u8 *temp_r3_2;
    u8 *temp_r3_37;
    u8 *temp_r3_38;
    u8 *temp_r3_39;
    u8 *temp_r3_42;
    u8 *temp_r3_43;
    u8 *temp_r3_44;
    u8 *temp_r3_47;
    u8 *temp_r3_48;
    u8 *temp_r3_49;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 *temp_r3_8;
    u8 *temp_r3_9;
    u8 *temp_r4_12;
    u8 *temp_r4_13;
    u8 *temp_r4_14;
    u8 *temp_r4_17;
    u8 *temp_r4_18;
    u8 *temp_r4_19;
    u8 *temp_r4_7;
    u8 *temp_r4_8;
    u8 *temp_r4_9;
    u8 *var_r19;
    u8 *var_r21;
    u8 *var_r21_2;
    u8 *var_r23;
    u8 *var_r24;
    u8 *var_r26;
    u8 *var_r27;
    u8 *var_r29;
    u8 *var_r30;
    u8 *var_r4;

    {
        TableEntry8 *table = *(TableEntry8 **) ((u8 *) g_actorManager + 0x4C);
        u16 kind = M2C_FIELD(arg0, u16 *, 0x14);
        temp_r20 = (void *) (s32) table[kind + 1].field0;
    }
    temp_r21 = M2C_FIELD(temp_r20, u16 *, 0xE);
    if ((s32) temp_r21 == 0) {
        return 0;
    }
    temp_r3 = AllocActor(3, arg0, -1);
    M2C_FIELD(temp_r3, u16 *, 0x14) = (u16) M2C_FIELD(arg0, u16 *, 0x14);
    fn_8003E6B8(temp_r3, 1);
    temp_r3_2 = M2C_FIELD(temp_r3, void **, 0x74);
    M2C_FIELD(temp_r3, s32 (**)(void), 0x78) = fn_80039CD0;
    var_r25 = temp_r21;
    var_r27 = temp_r3_2 + 0x34;
    var_r26 = temp_r20 + 0x20;
    /* real asm is 18 back-to-back lwz/stw word pairs (offsets 0x20-0x64
     * inclusive), not an actual `bl memcpy` - m2c's own M2C_STRUCT_COPY
     * guess got the total byte count right (6*0xC=0x48) but dropped the
     * destination/source offset entirely; confirmed via ground-truth
     * disasm (build/GKREB2/asm/auto_01_80039CD8_text.s @ 0x80039fc8). */
    M2C_FIELD(temp_r3, s32 *, 0x20) = M2C_FIELD(arg0, s32 *, 0x20);
    M2C_FIELD(temp_r3, s32 *, 0x24) = M2C_FIELD(arg0, s32 *, 0x24);
    M2C_FIELD(temp_r3, s32 *, 0x28) = M2C_FIELD(arg0, s32 *, 0x28);
    M2C_FIELD(temp_r3, s32 *, 0x2C) = M2C_FIELD(arg0, s32 *, 0x2C);
    M2C_FIELD(temp_r3, s32 *, 0x30) = M2C_FIELD(arg0, s32 *, 0x30);
    M2C_FIELD(temp_r3, s32 *, 0x34) = M2C_FIELD(arg0, s32 *, 0x34);
    M2C_FIELD(temp_r3, s32 *, 0x38) = M2C_FIELD(arg0, s32 *, 0x38);
    M2C_FIELD(temp_r3, s32 *, 0x3C) = M2C_FIELD(arg0, s32 *, 0x3C);
    M2C_FIELD(temp_r3, s32 *, 0x40) = M2C_FIELD(arg0, s32 *, 0x40);
    M2C_FIELD(temp_r3, s32 *, 0x44) = M2C_FIELD(arg0, s32 *, 0x44);
    M2C_FIELD(temp_r3, s32 *, 0x48) = M2C_FIELD(arg0, s32 *, 0x48);
    M2C_FIELD(temp_r3, s32 *, 0x4C) = M2C_FIELD(arg0, s32 *, 0x4C);
    M2C_FIELD(temp_r3, s32 *, 0x50) = M2C_FIELD(arg0, s32 *, 0x50);
    M2C_FIELD(temp_r3, s32 *, 0x54) = M2C_FIELD(arg0, s32 *, 0x54);
    M2C_FIELD(temp_r3, s32 *, 0x58) = M2C_FIELD(arg0, s32 *, 0x58);
    M2C_FIELD(temp_r3, s32 *, 0x5C) = M2C_FIELD(arg0, s32 *, 0x5C);
    M2C_FIELD(temp_r3, s32 *, 0x60) = M2C_FIELD(arg0, s32 *, 0x60);
    M2C_FIELD(temp_r3, s32 *, 0x64) = M2C_FIELD(arg0, s32 *, 0x64);
    M2C_FIELD(temp_r3, s32 *, 0x10) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x10) | 0x02000000);
    M2C_FIELD(temp_r3_2, void **, 0x20) = temp_r20;
    M2C_FIELD(temp_r3_2, f32 *, 0x24) = 0.0f;
    M2C_FIELD(temp_r3_2, f32 *, 0x28) = farg0;
    M2C_FIELD(temp_r3_2, f32 *, 0x2C) = farg2;
    M2C_FIELD(temp_r3_2, f32 *, 0x30) = farg3;
    M2C_FIELD(temp_r3_2, u16 *, 0x1E) = temp_r21;
loop_58:
    if ((s32) var_r25 != 0) {
        M2C_FIELD(var_r27, void **, 4) = var_r26;
        var_r4 = var_r27 + 8;
        var_ctr = 8;
        do {
            M2C_FIELD(var_r4, s8 *, 0) = 1;
            M2C_FIELD(var_r4, s8 *, 0x58) = 1;
            M2C_FIELD(var_r4, s8 *, 0xB0) = 1;
            M2C_FIELD(var_r4, s8 *, 0x108) = 1;
            M2C_FIELD(var_r4, s8 *, 0x160) = 1;
            M2C_FIELD(var_r4, s8 *, 0x1B8) = 1;
            M2C_FIELD(var_r4, s8 *, 0x210) = 1;
            M2C_FIELD(var_r4, s8 *, 0x268) = 1;
            var_r4 += 0x2C0;
            var_ctr -= 1;
        } while (var_ctr != 0);
        temp_r0 = M2C_FIELD(var_r26, u16 *, 0xC);
        var_r30 = var_r27 + 8;
        var_r31 = 0;
        temp_r3_3 = temp_r0 & 1;
        if ((temp_r3_3 == 0) || (temp_r0 & 0x80)) {
            temp_r24 = var_r26 + 0x30;
            temp_r29 = temp_r24 + (M2C_FIELD(var_r26, u16 *, 0x1C) * 0x14);
            if (temp_r3_3 != 0) {
                var_r20 = 0;
                temp_r19 = temp_r29 + (M2C_FIELD(var_r26, u16 *, 0x28) * 4);
                temp_r22 = M2C_FIELD(temp_r19, u16 *, 0);
                temp_r23 = M2C_FIELD(temp_r19, u16 *, 2);
                var_r19 = temp_r19 + 4;
loop_13:
                if (var_r20 < (s32) temp_r22) {
                    temp_r3_4 = temp_r24 + (M2C_FIELD(var_r19, u16 *, 0) * 0x14);
                    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) M2C_FIELD(temp_r3_4, f32 *, 0);
                    M2C_FIELD(var_r30, f32 *, 0x14) = (f32) M2C_FIELD(temp_r3_4, f32 *, 4);
                    M2C_FIELD(var_r30, f32 *, 0x18) = (f32) M2C_FIELD(temp_r3_4, f32 *, 8);
                    M2C_FIELD(var_r30, s16 *, 0x1C) = (s16) M2C_FIELD(temp_r3_4, s16 *, 0xC);
                    M2C_FIELD(var_r30, s16 *, 0x1E) = (s16) M2C_FIELD(temp_r3_4, s16 *, 0xE);
                    M2C_FIELD(var_r30, s16 *, 0x20) = (s16) M2C_FIELD(temp_r3_4, s16 *, 0x10);
                    temp_r3_5 = temp_r29 + (M2C_FIELD(var_r19, u16 *, 2) * 4);
                    M2C_FIELD(var_r30, s16 *, 0x24) = (s16) M2C_FIELD(temp_r3_5, s16 *, 0);
                    M2C_FIELD(var_r30, s16 *, 0x26) = (s16) M2C_FIELD(temp_r3_5, s16 *, 2);
                    temp_r3_6 = temp_r24 + (M2C_FIELD(var_r19, u16 *, 4) * 0x14);
                    M2C_FIELD(var_r30, f32 *, 0x28) = (f32) M2C_FIELD(temp_r3_6, f32 *, 0);
                    M2C_FIELD(var_r30, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r3_6, f32 *, 4);
                    M2C_FIELD(var_r30, f32 *, 0x30) = (f32) M2C_FIELD(temp_r3_6, f32 *, 8);
                    M2C_FIELD(var_r30, s16 *, 0x34) = (s16) M2C_FIELD(temp_r3_6, s16 *, 0xC);
                    M2C_FIELD(var_r30, s16 *, 0x36) = (s16) M2C_FIELD(temp_r3_6, s16 *, 0xE);
                    M2C_FIELD(var_r30, s16 *, 0x38) = (s16) M2C_FIELD(temp_r3_6, s16 *, 0x10);
                    temp_r3_7 = temp_r29 + (M2C_FIELD(var_r19, u16 *, 6) * 4);
                    M2C_FIELD(var_r30, s16 *, 0x3C) = (s16) M2C_FIELD(temp_r3_7, s16 *, 0);
                    M2C_FIELD(var_r30, s16 *, 0x3E) = (s16) M2C_FIELD(temp_r3_7, s16 *, 2);
                    temp_r3_8 = temp_r24 + (M2C_FIELD(var_r19, u16 *, 8) * 0x14);
                    M2C_FIELD(var_r30, f32 *, 0x40) = (f32) M2C_FIELD(temp_r3_8, f32 *, 0);
                    M2C_FIELD(var_r30, f32 *, 0x44) = (f32) M2C_FIELD(temp_r3_8, f32 *, 4);
                    M2C_FIELD(var_r30, f32 *, 0x48) = (f32) M2C_FIELD(temp_r3_8, f32 *, 8);
                    M2C_FIELD(var_r30, s16 *, 0x4C) = (s16) M2C_FIELD(temp_r3_8, s16 *, 0xC);
                    M2C_FIELD(var_r30, s16 *, 0x4E) = (s16) M2C_FIELD(temp_r3_8, s16 *, 0xE);
                    M2C_FIELD(var_r30, s16 *, 0x50) = (s16) M2C_FIELD(temp_r3_8, s16 *, 0x10);
                    temp_r3_9 = temp_r29 + (M2C_FIELD(var_r19, u16 *, 0xA) * 4);
                    M2C_FIELD(var_r30, s16 *, 0x54) = (s16) M2C_FIELD(temp_r3_9, s16 *, 0);
                    M2C_FIELD(var_r30, s16 *, 0x56) = (s16) M2C_FIELD(temp_r3_9, s16 *, 2);
                    temp_r4 = (u16) M2C_FIELD(var_r30, s16 *, 0x4C);
                    temp_r3_10 = (u16) M2C_FIELD(var_r30, s16 *, 0x1C);
                    temp_f1 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                    M2C_FIELD(var_r30, f32 *, 4) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_10 + ((u16) M2C_FIELD(var_r30, s16 *, 0x34) + temp_r4))) * temp_f1);
                    temp_r4_2 = (u16) M2C_FIELD(var_r30, s16 *, 0x4E);
                    temp_r3_11 = (u16) M2C_FIELD(var_r30, s16 *, 0x1E);
                    temp_f1_2 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                    M2C_FIELD(var_r30, f32 *, 8) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_11 + ((u16) M2C_FIELD(var_r30, s16 *, 0x36) + temp_r4_2))) * temp_f1_2);
                    var_r31 += 1;
                    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) (farg1 * (0.33333334f * (f32) ((u16) M2C_FIELD(var_r30, s16 *, 0x20) + ((u16) M2C_FIELD(var_r30, s16 *, 0x38) + (u16) M2C_FIELD(var_r30, s16 *, 0x50)))) * ((0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f));
                    if (var_r31 < 0x40) {
                        var_r30 += 0x58;
                    } else {
                        var_r30 = var_r27 + (((MTRandom() & 0x3F) * 0x58) + 8);
                    }
                    var_r19 += 0xC;
                    var_r20 += 1;
                    goto loop_13;
                }
                var_r20_2 = 0;
loop_22:
                if (var_r20_2 < (s32) temp_r23) {
                    temp_r3_12 = temp_r24 + (M2C_FIELD(var_r19, u16 *, 0) * 0x14);
                    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) M2C_FIELD(temp_r3_12, f32 *, 0);
                    M2C_FIELD(var_r30, f32 *, 0x14) = (f32) M2C_FIELD(temp_r3_12, f32 *, 4);
                    M2C_FIELD(var_r30, f32 *, 0x18) = (f32) M2C_FIELD(temp_r3_12, f32 *, 8);
                    M2C_FIELD(var_r30, s16 *, 0x1C) = (s16) M2C_FIELD(temp_r3_12, s16 *, 0xC);
                    M2C_FIELD(var_r30, s16 *, 0x1E) = (s16) M2C_FIELD(temp_r3_12, s16 *, 0xE);
                    M2C_FIELD(var_r30, s16 *, 0x20) = (s16) M2C_FIELD(temp_r3_12, s16 *, 0x10);
                    temp_r3_13 = temp_r29 + (M2C_FIELD(var_r19, u16 *, 2) * 4);
                    M2C_FIELD(var_r30, s16 *, 0x24) = (s16) M2C_FIELD(temp_r3_13, s16 *, 0);
                    M2C_FIELD(var_r30, s16 *, 0x26) = (s16) M2C_FIELD(temp_r3_13, s16 *, 2);
                    temp_r3_14 = temp_r24 + (M2C_FIELD(var_r19, u16 *, 4) * 0x14);
                    M2C_FIELD(var_r30, f32 *, 0x28) = (f32) M2C_FIELD(temp_r3_14, f32 *, 0);
                    M2C_FIELD(var_r30, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r3_14, f32 *, 4);
                    M2C_FIELD(var_r30, f32 *, 0x30) = (f32) M2C_FIELD(temp_r3_14, f32 *, 8);
                    M2C_FIELD(var_r30, s16 *, 0x34) = (s16) M2C_FIELD(temp_r3_14, s16 *, 0xC);
                    M2C_FIELD(var_r30, s16 *, 0x36) = (s16) M2C_FIELD(temp_r3_14, s16 *, 0xE);
                    M2C_FIELD(var_r30, s16 *, 0x38) = (s16) M2C_FIELD(temp_r3_14, s16 *, 0x10);
                    temp_r3_15 = temp_r29 + (M2C_FIELD(var_r19, u16 *, 6) * 4);
                    M2C_FIELD(var_r30, s16 *, 0x3C) = (s16) M2C_FIELD(temp_r3_15, s16 *, 0);
                    M2C_FIELD(var_r30, s16 *, 0x3E) = (s16) M2C_FIELD(temp_r3_15, s16 *, 2);
                    temp_r3_16 = temp_r24 + (M2C_FIELD(var_r19, u16 *, 0xC) * 0x14);
                    M2C_FIELD(var_r30, f32 *, 0x40) = (f32) M2C_FIELD(temp_r3_16, f32 *, 0);
                    M2C_FIELD(var_r30, f32 *, 0x44) = (f32) M2C_FIELD(temp_r3_16, f32 *, 4);
                    M2C_FIELD(var_r30, f32 *, 0x48) = (f32) M2C_FIELD(temp_r3_16, f32 *, 8);
                    M2C_FIELD(var_r30, s16 *, 0x4C) = (s16) M2C_FIELD(temp_r3_16, s16 *, 0xC);
                    M2C_FIELD(var_r30, s16 *, 0x4E) = (s16) M2C_FIELD(temp_r3_16, s16 *, 0xE);
                    M2C_FIELD(var_r30, s16 *, 0x50) = (s16) M2C_FIELD(temp_r3_16, s16 *, 0x10);
                    temp_r3_17 = temp_r29 + (M2C_FIELD(var_r19, u16 *, 0xE) * 4);
                    M2C_FIELD(var_r30, s16 *, 0x54) = (s16) M2C_FIELD(temp_r3_17, s16 *, 0);
                    M2C_FIELD(var_r30, s16 *, 0x56) = (s16) M2C_FIELD(temp_r3_17, s16 *, 2);
                    temp_r4_3 = (u16) M2C_FIELD(var_r30, s16 *, 0x4C);
                    temp_r3_18 = (u16) M2C_FIELD(var_r30, s16 *, 0x1C);
                    temp_f1_3 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                    M2C_FIELD(var_r30, f32 *, 4) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_18 + ((u16) M2C_FIELD(var_r30, s16 *, 0x34) + temp_r4_3))) * temp_f1_3);
                    temp_r4_4 = (u16) M2C_FIELD(var_r30, s16 *, 0x4E);
                    temp_r3_19 = (u16) M2C_FIELD(var_r30, s16 *, 0x1E);
                    temp_f1_4 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                    M2C_FIELD(var_r30, f32 *, 8) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_19 + ((u16) M2C_FIELD(var_r30, s16 *, 0x36) + temp_r4_4))) * temp_f1_4);
                    temp_r31 = var_r31 + 1;
                    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) (farg1 * (0.33333334f * (f32) ((u16) M2C_FIELD(var_r30, s16 *, 0x20) + ((u16) M2C_FIELD(var_r30, s16 *, 0x38) + (u16) M2C_FIELD(var_r30, s16 *, 0x50)))) * ((0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f));
                    if (temp_r31 < 0x40) {
                        var_r21 = var_r30 + 0x58;
                    } else {
                        var_r21 = var_r27 + (((MTRandom() & 0x3F) * 0x58) + 8);
                    }
                    temp_r3_20 = temp_r24 + (M2C_FIELD(var_r19, u16 *, 4) * 0x14);
                    M2C_FIELD(var_r21, f32 *, 0x10) = (f32) M2C_FIELD(temp_r3_20, f32 *, 0);
                    M2C_FIELD(var_r21, f32 *, 0x14) = (f32) M2C_FIELD(temp_r3_20, f32 *, 4);
                    M2C_FIELD(var_r21, f32 *, 0x18) = (f32) M2C_FIELD(temp_r3_20, f32 *, 8);
                    M2C_FIELD(var_r21, s16 *, 0x1C) = (s16) M2C_FIELD(temp_r3_20, s16 *, 0xC);
                    M2C_FIELD(var_r21, s16 *, 0x1E) = (s16) M2C_FIELD(temp_r3_20, s16 *, 0xE);
                    M2C_FIELD(var_r21, s16 *, 0x20) = (s16) M2C_FIELD(temp_r3_20, s16 *, 0x10);
                    temp_r3_21 = temp_r29 + (M2C_FIELD(var_r19, u16 *, 6) * 4);
                    M2C_FIELD(var_r21, s16 *, 0x24) = (s16) M2C_FIELD(temp_r3_21, s16 *, 0);
                    M2C_FIELD(var_r21, s16 *, 0x26) = (s16) M2C_FIELD(temp_r3_21, s16 *, 2);
                    temp_r3_22 = temp_r24 + (M2C_FIELD(var_r19, u16 *, 8) * 0x14);
                    M2C_FIELD(var_r21, f32 *, 0x28) = (f32) M2C_FIELD(temp_r3_22, f32 *, 0);
                    M2C_FIELD(var_r21, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r3_22, f32 *, 4);
                    M2C_FIELD(var_r21, f32 *, 0x30) = (f32) M2C_FIELD(temp_r3_22, f32 *, 8);
                    M2C_FIELD(var_r21, s16 *, 0x34) = (s16) M2C_FIELD(temp_r3_22, s16 *, 0xC);
                    M2C_FIELD(var_r21, s16 *, 0x36) = (s16) M2C_FIELD(temp_r3_22, s16 *, 0xE);
                    M2C_FIELD(var_r21, s16 *, 0x38) = (s16) M2C_FIELD(temp_r3_22, s16 *, 0x10);
                    temp_r3_23 = temp_r29 + (M2C_FIELD(var_r19, u16 *, 0xA) * 4);
                    M2C_FIELD(var_r21, s16 *, 0x3C) = (s16) M2C_FIELD(temp_r3_23, s16 *, 0);
                    M2C_FIELD(var_r21, s16 *, 0x3E) = (s16) M2C_FIELD(temp_r3_23, s16 *, 2);
                    temp_r3_24 = temp_r24 + (M2C_FIELD(var_r19, u16 *, 0xC) * 0x14);
                    M2C_FIELD(var_r21, f32 *, 0x40) = (f32) M2C_FIELD(temp_r3_24, f32 *, 0);
                    M2C_FIELD(var_r21, f32 *, 0x44) = (f32) M2C_FIELD(temp_r3_24, f32 *, 4);
                    M2C_FIELD(var_r21, f32 *, 0x48) = (f32) M2C_FIELD(temp_r3_24, f32 *, 8);
                    M2C_FIELD(var_r21, s16 *, 0x4C) = (s16) M2C_FIELD(temp_r3_24, s16 *, 0xC);
                    M2C_FIELD(var_r21, s16 *, 0x4E) = (s16) M2C_FIELD(temp_r3_24, s16 *, 0xE);
                    M2C_FIELD(var_r21, s16 *, 0x50) = (s16) M2C_FIELD(temp_r3_24, s16 *, 0x10);
                    temp_r3_25 = temp_r29 + (M2C_FIELD(var_r19, u16 *, 0xE) * 4);
                    M2C_FIELD(var_r21, s16 *, 0x54) = (s16) M2C_FIELD(temp_r3_25, s16 *, 0);
                    M2C_FIELD(var_r21, s16 *, 0x56) = (s16) M2C_FIELD(temp_r3_25, s16 *, 2);
                    temp_r4_5 = (u16) M2C_FIELD(var_r21, s16 *, 0x4C);
                    temp_r3_26 = (u16) M2C_FIELD(var_r21, s16 *, 0x1C);
                    temp_f1_5 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                    M2C_FIELD(var_r21, f32 *, 4) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_26 + ((u16) M2C_FIELD(var_r21, s16 *, 0x34) + temp_r4_5))) * temp_f1_5);
                    temp_r4_6 = (u16) M2C_FIELD(var_r21, s16 *, 0x4E);
                    temp_r3_27 = (u16) M2C_FIELD(var_r21, s16 *, 0x1E);
                    temp_f1_6 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                    M2C_FIELD(var_r21, f32 *, 8) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_27 + ((u16) M2C_FIELD(var_r21, s16 *, 0x36) + temp_r4_6))) * temp_f1_6);
                    var_r31 = temp_r31 + 1;
                    M2C_FIELD(var_r21, f32 *, 0xC) = (f32) (farg1 * (0.33333334f * (f32) ((u16) M2C_FIELD(var_r21, s16 *, 0x20) + ((u16) M2C_FIELD(var_r21, s16 *, 0x38) + (u16) M2C_FIELD(var_r21, s16 *, 0x50)))) * ((0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f));
                    if (var_r31 < 0x40) {
                        var_r30 = var_r21 + 0x58;
                    } else {
                        var_r30 = var_r27 + (((MTRandom() & 0x3F) * 0x58) + 8);
                    }
                    var_r19 += 0x10;
                    var_r20_2 += 1;
                    goto loop_22;
                }
            } else {
                temp_r23_2 = M2C_FIELD(temp_r29, u16 *, 0);
                var_r20_3 = 0;
                temp_r21_2 = M2C_FIELD(temp_r29, u16 *, 2);
                var_r29 = temp_r29 + 4;
loop_29:
                if (var_r20_3 < (s32) temp_r23_2) {
                    temp_r4_7 = temp_r24 + (M2C_FIELD(var_r29, u16 *, 0) * 0x14);
                    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) M2C_FIELD(temp_r4_7, f32 *, 0);
                    M2C_FIELD(var_r30, f32 *, 0x14) = (f32) M2C_FIELD(temp_r4_7, f32 *, 4);
                    M2C_FIELD(var_r30, f32 *, 0x18) = (f32) M2C_FIELD(temp_r4_7, f32 *, 8);
                    M2C_FIELD(var_r30, s16 *, 0x1C) = (s16) M2C_FIELD(temp_r4_7, s16 *, 0xC);
                    M2C_FIELD(var_r30, s16 *, 0x1E) = (s16) M2C_FIELD(temp_r4_7, s16 *, 0xE);
                    M2C_FIELD(var_r30, s16 *, 0x20) = (s16) M2C_FIELD(temp_r4_7, s16 *, 0x10);
                    temp_r4_8 = temp_r24 + (M2C_FIELD(var_r29, u16 *, 2) * 0x14);
                    M2C_FIELD(var_r30, f32 *, 0x28) = (f32) M2C_FIELD(temp_r4_8, f32 *, 0);
                    M2C_FIELD(var_r30, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r4_8, f32 *, 4);
                    M2C_FIELD(var_r30, f32 *, 0x30) = (f32) M2C_FIELD(temp_r4_8, f32 *, 8);
                    M2C_FIELD(var_r30, s16 *, 0x34) = (s16) M2C_FIELD(temp_r4_8, s16 *, 0xC);
                    M2C_FIELD(var_r30, s16 *, 0x36) = (s16) M2C_FIELD(temp_r4_8, s16 *, 0xE);
                    M2C_FIELD(var_r30, s16 *, 0x38) = (s16) M2C_FIELD(temp_r4_8, s16 *, 0x10);
                    temp_r4_9 = temp_r24 + (M2C_FIELD(var_r29, u16 *, 4) * 0x14);
                    M2C_FIELD(var_r30, f32 *, 0x40) = (f32) M2C_FIELD(temp_r4_9, f32 *, 0);
                    M2C_FIELD(var_r30, f32 *, 0x44) = (f32) M2C_FIELD(temp_r4_9, f32 *, 4);
                    M2C_FIELD(var_r30, f32 *, 0x48) = (f32) M2C_FIELD(temp_r4_9, f32 *, 8);
                    M2C_FIELD(var_r30, s16 *, 0x4C) = (s16) M2C_FIELD(temp_r4_9, s16 *, 0xC);
                    M2C_FIELD(var_r30, s16 *, 0x4E) = (s16) M2C_FIELD(temp_r4_9, s16 *, 0xE);
                    temp_r3_28 = M2C_FIELD(temp_r4_9, s16 *, 0x10);
                    M2C_FIELD(var_r30, s16 *, 0x50) = temp_r3_28;
                    M2C_FIELD(var_r30, s16 *, 0x26) = 0;
                    M2C_FIELD(var_r30, s16 *, 0x24) = 0;
                    M2C_FIELD(var_r30, s16 *, 0x3E) = 0;
                    M2C_FIELD(var_r30, s16 *, 0x3C) = 0;
                    M2C_FIELD(var_r30, s16 *, 0x56) = 0;
                    M2C_FIELD(var_r30, s16 *, 0x54) = 0;
                    temp_r4_10 = (u16) M2C_FIELD(var_r30, s16 *, 0x4C);
                    temp_r3_29 = (u16) M2C_FIELD(var_r30, s16 *, 0x1C);
                    temp_f1_7 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                    M2C_FIELD(var_r30, f32 *, 4) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_29 + ((u16) M2C_FIELD(var_r30, s16 *, 0x34) + temp_r4_10))) * temp_f1_7);
                    temp_r4_11 = (u16) M2C_FIELD(var_r30, s16 *, 0x4E);
                    temp_r3_30 = (u16) M2C_FIELD(var_r30, s16 *, 0x1E);
                    temp_f1_8 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                    M2C_FIELD(var_r30, f32 *, 8) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_30 + ((u16) M2C_FIELD(var_r30, s16 *, 0x36) + temp_r4_11))) * temp_f1_8);
                    var_r31 += 1;
                    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) (farg1 * (0.33333334f * (f32) ((u16) M2C_FIELD(var_r30, s16 *, 0x20) + ((u16) M2C_FIELD(var_r30, s16 *, 0x38) + (u16) M2C_FIELD(var_r30, s16 *, 0x50)))) * ((0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f));
                    if (var_r31 < 0x40) {
                        var_r30 += 0x58;
                    } else {
                        var_r30 = var_r27 + (((MTRandom() & 0x3F) * 0x58) + 8);
                    }
                    var_r29 += 6;
                    var_r20_3 += 1;
                    goto loop_29;
                }
                var_r20_4 = 0;
loop_38:
                if (var_r20_4 < (s32) temp_r21_2) {
                    temp_r4_12 = temp_r24 + (M2C_FIELD(var_r29, u16 *, 0) * 0x14);
                    M2C_FIELD(var_r30, f32 *, 0x10) = (f32) M2C_FIELD(temp_r4_12, f32 *, 0);
                    M2C_FIELD(var_r30, f32 *, 0x14) = (f32) M2C_FIELD(temp_r4_12, f32 *, 4);
                    M2C_FIELD(var_r30, f32 *, 0x18) = (f32) M2C_FIELD(temp_r4_12, f32 *, 8);
                    M2C_FIELD(var_r30, s16 *, 0x1C) = (s16) M2C_FIELD(temp_r4_12, s16 *, 0xC);
                    M2C_FIELD(var_r30, s16 *, 0x1E) = (s16) M2C_FIELD(temp_r4_12, s16 *, 0xE);
                    M2C_FIELD(var_r30, s16 *, 0x20) = (s16) M2C_FIELD(temp_r4_12, s16 *, 0x10);
                    temp_r4_13 = temp_r24 + (M2C_FIELD(var_r29, u16 *, 2) * 0x14);
                    M2C_FIELD(var_r30, f32 *, 0x28) = (f32) M2C_FIELD(temp_r4_13, f32 *, 0);
                    M2C_FIELD(var_r30, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r4_13, f32 *, 4);
                    M2C_FIELD(var_r30, f32 *, 0x30) = (f32) M2C_FIELD(temp_r4_13, f32 *, 8);
                    M2C_FIELD(var_r30, s16 *, 0x34) = (s16) M2C_FIELD(temp_r4_13, s16 *, 0xC);
                    M2C_FIELD(var_r30, s16 *, 0x36) = (s16) M2C_FIELD(temp_r4_13, s16 *, 0xE);
                    M2C_FIELD(var_r30, s16 *, 0x38) = (s16) M2C_FIELD(temp_r4_13, s16 *, 0x10);
                    temp_r4_14 = temp_r24 + (M2C_FIELD(var_r29, u16 *, 6) * 0x14);
                    M2C_FIELD(var_r30, f32 *, 0x40) = (f32) M2C_FIELD(temp_r4_14, f32 *, 0);
                    M2C_FIELD(var_r30, f32 *, 0x44) = (f32) M2C_FIELD(temp_r4_14, f32 *, 4);
                    M2C_FIELD(var_r30, f32 *, 0x48) = (f32) M2C_FIELD(temp_r4_14, f32 *, 8);
                    M2C_FIELD(var_r30, s16 *, 0x4C) = (s16) M2C_FIELD(temp_r4_14, s16 *, 0xC);
                    M2C_FIELD(var_r30, s16 *, 0x4E) = (s16) M2C_FIELD(temp_r4_14, s16 *, 0xE);
                    temp_r3_31 = M2C_FIELD(temp_r4_14, s16 *, 0x10);
                    M2C_FIELD(var_r30, s16 *, 0x50) = temp_r3_31;
                    M2C_FIELD(var_r30, s16 *, 0x26) = 0;
                    M2C_FIELD(var_r30, s16 *, 0x24) = 0;
                    M2C_FIELD(var_r30, s16 *, 0x3E) = 0;
                    M2C_FIELD(var_r30, s16 *, 0x3C) = 0;
                    M2C_FIELD(var_r30, s16 *, 0x56) = 0;
                    M2C_FIELD(var_r30, s16 *, 0x54) = 0;
                    temp_r4_15 = (u16) M2C_FIELD(var_r30, s16 *, 0x4C);
                    temp_r3_32 = (u16) M2C_FIELD(var_r30, s16 *, 0x1C);
                    temp_f1_9 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                    M2C_FIELD(var_r30, f32 *, 4) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_32 + ((u16) M2C_FIELD(var_r30, s16 *, 0x34) + temp_r4_15))) * temp_f1_9);
                    temp_r4_16 = (u16) M2C_FIELD(var_r30, s16 *, 0x4E);
                    temp_r3_33 = (u16) M2C_FIELD(var_r30, s16 *, 0x1E);
                    temp_f1_10 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                    M2C_FIELD(var_r30, f32 *, 8) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_33 + ((u16) M2C_FIELD(var_r30, s16 *, 0x36) + temp_r4_16))) * temp_f1_10);
                    temp_r31_2 = var_r31 + 1;
                    M2C_FIELD(var_r30, f32 *, 0xC) = (f32) (farg1 * (0.33333334f * (f32) ((u16) M2C_FIELD(var_r30, s16 *, 0x20) + ((u16) M2C_FIELD(var_r30, s16 *, 0x38) + (u16) M2C_FIELD(var_r30, s16 *, 0x50)))) * ((0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f));
                    if (temp_r31_2 < 0x40) {
                        var_r23 = var_r30 + 0x58;
                    } else {
                        var_r23 = var_r27 + (((MTRandom() & 0x3F) * 0x58) + 8);
                    }
                    temp_r4_17 = temp_r24 + (M2C_FIELD(var_r29, u16 *, 2) * 0x14);
                    M2C_FIELD(var_r23, f32 *, 0x10) = (f32) M2C_FIELD(temp_r4_17, f32 *, 0);
                    M2C_FIELD(var_r23, f32 *, 0x14) = (f32) M2C_FIELD(temp_r4_17, f32 *, 4);
                    M2C_FIELD(var_r23, f32 *, 0x18) = (f32) M2C_FIELD(temp_r4_17, f32 *, 8);
                    M2C_FIELD(var_r23, s16 *, 0x1C) = (s16) M2C_FIELD(temp_r4_17, s16 *, 0xC);
                    M2C_FIELD(var_r23, s16 *, 0x1E) = (s16) M2C_FIELD(temp_r4_17, s16 *, 0xE);
                    M2C_FIELD(var_r23, s16 *, 0x20) = (s16) M2C_FIELD(temp_r4_17, s16 *, 0x10);
                    temp_r4_18 = temp_r24 + (M2C_FIELD(var_r29, u16 *, 4) * 0x14);
                    M2C_FIELD(var_r23, f32 *, 0x28) = (f32) M2C_FIELD(temp_r4_18, f32 *, 0);
                    M2C_FIELD(var_r23, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r4_18, f32 *, 4);
                    M2C_FIELD(var_r23, f32 *, 0x30) = (f32) M2C_FIELD(temp_r4_18, f32 *, 8);
                    M2C_FIELD(var_r23, s16 *, 0x34) = (s16) M2C_FIELD(temp_r4_18, s16 *, 0xC);
                    M2C_FIELD(var_r23, s16 *, 0x36) = (s16) M2C_FIELD(temp_r4_18, s16 *, 0xE);
                    M2C_FIELD(var_r23, s16 *, 0x38) = (s16) M2C_FIELD(temp_r4_18, s16 *, 0x10);
                    temp_r4_19 = temp_r24 + (M2C_FIELD(var_r29, u16 *, 6) * 0x14);
                    M2C_FIELD(var_r23, f32 *, 0x40) = (f32) M2C_FIELD(temp_r4_19, f32 *, 0);
                    M2C_FIELD(var_r23, f32 *, 0x44) = (f32) M2C_FIELD(temp_r4_19, f32 *, 4);
                    M2C_FIELD(var_r23, f32 *, 0x48) = (f32) M2C_FIELD(temp_r4_19, f32 *, 8);
                    M2C_FIELD(var_r23, s16 *, 0x4C) = (s16) M2C_FIELD(temp_r4_19, s16 *, 0xC);
                    M2C_FIELD(var_r23, s16 *, 0x4E) = (s16) M2C_FIELD(temp_r4_19, s16 *, 0xE);
                    temp_r3_34 = M2C_FIELD(temp_r4_19, s16 *, 0x10);
                    M2C_FIELD(var_r23, s16 *, 0x50) = temp_r3_34;
                    M2C_FIELD(var_r23, s16 *, 0x26) = 0;
                    M2C_FIELD(var_r23, s16 *, 0x24) = 0;
                    M2C_FIELD(var_r23, s16 *, 0x3E) = 0;
                    M2C_FIELD(var_r23, s16 *, 0x3C) = 0;
                    M2C_FIELD(var_r23, s16 *, 0x56) = 0;
                    M2C_FIELD(var_r23, s16 *, 0x54) = 0;
                    temp_r4_20 = (u16) M2C_FIELD(var_r23, s16 *, 0x4C);
                    temp_r3_35 = (u16) M2C_FIELD(var_r23, s16 *, 0x1C);
                    temp_f1_11 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                    M2C_FIELD(var_r23, f32 *, 4) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_35 + ((u16) M2C_FIELD(var_r23, s16 *, 0x34) + temp_r4_20))) * temp_f1_11);
                    temp_r4_21 = (u16) M2C_FIELD(var_r23, s16 *, 0x4E);
                    temp_r3_36 = (u16) M2C_FIELD(var_r23, s16 *, 0x1E);
                    temp_f1_12 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                    M2C_FIELD(var_r23, f32 *, 8) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_36 + ((u16) M2C_FIELD(var_r23, s16 *, 0x36) + temp_r4_21))) * temp_f1_12);
                    var_r31 = temp_r31_2 + 1;
                    M2C_FIELD(var_r23, f32 *, 0xC) = (f32) (farg1 * (0.33333334f * (f32) ((u16) M2C_FIELD(var_r23, s16 *, 0x20) + ((u16) M2C_FIELD(var_r23, s16 *, 0x38) + (u16) M2C_FIELD(var_r23, s16 *, 0x50)))) * ((0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f));
                    if (var_r31 < 0x40) {
                        var_r30 = var_r23 + 0x58;
                    } else {
                        var_r30 = var_r27 + (((MTRandom() & 0x3F) * 0x58) + 8);
                    }
                    var_r29 += 8;
                    var_r20_4 += 1;
                    goto loop_38;
                }
            }
        } else {
            temp_r19_2 = var_r26 + 0x30;
            var_r22 = 0;
            temp_r21_3 = temp_r19_2 + (M2C_FIELD(var_r26, u16 *, 0x1C) * 0x18);
            temp_r29_2 = M2C_FIELD(temp_r21_3, u16 *, 0);
            temp_r23_3 = M2C_FIELD(temp_r21_3, u16 *, 2);
            var_r21_2 = temp_r21_3 + 4;
loop_45:
            if (var_r22 < (s32) temp_r29_2) {
                temp_r3_37 = temp_r19_2 + (M2C_FIELD(var_r21_2, u16 *, 0) * 0x18);
                M2C_FIELD(var_r30, f32 *, 0x10) = (f32) M2C_FIELD(temp_r3_37, f32 *, 0);
                M2C_FIELD(var_r30, f32 *, 0x14) = (f32) M2C_FIELD(temp_r3_37, f32 *, 4);
                M2C_FIELD(var_r30, f32 *, 0x18) = (f32) M2C_FIELD(temp_r3_37, f32 *, 8);
                M2C_FIELD(var_r30, s16 *, 0x1C) = (s16) M2C_FIELD(temp_r3_37, s16 *, 0xC);
                M2C_FIELD(var_r30, s16 *, 0x1E) = (s16) M2C_FIELD(temp_r3_37, s16 *, 0xE);
                M2C_FIELD(var_r30, s16 *, 0x20) = (s16) M2C_FIELD(temp_r3_37, s16 *, 0x10);
                M2C_FIELD(var_r30, s16 *, 0x24) = (s16) M2C_FIELD(temp_r3_37, s16 *, 0x14);
                M2C_FIELD(var_r30, s16 *, 0x26) = (s16) M2C_FIELD(temp_r3_37, s16 *, 0x16);
                temp_r3_38 = temp_r19_2 + (M2C_FIELD(var_r21_2, u16 *, 2) * 0x18);
                M2C_FIELD(var_r30, f32 *, 0x28) = (f32) M2C_FIELD(temp_r3_38, f32 *, 0);
                M2C_FIELD(var_r30, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r3_38, f32 *, 4);
                M2C_FIELD(var_r30, f32 *, 0x30) = (f32) M2C_FIELD(temp_r3_38, f32 *, 8);
                M2C_FIELD(var_r30, s16 *, 0x34) = (s16) M2C_FIELD(temp_r3_38, s16 *, 0xC);
                M2C_FIELD(var_r30, s16 *, 0x36) = (s16) M2C_FIELD(temp_r3_38, s16 *, 0xE);
                M2C_FIELD(var_r30, s16 *, 0x38) = (s16) M2C_FIELD(temp_r3_38, s16 *, 0x10);
                M2C_FIELD(var_r30, s16 *, 0x3C) = (s16) M2C_FIELD(temp_r3_38, s16 *, 0x14);
                M2C_FIELD(var_r30, s16 *, 0x3E) = (s16) M2C_FIELD(temp_r3_38, s16 *, 0x16);
                temp_r3_39 = temp_r19_2 + (M2C_FIELD(var_r21_2, u16 *, 4) * 0x18);
                M2C_FIELD(var_r30, f32 *, 0x40) = (f32) M2C_FIELD(temp_r3_39, f32 *, 0);
                M2C_FIELD(var_r30, f32 *, 0x44) = (f32) M2C_FIELD(temp_r3_39, f32 *, 4);
                M2C_FIELD(var_r30, f32 *, 0x48) = (f32) M2C_FIELD(temp_r3_39, f32 *, 8);
                M2C_FIELD(var_r30, s16 *, 0x4C) = (s16) M2C_FIELD(temp_r3_39, s16 *, 0xC);
                M2C_FIELD(var_r30, s16 *, 0x4E) = (s16) M2C_FIELD(temp_r3_39, s16 *, 0xE);
                M2C_FIELD(var_r30, s16 *, 0x50) = (s16) M2C_FIELD(temp_r3_39, s16 *, 0x10);
                M2C_FIELD(var_r30, s16 *, 0x54) = (s16) M2C_FIELD(temp_r3_39, s16 *, 0x14);
                M2C_FIELD(var_r30, s16 *, 0x56) = (s16) M2C_FIELD(temp_r3_39, s16 *, 0x16);
                temp_r4_22 = (u16) M2C_FIELD(var_r30, s16 *, 0x4C);
                temp_r3_40 = (u16) M2C_FIELD(var_r30, s16 *, 0x1C);
                temp_f1_13 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                M2C_FIELD(var_r30, f32 *, 4) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_40 + ((u16) M2C_FIELD(var_r30, s16 *, 0x34) + temp_r4_22))) * temp_f1_13);
                temp_r4_23 = (u16) M2C_FIELD(var_r30, s16 *, 0x4E);
                temp_r3_41 = (u16) M2C_FIELD(var_r30, s16 *, 0x1E);
                temp_f1_14 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                M2C_FIELD(var_r30, f32 *, 8) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_41 + ((u16) M2C_FIELD(var_r30, s16 *, 0x36) + temp_r4_23))) * temp_f1_14);
                var_r31 += 1;
                M2C_FIELD(var_r30, f32 *, 0xC) = (f32) (farg1 * (0.33333334f * (f32) ((u16) M2C_FIELD(var_r30, s16 *, 0x20) + ((u16) M2C_FIELD(var_r30, s16 *, 0x38) + (u16) M2C_FIELD(var_r30, s16 *, 0x50)))) * ((0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f));
                if (var_r31 < 0x40) {
                    var_r30 += 0x58;
                } else {
                    var_r30 = var_r27 + (((MTRandom() & 0x3F) * 0x58) + 8);
                }
                var_r21_2 += 6;
                var_r22 += 1;
                goto loop_45;
            }
            var_r22_2 = 0;
loop_54:
            if (var_r22_2 < (s32) temp_r23_3) {
                temp_r3_42 = temp_r19_2 + (M2C_FIELD(var_r21_2, u16 *, 0) * 0x18);
                M2C_FIELD(var_r30, f32 *, 0x10) = (f32) M2C_FIELD(temp_r3_42, f32 *, 0);
                M2C_FIELD(var_r30, f32 *, 0x14) = (f32) M2C_FIELD(temp_r3_42, f32 *, 4);
                M2C_FIELD(var_r30, f32 *, 0x18) = (f32) M2C_FIELD(temp_r3_42, f32 *, 8);
                M2C_FIELD(var_r30, s16 *, 0x1C) = (s16) M2C_FIELD(temp_r3_42, s16 *, 0xC);
                M2C_FIELD(var_r30, s16 *, 0x1E) = (s16) M2C_FIELD(temp_r3_42, s16 *, 0xE);
                M2C_FIELD(var_r30, s16 *, 0x20) = (s16) M2C_FIELD(temp_r3_42, s16 *, 0x10);
                M2C_FIELD(var_r30, s16 *, 0x24) = (s16) M2C_FIELD(temp_r3_42, s16 *, 0x14);
                M2C_FIELD(var_r30, s16 *, 0x26) = (s16) M2C_FIELD(temp_r3_42, s16 *, 0x16);
                temp_r3_43 = temp_r19_2 + (M2C_FIELD(var_r21_2, u16 *, 2) * 0x18);
                M2C_FIELD(var_r30, f32 *, 0x28) = (f32) M2C_FIELD(temp_r3_43, f32 *, 0);
                M2C_FIELD(var_r30, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r3_43, f32 *, 4);
                M2C_FIELD(var_r30, f32 *, 0x30) = (f32) M2C_FIELD(temp_r3_43, f32 *, 8);
                M2C_FIELD(var_r30, s16 *, 0x34) = (s16) M2C_FIELD(temp_r3_43, s16 *, 0xC);
                M2C_FIELD(var_r30, s16 *, 0x36) = (s16) M2C_FIELD(temp_r3_43, s16 *, 0xE);
                M2C_FIELD(var_r30, s16 *, 0x38) = (s16) M2C_FIELD(temp_r3_43, s16 *, 0x10);
                M2C_FIELD(var_r30, s16 *, 0x3C) = (s16) M2C_FIELD(temp_r3_43, s16 *, 0x14);
                M2C_FIELD(var_r30, s16 *, 0x3E) = (s16) M2C_FIELD(temp_r3_43, s16 *, 0x16);
                temp_r3_44 = temp_r19_2 + (M2C_FIELD(var_r21_2, u16 *, 6) * 0x18);
                M2C_FIELD(var_r30, f32 *, 0x40) = (f32) M2C_FIELD(temp_r3_44, f32 *, 0);
                M2C_FIELD(var_r30, f32 *, 0x44) = (f32) M2C_FIELD(temp_r3_44, f32 *, 4);
                M2C_FIELD(var_r30, f32 *, 0x48) = (f32) M2C_FIELD(temp_r3_44, f32 *, 8);
                M2C_FIELD(var_r30, s16 *, 0x4C) = (s16) M2C_FIELD(temp_r3_44, s16 *, 0xC);
                M2C_FIELD(var_r30, s16 *, 0x4E) = (s16) M2C_FIELD(temp_r3_44, s16 *, 0xE);
                M2C_FIELD(var_r30, s16 *, 0x50) = (s16) M2C_FIELD(temp_r3_44, s16 *, 0x10);
                M2C_FIELD(var_r30, s16 *, 0x54) = (s16) M2C_FIELD(temp_r3_44, s16 *, 0x14);
                M2C_FIELD(var_r30, s16 *, 0x56) = (s16) M2C_FIELD(temp_r3_44, s16 *, 0x16);
                temp_r4_24 = (u16) M2C_FIELD(var_r30, s16 *, 0x4C);
                temp_r3_45 = (u16) M2C_FIELD(var_r30, s16 *, 0x1C);
                temp_f1_15 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                M2C_FIELD(var_r30, f32 *, 4) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_45 + ((u16) M2C_FIELD(var_r30, s16 *, 0x34) + temp_r4_24))) * temp_f1_15);
                temp_r4_25 = (u16) M2C_FIELD(var_r30, s16 *, 0x4E);
                temp_r3_46 = (u16) M2C_FIELD(var_r30, s16 *, 0x1E);
                temp_f1_16 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                M2C_FIELD(var_r30, f32 *, 8) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_46 + ((u16) M2C_FIELD(var_r30, s16 *, 0x36) + temp_r4_25))) * temp_f1_16);
                temp_r31_3 = var_r31 + 1;
                M2C_FIELD(var_r30, f32 *, 0xC) = (f32) (farg1 * (0.33333334f * (f32) ((u16) M2C_FIELD(var_r30, s16 *, 0x20) + ((u16) M2C_FIELD(var_r30, s16 *, 0x38) + (u16) M2C_FIELD(var_r30, s16 *, 0x50)))) * ((0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f));
                if (temp_r31_3 < 0x40) {
                    var_r24 = var_r30 + 0x58;
                } else {
                    var_r24 = var_r27 + (((MTRandom() & 0x3F) * 0x58) + 8);
                }
                temp_r3_47 = temp_r19_2 + (M2C_FIELD(var_r21_2, u16 *, 2) * 0x18);
                M2C_FIELD(var_r24, f32 *, 0x10) = (f32) M2C_FIELD(temp_r3_47, f32 *, 0);
                M2C_FIELD(var_r24, f32 *, 0x14) = (f32) M2C_FIELD(temp_r3_47, f32 *, 4);
                M2C_FIELD(var_r24, f32 *, 0x18) = (f32) M2C_FIELD(temp_r3_47, f32 *, 8);
                M2C_FIELD(var_r24, s16 *, 0x1C) = (s16) M2C_FIELD(temp_r3_47, s16 *, 0xC);
                M2C_FIELD(var_r24, s16 *, 0x1E) = (s16) M2C_FIELD(temp_r3_47, s16 *, 0xE);
                M2C_FIELD(var_r24, s16 *, 0x20) = (s16) M2C_FIELD(temp_r3_47, s16 *, 0x10);
                M2C_FIELD(var_r24, s16 *, 0x24) = (s16) M2C_FIELD(temp_r3_47, s16 *, 0x14);
                M2C_FIELD(var_r24, s16 *, 0x26) = (s16) M2C_FIELD(temp_r3_47, s16 *, 0x16);
                temp_r3_48 = temp_r19_2 + (M2C_FIELD(var_r21_2, u16 *, 4) * 0x18);
                M2C_FIELD(var_r24, f32 *, 0x28) = (f32) M2C_FIELD(temp_r3_48, f32 *, 0);
                M2C_FIELD(var_r24, f32 *, 0x2C) = (f32) M2C_FIELD(temp_r3_48, f32 *, 4);
                M2C_FIELD(var_r24, f32 *, 0x30) = (f32) M2C_FIELD(temp_r3_48, f32 *, 8);
                M2C_FIELD(var_r24, s16 *, 0x34) = (s16) M2C_FIELD(temp_r3_48, s16 *, 0xC);
                M2C_FIELD(var_r24, s16 *, 0x36) = (s16) M2C_FIELD(temp_r3_48, s16 *, 0xE);
                M2C_FIELD(var_r24, s16 *, 0x38) = (s16) M2C_FIELD(temp_r3_48, s16 *, 0x10);
                M2C_FIELD(var_r24, s16 *, 0x3C) = (s16) M2C_FIELD(temp_r3_48, s16 *, 0x14);
                M2C_FIELD(var_r24, s16 *, 0x3E) = (s16) M2C_FIELD(temp_r3_48, s16 *, 0x16);
                temp_r3_49 = temp_r19_2 + (M2C_FIELD(var_r21_2, u16 *, 6) * 0x18);
                M2C_FIELD(var_r24, f32 *, 0x40) = (f32) M2C_FIELD(temp_r3_49, f32 *, 0);
                M2C_FIELD(var_r24, f32 *, 0x44) = (f32) M2C_FIELD(temp_r3_49, f32 *, 4);
                M2C_FIELD(var_r24, f32 *, 0x48) = (f32) M2C_FIELD(temp_r3_49, f32 *, 8);
                M2C_FIELD(var_r24, s16 *, 0x4C) = (s16) M2C_FIELD(temp_r3_49, s16 *, 0xC);
                M2C_FIELD(var_r24, s16 *, 0x4E) = (s16) M2C_FIELD(temp_r3_49, s16 *, 0xE);
                M2C_FIELD(var_r24, s16 *, 0x50) = (s16) M2C_FIELD(temp_r3_49, s16 *, 0x10);
                M2C_FIELD(var_r24, s16 *, 0x54) = (s16) M2C_FIELD(temp_r3_49, s16 *, 0x14);
                M2C_FIELD(var_r24, s16 *, 0x56) = (s16) M2C_FIELD(temp_r3_49, s16 *, 0x16);
                temp_r4_26 = (u16) M2C_FIELD(var_r24, s16 *, 0x4C);
                temp_r3_50 = (u16) M2C_FIELD(var_r24, s16 *, 0x1C);
                temp_f1_17 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                M2C_FIELD(var_r24, f32 *, 4) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_50 + ((u16) M2C_FIELD(var_r24, s16 *, 0x34) + temp_r4_26))) * temp_f1_17);
                temp_r4_27 = (u16) M2C_FIELD(var_r24, s16 *, 0x4E);
                temp_r3_51 = (u16) M2C_FIELD(var_r24, s16 *, 0x1E);
                temp_f1_18 = (0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f;
                M2C_FIELD(var_r24, f32 *, 8) = (f32) (farg1 * (0.33333334f * (f32) (temp_r3_51 + ((u16) M2C_FIELD(var_r24, s16 *, 0x36) + temp_r4_27))) * temp_f1_18);
                var_r31 = temp_r31_3 + 1;
                M2C_FIELD(var_r24, f32 *, 0xC) = (f32) (farg1 * (0.33333334f * (f32) ((u16) M2C_FIELD(var_r24, s16 *, 0x20) + ((u16) M2C_FIELD(var_r24, s16 *, 0x38) + (u16) M2C_FIELD(var_r24, s16 *, 0x50)))) * ((0.0000061035157f * (f32) ((MTRandom() & 0x7FFF) - 0x4000)) + 1.0f));
                if (var_r31 < 0x40) {
                    var_r30 = var_r24 + 0x58;
                } else {
                    var_r30 = var_r27 + (((MTRandom() & 0x3F) * 0x58) + 8);
                }
                var_r21_2 += 8;
                var_r22_2 += 1;
                goto loop_54;
            }
        }
        var_r0 = 0x40;
        if (var_r31 <= 0x40) {
            var_r0 = var_r31;
        }
        M2C_FIELD(var_r27, s16 *, 2) = var_r0;
        var_r25 -= 1;
        var_r27 += 0x1608;
        var_r26 += M2C_FIELD(var_r26, s32 *, 0x20);
        goto loop_58;
    }
    return (s32) temp_r3;
}
