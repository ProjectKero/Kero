/* Real definition of g_actorEventLowOpcodeTable[56] - the actor-event
 * bytecode dispatcher's OTHER handler table, for "code < 0x100" (see
 * include/game/ActorEventRecord.h for the full dispatcher mechanism this
 * table drives, and game/UpdateActorEventRecords.c for the dispatch call
 * site: `handler(record, g_actorEventLowOpcodeTable)` where `handler` is
 * this table's own entry N for code value N - unlike g_actorEventOpcodeTable
 * there is no +0x100 offset, and the confirmed-correct quirk documented at
 * that call site is that every handler here is invoked with the table's
 * OWN base address as its 2nd argument, not `&record->argSlots[...]`).
 * Confirmed real address .data:0x8025EDD8, size 0xE0 (56 * 4 bytes) - was
 * `lbl_8025EDD8` in config/GKREB2/symbols.txt before this file renamed it
 * via tools/elfutil.py's rename subcommand.
 *
 * Every one of these 56 entries is a CONFIRMED real value, extracted
 * directly from decomp-toolkit's own auto-generated reference disassembly
 * for this exact span (build/GKREB2/asm/auto_05_8025EDD8_data.s) - the
 * same technique used for g_actorEventOpcodeTable via
 * tools/elfutil.py's read_relocations(), just read directly here since
 * dtk's own auto-gen .s already resolves each word against symbols.txt.
 * Entries 0-54 are real R_PPC_ADDR32 function-pointer relocations; entry
 * 55 is a literal 0x00000000 with NO relocation at all - a real null
 * terminator/sentinel, not an unclaimed gap, matching
 * include/game/ActorEventRecord.h's own "entry 55 is a null
 * terminator/sentinel" note from the original raw-bytes table-bounds scan.
 *
 * Unlike g_actorEventOpcodeTable, NONE of these 56 slots are still raw
 * fn_XXXXXXXX placeholders - every non-null entry already has a real,
 * independently-decompiled name. 50 of the 55 non-null entries were
 * landed as a coherent little stack-VM instruction family across the four
 * game/ActorEventLowOpCluster_*.c files (see configure.py's own per-file
 * summaries); 3 more (OpDecrementActorEventArgSlotIndex, index 28;
 * OpSetActorEventFlag0x80, index 46; MaybeCopyIndexedField0x2C, index 43)
 * were landed as standalone single-function files; and entries 0 and 42
 * both point at the same shared Nop_8013615C no-op stub also used as a
 * handler INSIDE g_actorEventOpcodeTable itself (see
 * game/Nop_8013615C.c and game/ActorInitValueHandlers.c) - a real
 * cross-table-shared function, not a naming collision.
 *
 * Each entry gets its own local `extern void Name(ActorEventRecord
 * *record, void *stack);` forward declaration below, using this
 * project's own established richer 2-arg placeholder signature
 * convention (see g_actorEventOpcodeTable's identical convention in
 * game/ActorInitValueHandlers.c, and game/GameStates.c) even where a
 * target's own real file declares a narrower/differently-typed signature
 * - e.g. MaybeCopyIndexedField0x2C's real definition in
 * game/CopyIndexedField0x2C.c takes `(void *self)`, and most
 * ActorEventLowOpCluster_*.c handlers take only `(ActorEventRecord
 * *dest)`. This doesn't conflict with those real declarations: each .c
 * file's own extern declarations are scoped to itself, and the real
 * PowerPC EABI costs zero instructions for a trailing register argument
 * the callee never reads, so a handler compiles byte-identically
 * regardless of which of these mutually-incompatible local prototypes
 * called it.
 *
 * The table itself is kept as a `void *` array (matching the pre-rename
 * `lbl_8025EDD8` extern's own type), NOT retyped to a real function-pointer
 * array like g_actorEventOpcodeTable, because game/UpdateActorEventRecords.c's
 * own dispatch call site casts through an explicit local
 * `void (*handler)(ActorEventRecord *, void *)` variable as a CONFIRMED,
 * deliberate codegen fix (closes an r3-vs-lwzx scheduling issue - see
 * that function's own doc comment, landed at 98.1%/raw_bytes_match 9/130,
 * real logic 100% confirmed). Retyping this table would require touching
 * that already-verified call site; left alone here on purpose. */

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

extern void MaybeCopyIndexedField0x2C(ActorEventRecord *record, void *stack);
extern void Nop_8013615C(ActorEventRecord *record, void *stack);
extern void OpAdd(ActorEventRecord *record, void *stack);
extern void OpAddAlt(ActorEventRecord *record, void *stack);
extern void OpAddAssignIndirect(ActorEventRecord *record, void *stack);
extern void OpAndAssignIndirect(ActorEventRecord *record, void *stack);
extern void OpBitwiseAnd(ActorEventRecord *record, void *stack);
extern void OpBitwiseNot(ActorEventRecord *record, void *stack);
extern void OpBitwiseOr(ActorEventRecord *record, void *stack);
extern void OpCall(ActorEventRecord *record, void *stack);
extern void OpCompareWiden1(ActorEventRecord *record, void *stack);
extern void OpCompareWiden2(ActorEventRecord *record, void *stack);
extern void OpDeallocateArgSlots(ActorEventRecord *record, void *stack);
extern void OpDecrementActorEventArgSlotIndex(ActorEventRecord *record, void *stack);
extern void OpDereferenceTop(ActorEventRecord *record, void *stack);
extern void OpDivide(ActorEventRecord *record, void *stack);
extern void OpEnterFrame(ActorEventRecord *record, void *stack);
extern void OpEqual(ActorEventRecord *record, void *stack);
extern void OpGreaterThan(ActorEventRecord *record, void *stack);
extern void OpInitOwnerHandleClearFlagAndForwardResolvedOffset(ActorEventRecord *record, void *stack);
extern void OpJumpOrTerminate(ActorEventRecord *record, void *stack);
extern void OpJumpRelative(ActorEventRecord *record, void *stack);
extern void OpJumpRelative2(ActorEventRecord *record, void *stack);
extern void OpJumpRelativeIfNonZero(ActorEventRecord *record, void *stack);
extern void OpJumpRelativeIfZero(ActorEventRecord *record, void *stack);
extern void OpLessThan(ActorEventRecord *record, void *stack);
extern void OpLogicalAnd(ActorEventRecord *record, void *stack);
extern void OpLogicalNot(ActorEventRecord *record, void *stack);
extern void OpLogicalOr(ActorEventRecord *record, void *stack);
extern void OpModulo(ActorEventRecord *record, void *stack);
extern void OpMultiply(ActorEventRecord *record, void *stack);
extern void OpNotEqual(ActorEventRecord *record, void *stack);
extern void OpOrAssignIndirect(ActorEventRecord *record, void *stack);
extern void OpPushGlobal(ActorEventRecord *record, void *stack);
extern void OpPushImmediate16(ActorEventRecord *record, void *stack);
extern void OpPushImmediate32(ActorEventRecord *record, void *stack);
extern void OpPushImmediateWord(ActorEventRecord *record, void *stack);
extern void OpPushIndirect(ActorEventRecord *record, void *stack);
extern void OpPushLocal(ActorEventRecord *record, void *stack);
extern void OpPushLocalRef(ActorEventRecord *record, void *stack);
extern void OpPushResult(ActorEventRecord *record, void *stack);
extern void OpRestoreFrame(ActorEventRecord *record, void *stack);
extern void OpSetActorEventFlag0x80(ActorEventRecord *record, void *stack);
extern void OpSetHighBit(ActorEventRecord *record, void *stack);
extern void OpShiftLeft(ActorEventRecord *record, void *stack);
extern void OpShiftRightArithmetic(ActorEventRecord *record, void *stack);
extern void OpStoreBelowToIndirect(ActorEventRecord *record, void *stack);
extern void OpStoreTopToIndirect(ActorEventRecord *record, void *stack);
extern void OpStringEquals(ActorEventRecord *record, void *stack);
extern void OpSubAssignIndirect(ActorEventRecord *record, void *stack);
extern void OpSubtract(ActorEventRecord *record, void *stack);
extern void OpSwapTop2(ActorEventRecord *record, void *stack);
extern void OpXor(ActorEventRecord *record, void *stack);
extern void OpXorAssignIndirect(ActorEventRecord *record, void *stack);

void *g_actorEventLowOpcodeTable[56] = {
    (void *) Nop_8013615C,                                     /* 0 */
    (void *) OpAddAlt,                                         /* 1 */
    (void *) OpMultiply,                                       /* 2 */
    (void *) OpSubtract,                                       /* 3 */
    (void *) OpDivide,                                         /* 4 */
    (void *) OpModulo,                                         /* 5 */
    (void *) OpBitwiseOr,                                      /* 6 */
    (void *) OpBitwiseAnd,                                     /* 7 */
    (void *) OpLogicalNot,                                     /* 8 */
    (void *) OpSetHighBit,                                     /* 9 */
    (void *) OpLogicalOr,                                      /* 10 */
    (void *) OpLogicalAnd,                                     /* 11 */
    (void *) OpXor,                                            /* 12 */
    (void *) OpGreaterThan,                                    /* 13 */
    (void *) OpCompareWiden2,                                  /* 14 */
    (void *) OpLessThan,                                       /* 15 */
    (void *) OpCompareWiden1,                                  /* 16 */
    (void *) OpEqual,                                          /* 17 */
    (void *) OpNotEqual,                                       /* 18 */
    (void *) OpJumpRelative2,                                  /* 19 */
    (void *) OpJumpRelativeIfZero,                             /* 20 */
    (void *) OpJumpRelativeIfNonZero,                          /* 21 */
    (void *) OpJumpRelative,                                   /* 22 */
    (void *) OpCall,                                           /* 23 */
    (void *) OpJumpOrTerminate,                                /* 24 */
    (void *) OpPushImmediate16,                                /* 25 */
    (void *) OpPushImmediateWord,                               /* 26 */
    (void *) OpPushLocalRef,                                   /* 27 */
    (void *) OpDecrementActorEventArgSlotIndex,                /* 28 */
    (void *) OpDeallocateArgSlots,                              /* 29 */
    (void *) OpSwapTop2,                                       /* 30 */
    (void *) OpEnterFrame,                                     /* 31 */
    (void *) OpRestoreFrame,                                   /* 32 */
    (void *) OpStoreBelowToIndirect,                           /* 33 */
    (void *) OpDereferenceTop,                                 /* 34 */
    (void *) OpStoreTopToIndirect,                             /* 35 */
    (void *) OpAddAssignIndirect,                              /* 36 */
    (void *) OpSubAssignIndirect,                              /* 37 */
    (void *) OpAndAssignIndirect,                              /* 38 */
    (void *) OpOrAssignIndirect,                               /* 39 */
    (void *) OpXorAssignIndirect,                              /* 40 */
    (void *) OpAdd,                                            /* 41 */
    (void *) Nop_8013615C,                                     /* 42 */
    (void *) MaybeCopyIndexedField0x2C,                        /* 43 */
    (void *) OpPushResult,                                     /* 44 */
    (void *) OpStringEquals,                                   /* 45 */
    (void *) OpSetActorEventFlag0x80,                          /* 46 */
    (void *) OpInitOwnerHandleClearFlagAndForwardResolvedOffset, /* 47 */
    (void *) OpPushImmediate32,                                /* 48 */
    (void *) OpPushGlobal,                                     /* 49 */
    (void *) OpPushLocal,                                      /* 50 */
    (void *) OpPushIndirect,                                   /* 51 */
    (void *) OpBitwiseNot,                                     /* 52 */
    (void *) OpShiftLeft,                                      /* 53 */
    (void *) OpShiftRightArithmetic,                           /* 54 */
    (void *) 0x00000000,                                       /* 55 */
};
