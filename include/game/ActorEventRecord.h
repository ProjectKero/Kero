#ifndef GAME_ACTOREVENTRECORD_H
#define GAME_ACTOREVENTRECORD_H

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/ActorEventOpcode.h"
#include "game/WidgetRecord.h"

/* Real struct confirmed via ground-truth disasm of the dispatch function
 * UpdateActorEventRecords (0x80134E70, now landed as real C - see
 * game/ActorEventVM.c) that drives BOTH of two separate
 * handler tables: an array of these records lives at some owner+0x530
 * (count at owner+0x52E, a u16), each stride 0x42C. If code<0x100 it
 * calls a DIFFERENT, smaller 56-entry table at .data:0x8025EDD8 (real
 * bounds confirmed via a raw table-bytes scan: entries 0-54 are real
 * code pointers, entry 55 is a null terminator/sentinel) with `dest`
 * only (no `stack`) - this is what OpStringEquals (index 28) and
 * OpSetActorEventFlag0x80 (index 46, both game/ActorEventVM.c) actually are -
 * NOT entries of the 508-entry g_actorEventOpcodeTable table below,
 * despite their function addresses being real. If code>=0x100, it calls
 * g_actorEventOpcodeTable[code-0x100](record, &record->argSlots[argSlotIndex])
 * - g_actorEventOpcodeTable is the REAL 508-entry table, confirmed via
 * disasm at .data:0x80166C58 (`lis r4,g_actorEventOpcodeTable@ha` /
 * `addi r0,r4,g_actorEventOpcodeTable@l` then `lwz r12,-0x400(r5)` where
 * r5 = table_base + code*4, i.e. code-0x100 indexing), matching
 * symbols.txt's own pre-existing g_actorEventOpcodeTable entry.
 *
 * CORRECTED 2026-09-11: an earlier pass of this comment claimed the
 * "lazy-bind"/magic-check step below happens INSIDE UpdateActorEventRecords
 * itself, gated by `codes == NULL`. That's wrong - re-read the dispatcher's
 * COMPLETE disasm end to end (it was fully landed by this point, not just
 * partially read) and confirmed `codes == NULL` there ONLY ever means
 * "skip this record, nothing to do" (`continue`) - it never binds/validates
 * anything, and there is no 0x2a-literal comparison anywhere in that
 * function's real machine code. The genuine bind/validate mechanism
 * described below is REAL (confirmed via full disasm of both functions
 * that actually implement it) but lives in two separate, still-
 * undecompiled sibling functions immediately preceding the dispatcher in
 * the same address range: `StartActorEvent(owner, eventIndex, arg3, arg4)`
 * (looks up the starting codeIndex via `owner+0xC[eventIndex]`, a real
 * per-course/state "event index -> starting offset" table - see below)
 * and `BindActorEventRecord(owner, startingCodeIndex, arg3, arg4)` (takes the
 * starting codeIndex directly, no table lookup; also accepts the
 * literal opcode value 0x1F/31, not just 0x2a, as an alternate valid
 * "fresh stream" magic - real difference from StartActorEvent, not yet
 * understood). Both scan owner's record array for a free slot
 * (`codes == NULL`), and only THAT scan is what the "lazy bind... first
 * time it's touched" language below actually refers to - not anything
 * inside the per-frame dispatcher. `owner` here is confirmed (via ~240
 * combined real call sites across nearly the whole actor-behavior
 * codebase, including game/ObjectTriggerCheck.c's
 * `StartActorEvent(*(owner+0x44), trigger->0x18, trigger, 0)` and
 * game/EatFly.c's near-identical call) to be
 * `*(g_scene+0x44)` - i.e. every actor/trigger in the game shares
 * this SAME 4-slot record pool, and a placed actor/trigger's own
 * per-instance `+0x18` field is its assigned "event index" (level/course
 * placement data, not a hardcoded constant).
 *
 * THE REAL CONTAINER FORMAT (found by tracing `owner+4`/`owner+0xC`'s
 * only real writer, `LoadActorEventScripts(owner, blob)` - called from
 * ResolveCourseHandle, the real per-course/state actor-data loader invoked by
 * the already-landed game/LoadStateScene.c via LoadDvdAssetEntry's LZ+zlib
 * DVD-asset pipeline): `blob` is `u32 entryCount; u32
 * offsetTable[entryCount]; u32 codeWordCount; s16 codes[codeWordCount]
 * (4-byte padded); ...a 3rd resolved-offset table right after, used for
 * strings (see game/OpStringEquals.c)`. LoadActorEventScripts stores
 * `owner->4 = &codes[0]` (the ENTIRE course/state's actor scripts share
 * ONE codes stream) and `owner->0xC = &offsetTable[0]` (so
 * `StartActorEvent`'s `eventIndex` is just an index into this same table).
 * Confirmed structurally valid (plausible small `entryCount`, ascending
 * in-range `offsetTable` entries, offset+size landing exactly on EOF)
 * against every one of the 63 real retail `.db` DVD assets.
 *
 * WHY THE BACKWARD `stack[-N]` INDEXING EXISTS (confirmed 2026-09-03 by
 * reading the dispatcher's own machine code, not inferred): this is a
 * small stack-based bytecode interpreter for scripted actor init/events.
 * `codes[]` is a compact stream of signed 16-bit "event codes";
 * `codeIndex` is the read cursor into it. A record is lazily bound to
 * its owner's shared code stream the first time it's touched (by
 * `BindActorEventRecord`/`StartActorEvent` above, scanning for a `codes == NULL`
 * free slot) - and the VERY FIRST code read for a freshly-bound record
 * MUST be the literal value 0x2a (42) (or, for BindActorEventRecord only, 0x1F/31)
 * a magic stream-validity marker, not a real opcode: anything else
 * immediately aborts the bind (`codes` is reset to NULL, bind returns
 * failure - "nothing to do this record"). Passing that check seeds
 * this call's owner-relative context by pushing exactly 3 words - the
 * bind function's own 3rd/4th incoming arguments plus a literal `2` -
 * onto `argSlots[]` (via a tiny shared push helper: store to
 * `argSlots[argSlotIndex]`, then `argSlotIndex++`, repeated once per
 * pushed word - a literal software stack push) and setting `ownerPtr`/
 * `field0x1c`(=owner+0x14)/`bitFieldArray`(=owner+0x414) to
 * owner-relative pointers. Note the magic byte itself is never actually
 * "skipped" afterward - low-table entry 42 (opcode value 0x2a) is simply
 * a NOP (`OpNop`, the same function as entry 0), so the
 * dispatcher's normal per-frame loop harmlessly re-reads and no-ops past
 * it the first time it runs. Every SUBSEQUENT opcode has its own
 * hardcoded, fixed arity (known only inside that opcode's own handler
 * body, not looked up anywhere) - the dispatcher pushes that many words
 * via the same push helper, advancing `argSlotIndex` past them, then
 * calls the handler with `&argSlots[argSlotIndex]` - one slot PAST its
 * own just-pushed arguments. The handler reads them back in reverse
 * push order: `stack[-1]` is the LAST-pushed word (almost always the
 * actual value being applied), `stack[-2]` the one pushed just before it
 * (commonly an index/selector), `stack[-3]`/`stack[-4]` earlier pushes
 * still (broader context, e.g. which owner/sub-array). This is exactly
 * the shape of a hardware calling convention that pushes arguments then
 * reads them as negative offsets from a post-push stack pointer -
 * implemented here by hand in a shared per-record scratch array so one
 * generic `(record, stack)` signature can serve hundreds of
 * differently-shaped handlers without the dispatcher needing to know
 * each one's individual arity.
 *
 * Field/array names below are working hypotheses, not independently
 * confirmed beyond their offsets and access widths; only offsets
 * 0x0/0x4/0x8/0x10/0x14/0x16/0x18/0x1C/0x20/0x24/0x28/0x2C are used by
 * the dispatcher itself (0x1C/0x20/0x28 confirmed set during the 0x2a
 * init step above; everything else genuinely unconfirmed padding).
 *
 * NAMING CONVENTION for handlers in this table: prefix with `Op`
 * (e.g. `OpAimAt`) once a handler's real behavior is understood -
 * marks it at a glance as "a g_actorEventOpcodeTable bytecode handler",
 * distinct from this project's many other kinds of forwarding/setter
 * helpers. See include/game/ActorEventOpcode.h (auto-generated by
 * tools/gen_actor_opcode_enum.py from configure.py's own comments - rerun
 * that script, don't hand-edit the header) for the real opcode enum;
 * table index N there is real opcode value 0x100+N. */
#define ACTOR_EVENT_STREAM_MAGIC 0x2a /* required first code[] entry for a freshly-bound record - see
                                        * above (BindActorEventRecord also separately accepts 0x1F/31, unlike
                                        * StartActorEvent - not yet given its own named constant) */

typedef struct ActorEventRecord {
    s16 *codes;         /* +0x00: pending event/init-value code list */
    s32 codeIndex;      /* +0x04: cursor into codes[] */
    s32 argSlotIndex;   /* +0x08: push-stack cursor into argSlots[] - see top comment. Zeroed by
                          * BindActorEventRecord/StartActorEvent's own bind step alongside +0xC/+0x10/+0x14/+0x16
                          * (NOT by UpdateActorEventRecords itself - see this header's top comment). */
    s32 field0xC;       /* +0x0C: NOT padding - confirmed zeroed by the same bind step that
                          * resets argSlotIndex/result/flags1/flags2; real purpose still unconfirmed. */
    s32 result;         /* +0x10: shared scratch result slot most handlers write to */
    u16 flags1;         /* +0x14: bitfield, several individual bits tested/cleared by the dispatcher */
    u16 flags2;         /* +0x16: bitfield, tested/cleared by the dispatcher */
    s32 field0x18;      /* +0x18: dispatcher decrements this as a counter in one path; other
                          * handlers overwrite it directly with an arbitrary argSlots value */
    s32 *vars;          /* +0x1C: the manager's shared script variables (its vars[]), which
                          * refs from SCRIPT_REF_VARS up name (SCRIPT_VAR) */
    void *bitFieldArray; /* +0x20: base of a byte array handlers clear/read individual bits of
                           * (idx>>3 selects the byte via indexed lbzx/stbx, idx&7 selects the bit) */
    PadTriggerPopupRecord *popup; /* +0x24 */
    void *ownerPtr;      /* +0x28: back-pointer to the owning actor/template struct - used both as a
                           * raw pointer (dereferenced for its own +0x4D4 field) and as an integer
                           * "base" passed to ResolveRelOffsetEntry(ownerPtr, relOffset)+4 */
    s32 argSlots[0x100]; /* +0x2C: argument-slot array handlers index into (backward, from a
                           * per-call base at argSlots[argSlotIndex]); real length unconfirmed,
                           * sized here only to fill out the record's real 0x42C stride. */
} ActorEventRecord;

/* A native call from an event script (codes from ACTOR_OP_BASE); `stack`
 * points at the record's current argSlot, just past its arguments. */
typedef void (*ActorEventHandler)(ActorEventRecord *record, void *stack);

/* A VM instruction (codes below ACTOR_OP_BASE): push/pop, arithmetic,
 * compares, jumps and call frames. It works on the record's own stack
 * and code cursor, so it takes no argument pointer. */
typedef void (*ActorEventInstruction)(ActorEventRecord *record);

extern ActorEventInstruction g_actorEventLowOpcodeTable[56];      /* codes below ACTOR_OP_BASE */
extern ActorEventHandler g_actorEventOpcodeTable[ACTOR_OP_COUNT]; /* code - ACTOR_OP_BASE */

/* Where AllocWidgetRecord puts a script's message widget. */
typedef struct EventWidgetRect {
    u16 x;
    u16 y;
    u16 cols;
    u16 rows;
} EventWidgetRect;

/* A script "ref": the VM's one address space for the variables a script
 * stores through. A ref below SCRIPT_REF_VARS is an argSlots index (a local;
 * OpPushLocalRef pushes frame base + n), and SCRIPT_REF_VARS + n is the
 * manager's shared vars[n]. */
#define SCRIPT_REF_VARS 0x1000
#define SCRIPT_REF_IS_LOCAL(ref) ((ref) < SCRIPT_REF_VARS)
#define SCRIPT_REF_IS_VAR(ref) ((ref) >= SCRIPT_REF_VARS)
/* The shared variable a ref at or above SCRIPT_REF_VARS names. */
#define SCRIPT_VAR(rec, ref) (((rec)->vars - SCRIPT_REF_VARS)[ref])

/* What the native code keeps in ActorEventRecordManager.vars for the
 * scripts; each scene gives the slots its own meaning. */
enum ScriptVar {
    /* The save screen's yes/no dialogue: the step (it asks at 1 and 3 and
     * advances it), and the answer: 1 yes, 0 no, -1 cancelled (B), or the
     * save result. */
    SCRIPT_VAR_DIALOG_STEP = 0,
    SCRIPT_VAR_DIALOG_CHOICE = 1,

    /* Results: the 1-based player in each place, sorted by
     * g_levelTransitionParams.time. */
    SCRIPT_VAR_RESULTS_PLACE1 = 0,
    SCRIPT_VAR_RESULTS_PLACE2 = 1,
    SCRIPT_VAR_RESULTS_PLACE3 = 2,
    SCRIPT_VAR_RESULTS_PLACE4 = 3
};

/* The scene's event record set (Scene.eventRecords): a header, then
 * `recordCount` records. Only the fields ResetActorEventRecords and
 * AllocActorEventRecords touch are named so far. */
typedef struct ActorEventRecordManager {
    u32 *scripts;              /* 0x000 - the loaded script blob (LoadActorEventScripts); freed on reset */
    s16 *codes;                /* 0x004 - the code stream every record's script runs from */
    void *stringTable;         /* 0x008 - the table after the codes (see OpStringEquals) */
    u32 *entryOffsets;         /* 0x00C - where each event index's script starts in `codes` */
    u32 entryCount;            /* 0x010 */
    s32 vars[256];             /* 0x014: the scene's shared script variables (ScriptVar), the
                                * scripts' g[] (operands 0x1000 and up) */
    u8 eventFlags[0xC0];       /* 0x414: the bit array every bound record's bitFieldArray points at */
    s32 widgetActive;          /* 0x4D4: set once a script opens its message widget; input
                                * waits while it is (Results, WorldHub) */
    WidgetRecord *widgets[4];  /* 0x4D8 */
    void (*onWidgetOpen)(WidgetRecord *widget); /* 0x4E8: called with each widget the scripts open */
    EventWidgetRect widgetRects[8]; /* 0x4EC: rect 0 is {0x40, 0x140, 0x1A, 4} after reset */
    u16 widgetRectIndex;       /* 0x52C: which rect the next widget uses */
    u16 recordCount;           /* 0x52E */
    ActorEventRecord records[1]; /* 0x530 - really `recordCount` records */
} ActorEventRecordManager;

ActorEventRecordManager *AllocActorEventRecords(s32 count);
void ResetActorEventRecords(ActorEventRecordManager *manager);

#endif
