#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/IsSlotRecordLinked.h"
#include "game/InvokeListEntryKinds0And1.h"
#include "dsp/fn_8011BBFC.h"
#include "dsp/fn_8011BFE4.h"
#include "game/fn_8010CB10.h"
#include "dsp/MaybeGetSoundChannelSlotStatus.h"
#include "game/SlotRecordFreeListCluster_80111BEC.h"
#include "game/MaybeAssignSlotRecordPriorityBucket.h"
#include "game/fn_8011D738.h"
#include "game/MaybeDetachSlotRecord.h"
#include "game/InsertSlotRecordFreelistNode.h"
#include "game/MaybeFindOrReclaimSlotRecordSlot.h"

/**
 * @file
 * @note Address: 0x801117B4
 * @note Size: 0x438
 * @note Match: 77.16%
 *
 * "Allocate and initialize a new slot record" - the largest remaining
 * unclaimed function in this whole (ctx,event) actor-event gap after
 * fn_801101C0 (the master dispatcher). Previously flagged too risky to
 * land blind (m2c's own raw guess was a bogus 17-parameter signature with
 * no independent caller to cross-check). That blocker is now resolved: 5
 * real callers exist project-wide (0x8010714c, 0x801074bc, 0x8010767c,
 * 0x80107824, 0x8010d5a0, all inside still-unclaimed gaps -
 * fn_80106F18/fn_801072D8/fn_80107534/fn_8010D4CC - out of scope here),
 * and this function's OWN prologue (the real ground truth, not caller
 * reconstruction) confirms exactly 8 register args (r3-r10) + 8
 * stack-passed args (word-aligned slots at r1+0x58/0x5c/0x60/0x64/0x68/
 * 0x6c/0x70/0x74, read as byte/byte/half/half/byte/byte/byte/word) - 16
 * total, NOT 17. m2c's own guessed signature already contained the proof
 * of its own over-count: its 17th parameter (`arg_sp0`, m2c's own name for
 * r1+0x50, the linkage-area/back-chain word one slot before the real
 * argument area starts at r1+0x58) is declared in the signature but never
 * once referenced in the entire decompiled body - a dead placeholder, not
 * a real argument. All 8 register + 8 real stack slots ARE read and used
 * in the body below; every one of the 5 real call sites sets up exactly
 * this same 8-reg + 8-stack shape immediately before its own `bl`
 * (confirmed via direct disasm at each site), so the signature is
 * cross-checked, not just single-caller-guessed.
 *
 * Shape: if fn_8010CB10(arg0) (an event-stream lookup, real confirmed
 * 1-arg signature per game/fn_8010CB10.c) returns 0, bail out (-1).
 * Otherwise, resolve arg1 through MaybeGetSoundChannelSlotStatus(arg8,
 * arg7) when arg4's own top bit isn't already set (real confirmed 2-arg
 * signature, dsp/MaybeGetSoundChannelSlotStatus.c - this function becomes
 * its first known real caller). Allocate a new slot-record index via the
 * still-unclaimed MaybeFindOrReclaimSlotRecordSlot (bailing out on its own -1-in-low-16-bits
 * sentinel), detach any stale links via the already-landed fn_80111D34,
 * normalize the record's list-state field (same 0x3C/0x40 and 0x44/0x48
 * doubly-linked-list unlink idiom fn_801115B0/fn_801116B8 already
 * establish in game/ActorNodeListCluster_80111268.c), consult
 * IsSlotRecordLinked (confirmed real 1-arg signature,
 * game/IsSlotRecordLinked.c - operates on the UNRELATED `g_slotRecords`
 * DSP voice-task pool, not this function's own `lbl_8029C5D8` actor-record
 * array; confirmed correct anyway via this function's own ground-truth
 * disasm, a real cross-subsystem index reuse, not a naming collision
 * mistake), then fully initialize the new record's fields from the 16
 * incoming arguments (event type/bank/priority/sound routing bytes) and a
 * couple of derived values (an event-stream cursor offset from arg10, and
 * a highest-set-bit index from arg15). If arg4's top bit WAS set, this
 * also allocates 2 DSP sound-channel resources via the already-landed
 * fn_8011BBFC/fn_8011BFE4 (confirmed real 3-arg/2-arg signatures,
 * dsp/fn_8011BBFC.c / dsp/fn_8011BFE4.c). Finally forwards the new record
 * to the still-unclaimed MaybeAssignSlotRecordPriorityBucket and InsertSlotRecordFreelistNode; on InsertSlotRecordFreelistNode
 * success, links the record onto the front of the `lbl_8029C654` active
 * list (same tail as fn_801115B0) and returns its result; on failure,
 * detaches it again (IsSlotRecordLinked + fn_8011D738) and frees it back
 * via the still-unclaimed MaybeDetachSlotRecord, then returns -1.
 *
 * m2c's raw output needed 3 real call-argument-count fixes beyond the
 * arg_sp0 signature bug above, all the same "m2c's per-call-site
 * argument-count guess is wrong whenever an argument register was last
 * written by an earlier, unrelated computation rather than freshly for
 * that `bl`" bug class documented throughout this gap (e.g.
 * game/fn_801101C0.c's own comment):
 * - `fn_8010CB10(arg0)`: m2c rendered this as a 0-argument call
 *   (`fn_8010CB10()`). Disasm (0x801117c4-0x80111804) shows the incoming
 *   r3 (=arg0) is copied to r15 right after entry (`mr r15, r3`) but r3
 *   ITSELF is never subsequently reassigned before this `bl` - m2c didn't
 *   count it as "live" because it originated from the function's own
 *   incoming parameter rather than a fresh in-body computation. Confirmed
 *   against fn_8010CB10's own real, already-landed 1-arg (u16 key)
 *   signature (game/fn_8010CB10.c) - this becomes that file's 2nd
 *   confirmed real caller (its own comment previously named only
 *   game/fn_801101C0.c).
 * - `IsSlotRecordLinked`'s FIRST call site (right after the fn_80111D34
 *   unlink block): m2c guessed 3 arguments
 *   (`IsSlotRecordLinked(temp_r3_4, temp_r4_2, temp_r5_2)`), but disasm
 *   (0x8011197c-0x80111990) shows only r3 (=the allocated slot index) is
 *   freshly set for this call; r4/r5 are leftover values from the
 *   immediately preceding `unk118`/`unk114` field-update ("&0" xor-fold)
 *   computation, never re-touched for the call itself. Fixed to the real,
 *   already-landed, already-used-correctly-at-its-OWN-2nd-call-site-in-
 *   this-same-function 1-arg signature (`u32 IsSlotRecordLinked(s32
 *   index)`, game/IsSlotRecordLinked.c).
 * - `MaybeAssignSlotRecordPriorityBucket`: m2c guessed 8 arguments
 *   (`MaybeAssignSlotRecordPriorityBucket(temp_r28, var_r16, temp_r5_3, temp_r6, -1, 0, var_r18,
 *   temp_r10)`), but disasm (0x80111a50-0x80111aa8) shows only r3 (=rec)
 *   and r4 (=var_r16, set at 0x80111a58, right before the call) are
 *   fresh; r5-r10 are simply whatever the preceding ~15-instruction field-
 *   initialization block happened to leave sitting in those registers.
 *   Fixed to the real, already-confirmed 2-arg signature
 *   (`void MaybeAssignSlotRecordPriorityBucket(void *ctx, u8 arg1)`, established via 2 real call
 *   sites in the already-landed game/fn_801101C0.c).
 *
 * NonMatching, 76.4% fuzzy match (build/GKREB2/report.json) - our compiled
 * object is 1044 bytes vs retail's 1080 (36 bytes smaller); no codegen-
 * tuning/permuter pass attempted given the function's size and how much
 * ground-truth verification this first pass already required. Every field
 * offset/global/call-argument above was cross-checked against direct
 * disasm, this function's own prologue, and the 5 real caller sites; the
 * 0x3C/0x40 and 0x44/0x48 list-unlink blocks reuse the exact same idiom
 * (including the established "(x^0)|(y^0)" / "(x^-1)|(y^-1)"
 * 64-bit-sentinel tests and "&0"/"& ~0" fold artifacts) already landed in
 * game/ActorNodeListCluster_80111268.c's fn_801115B0/fn_801116B8, kept
 * textually identical here for consistency - the residual is register
 * allocation/instruction scheduling around the large flat field-
 * initializer block and the 2 repeated list-unlink blocks, not a logic
 * gap.
 */

extern void *lbl_8029C5D8; /* real, established base of the 0x404-byte-
                             * stride slot-record array (game/
                             * ActorEventFieldOpCluster_8010FAB4.c,
                             * game/fn_801101C0.c, game/
                             * SlotRecordFreeListCluster_80111BEC.c,
                             * dsp/fn_80107990.c, dsp/fn_801080D4.c) */
extern void *lbl_8029C650; /* sorted (ctx+0x98:0x9C) list head - game/
                             * ActorNodeListCluster_80111268.c */
extern void *lbl_8029C654; /* LIFO list head - game/
                             * ActorNodeListCluster_80111268.c */
extern s32 lbl_8029C648;   /* shared "current timestamp" hi word - game/
                             * SlotRecordFreeListCluster_80111BEC.c */
extern s32 lbl_8029C64C;   /* shared "current timestamp" lo word - game/
                             * SlotRecordFreeListCluster_80111BEC.c */

/**
 * arg0: event "type" field (also packed into rec+0xF4's high 16 bits and
 *   stored directly at rec+0x102).
 * arg1: forwarded (after optional resolution below) to MaybeAssignSlotRecordPriorityBucket as its
 *   own confirmed u8 arg1.
 * arg2/arg3: forwarded to MaybeFindOrReclaimSlotRecordSlot (2nd/3rd args); arg3 also stored at
 *   rec+0x100.
 * arg4: a bank/note-style byte whose top bit (0x80) selects the "resolve a
 *   sound-channel slot" path below; low 7 bits end up in rec+0x12F/0x12C
 *   and packed into rec+0xF4's middle byte.
 * arg5/arg6: stored directly at rec+0x208/rec+0x209.
 * arg7: forwarded to MaybeGetSoundChannelSlotStatus as its own confirmed
 *   "slot" arg; also the fallback value for rec+0x20A when arg4's top bit
 *   isn't set.
 * arg8: forwarded to MaybeGetSoundChannelSlotStatus as its own confirmed
 *   "channel" arg; also the fallback value for rec+0x20B.
 * arg9: fallback value for rec+0x20C.
 * arg10: event-stream index, scaled by 8 and added to fn_8010CB10's own
 *   return value to form rec+0x38 (the "cursor into an 8-byte-stride
 *   event stream" convention game/fn_801101C0.c's own comment
 *   establishes for this same field).
 * arg11: stored (as s8) at rec+0x20D.
 * arg12: forwarded to InsertSlotRecordFreelistNode as its own confirmed 2nd arg.
 * arg13/arg14: stored directly at rec+0x20E/rec+0x20F.
 * arg15: zero-tested; the boolean result is stored at rec+0x210.
 */
s32 AllocAndInitSlotRecord(s16 arg0, u8 arg1, s32 arg2, s16 arg3, u8 arg4, s8 arg5, s8 arg6, u8 arg7,
                u8 arg8, u8 arg9, u16 arg10, u16 arg11, u8 arg12, u8 arg13, u8 arg14, s32 arg15) {
    u8 var_r16 = arg1;
    u8 var_r18 = arg4;
    s32 temp_r3_2 = fn_8010CB10((u16) arg0);
    s32 temp_r30;
    s32 idx;
    void *rec;

    if (temp_r3_2 == 0) {
        return -1;
    }

    temp_r30 = var_r18 & 0x80;
    if (temp_r30 == 0) {
        u16 status = MaybeGetSoundChannelSlotStatus(arg8, arg7);
        if (status != 0xFFFFU) {
            var_r16 = (u8) status;
        }
    }

    idx = MaybeFindOrReclaimSlotRecordSlot(var_r16, arg2, arg3, temp_r30 != 0);
    if ((u32) (idx + 0x10000) == 0xFFFF) {
        return -1;
    }

    rec = (u8 *) lbl_8029C5D8 + (idx * 0x404);
    fn_80111D34(rec);

    {
        s32 state = M2C_FIELD(rec, s32 *, 0x4C);
        if (state != 2) {
            if (state == 0) {
                void *temp_r5 = M2C_FIELD(rec, void **, 0x40);
                if (temp_r5 == NULL) {
                    lbl_8029C654 = M2C_FIELD(rec, void **, 0x3C);
                } else {
                    M2C_FIELD(temp_r5, void **, 0x3C) = (void *) M2C_FIELD(rec, void **, 0x3C);
                }
                {
                    void *temp_r5_2 = M2C_FIELD(rec, void **, 0x3C);
                    if (temp_r5_2 != NULL) {
                        M2C_FIELD(temp_r5_2, void **, 0x40) = (void *) M2C_FIELD(rec, void **, 0x40);
                    }
                }
            }
            {
                s32 temp_r6 = M2C_FIELD(rec, s32 *, 0x98);
                s32 temp_r7 = M2C_FIELD(rec, s32 *, 0x9C);
                if (((temp_r7 ^ 0) | (temp_r6 ^ 0)) != 0) {
                    if (((temp_r7 ^ -1) | (temp_r6 ^ -1)) != 0) {
                        void *temp_r5_3 = M2C_FIELD(rec, void **, 0x48);
                        if (temp_r5_3 == NULL) {
                            lbl_8029C650 = M2C_FIELD(rec, void **, 0x44);
                        } else {
                            M2C_FIELD(temp_r5_3, void **, 0x44) = (void *) M2C_FIELD(rec, void **, 0x44);
                        }
                        {
                            void *temp_r5_4 = M2C_FIELD(rec, void **, 0x44);
                            if (temp_r5_4 != NULL) {
                                M2C_FIELD(temp_r5_4, void **, 0x48) = (void *) M2C_FIELD(rec, void **, 0x48);
                            }
                        }
                    }
                    M2C_FIELD(rec, s32 *, 0x9C) = 0;
                    M2C_FIELD(rec, s32 *, 0x98) = 0;
                    {
                        s32 a0 = lbl_8029C648;
                        s32 a1 = lbl_8029C64C;
                        M2C_FIELD(rec, s32 *, 0xA4) = a1;
                        M2C_FIELD(rec, s32 *, 0xA0) = a0;
                    }
                    M2C_FIELD(rec, s32 *, 0x118) = (s32) (M2C_FIELD(rec, s32 *, 0x118) & 0xFFFBFFFB);
                    M2C_FIELD(rec, s32 *, 0x114) = (s32) (M2C_FIELD(rec, s32 *, 0x114) & ~0);
                }
            }
            M2C_FIELD(rec, s32 *, 0x4C) = 2;
        }
    }

    {
        s32 flags114 = M2C_FIELD(rec, s32 *, 0x114);
        s32 masked114 = flags114 & 0;
        M2C_FIELD(rec, s32 *, 0x118) = (s32) ((M2C_FIELD(rec, s32 *, 0x118) & 0x10) | 2);
        M2C_FIELD(rec, s32 *, 0x114) = masked114;
        if (IsSlotRecordLinked(idx) != 0U) {
            M2C_FIELD(rec, s32 *, 0x118) = (s32) (M2C_FIELD(rec, s32 *, 0x118) | 1);
        }
    }

    M2C_FIELD(rec, s32 *, 0x9C) = 0;
    M2C_FIELD(rec, s32 *, 0x98) = 0;

    if (temp_r30 != 0) {
        var_r18 &= 0x7F;
        M2C_FIELD(rec, u8 *, 0x11D) = 1;
        fn_8011BBFC((u8) idx, 0xFF, 1);
        fn_8011BFE4((u8) idx, 0xFF);
        M2C_FIELD(rec, u8 *, 0x20A) = (u8) idx;
        M2C_FIELD(rec, u8 *, 0x20B) = 0xFFU;
        M2C_FIELD(rec, u8 *, 0x20C) = 0U;
    } else {
        M2C_FIELD(rec, u8 *, 0x11D) = 0;
        M2C_FIELD(rec, u8 *, 0x20A) = arg7;
        M2C_FIELD(rec, u8 *, 0x20B) = arg8;
        M2C_FIELD(rec, u8 *, 0x20C) = arg9;
    }

    M2C_FIELD(rec, s16 *, 0x102) = arg0;
    {
        s32 cursor = temp_r3_2 + ((arg10 * 8) & 0x7FFF8);
        u8 highBitFlag = (arg15 == 0);
        s32 packed0xF4 = idx | ((var_r18 << 8) & 0xFF00) | (arg0 << 0x10);

        M2C_FIELD(rec, s16 *, 0x100) = arg3;
        M2C_FIELD(rec, s32 *, 0x110) = 0x75300000;
        M2C_FIELD(rec, s16 *, 0x10E) = 0x400;
        M2C_FIELD(rec, s32 *, 0x34) = temp_r3_2;
        M2C_FIELD(rec, s32 *, 0x38) = cursor;
        M2C_FIELD(rec, u8 *, 0x12F) = var_r18;
        M2C_FIELD(rec, s16 *, 0x12C) = (s16) var_r18;
        M2C_FIELD(rec, u8 *, 0x12E) = 0;
        M2C_FIELD(rec, s8 *, 0x208) = arg5;
        M2C_FIELD(rec, s8 *, 0x209) = arg6;
        M2C_FIELD(rec, s8 *, 0x20D) = (s8) arg11;
        M2C_FIELD(rec, u8 *, 0x8C) = 0;
        M2C_FIELD(rec, u8 *, 0x8D) = 0;
        M2C_FIELD(rec, s32 *, 0xEC) = -1;
        M2C_FIELD(rec, s32 *, 0xF0) = -1;
        M2C_FIELD(rec, s32 *, 0x108) = -1;
        M2C_FIELD(rec, u8 *, 0x20E) = arg13;
        M2C_FIELD(rec, u8 *, 0x20F) = arg14;
        M2C_FIELD(rec, u8 *, 0x210) = highBitFlag;
        M2C_FIELD(rec, u8 *, 0x3EE) = 0;
        M2C_FIELD(rec, u8 *, 0x3ED) = 0;
        M2C_FIELD(rec, u8 *, 0x3EC) = 0;
        M2C_FIELD(rec, s32 *, 0xF4) = packed0xF4;

        MaybeAssignSlotRecordPriorityBucket(rec, var_r16);
    }

    {
        s32 result = InsertSlotRecordFreelistNode(rec, arg12);
        if ((u32) (result + 0x10000) != 0xFFFF) {
            if ((s32) M2C_FIELD(rec, s32 *, 0x4C) != 0) {
                s32 temp_r4 = M2C_FIELD(rec, s32 *, 0x98);
                s32 temp_r5 = M2C_FIELD(rec, s32 *, 0x9C);
                if (((temp_r5 ^ 0) | (temp_r4 ^ 0)) != 0) {
                    if (((temp_r5 ^ -1) | (temp_r4 ^ -1)) != 0) {
                        void *temp_r3_9 = M2C_FIELD(rec, void **, 0x48);
                        if (temp_r3_9 == NULL) {
                            lbl_8029C650 = M2C_FIELD(rec, void **, 0x44);
                        } else {
                            M2C_FIELD(temp_r3_9, void **, 0x44) = (void *) M2C_FIELD(rec, void **, 0x44);
                        }
                        {
                            void *temp_r3_10 = M2C_FIELD(rec, void **, 0x44);
                            if (temp_r3_10 != NULL) {
                                M2C_FIELD(temp_r3_10, void **, 0x48) = (void *) M2C_FIELD(rec, void **, 0x48);
                            }
                        }
                    }
                    InvokeListEntryKinds0And1(rec);
                    M2C_FIELD(rec, s32 *, 0x9C) = 0;
                    M2C_FIELD(rec, s32 *, 0x98) = 0;
                    {
                        s32 a0 = lbl_8029C648;
                        s32 a1 = lbl_8029C64C;
                        M2C_FIELD(rec, s32 *, 0xA4) = a1;
                        M2C_FIELD(rec, s32 *, 0xA0) = a0;
                    }
                    M2C_FIELD(rec, s32 *, 0x118) = (s32) (M2C_FIELD(rec, s32 *, 0x118) & 0xFFFBFFFB);
                    M2C_FIELD(rec, s32 *, 0x114) = (s32) (M2C_FIELD(rec, s32 *, 0x114) & ~0);
                }
                M2C_FIELD(rec, void **, 0x3C) = (void *) lbl_8029C654;
                if ((void *) lbl_8029C654 != NULL) {
                    M2C_FIELD(lbl_8029C654, void **, 0x40) = rec;
                }
                M2C_FIELD(rec, s32 *, 0x40) = 0;
                lbl_8029C654 = rec;
                M2C_FIELD(rec, s32 *, 0x4C) = 0;
            }
            return result;
        }
        if (IsSlotRecordLinked(idx) != 0U) {
            fn_8011D738((u8) idx);
        }
        MaybeDetachSlotRecord(rec);
    }

    return -1;
}
