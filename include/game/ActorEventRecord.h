#ifndef GAME_ACTOREVENTRECORD_H
#define GAME_ACTOREVENTRECORD_H

#include <dolphin/types.h>

/* Real struct confirmed via ground-truth disasm of the dispatch function
 * fn_80134E70 (0x80134E70, not yet decompiled as real C, but read in full
 * to understand the mechanism below) that drives BOTH of two separate
 * handler tables: an array of these records lives at some owner+0x530
 * (count at owner+0x52E, a u16), each stride 0x42C. If code<0x100 it
 * calls a DIFFERENT, smaller 56-entry table at .data:0x8025EDD8 (real
 * bounds confirmed via a raw table-bytes scan: entries 0-54 are real
 * code pointers, entry 55 is a null terminator/sentinel) with `dest`
 * only (no `list`) - this is what game/DecrementActorEventArgSlotIndex.c
 * (index 28) and game/SetActorEventFlag0x80.c (index 46) actually are;
 * CORRECTING an earlier pass's mislabeling of both as "the 508-entry
 * g_actorInitValueHandlers table" (wrong table entirely, right function
 * addresses). If code>=0x100, it calls
 * g_actorInitValueHandlers[code-0x100](record, &record->argSlots[argSlotIndex])
 * - g_actorInitValueHandlers is the REAL 508-entry table, confirmed via
 * disasm at .data:0x80166C58 (`lis r4,g_actorInitValueHandlers@ha` /
 * `addi r0,r4,g_actorInitValueHandlers@l` then `lwz r12,-0x400(r5)` where
 * r5 = table_base + code*4, i.e. code-0x100 indexing), matching
 * symbols.txt's own pre-existing g_actorInitValueHandlers entry.
 *
 * WHY THE BACKWARD `list[-N]` INDEXING EXISTS (confirmed 2026-09-03 by
 * reading the dispatcher's own machine code, not inferred): this is a
 * small stack-based bytecode interpreter for scripted actor init/events.
 * `codes[]` is a compact stream of signed 16-bit "event codes";
 * `codeIndex` is the read cursor into it. A record is lazily bound to
 * its owner's shared code stream the first time it's touched
 * (`codes == NULL` gates a one-time init block) - and the VERY FIRST
 * code read for a freshly-bound record MUST be the literal value 0x2a
 * (42), a magic stream-validity marker, not a real opcode: anything else
 * immediately aborts the stream (`codes` is reset to NULL, dispatcher
 * returns 0 - "nothing to do this record"). Passing that check seeds
 * this call's owner-relative context by pushing exactly 3 words - the
 * dispatcher's own 3rd/4th incoming arguments plus a literal `2` - onto
 * `argSlots[]` (via a tiny shared push helper: store to
 * `argSlots[argSlotIndex]`, then `argSlotIndex++`, repeated once per
 * pushed word - a literal software stack push) and setting `ownerPtr`/
 * `field0x1c`(=owner+0x14)/`bitFieldArray`(=owner+0x414) to
 * owner-relative pointers. Every SUBSEQUENT opcode has its own
 * hardcoded, fixed arity (known only inside that opcode's own handler
 * body, not looked up anywhere) - the dispatcher pushes that many words
 * via the same push helper, advancing `argSlotIndex` past them, then
 * calls the handler with `&argSlots[argSlotIndex]` - one slot PAST its
 * own just-pushed arguments. The handler reads them back in reverse
 * push order: `list[-1]` is the LAST-pushed word (almost always the
 * actual value being applied), `list[-2]` the one pushed just before it
 * (commonly an index/selector), `list[-3]`/`list[-4]` earlier pushes
 * still (broader context, e.g. which owner/sub-array). This is exactly
 * the shape of a hardware calling convention that pushes arguments then
 * reads them as negative offsets from a post-push stack pointer -
 * implemented here by hand in a shared per-record scratch array so one
 * generic `(record, argsEnd)` signature can serve hundreds of
 * differently-shaped handlers without the dispatcher needing to know
 * each one's individual arity.
 *
 * Field/array names below are working hypotheses, not independently
 * confirmed beyond their offsets and access widths; only offsets
 * 0x0/0x4/0x8/0x10/0x14/0x16/0x18/0x1C/0x20/0x24/0x28/0x2C are used by
 * the dispatcher itself (0x1C/0x20/0x28 confirmed set during the 0x2a
 * init step above; everything else genuinely unconfirmed padding). */
typedef struct ActorEventRecord {
    s16 *codes;         /* +0x00: pending event/init-value code list */
    s32 codeIndex;      /* +0x04: cursor into codes[] */
    s32 argSlotIndex;   /* +0x08: push-stack cursor into argSlots[] - see top comment. Zeroed by the
                          * dispatcher's lazy-bind init step alongside +0xC/+0x10/+0x14/+0x16. */
    s32 field0xC;       /* +0x0C: NOT padding - confirmed zeroed by the same lazy-bind init step that
                          * resets argSlotIndex/result/flags1/flags2; real purpose still unconfirmed. */
    s32 result;         /* +0x10: shared scratch result slot most handlers write to */
    u16 flags1;         /* +0x14: bitfield, several individual bits tested/cleared by the dispatcher */
    u16 flags2;         /* +0x16: bitfield, tested/cleared by the dispatcher */
    s32 field0x18;      /* +0x18: dispatcher decrements this as a counter in one path; other
                          * handlers overwrite it directly with an arbitrary argSlots value */
    void *field0x1C;     /* +0x1C: NOT padding - confirmed set to owner+0x14 by the dispatcher's
                           * "0x2a" lazy-bind init step (see top comment); real purpose unconfirmed. */
    void *bitFieldArray; /* +0x20: base of a byte array handlers clear/read individual bits of
                           * (idx>>3 selects the byte via indexed lbzx/stbx, idx&7 selects the bit) */
    void *ptr0x24;       /* +0x24: passed to 2 unidentified helper calls (fn_800bc10c/fn_800bc618) */
    void *ownerPtr;      /* +0x28: back-pointer to the owning actor/template struct - used both as a
                           * raw pointer (dereferenced for its own +0x4D4 field) and as an integer
                           * "base" passed to ResolveRelOffsetEntry(ownerPtr, relOffset)+4 */
    s32 argSlots[0x100]; /* +0x2C: argument-slot array handlers index into (backward, from a
                           * per-call base at argSlots[argSlotIndex]); real length unconfirmed,
                           * sized here only to fill out the record's real 0x42C stride. */
} ActorEventRecord;

#endif
