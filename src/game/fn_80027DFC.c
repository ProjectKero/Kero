#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern void *AllocTask(s32 count, void *initVec, s32 (*tick)(void *, f32), s32 userData, s32 stride);
extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
extern f32 lbl_8029BFFC[2];

/**
 * @note Address: 0x80027DFC
 * @note Size: 0x158
 *
 * Entry 202 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same AllocTask +
 * template-copy shape as game/fn_80027F54.c (AllocTask(list[-3],
 * list[-5]+0x38, NULL, 0, 0x70), stored into list[-5]'s own
 * `list[-4]`-indexed +0x68 table slot; template resolved via
 * ResolveRelOffsetEntry(record->ownerPtr, list[-2])), but with a
 * DIFFERENT destination field mapping and 3 extra packed-word ->
 * paired-float conversions: tmpl's own +0x3C/+0x40/+0x44 fields are
 * each dequantized (real Gekko GQR2-quantized `psq_l`, undecodable by
 * m2c - see kero_ps_math_asm_blocks memory, same technique
 * game/LevelStateUpdate.c already uses for a GQR2 quantize-store) into
 * 2 floats apiece, scaled by the shared paired constant lbl_8029BFFC,
 * and written to the new task's own +0xE0/+0xE8, +0xF0/+0xF8, +0x100/
 * +0x108 fields. Finally stores tmpl's own +0x48 field (u16) into the
 * task's own +0xA, `list[-5]` into the task's own +0x0 back-pointer,
 * and `list[-1]` (u16) into the task's own +0xC. NonMatching: the
 * length matches exactly and the psq_l/ps_mul/psq_st mnemonic sequence
 * for all 3 dequantize blocks is byte-identical to retail (confirms the
 * reversed shape is correct); a residual register-allocation gap
 * remains in the simple field-copy loop (f0 vs f3) and the constant
 * pointer's materialization timing.
 */
void fn_80027DFC(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    u8 *owner = (u8 *) listI[-5];
    s32 slotIdx = listI[-4];
    void *task = AllocTask(listI[-3], owner + 0x38, NULL, 0, 0x70);

    *(void **) (owner + slotIdx * 4 + 0x68) = task;

    if (task != NULL) {
        u8 *tmpl = (u8 *) ResolveRelOffsetEntry((s32) record->ownerPtr, listI[-2]);

        *(s32 *) ((u8 *) task + 0x34) = *(s32 *) (tmpl + 0x4);
        *(f32 *) ((u8 *) task + 0x54) = *(f32 *) (tmpl + 0x8);
        *(f32 *) ((u8 *) task + 0x58) = *(f32 *) (tmpl + 0xC);
        *(f32 *) ((u8 *) task + 0x50) = *(f32 *) (tmpl + 0x10);
        *(f32 *) ((u8 *) task + 0x3C) = *(f32 *) (tmpl + 0x14);
        *(f32 *) ((u8 *) task + 0x40) = *(f32 *) (tmpl + 0x18);
        *(f32 *) ((u8 *) task + 0x5C) = *(f32 *) (tmpl + 0x1C);
        *(f32 *) ((u8 *) task + 0x60) = *(f32 *) (tmpl + 0x20);
        *(f32 *) ((u8 *) task + 0x64) = *(f32 *) (tmpl + 0x24);
        *(f32 *) ((u8 *) task + 0x68) = *(f32 *) (tmpl + 0x28);
        *(f32 *) ((u8 *) task + 0x6C) = *(f32 *) (tmpl + 0x2C);
        *(f32 *) ((u8 *) task + 0x70) = *(f32 *) (tmpl + 0x30);
        *(f32 *) ((u8 *) task + 0x74) = *(f32 *) (tmpl + 0x34);
        *(f32 *) ((u8 *) task + 0x78) = *(f32 *) (tmpl + 0x38);

        {
            s32 stage;
            register void *pTmpl = tmpl;
            register void *pTask = task;
            register void *pStage = &stage;
            register f32 *pConst = lbl_8029BFFC;

#ifdef __MWERKS__ // clang-format off
            ASM {
                lwz    r0, 0x3c(pTmpl)
                stw    r0, 0(pStage)
                psq_l  f2, 0(pStage), 0, 2
                psq_l  f1, 2(pStage), 0, 2
                psq_l  f0, 0(pConst), 0, 0
                ps_mul f2, f2, f0
                ps_mul f1, f1, f0
                psq_st f2, 0xe0(pTask), 0, 0
                psq_st f1, 0xe8(pTask), 0, 0

                lwz    r0, 0x40(pTmpl)
                stw    r0, 0(pStage)
                psq_l  f2, 0(pStage), 0, 2
                psq_l  f1, 2(pStage), 0, 2
                ps_mul f2, f2, f0
                ps_mul f1, f1, f0
                psq_st f2, 0xf0(pTask), 0, 0
                psq_st f1, 0xf8(pTask), 0, 0

                lwz    r0, 0x44(pTmpl)
                stw    r0, 0(pStage)
                psq_l  f2, 0(pStage), 0, 2
                psq_l  f1, 2(pStage), 0, 2
                ps_mul f2, f2, f0
                ps_mul f1, f1, f0
                psq_st f2, 0x100(pTask), 0, 0
                psq_st f1, 0x108(pTask), 0, 0
            }
#endif // clang-format on
        }

        *(u16 *) ((u8 *) task + 0xA) = (u16) *(s32 *) (tmpl + 0x48);
        *(void **) task = owner;
        *(u16 *) ((u8 *) task + 0xC) = (u16) listI[-1];
    }
}
