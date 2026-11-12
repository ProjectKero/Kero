#ifndef GAME_KEROVM_H
#define GAME_KEROVM_H

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/KeroCodes.h"
#include "game/WidgetRecord.h"

/* KeroVM: the game's script machine. A scene loads one script container
 * (a stage's `.db` file, LoadKeroScripts) into its KeroVM: an event table,
 * one shared stream of s16 codes, and a resource table (spawn templates,
 * curves, message text; GetKeroResource).
 *
 * Scripts run as fibers. StartKeroEvent starts event N from the event table
 * (StartKeroFiberAt starts at a code index) in a free KeroFiber, pushing its
 * two arguments. Each frame RunKeroVM resumes every live fiber and runs it
 * until it sets a waitFlags bit: wait waitFrames frames, wait for a popup's
 * answer, wait for the message box, or end.
 *
 * Codes below KERO_NATIVE_BASE are VM instructions (g_keroOps: push/pop,
 * arithmetic, compares, jumps, call frames); codes from it are native calls
 * (g_keroNatives). KeroCode (game/KeroCodes.h) names both. For a native the
 * script pushes the arguments and their count, and the native gets a pointer
 * just past them, so it reads the last argument as stack[-1]. A script's first code is KERO_SCRIPT_MAGIC, which
 * the VM runs as a no-op. */
#define KERO_SCRIPT_MAGIC 0x2a /* StartKeroFiberAt also accepts 0x1F */

/* KeroFiber.waitFlags: why a fiber yields; RunKeroVM runs it while none is set */
#define KERO_WAIT_FRAMES 0x40      /* waitFrames frames (OpWait) */
#define KERO_WAIT_POPUP_OPEN 0x8   /* a popup is open and waiting for its answer */
#define KERO_WAIT_POPUP 0xC        /* either popup wait bit */
#define KERO_WAIT_MESSAGE_BOX 0x10 /* the message box is up */
#define KERO_WAIT_ENDED 0x80       /* the script has ended */

/* KeroFiber.blockFlags: the fiber owns the message box */
#define KERO_BLOCK_EVENT 0x40       /* OpBeginBlockingEvent holds it */
#define KERO_BLOCK_MESSAGE_BOX 0xC0 /* either bit: the message natives hold it */

typedef struct KeroFiber {
    s16 *code;          /* +0x00: the VM's code stream; NULL while the fiber is free */
    s32 pc;             /* +0x04: index into code */
    s32 sp;             /* +0x08: index of the top of stack */
    s32 fp;             /* +0x0C: frame pointer: the current call's locals are stack[fp + n] */
    s32 result;         /* +0x10: the last native's result (OpPushResult pushes it) */
    u16 waitFlags;      /* +0x14: why the fiber yields: 0x40 waitFrames, 0x0C a popup's answer,
                         * 0x10 the message box, 0x80 ended; RunKeroVM runs it while 0 */
    u16 blockFlags;     /* +0x16: 0xC0 while it owns the message box (the message natives,
                         * OpBeginBlockingEvent); the VM closes the box and clears
                         * widgetActive once no fiber has them */
    s32 waitFrames;     /* +0x18: frames left to wait (OpWait) */
    s32 *globals;       /* +0x1C: the VM's globals (SCRIPT_GLOBAL) */
    u8 *eventFlags;     /* +0x20: the VM's event flag bits */
    PadTriggerPopupRecord *popup; /* +0x24: the popup it waits on */
    struct KeroVM *vm;  /* +0x28: the VM it runs in */
    s32 stack[0x100];   /* +0x2C */
} KeroFiber;

/* A native call (codes from KERO_NATIVE_BASE); `stack` points just past
 * its arguments. */
typedef void (*KeroNative)(KeroFiber *fiber, s32 *stack);

/* A VM instruction (codes below KERO_NATIVE_BASE); it works on the fiber's
 * own stack and pc. */
typedef void (*KeroOp)(KeroFiber *fiber);

extern KeroOp g_keroOps[56];      /* codes below KERO_NATIVE_BASE */
extern KeroNative g_keroNatives[KERO_NATIVE_COUNT]; /* code - KERO_NATIVE_BASE */

/* Where AllocWidgetRecord puts a script's message widget. */
typedef struct EventWidgetRect {
    u16 x;
    u16 y;
    u16 cols;
    u16 rows;
} EventWidgetRect;

/* A script "ref" names a variable a script stores through: below 0x1000 it
 * is a stack index (a local; OpPushLocalRef pushes fp + n), and 0x1000 + n
 * is the VM's globals[n]. */
#define SCRIPT_REF_IS_LOCAL(ref) ((ref) < 0x1000)

#define SCRIPT_REF_IS_GLOBAL(ref) ((ref) >= 0x1000)
#define SCRIPT_GLOBAL(fiber, ref) (((fiber)->globals - 0x1000)[ref])

/* What the native code keeps in KeroVM.globals for the
 * scripts; each scene gives the slots its own meaning. */
enum ScriptGlobal {
    /* The save screen's yes/no dialogue: the step (it asks at 1 and 3 and
     * advances it), and the answer: 1 yes, 0 no, -1 cancelled (B), or the
     * save result. */
    SCRIPT_GLOBAL_DIALOG_STEP = 0,
    SCRIPT_GLOBAL_DIALOG_CHOICE = 1,

    /* Results: the 1-based player in each place, sorted by
     * g_levelTransitionParams.time. */
    SCRIPT_GLOBAL_RESULTS_PLACE1 = 0,
    SCRIPT_GLOBAL_RESULTS_PLACE2 = 1,
    SCRIPT_GLOBAL_RESULTS_PLACE3 = 2,
    SCRIPT_GLOBAL_RESULTS_PLACE4 = 3
};

/* A scene's script machine (Scene.vm): the loaded scripts, the globals and
 * event flags they share, the message box state, and the fibers. */
typedef struct KeroVM {
    u32 *scripts;              /* 0x000 - the loaded script blob (LoadKeroScripts); freed on reset */
    s16 *codes;                /* 0x004 - the code stream every fiber runs from */
    void *resources;           /* 0x008 - the resource table after the codes (GetKeroResource) */
    u32 *entryOffsets;         /* 0x00C - where each event index's script starts in `codes` */
    u32 entryCount;            /* 0x010 */
    s32 globals[256];          /* 0x014: the scene's script globals (ScriptGlobal), the scripts' g[] */
    u8 eventFlags[0xC0];       /* 0x414: bits the scripts set and test (OpSetEventFlag) */
    s32 widgetActive;          /* 0x4D4: set while a script holds the message box; input
                                * waits while it is (Results, WorldHub) */
    WidgetRecord *widgets[4];  /* 0x4D8 */
    void (*onWidgetOpen)(WidgetRecord *widget); /* 0x4E8: called with each widget the scripts open */
    EventWidgetRect widgetRects[8]; /* 0x4EC: rect 0 is {0x40, 0x140, 0x1A, 4} after reset */
    u16 widgetRectIndex;       /* 0x52C: which rect the next widget uses */
    u16 fiberCount;            /* 0x52E */
    KeroFiber fibers[1];       /* 0x530 - really `fiberCount` */
} KeroVM;

KeroVM *AllocKeroVM(s32 count);
void ResetKeroVM(KeroVM *vm);
void SetEventWidgetRect(void *base, s32 index, s16 x, s16 y, s16 cols, s16 rows, s32 unused7);
void CloseEventMessageWidget(KeroVM *owner, s32 slot);
WidgetRecord *OpenEventMessageWidget(KeroVM *owner, s32 slot);
void LoadKeroScripts(KeroVM *manager, u32 *scripts);

/* See game/KeroVM.c. `pc` indexes a shared type table (base+4), so it's a
 * small int, not a pointer. `fiberArg0`/`fiberArg1` are pushed onto the
 * fiber's s32 stack as they are: script values, so callers pass an actor as
 * `(s32) actor`. */
s32 StartKeroFiberAt(KeroVM *owner, s32 pc, s32 fiberArg0, s32 fiberArg1);

/* Starts the script of event `eventIndex` on a free record of `owner`, with
 * `eventArg0` and `eventArg1` (s32 script values, like StartKeroFiberAt's) as
 * its arguments, and returns the record (NULL if the
 * index is not a script or no record is free). The record's waitFlags bit 0x80
 * is set once the script has ended. */
/* Script values are 32 bits wide. A pointer goes into one as
 * KERO_VALUE_FROM_PTR(p) and comes back typed as KERO_VALUE_PTR(type, value).
 * On the GameCube the value is the address itself; where a pointer is wider,
 * it is the pointer's offset from main memory (port/src/port_64bit.c). */
#ifdef KERO_PORT_64BIT
s32 PortValueFromPtr(const void *ptr);
void *PortPtrFromValue(s32 value);
#define KERO_VALUE_FROM_PTR(ptr) PortValueFromPtr(ptr)
#define KERO_VALUE_PTR(type, value) ((type *) PortPtrFromValue(value))
#else
#define KERO_VALUE_FROM_PTR(ptr) ((s32) (ptr))
#define KERO_VALUE_PTR(type, value) ((type *) (value))
#endif

KeroFiber *StartKeroEvent(KeroVM *owner, s32 eventIndex, s32 eventArg0, s32 eventArg1);

s32 RunKeroVM(KeroVM *owner);
void *GetKeroResource(KeroVM *owner, s32 index);

/* Template and curve resources start with a 4-byte header; this is what follows it. */
static inline void *GetKeroResourceBody(KeroVM *owner, s32 index) {
    u8 *resource = GetKeroResource(owner, index);

    return resource + 4;
}
void OpClearEventFlag(KeroFiber *dest, s32 *stack);
void OpEmpty261(KeroFiber *record, s32 *stack);
void OpEmpty260(KeroFiber *record, s32 *stack);
void OpSetEventFlag(KeroFiber *dest, s32 *stack);
void OpTestEventFlag(KeroFiber *record, s32 *stack);
void OpRandom(KeroFiber *dest, s32 *stack);
void OpShowMessageNoWait(KeroFiber *record, s32 *stack);
void OpShiftRightArithmetic(KeroFiber *dest);
void OpShiftLeft(KeroFiber *dest);
void OpBitwiseNot(KeroFiber *dest);
void OpPushIndirect(KeroFiber *dest);
void OpPushLocal(KeroFiber *dest);
void OpPushGlobal(KeroFiber *dest);
void OpPushImmediate32(KeroFiber *dest);
void OpShowMessage(KeroFiber *dest);
void OpEnd(KeroFiber *dest);
void OpStringEquals(KeroFiber *dest);
void OpPushResult(KeroFiber *dest);
void OpSetResult(KeroFiber *fiber);
void OpAdd(KeroFiber *dest);
void OpXorAssignIndirect(KeroFiber *dest);
void OpOrAssignIndirect(KeroFiber *dest);
void OpAndAssignIndirect(KeroFiber *dest);
void OpSubAssignIndirect(KeroFiber *dest);
void OpAddAssignIndirect(KeroFiber *dest);
void OpStoreTopToIndirect(KeroFiber *dest);
void OpDereferenceTop(KeroFiber *dest);
void OpStoreBelowToIndirect(KeroFiber *dest);
void OpRestoreFrame(KeroFiber *dest);
void OpEnterFrame(KeroFiber *dest);
void OpSwapTop2(KeroFiber *dest);
void OpDrop(KeroFiber *dest);
void OpPop(KeroFiber *dest);
void OpPushLocalRef(KeroFiber *dest);
void OpPushImmediateWord(KeroFiber *dest);
void OpPushImmediate16(KeroFiber *dest);
void OpReturn(KeroFiber *dest);
void OpCall(KeroFiber *dest);
void OpJumpRelative(KeroFiber *dest);
void OpJumpRelativeIfNonZero(KeroFiber *dest);
void OpJumpRelativeIfZero(KeroFiber *dest);
void OpJumpRelativeFromOpcode(KeroFiber *dest);
void OpNotEqual(KeroFiber *dest);
void OpEqual(KeroFiber *dest);
void OpLessOrEqual(KeroFiber *dest);
void OpLessThan(KeroFiber *dest);
void OpGreaterOrEqual(KeroFiber *dest);
void OpGreaterThan(KeroFiber *dest);
void OpXor(KeroFiber *dest);
void OpLogicalAnd(KeroFiber *dest);
void OpLogicalOr(KeroFiber *dest);
void OpSetSignBit(KeroFiber *dest);
void OpLogicalNot(KeroFiber *dest);
void OpBitwiseAnd(KeroFiber *dest);
void OpBitwiseOr(KeroFiber *dest);
void OpModulo(KeroFiber *dest);
void OpDivide(KeroFiber *dest);
void OpSubtract(KeroFiber *dest);
void OpMultiply(KeroFiber *dest);
void OpAddAlt(KeroFiber *dest);
void OpNop(KeroFiber *record, s32 *stack);

#endif
