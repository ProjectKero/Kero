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
 * The table is a real `void (*)(ActorEventRecord *, void *)` function-
 * pointer array, matching g_actorEventOpcodeTable's own type - storing a
 * function address as a bare `void *` (object pointer) is not guaranteed
 * representable by ISO C (function and object pointers aren't guaranteed
 * compatible), unlike the calling-convention-only mismatch the rest of
 * this project's dispatch tables rely on (see
 * kero_dispatch_table_ub_portability memory). game/UpdateActorEventRecords.c's
 * own dispatch call site keeps its explicit local
 * `void (*handler)(ActorEventRecord *, void *)` variable as a CONFIRMED,
 * deliberate codegen fix (closes an r3-vs-lwzx scheduling issue - see
 * that function's own doc comment, landed at 98.1%/raw_bytes_match 9/130,
 * real logic 100% confirmed) - the local variable itself is load-bearing,
 * but the explicit cast on its initializer, now that this table is a real
 * function-pointer array, is a genuine same-type no-op (empirically
 * confirmed byte-identical with or without it) and was dropped. */

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/Nop_8013615C.h"
#include "game/MaybeCopyIndexedField0x2C.h"
#include "game/OpAdd.h"
#include "game/OpAddAlt.h"
#include "game/OpAddAssignIndirect.h"
#include "game/OpAndAssignIndirect.h"
#include "game/OpBitwiseAnd.h"
#include "game/OpBitwiseNot.h"
#include "game/OpBitwiseOr.h"
#include "game/OpCall.h"
#include "game/OpCompareWiden1.h"
#include "game/OpCompareWiden2.h"
#include "game/OpDeallocateArgSlots.h"
#include "game/OpDecrementActorEventArgSlotIndex.h"
#include "game/OpDereferenceTop.h"
#include "game/OpDivide.h"
#include "game/OpEnterFrame.h"
#include "game/OpEqual.h"
#include "game/OpGreaterThan.h"
#include "game/OpInitOwnerHandleClearFlagAndForwardResolvedOffset.h"
#include "game/OpJumpOrTerminate.h"
#include "game/OpJumpRelative.h"
#include "game/OpJumpRelative2.h"
#include "game/OpJumpRelativeIfNonZero.h"
#include "game/OpJumpRelativeIfZero.h"
#include "game/OpLessThan.h"
#include "game/OpLogicalAnd.h"
#include "game/OpLogicalNot.h"
#include "game/OpLogicalOr.h"
#include "game/OpModulo.h"
#include "game/OpMultiply.h"
#include "game/OpNotEqual.h"
#include "game/OpOrAssignIndirect.h"
#include "game/OpPushGlobal.h"
#include "game/OpPushImmediate16.h"
#include "game/OpPushImmediate32.h"
#include "game/OpPushImmediateWord.h"
#include "game/OpPushIndirect.h"
#include "game/OpPushLocal.h"
#include "game/OpPushLocalRef.h"
#include "game/OpPushResult.h"
#include "game/OpRestoreFrame.h"
#include "game/OpSetActorEventFlag0x80.h"
#include "game/OpSetHighBit.h"
#include "game/OpShiftLeft.h"
#include "game/OpShiftRightArithmetic.h"
#include "game/OpStoreBelowToIndirect.h"
#include "game/OpStoreTopToIndirect.h"
#include "game/OpStringEquals.h"
#include "game/OpSubAssignIndirect.h"
#include "game/OpSubtract.h"
#include "game/OpSwapTop2.h"
#include "game/OpXor.h"
#include "game/OpXorAssignIndirect.h"


void (*g_actorEventLowOpcodeTable[56])(ActorEventRecord *record, void *stack) = {
    Nop_8013615C,                                     /* 0 */
    OpAddAlt,                                         /* 1 */
    OpMultiply,                                       /* 2 */
    OpSubtract,                                       /* 3 */
    OpDivide,                                         /* 4 */
    OpModulo,                                         /* 5 */
    OpBitwiseOr,                                      /* 6 */
    OpBitwiseAnd,                                     /* 7 */
    OpLogicalNot,                                     /* 8 */
    OpSetHighBit,                                     /* 9 */
    OpLogicalOr,                                      /* 10 */
    OpLogicalAnd,                                     /* 11 */
    OpXor,                                            /* 12 */
    OpGreaterThan,                                    /* 13 */
    OpCompareWiden2,                                  /* 14 */
    OpLessThan,                                       /* 15 */
    OpCompareWiden1,                                  /* 16 */
    OpEqual,                                          /* 17 */
    OpNotEqual,                                       /* 18 */
    OpJumpRelative2,                                  /* 19 */
    OpJumpRelativeIfZero,                             /* 20 */
    OpJumpRelativeIfNonZero,                          /* 21 */
    OpJumpRelative,                                   /* 22 */
    OpCall,                                           /* 23 */
    OpJumpOrTerminate,                                /* 24 */
    OpPushImmediate16,                                /* 25 */
    OpPushImmediateWord,                               /* 26 */
    OpPushLocalRef,                                   /* 27 */
    OpDecrementActorEventArgSlotIndex,                /* 28 */
    OpDeallocateArgSlots,                              /* 29 */
    OpSwapTop2,                                       /* 30 */
    OpEnterFrame,                                     /* 31 */
    OpRestoreFrame,                                   /* 32 */
    OpStoreBelowToIndirect,                           /* 33 */
    OpDereferenceTop,                                 /* 34 */
    OpStoreTopToIndirect,                             /* 35 */
    OpAddAssignIndirect,                              /* 36 */
    OpSubAssignIndirect,                              /* 37 */
    OpAndAssignIndirect,                              /* 38 */
    OpOrAssignIndirect,                               /* 39 */
    OpXorAssignIndirect,                              /* 40 */
    OpAdd,                                            /* 41 */
    Nop_8013615C,                                     /* 42 */
    MaybeCopyIndexedField0x2C,                        /* 43 */
    OpPushResult,                                     /* 44 */
    OpStringEquals,                                   /* 45 */
    OpSetActorEventFlag0x80,                          /* 46 */
    OpInitOwnerHandleClearFlagAndForwardResolvedOffset, /* 47 */
    OpPushImmediate32,                                /* 48 */
    OpPushGlobal,                                     /* 49 */
    OpPushLocal,                                      /* 50 */
    OpPushIndirect,                                   /* 51 */
    OpBitwiseNot,                                     /* 52 */
    OpShiftLeft,                                      /* 53 */
    OpShiftRightArithmetic,                           /* 54 */
    NULL,                                              /* 55 */
};
