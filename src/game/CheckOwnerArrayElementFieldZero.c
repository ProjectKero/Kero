#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80029E5C
 * @note Size: 0x24
 *
 * Real logic confirmed via ground-truth disasm: base = dest->ownerPtr
 * (+0x28), element = base + list[-1]*0x42C (the same 0x42C stride
 * ActorEventRecord/AllocCounted1068ByteArray's elements use elsewhere in
 * this project - real relationship, if any, between this array and
 * either of those NOT confirmed), and dest->result is set to 1 if
 * element's own +0x530 field is zero, else 0 (a cntlzw/srwi
 * "is-zero-as-1-or-0" idiom, not a real shift value). Note the read
 * offset (0x530) exceeds the element stride (0x42C) - genuinely reads
 * past one element's own bounds into the next, not a bug in this
 * reading; retail's own compiled code does the exact same thing.
 *
 * NOT byte-matched (4/9 words differ): retail's final read is a plain
 * immediate `lwz r0, 0x530(r4)` off the already-computed element
 * pointer; every C-level shape tried here compiles to an indexed
 * `lwzx` instead (computing 0x530 as a separate value added via the
 * index register rather than folding it into the immediate). Tried and
 * rejected: a plain inline expression (this file's shape), a named
 * intermediate `u8 *element` pointer dereferenced separately, real
 * struct-array indexing via a 0x42C-sized element type with a further
 * pointer-offset cast, real struct-array indexing via a deliberately
 * oversized (0x534) element type with a matching field member
 * (produced the right INSTRUCTION SHAPE but wrong constants - 0x534/
 * 0x428 instead of 0x42C/0x530, confirmed non-equivalent for index != 0,
 * not real progress despite the closer diff count), and a `volatile`-
 * qualified intermediate pointer (regressed further, extra stack
 * spill), and `elements[index+1]` at relative offset 0x104 (0x530-0x42C,
 * mathematically equivalent to `elements[index]`+0x530 for the ADDRESS
 * computed - a plausible alternate real-source shape, but MWCC compiles
 * the `+1` index completely differently: worse, 10/9 words differ, wrong
 * length). m2c's own independent raw decompile of this exact function
 * arrives at the identical `base + index*0x42C, read +0x530` shape
 * unprompted, ruling out an alternate natural C phrasing being the
 * fix. This looks like a genuine MWCC -O4 heuristic difference for
 * "constant offset added past a variably-scaled base," not a plain
 * source-level rephrasing away - same not-source-controllable class as
 * other MWCC -O4 quirks in this project. A permuter run is the natural
 * next step if picked back up. Batch-mined from g_actorInitValueHandlers.
 */
void MaybeCheckOwnerArrayElementFieldZero(ActorEventRecord *dest, s32 *list) {
    dest->result = (*(s32 *) ((u8 *) dest->ownerPtr + list[-1] * 0x42C + 0x530) == 0) ? 1 : 0;
}
