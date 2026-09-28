/* g_actorEventLowOpcodeTable: the actor-event script VM's instructions,
 * indexed by code for codes below ACTOR_OP_BASE (UpdateActorEventRecords).
 * Unlike the native calls in g_actorEventOpcodeTable, these take only the
 * record: they pop and push the record's own stack and move its code
 * cursor, so the dispatcher passes no argument pointer (see
 * ActorEventInstruction). Entry 55 is a null terminator.
 *
 * Entries 0 and 42 (the magic byte that starts a script) are OpNop, which
 * retail shares with g_actorEventOpcodeTable, where it fills eight native
 * call slots. It keeps that signature and is cast here: calling it
 * through this type is a signature mismatch (undefined in ISO C), which
 * the original code must also have had, since both tables hold the same
 * address.
 */

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/OpNop.h"
#include "game/CopyIndexedField0x2C.h"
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


ActorEventInstruction g_actorEventLowOpcodeTable[56] = {
    (ActorEventInstruction) OpNop,                    /* 0 */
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
    (ActorEventInstruction) OpNop,                    /* 42 */
    CopyIndexedField0x2C,                        /* 43 */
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
