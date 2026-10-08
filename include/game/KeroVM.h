#ifndef GAME_KEROVM_H
#define GAME_KEROVM_H

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/KeroNatives.h"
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
 * arithmetic, compares, jumps, call frames). Codes from KERO_NATIVE_BASE are
 * native calls (g_keroNatives): the script pushes the arguments and their
 * count, and the native gets a pointer just past them, so it reads the last
 * argument as stack[-1]. A script's first code is KERO_SCRIPT_MAGIC, which
 * the VM runs as a no-op. */
#define KERO_SCRIPT_MAGIC 0x2a /* StartKeroFiberAt also accepts 0x1F */

/* VM instructions: code values below KERO_NATIVE_BASE, run from g_keroOps.
 * KERO_OP_SCRIPT_MAGIC is KERO_SCRIPT_MAGIC, a no-op that starts each script. */
typedef enum KeroOpId {
    KERO_OP_NOP = 0,
    KERO_OP_ADD_ALT = 1,
    KERO_OP_MULTIPLY = 2,
    KERO_OP_SUBTRACT = 3,
    KERO_OP_DIVIDE = 4,
    KERO_OP_MODULO = 5,
    KERO_OP_BITWISE_OR = 6,
    KERO_OP_BITWISE_AND = 7,
    KERO_OP_LOGICAL_NOT = 8,
    KERO_OP_SET_SIGN_BIT = 9,
    KERO_OP_LOGICAL_OR = 10,
    KERO_OP_LOGICAL_AND = 11,
    KERO_OP_XOR = 12,
    KERO_OP_GREATER_THAN = 13,
    KERO_OP_GREATER_OR_EQUAL = 14,
    KERO_OP_LESS_THAN = 15,
    KERO_OP_LESS_OR_EQUAL = 16,
    KERO_OP_EQUAL = 17,
    KERO_OP_NOT_EQUAL = 18,
    KERO_OP_JUMP_RELATIVE2 = 19,
    KERO_OP_JUMP_RELATIVE_IF_ZERO = 20,
    KERO_OP_JUMP_RELATIVE_IF_NON_ZERO = 21,
    KERO_OP_JUMP_RELATIVE = 22,
    KERO_OP_CALL = 23,
    KERO_OP_RETURN = 24,
    KERO_OP_PUSH_IMMEDIATE16 = 25,
    KERO_OP_PUSH_IMMEDIATE_WORD = 26,
    KERO_OP_PUSH_LOCAL_REF = 27,
    KERO_OP_POP = 28,
    KERO_OP_DROP = 29,
    KERO_OP_SWAP_TOP2 = 30,
    KERO_OP_ENTER_FRAME = 31,
    KERO_OP_RESTORE_FRAME = 32,
    KERO_OP_STORE_BELOW_TO_INDIRECT = 33,
    KERO_OP_DEREFERENCE_TOP = 34,
    KERO_OP_STORE_TOP_TO_INDIRECT = 35,
    KERO_OP_ADD_ASSIGN_INDIRECT = 36,
    KERO_OP_SUB_ASSIGN_INDIRECT = 37,
    KERO_OP_AND_ASSIGN_INDIRECT = 38,
    KERO_OP_OR_ASSIGN_INDIRECT = 39,
    KERO_OP_XOR_ASSIGN_INDIRECT = 40,
    KERO_OP_ADD = 41,
    KERO_OP_SCRIPT_MAGIC = 42,
    KERO_OP_SET_RESULT = 43,
    KERO_OP_PUSH_RESULT = 44,
    KERO_OP_STRING_EQUALS = 45,
    KERO_OP_END = 46,
    KERO_OP_SHOW_MESSAGE = 47,
    KERO_OP_PUSH_IMMEDIATE32 = 48,
    KERO_OP_PUSH_GLOBAL = 49,
    KERO_OP_PUSH_LOCAL = 50,
    KERO_OP_PUSH_INDIRECT = 51,
    KERO_OP_BITWISE_NOT = 52,
    KERO_OP_SHIFT_LEFT = 53,
    KERO_OP_SHIFT_RIGHT_ARITHMETIC = 54
} KeroOpId;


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
typedef void (*KeroNative)(KeroFiber *fiber, void *stack);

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

#endif
