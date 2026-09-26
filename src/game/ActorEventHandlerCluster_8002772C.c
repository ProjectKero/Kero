#include <dolphin/types.h>
#include "game/ApplySpawnTemplateToTask.h"
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/AllocTask.h"
#include "game/fn_80006888.h"
#include "game/fn_8003B620.h"
#include "game/fn_80055B60.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/OpClearChannelBitField0x18.h"
#include "game/OpClearChannelFlagAndResetFloat0x48.h"
#include "game/OpSetChannelBitField0x18.h"
#include "game/OpAddStatePositionOffsetToTarget.h"
#include "game/OpForwardExtraDataField0x4WithFallback.h"
#include "game/OpForwardThreeValues1.h"
#include "game/OpForwardTwoValuesResult1.h"
#include "game/OpSetChannelFloatField0x40.h"
#include "game/OpSetChannelFloatField0x4C.h"
#include "game/OpSetChannelFloatField0x58.h"
#include "game/OpSetChannelFloatField0x60.h"
#include "game/OpSetChannelFloatField0x6C.h"
#include "game/OpSetChannelFourFloatField0xF0.h"
#include "game/OpSetIndexedChannelFloatField0x4C.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kActorEventFloatZero;
extern f32 lbl_8029BFFC[2];

/* The "channel" ops act on the four Tasks an event-script owner keeps at
 * +0x68 (TaskOwner.tasks): index -1 means all four, any other index one.
 * Each is a plain loop over the tasks. More of them live in
 * game/SetChannelShortField0xC.c, game/SetChannelFloatField0x50Conditional.c
 * and game/SetChannelBitField0x102.c. */

/**
 * @note Address: 0x8002772C
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Same NULL-fallback shape as game/GetActorExtraDataField.c, offset
 * +0x4 instead of +0x0/+0xBC.
 */
void OpForwardExtraDataField0x4WithFallback(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    if (extraData != NULL) {
        dest->result = *(s32 *) ((u8 *) extraData + 4);
    } else {
        dest->result = 0;
    }
}

/**
 * @note Address: 0x80027754
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Adds a stored position (g_levelData's own `+0x2DC/+0x2E0/+0x2E4`
 * floats) to `stack[-3..-1]` and stores the sum into `stack[-4]`'s own
 * `+0x38/+0x3C/+0x40` fields. No-op if `stack[-4]` or g_levelData is
 * NULL. `dest` is never read.
 */
void OpAddStatePositionOffsetToTarget(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *target = (void *) stack[-4];
    void *state;

    if (target == NULL) {
        return;
    }

    state = g_levelData;
    if (state == NULL) {
        return;
    }

    *(f32 *) ((u8 *) target + 0x38) = *(f32 *) ((u8 *) state + 0x2DC) + *(f32 *) &stack[-3];
    *(f32 *) ((u8 *) target + 0x3C) = *(f32 *) ((u8 *) state + 0x2E0) + *(f32 *) &stack[-2];
    *(f32 *) ((u8 *) target + 0x40) = *(f32 *) ((u8 *) state + 0x2E4) + *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x800277A0
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Reached only through g_actorEventOpcodeTable. Forwards 2 argSlots
 * values to fn_80006888, storing its return into dest->result.
 */
void OpForwardTwoValuesResult1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;

    dest->result = fn_80006888(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x800277D8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * `stack[-3]`'s own `+0x68` is treated as the base of a flat pointer
 * array (same "channels" shape as OpSetChannelFloatField0x58/etc.
 * below), indexed by `stack[-2]` with no NULL check on the selected
 * channel before writing `stack[-1]` (as f32) into its `+0x4C` field -
 * retail trusts the caller to pass a valid index/non-NULL channel here
 * (unlike the checked siblings, which also support a `-1`
 * broadcast-to-all-4 mode this one lacks). `dest` is never read.
 */
void OpSetIndexedChannelFloatField0x4C(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void **channels = (void **) ((u8 *) stack[-3] + 0x68);
    void *target = channels[stack[-2]];

    *(f32 *) ((u8 *) target + 0x4C) = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x800277F8
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Target not independently landed. Forwards 3 argSlots values (see
 * game/ActorEventRecord.h) to a 3-arg target.
 */
void OpForwardThreeValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_80055B60(stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80027828
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Real logic: forwards `stack[-4]`/`stack[-3]`/`stack[-2]` plus
 * ResolveRelOffsetEntry(record->ownerPtr, stack[-1]) + 4 to fn_8003B620 (not
 * independently landed).
 */
void OpForwardThreeValuesAndResolvedOffset1(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    void *a = (void *) listI[-4];
    void *b = (void *) listI[-3];
    s32 resolved = ResolveRelOffsetEntry((s32) record->ownerPtr, listI[-1]);

    fn_8003B620(a, b, (void *) listI[-2], (void *) (resolved + 4));
}

/**
 * @note Address: 0x8002788C
 * @note Size: 0x78
 *
 * Sets the selected tasks' unk50[2] (+0x58) to argSlots[-1].
 */
void OpSetChannelFloatField0x58(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->unk50[2] = value;
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->unk50[2] = value;
    }
}

/**
 * @note Address: 0x80027904
 * @note Size: 0x78
 *
 * Sets the selected tasks' unk40 to argSlots[-1].
 */
void OpSetChannelFloatField0x40(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->unk40 = value;
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->unk40 = value;
    }
}

/**
 * @note Address: 0x8002797C
 * @note Size: 0x78
 *
 * Sets the selected tasks' unk6C to argSlots[-1].
 */
void OpSetChannelFloatField0x6C(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->unk6C = value;
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->unk6C = value;
    }
}

/**
 * @note Address: 0x800279F4
 * @note Size: 0x100
 *
 * Sets the selected tasks' unkF0[0..3] to argSlots[-4..-1].
 */
void OpSetChannelFourFloatField0xF0(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-6];
    s32 index = stack[-5];
    Task *task;
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            task = owner->tasks[i];
            if (task != NULL) {
                task->unkF0[0] = *(f32 *) &stack[-4];
                task->unkF0[1] = *(f32 *) &stack[-3];
                task->unkF0[2] = *(f32 *) &stack[-2];
                task->unkF0[3] = *(f32 *) &stack[-1];
            }
        }
    } else {
        task = owner->tasks[index];
        if (task != NULL) {
            task->unkF0[0] = *(f32 *) &stack[-4];
            task->unkF0[1] = *(f32 *) &stack[-3];
            task->unkF0[2] = *(f32 *) &stack[-2];
            task->unkF0[3] = *(f32 *) &stack[-1];
        }
    }
}

/**
 * @note Address: 0x80027AF4
 * @note Size: 0x78
 *
 * Sets the selected tasks' unk60 to argSlots[-1].
 */
void OpSetChannelFloatField0x60(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->unk60 = value;
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->unk60 = value;
    }
}

/**
 * @note Address: 0x80027B6C
 * @note Size: 0x78
 *
 * Sets the selected tasks' unk4C to argSlots[-1].
 */
void OpSetChannelFloatField0x4C(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    f32 value = *(f32 *) &stack[-1];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->unk4C = value;
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->unk4C = value;
    }
}

/**
 * @note Address: 0x80027BE4
 * @note Size: 0xB8
 *
 * Clears flag 0x4 on the selected tasks and zeroes their unk48.
 */
void OpClearChannelFlagAndResetFloat0x48(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    Task *task;
    s32 i;

    if (index == -1) {
        f32 zero = kActorEventFloatZero;

        for (i = 0; i < 4; i++) {
            task = owner->tasks[i];
            if (task != NULL) {
                task->flags &= ~4;
                task->unk48 = zero;
            }
        }
    } else {
        task = owner->tasks[index];
        if (task != NULL) {
            task->flags &= ~4;
            task->unk48 = kActorEventFloatZero;
        }
    }
}

/**
 * @note Address: 0x80027C9C
 * @note Size: 0xB0
 *
 * Clears flag bits argSlots[-1] on the selected tasks.
 */
void OpClearChannelBitField0x18(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->flags &= ~stack[-1];
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->flags &= ~stack[-1];
    }
}

/**
 * @note Address: 0x80027D4C
 * @note Size: 0xB0
 *
 * Sets flag bits argSlots[-1] on the selected tasks.
 */
void OpSetChannelBitField0x18(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    TaskOwner *owner = (TaskOwner *) stack[-3];
    s32 index = stack[-2];
    s32 i;

    if (index == -1) {
        for (i = 0; i < 4; i++) {
            if (owner->tasks[i] != NULL) {
                owner->tasks[i]->flags |= stack[-1];
            }
        }
    } else if (owner->tasks[index] != NULL) {
        owner->tasks[index]->flags |= stack[-1];
    }
}

/**
 * @note Address: 0x80027DFC
 * @note Size: 0x158
 * @note Match: 95.57% (fuzzy)
 *
 * Entry 202 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same AllocTask +
 * template-copy shape as OpAllocTaskAndApplySpawnTemplateInline1 below (AllocTask(stack[-3],
 * stack[-5]+0x38, NULL, 0, 0x70), stored into stack[-5]'s own
 * `stack[-4]`-indexed +0x68 table slot; template resolved via
 * ResolveRelOffsetEntry(record->ownerPtr, stack[-2])), but with a
 * DIFFERENT destination field mapping and 3 extra packed-word ->
 * paired-float conversions: tmpl's own +0x3C/+0x40/+0x44 fields are
 * each dequantized (real Gekko GQR2-quantized `psq_l`, undecodable by
 * m2c - see kero_ps_math_asm_blocks memory, same technique
 * game/LevelStateUpdate.c already uses for a GQR2 quantize-store) into
 * 2 floats apiece, scaled by the shared paired constant lbl_8029BFFC,
 * and written to the new task's own +0xE0/+0xE8, +0xF0/+0xF8, +0x100/
 * +0x108 fields. Finally stores tmpl's own +0x48 field (u16) into the
 * task's own +0xA, `stack[-5]` into the task's own +0x0 back-pointer,
 * and `stack[-1]` (u16) into the task's own +0xC. NonMatching: the
 * length matches exactly and the psq_l/ps_mul/psq_st mnemonic sequence
 * for all 3 dequantize blocks is byte-identical to retail (confirms the
 * reversed shape is correct); a residual register-allocation gap
 * remains in the simple field-copy loop (f0 vs f3) and the constant
 * pointer's materialization timing.
 */
void OpAllocTaskAndApplySpawnTemplateInlineQuantized1(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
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

/**
 * @note Address: 0x80027F54
 * @note Size: 0x100
 * @note Match: 100% (fuzzy)
 *
 * Entry 87 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: allocates a task via AllocTask(stack[-2],
 * stack[-4]+0x38, NULL, 0, 0x70) (same fixed stride=0x70 shape
 * game/ApplySpawnTemplateToTask.c's own comment documents, but with a
 * NULL tick callback here), stores it into stack[-4]'s own
 * `stack[-3]`-indexed (stride 4) +0x68 table slot. If the allocation
 * succeeded, resolves a template via ResolveRelOffsetEntry(record->
 * ownerPtr, stack[-1]) and copies its fields into the new task - the
 * exact same 18-field mapping game/ApplySpawnTemplateToTask.c
 * implements, inlined here rather than called (retail's own machine
 * code for this caller has the copies inline, not a `bl`), then stores
 * `stack[-4]` into the new task's own +0x0 back-pointer field.
 */
void OpAllocTaskAndApplySpawnTemplateInline1(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u8 *owner = (u8 *) listI[-4];
    s32 slotIdx = listI[-3];
    void *task = AllocTask(listI[-2], owner + 0x38, NULL, 0, 0x70);

    *(void **) (owner + slotIdx * 4 + 0x68) = task;

    if (task != NULL) {
        u8 *tmpl = (u8 *) ResolveRelOffsetEntry((s32) record->ownerPtr, listI[-1]);

        *(s32 *) ((u8 *) task + 0x34) = *(s32 *) (tmpl + 0x4);
        *(f32 *) ((u8 *) task + 0x54) = *(f32 *) (tmpl + 0x8);
        *(f32 *) ((u8 *) task + 0x58) = *(f32 *) (tmpl + 0xC);
        *(f32 *) ((u8 *) task + 0x50) = *(f32 *) (tmpl + 0x10);
        *(f32 *) ((u8 *) task + 0x3C) = *(f32 *) (tmpl + 0x14);
        *(f32 *) ((u8 *) task + 0x5C) = *(f32 *) (tmpl + 0x18);
        *(f32 *) ((u8 *) task + 0x64) = *(f32 *) (tmpl + 0x1C);
        *(f32 *) ((u8 *) task + 0x68) = *(f32 *) (tmpl + 0x20);
        *(f32 *) ((u8 *) task + 0x70) = *(f32 *) (tmpl + 0x24);
        *(f32 *) ((u8 *) task + 0xE0) = *(f32 *) (tmpl + 0x28);
        *(f32 *) ((u8 *) task + 0xE4) = *(f32 *) (tmpl + 0x2C);
        *(f32 *) ((u8 *) task + 0xE8) = *(f32 *) (tmpl + 0x30);
        *(f32 *) ((u8 *) task + 0xEC) = *(f32 *) (tmpl + 0x34);
        *(f32 *) ((u8 *) task + 0x100) = *(f32 *) (tmpl + 0x38);
        *(f32 *) ((u8 *) task + 0x104) = *(f32 *) (tmpl + 0x3C);
        *(f32 *) ((u8 *) task + 0x108) = *(f32 *) (tmpl + 0x40);
        *(f32 *) ((u8 *) task + 0x10C) = *(f32 *) (tmpl + 0x44);
        *(s16 *) ((u8 *) task + 0xA) = (s16) *(s32 *) (tmpl + 0x48);

        *(void **) task = owner;
    }
}
