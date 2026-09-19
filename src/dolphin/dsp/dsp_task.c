#include <dolphin/types.h>
#include <dolphin/dsp.h>
#include <dolphin/os.h>

/* real SDK global, verbatim (pikmin2 Dolphin/hw_regs.h) - matches this
 * project's established per-TU AT_ADDRESS pattern for DSP registers (see
 * dolphin/dsp/dsp.c's own copy plus OSAudioSystem.c/OSError.c/
 * OSInterrupt.c). */
vu16 __DSPRegs[32] AT_ADDRESS(0xCC005000);

#define DSP_CONTROL_STATUS (5)

/* dolphin/dsp/dsp_task.c (this file) - forward decl for __DSPHandler's own use, defined below */

/* Real backing storage for these 2 globals not yet graduated out of
 * game/OSInternalStateGap4b.c's opaque .sbss catch-all - both are clean,
 * individually-sized (0x4) .sbss entries, but their real names/purpose are
 * still unconfirmed (no pikmin2/tww C reference exists for __DSPHandler
 * itself to cross-check against - see this file's own __DSPHandler
 * comment). Used together as what looks like a "pending override task"
 * mechanism: __DSP_rude_task_pending a validity flag, __DSP_rude_task the pending
 * DSPTaskInfo* itself - distinct from the real, header-declared
 * __DSP_tmp_task (0x8029C498, immediately adjacent). */
extern s32 __DSP_rude_task_pending;
extern DSPTaskInfo *__DSP_rude_task;

/* real SDK data blob, verbatim (pikmin2 Dolphin/dsp/dsp_task.c) - one
 * 0x110-byte .data object holding __DSP_boot_task's 6 debug-printf format
 * strings back to back, each 4-byte-aligned, confirmed byte-identical to
 * pikmin2's own source text via direct DOL inspection at 0x80259990.
 * Referenced by offset below (matching dolphin/dsp/dsp.c's own established
 * convention for the same class of pooled-literal blob) rather than as
 * independent string-literal call arguments, to force MWCC to place them
 * at this exact retail address instead of wherever its own literal-pooling
 * heuristic would otherwise put them. This is only the FIRST 0x110 bytes
 * of dtk's original 0x140-byte auto-detected lbl_80259990 symbol - the
 * trailing 0x30 bytes hold pikmin2's own dead, unlinked __DSP_add_task's
 * format string ("__DSP_add_task() : Added task    : 0x%08X\n" - that
 * function has no confirmed real address in either pikmin2 or this
 * project's own build, matching pikmin2's own "Unused, but close enough"
 * source comment), so symbols.txt now splits it into this real symbol plus
 * a separate still-unclaimed lbl_80259AA0. See
 * kero_data_gap_sweep_2026_09_12 memory. */
char lbl_80259990[0x110] = "\104\123\120\040\151\163\040\142\157\157\164\151\156\147\040\164\141\163\153\072\040\060\170\045\060\070\130\012\000\000\000\000\137\137\104\123\120\137\142\157\157\164\137\164\141\163\153\050\051\040\040\072\040\111\122\101\115\040\115\115\105\115\040\101\104\104\122\072\040\060\170\045\060\070\130\012\000\000\000\000\137\137\104\123\120\137\142\157\157\164\137\164\141\163\153\050\051\040\040\072\040\111\122\101\115\040\104\123\120\040\101\104\104\122\040\072\040\060\170\045\060\070\130\012\000\000\000\000\137\137\104\123\120\137\142\157\157\164\137\164\141\163\153\050\051\040\040\072\040\111\122\101\115\040\114\105\116\107\124\110\040\040\040\072\040\060\170\045\060\070\130\012\000\000\000\000\137\137\104\123\120\137\142\157\157\164\137\164\141\163\153\050\051\040\040\072\040\104\122\101\115\040\115\115\105\115\040\101\104\104\122\072\040\060\170\045\060\070\130\012\000\000\000\000\137\137\104\123\120\137\142\157\157\164\137\164\141\163\153\050\051\040\040\072\040\123\164\141\162\164\040\126\145\143\164\157\162\040\040\072\040\060\170\045\060\070\130\012\000\000\000";

/**
 * @note Address: N/A (pikmin2/tww both declare this only as `extern void
 * __DSP_debug_printf(const char*, ...);` - no C source exists in either
 * reference tree to compare against)
 * @note Kero real address 0x800E1F08, size 0x50
 *
 * TRUE 100% match. Real, genuinely-linked SDK function (unlike pikmin2/tww
 * where every call site is DEBUG-only and compiled out entirely) - but
 * still an empty no-op body in this NDEBUG retail build, confirmed via its
 * own disassembly: just the standard MWCC varargs-prologue register/stack
 * spill for a `(const char*, ...)` signature, no printf/OSReport call and
 * no return value use anywhere. Called from DSPInit (dolphin/dsp/dsp.c),
 * __DSP_boot_task and __DSPHandler (both below) with real, meaningful
 * format strings/args (confirmed via their own exact rodata byte content),
 * proving the call sites are real source, not m2c artifacts - they just
 * compile away to nothing downstream of this stub.
 */
void __DSP_debug_printf(const char *fmt, ...) {
}

/**
 * @note Address: 0x800DB17C (pikmin2)
 * @note Size: 0xA0
 * @note Match: 100% (fuzzy)
 *
 * Direct pikmin2/tww port (both identical here). Confirmed via exact
 * DSPTaskInfo field offsets (dolphin/dsp.h) and __DSP_remove_task's own
 * already-landed, byte-verified use of the same next(+0x38)/prev(+0x3C)
 * list shape (see this file's own __DSP_remove_task, formerly
 * game/UnlinkActiveNode.c's MaybeUnlinkActiveNode).
 */
void __DSP_insert_task(DSPTaskInfo *task) {
    DSPTaskInfo *temp;

    if (__DSP_first_task == NULL) {
        __DSP_first_task = __DSP_last_task = __DSP_curr_task = task;
        task->next = task->prev = NULL;
        return;
    }

    temp = __DSP_first_task;
    while (temp != NULL) {
        if (task->priority < temp->priority) {
            task->prev = temp->prev;
            temp->prev = task;
            task->next = temp;
            if (task->prev == NULL) {
                __DSP_first_task = task;
            } else {
                task->prev->next = task;
            }
            break;
        }
        temp = temp->next;
    }

    if (temp == NULL) {
        __DSP_last_task->next = task;
        task->next = NULL;
        task->prev = __DSP_last_task;
        __DSP_last_task = task;
    }
}

/**
 * @note Address: 0x800DB21C (pikmin2)
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * Formerly landed as game/UnlinkActiveNode.c's MaybeUnlinkActiveNode with
 * all struct/field names unconfirmed - now confirmed a direct pikmin2/tww
 * port of __DSP_remove_task (DSPTaskInfo's next/prev at +0x38/+0x3C exactly
 * matches dolphin/dsp.h; lbl_8029C4A0/lbl_8029C49C/lbl_8029C4A4 are
 * __DSP_first_task/__DSP_last_task/__DSP_curr_task, renamed project-wide).
 * Moved here from game/UnlinkActiveNode.c (deleted) since this is its real
 * home file. Still NonMatching: 2/37 instructions differ (retail schedules
 * the +0x8 field store before the `li r0, 3` load; this compile schedules
 * them the other way around) - a genuine -O4 independent-instruction
 * scheduling tie, already confirmed unfixable via ~10 manual C-level
 * variants (including literal hardware-register asm blocks that MWCC's own
 * scheduler silently reordered back) plus ~36000 decomp-permuter
 * iterations (best score 75/210) when this was still MaybeUnlinkActiveNode
 * - see that history in git log. Re-verified not accidentally fixed by
 * the real-struct-typed rewrite.
 */
void __DSP_remove_task(DSPTaskInfo *task) {
    task->flags = DSP_TASK_FLAG_CLEARALL;
    task->state = DSP_TASK_STATE_DONE;

    if (__DSP_first_task == task) {
        if (task->next != NULL) {
            __DSP_first_task = task->next;
            task->next->prev = NULL;
            return;
        }
        __DSP_curr_task = NULL;
        __DSP_last_task = NULL;
        __DSP_first_task = NULL;
        return;
    }

    if (__DSP_last_task == task) {
        __DSP_last_task = task->prev;
        task->prev->next = NULL;
        __DSP_curr_task = __DSP_first_task;
        return;
    }

    __DSP_curr_task = task->next;
    task->prev->next = task->next;
    task->next->prev = task->prev;
}

/**
 * @note Address: N/A (pikmin2 declares `DSPTaskInfo* DSPAddTask(DSPTaskInfo*
 * task);` under "// Used/defined in JSystem" - no SDK C source in either
 * reference tree; Kero (not JSystem-based) defines it directly here instead)
 * @note Kero real address 0x800E1E98, size 0x94
 *
 * Public "add and immediately boot if first" API wrapping
 * __DSP_insert_task + __DSP_boot_task. TRUE 100% match.
 */
DSPTaskInfo *DSPAddTask(DSPTaskInfo *task) {
    BOOL old;

    old = OSDisableInterrupts();
    __DSP_insert_task(task);
    task->state = DSP_TASK_STATE_INIT;
    task->flags = DSP_TASK_FLAG_ATTACHED;
    OSRestoreInterrupts(old);
    if (task == __DSP_first_task) {
        __DSP_boot_task(task);
    }
    return task;
}

/**
 * @note Address: 0x800DAE50 (pikmin2/tww)
 * @note Size: 0x1A0
 * @note Match: 100% (fuzzy)
 *
 * Direct pikmin2/tww port (both identical here, modulo tww's own
 * ASSERTMSGLINE which compiles out under this project's NDEBUG build).
 */
void __DSP_exec_task(DSPTaskInfo *curr, DSPTaskInfo *next) {
    if (curr != NULL) {
        DSPSendMailToDSP((u32) curr->dram_mmem_addr);
        while (DSPCheckMailToDSP() != 0)
            ;
        DSPSendMailToDSP(curr->dram_length);
        while (DSPCheckMailToDSP() != 0)
            ;
        DSPSendMailToDSP(curr->dram_addr);
        while (DSPCheckMailToDSP() != 0)
            ;
    } else {
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0)
            ;
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0)
            ;
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0)
            ;
    }

    DSPSendMailToDSP((u32) next->iram_mmem_addr);
    while (DSPCheckMailToDSP() != 0)
        ;
    DSPSendMailToDSP(next->iram_length);
    while (DSPCheckMailToDSP() != 0)
        ;
    DSPSendMailToDSP(next->iram_addr);
    while (DSPCheckMailToDSP() != 0)
        ;

    if (next->state == DSP_TASK_STATE_INIT) {
        DSPSendMailToDSP(next->dsp_init_vector);
        while (DSPCheckMailToDSP() != 0)
            ;
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0)
            ;
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0)
            ;
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0)
            ;
    } else {
        DSPSendMailToDSP(next->dsp_resume_vector);
        while (DSPCheckMailToDSP() != 0)
            ;
        DSPSendMailToDSP((u32) next->dram_mmem_addr);
        while (DSPCheckMailToDSP() != 0)
            ;
        DSPSendMailToDSP(next->dram_length);
        while (DSPCheckMailToDSP() != 0)
            ;
        DSPSendMailToDSP(next->dram_addr);
        while (DSPCheckMailToDSP() != 0)
            ;
    }
}

/**
 * @note Address: 0x800DAFF0 (pikmin2/tww)
 * @note Size: 0x18C
 * @note Match: 100% (fuzzy)
 *
 * Direct pikmin2/tww port. `mail` is genuinely unused after the assignment
 * once ASSERTMSGLINEV compiles out under NDEBUG - kept `vu32` (matching
 * tww's own `volatile u32`) so the real hardware-mailbox read isn't
 * optimized away, exactly reproducing retail's own dead-but-present store.
 */
void __DSP_boot_task(DSPTaskInfo *task) {
    vu32 mail;

    while (DSPCheckMailFromDSP() == 0)
        ;
    mail = DSPReadMailFromDSP();

    DSPSendMailToDSP(0x80F3A001);
    while (DSPCheckMailToDSP() != 0)
        ;
    DSPSendMailToDSP((u32) task->iram_mmem_addr);
    while (DSPCheckMailToDSP() != 0)
        ;

    DSPSendMailToDSP(0x80F3C002);
    while (DSPCheckMailToDSP() != 0)
        ;
    DSPSendMailToDSP(task->iram_addr & 0xFFFF);
    while (DSPCheckMailToDSP() != 0)
        ;

    DSPSendMailToDSP(0x80F3A002);
    while (DSPCheckMailToDSP() != 0)
        ;
    DSPSendMailToDSP(task->iram_length);
    while (DSPCheckMailToDSP() != 0)
        ;

    DSPSendMailToDSP(0x80F3B002);
    while (DSPCheckMailToDSP() != 0)
        ;
    DSPSendMailToDSP(0);
    while (DSPCheckMailToDSP() != 0)
        ;

    DSPSendMailToDSP(0x80F3D001);
    while (DSPCheckMailToDSP() != 0)
        ;
    DSPSendMailToDSP(task->dsp_init_vector);
    while (DSPCheckMailToDSP() != 0)
        ;

    __DSP_debug_printf(lbl_80259990 + 0x00, (u32) task);
    __DSP_debug_printf(lbl_80259990 + 0x20, (u32) task->iram_mmem_addr);
    __DSP_debug_printf(lbl_80259990 + 0x50, task->iram_addr);
    __DSP_debug_printf(lbl_80259990 + 0x80, task->iram_length);
    __DSP_debug_printf(lbl_80259990 + 0xB0, task->dram_length);
    __DSP_debug_printf(lbl_80259990 + 0xE0, task->dsp_init_vector);
}

/**
 * @note Address: N/A (pikmin2 declares `void __DSPHandler(__OSInterrupt,
 * OSContext*);` under "// Used/defined in JSystem" - no SDK C source in
 * either reference tree)
 * @note Kero real address 0x800E1F58, size 0x424
 *
 * The real DSP interrupt (type 7) handler, confirmed by being passed
 * directly to __OSSetInterruptHandler(7, ...) from DSPInit
 * (dolphin/dsp/dsp.c), matching pikmin2's own `__OSSetInterruptHandler(7,
 * __DSPHandler)` call exactly. Saves/restores the current OSContext around
 * dispatch (same shape as every other handler in this project - see e.g.
 * dolphin/dvd/dvdlow.c's AlarmHandlerForTimeout). Reads one mailbox word
 * from the DSP and dispatches on it: the 5 `0xDCD1000x` values are the
 * real per-state acks (matching dolphin/dsp.h's DSP_TASK_STATE_* order -
 * INIT/RESUME/YIELD/DONE, plus a REQUEST case) and the `0xCDD1000x` values
 * sent back are the matching host->DSP commands (exec-next/resume-same/
 * yield-ack) - pikmin2 has no C source; tww's src/JSystem/JAudio/
 * osdsp_task.c DOES have a real __DSPHandler body, but it's JAudio's own
 * reworked variant (extra DSP_prior_task/DSP_prior_yield/sync-frame
 * fields Kero's simpler dsp_task.c has no trace of) - not directly
 * portable, though its case-body shape (state transitions + callback
 * dispatch per mail value) corroborates this file's own control-flow
 * structure. Field names beyond what dolphin/dsp.h and __DSP_exec_task/
 * __DSP_remove_task's own already-confirmed layout provide are still
 * this transcription's own inference from m2c's control flow, cross-
 * checked instruction-by-instruction against the real disassembly, not
 * independently source-verified.
 *
 * NonMatching, 13/? raw diffs (was 18 - a genuine 8-byte stack-frame
 * gap closed by giving the 2 "swap curr_task/__DSP_rude_task" reset blocks
 * (case 0xDCD10002's yield path, case 0xDCD10003's done path) each a
 * real named `next` intermediate instead of reading __DSP_rude_task inline
 * at the assignment point - same class of fix as dolphin/card/
 * CARDBlock.c's EraseCallback this session. Remaining residual is
 * confined to 3 spots, all pure register-role/stack-slot tiebreaks, no
 * more logic differences: exceptionContext's stack position (retail
 * r1+0x10, this compile r1+0x18 - some other local's slot ordering
 * differs), and both reset blocks' own register numbering for the
 * curr_task/__DSP_rude_task/zero values (same shape, different physical
 * registers). Not chased further - a permuter run is the next lever.
 *
 * 2026-09-11: ran decomp-permuter (-j 20, genetic, real GC/1.2.5n
 * compile.sh) for ~9 minutes/-j20, 6 candidates saved. None were
 * valid: the best-scoring one (score 155 vs base 470) replaces
 * `DSPTaskInfo *next = __DSP_rude_task;` with `DSPTaskInfo *next = 0;` -
 * a real bug that would null out __DSP_curr_task instead of advancing
 * it to the pending task, caught by reading the diff before landing.
 * The other 5 are inert scorer-fooling noise (dead `if
 * (!__DSP_curr_task) {}` blocks, a `__DSP_curr_task->next =
 * __DSP_curr_task->next;` self-assignment, redundant `& 0xFFFFFFFF`/`&
 * 0xFFFF` masking chains on the compile-time-constant register index
 * 5, a duplicate `__DSP_rude_task = 0;`) - none touch the 3 real
 * register-role/stack-slot spots described above. Rejected, not
 * landed. Not exhaustively confirmed unfixable; a longer or
 * differently-seeded pass may still find the real 3-spot tiebreak.
 */
void __DSPHandler(__OSInterrupt interrupt, OSContext *context) {
    OSContext exceptionContext;
    u16 status;
    u32 mail;

    status = __DSPRegs[DSP_CONTROL_STATUS];
    __DSPRegs[DSP_CONTROL_STATUS] = (status & ~0x28) | 0x80;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);

    while (DSPCheckMailFromDSP() == 0)
        ;
    mail = DSPReadMailFromDSP();

    if ((__DSP_curr_task->flags & DSP_TASK_FLAG_CANCEL) && (mail == 0xDCD10002)) {
        mail = 0xDCD10003;
    }

    switch (mail) { /* irregular */
    case 0xDCD10000:
        __DSP_curr_task->state = DSP_TASK_STATE_RUN;
        if (__DSP_curr_task->init_cb != NULL) {
            __DSP_curr_task->init_cb(__DSP_curr_task);
        }
        break;
    case 0xDCD10001:
        __DSP_curr_task->state = DSP_TASK_STATE_RUN;
        if (__DSP_curr_task->res_cb != NULL) {
            __DSP_curr_task->res_cb(__DSP_curr_task);
        }
        break;
    case 0xDCD10002:
        if (__DSP_rude_task_pending != 0) {
            if (__DSP_curr_task == __DSP_rude_task) {
                DSPSendMailToDSP(0xCDD10003);
                while (DSPCheckMailToDSP() != 0)
                    ;
                __DSP_rude_task = NULL;
                __DSP_rude_task_pending = 0;
                if (__DSP_curr_task->res_cb != NULL) {
                    __DSP_curr_task->res_cb(__DSP_curr_task);
                }
            } else {
                DSPSendMailToDSP(0xCDD10001);
                while (DSPCheckMailToDSP() != 0)
                    ;
                __DSP_exec_task(__DSP_curr_task, __DSP_rude_task);
                {
                    DSPTaskInfo *next = __DSP_rude_task;
                    __DSP_curr_task->state = DSP_TASK_STATE_YIELD;
                    __DSP_rude_task_pending = 0;
                    __DSP_curr_task = next;
                    __DSP_rude_task = NULL;
                }
            }
        } else if (__DSP_curr_task->next == NULL) {
            if (__DSP_curr_task == __DSP_first_task) {
                DSPSendMailToDSP(0xCDD10003);
                while (DSPCheckMailToDSP() != 0)
                    ;
                if (__DSP_curr_task->res_cb != NULL) {
                    __DSP_curr_task->res_cb(__DSP_curr_task);
                }
            } else {
                DSPSendMailToDSP(0xCDD10001);
                while (DSPCheckMailToDSP() != 0)
                    ;
                __DSP_exec_task(__DSP_curr_task, __DSP_first_task);
                __DSP_curr_task->state = DSP_TASK_STATE_YIELD;
                __DSP_curr_task = __DSP_first_task;
            }
        } else {
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP() != 0)
                ;
            __DSP_exec_task(__DSP_curr_task, __DSP_curr_task->next);
            __DSP_curr_task->state = DSP_TASK_STATE_YIELD;
            __DSP_curr_task = __DSP_curr_task->next;
        }
        break;
    case 0xDCD10003:
        if (__DSP_rude_task_pending != 0) {
            if (__DSP_curr_task->done_cb != NULL) {
                __DSP_curr_task->done_cb(__DSP_curr_task);
            }
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP() != 0)
                ;
            __DSP_exec_task(NULL, __DSP_rude_task);
            __DSP_remove_task(__DSP_curr_task);
            {
                DSPTaskInfo *next = __DSP_rude_task;
                __DSP_rude_task_pending = 0;
                __DSP_curr_task = next;
                __DSP_rude_task = NULL;
            }
        } else if (__DSP_curr_task->next == NULL) {
            if (__DSP_curr_task == __DSP_first_task) {
                if (__DSP_curr_task->done_cb != NULL) {
                    __DSP_curr_task->done_cb(__DSP_curr_task);
                }
                DSPSendMailToDSP(0xCDD10002);
                while (DSPCheckMailToDSP() != 0)
                    ;
                __DSP_curr_task->state = DSP_TASK_STATE_DONE;
                __DSP_remove_task(__DSP_curr_task);
            } else {
                if (__DSP_curr_task->done_cb != NULL) {
                    __DSP_curr_task->done_cb(__DSP_curr_task);
                }
                DSPSendMailToDSP(0xCDD10001);
                while (DSPCheckMailToDSP() != 0)
                    ;
                __DSP_curr_task->state = DSP_TASK_STATE_DONE;
                __DSP_exec_task(NULL, __DSP_first_task);
                __DSP_curr_task = __DSP_first_task;
                __DSP_remove_task(__DSP_last_task);
            }
        } else {
            if (__DSP_curr_task->done_cb != NULL) {
                __DSP_curr_task->done_cb(__DSP_curr_task);
            }
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP() != 0)
                ;
            __DSP_curr_task->state = DSP_TASK_STATE_DONE;
            __DSP_exec_task(NULL, __DSP_curr_task->next);
            __DSP_curr_task = __DSP_curr_task->next;
            __DSP_remove_task(__DSP_curr_task->prev);
        }
        break;
    case 0xDCD10004:
        if (__DSP_curr_task->req_cb != NULL) {
            __DSP_curr_task->req_cb(__DSP_curr_task);
        }
        break;
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}
