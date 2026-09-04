/* Honest mechanical claim, part of a systematic pass over the large
   0x8016A5F8-0x80258A10 unclaimed .data span (see kero project notes for the
   full investigation writeup). Every byte range and size below comes
   directly from decomp-toolkit's own real relocation-based symbol inference
   (dtk emits a genuine error, "ends within symbol 'lbl_ADDR'", when a
   splits.txt boundary tries to cut through one of these - the same
   authoritative signal used to derive every boundary here); every byte
   value is extracted verbatim from the retail DOL (orig/GKREB2/sys/main.dol);
   and every POINTER field below is a REAL cross-reference, confirmed by
   reading the exact relocation entries (target symbol + addend) dtk itself
   generates for this range - not a guessed address. Many of these point at
   already-decompiled, real-named project functions (a genuine, high-
   confidence "this table dispatches to X" finding); others point at
   addresses inside this same still-mostly-unclaimed .data span, or into the
   separately still-unclaimed .rodata/.sdata2 spans (referenced here via a
   plain `extern u8 name[];` - the auto-generated blob object for whichever
   span currently owns that address exports it under this exact name, the
   same mechanism this project's own already-decompiled dolphin/os code
   already relies on for not-yet-claimed cross-references).

   What is NOT yet known for most symbols here is real field-level C
   struct/semantics beyond "this byte range is a symbol, these specific
   words are pointers to X" - each is claimed as an honest struct of opaque
   byte-array spans plus real typed pointer fields, rather than guessed at.
   A future pass should replace these with real named struct types as more
   content is understood - see the parent investigation notes for known
   clues (repeating strides, string/float content spotted during the
   initial survey, the real function names already surfaced here). */

/* FOLLOW-UP PASS (mechanical struct-array conversion): several of the flat,
   individually-numbered `pN`/`bN` field lists below actually turned out to be
   a real repeating record shape - the SAME (pointer, fixed-size byte blob)
   pair occurring 3+ times in a row with an EXACTLY matching blob size each
   time (dtk's own relocation boundaries are what expose the repeat; this
   isn't guessed). Those runs were rewritten from N separately-numbered flat
   fields into a real `struct { void* ptr; u8 data[SIZE]; } entries[N];`
   array - same bytes, same layout (C guarantees identical struct offsets
   whether you write N flat copies of a field sequence or one array of it),
   but now honestly typed as a real repeating array instead of an ad-hoc pile
   of unrelated-looking numbered fields. Any run shorter than 3, or with a
   mismatched blob size partway through, was deliberately left as individual
   fields rather than guessed at - see the parent investigation notes for the
   detection method (exact-size-match streak, verified byte-for-byte via a
   self-consistency check against the original field/value sequence before
   ever touching the file). The blob CONTENTS inside `data[SIZE]` are still
   opaque (real bytes, unconfirmed semantic meaning) except where a specific
   struct's own comment says otherwise - this pass only recovers the ARRAY
   SHAPE, not full field semantics. */

/* FIELD-LEVEL PASS (2026-09, corrective re-investigation): every one of
 * this file's 92 opaque keyframe-shaped blobs (`u8 lbl_X[N]` with N a
 * multiple of 0x2C=44) is now typed as `AnimCurveKeyF32 lbl_X[N/44]`
 * (below). This is NOT a byte-pattern guess - it is cross-validated two
 * independent ways with zero exceptions across all 92 blobs / 717
 * records:
 *
 *   1. INTERNAL periodicity: every blob decomposes into N/44 identical
 *      44-byte records. Within every record, bytes 0x0C-0x17 and
 *      0x20-0x2B are unconditionally zero (real reserved space, checked
 *      in all 717 records, zero exceptions), the s32 at +0x1C is always
 *      exactly 0 or 1 (a real 2-state field, 65/717 records are 1), and
 *      the s32 at +0x18 is a monotonically increasing per-record counter
 *      that always starts at 0 in a blob's first record.
 *
 *   2. EXTERNAL cross-reference (the real accessor-adjacent evidence):
 *      this file's own two lookahead-descriptor tables (the `entries[]`
 *      arrays inside `lbl_8018C194`/`lbl_8018F908`, see their own
 *      comments below) each carry a `{0, count8, 0, frame8}` tag next to
 *      every pointer - really a `(u16 count, u16 frame)` pair, the high
 *      byte of each half being unconditionally 0. For EVERY descriptor
 *      in this file except the trivial last-slot self-reference, that
 *      pair exactly equals (recordCountOf(nextBlob), lastRecordFrameOf
 *      (nextBlob)) of the FOLLOWING entry's target blob - including the
 *      leading `b1`-turned-`selfCurve`/`nextTag` split, and even
 *      reaching into the sibling file sweep_data_80183BB8.c's
 *      lbl_8018AF88..lbl_8018BA5C blobs (read-only cross-check, that
 *      file is out of scope for this pass but its already-declared
 *      array sizes independently confirm the same relationship). 58/58
 *      descriptor/blob pairs checked, zero exceptions - this is what
 *      justifies asserting `frame` (not just "looks like a counter") and
 *      the exact record count (not just "looks periodic").
 *
 * What is NOT confirmed: the ENGLISH role of the 3 leading floats or the
 * +0x1C flag. No accessor CODE exists anywhere for any symbol in this
 * file - verified via tools/elfutil.py find_address_taken_refs scanning
 * every .text section of the retail DOL (orig/GKREB2/sys/main.dol) for a
 * `lis`+`{addi,ori}` pair materializing any of this file's 106 symbol
 * addresses (zero hits), plus SDA-relative addressing is range-
 * impossible (these addresses are >1MB from both _SDA_BASE_/
 * _SDA2_BASE_), plus a full project-wide source grep outside this file's
 * own entries[] tables (zero hits). So `valueA`/`valueB`/`valueC`/`flag`
 * are named neutrally rather than as "value/tangent/interpolation-type",
 * which would be exactly the kind of unconfirmed byte-pattern guess this
 * project's conventions warn against. `valueB` is frequently `valueA`'s
 * exact negation (a paired-bound pattern) and `valueC` is 0.0f in all
 * but one of the 717 records - noted for a future pass, not asserted. */

#include <dolphin/types.h>
#include <dolphin/gx.h>

typedef struct {
    f32 valueA;
    f32 valueB;
    f32 valueC;
    u8 pad0[0xC];
    s32 frame;
    s32 flag;
    u8 pad1[0xC];
} AnimCurveKeyF32;

/* The lookahead-descriptor tag itself - see AnimCurveKeyF32's own comment
 * above for the full cross-validation that makes `nextKeyCount`/
 * `nextFinalFrame` real (not guessed) names. */
typedef struct {
    u16 nextKeyCount;
    u16 nextFinalFrame;
} AnimCurveNextTag;

extern u8 lbl_8018AF88[];
extern u8 lbl_8018B0E8[];
extern u8 lbl_8018B1C4[];
extern u8 lbl_8018B37C[];
extern u8 lbl_8018B2A0[];
extern u8 lbl_8018B458[];
extern u8 lbl_8018B5B8[];
extern u8 lbl_8018B694[];
extern u8 lbl_8018B84C[];
extern u8 lbl_8018B770[];
extern u8 lbl_8018B928[];
extern u8 lbl_8018BA5C[];

AnimCurveKeyF32 lbl_8018BB38[5] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 8, 0, {0} },
    { 0.25f, 0.25f, 0.0f, {0}, 13, 0, {0} },
    { 0.75f, 0.75f, 0.0f, {0}, 18, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 23, 0, {0} },
};

AnimCurveKeyF32 lbl_8018BC14[5] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 8, 0, {0} },
    { -0.25f, -0.25f, 0.0f, {0}, 13, 0, {0} },
    { -0.75f, -0.75f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 23, 0, {0} },
};

AnimCurveKeyF32 lbl_8018BCF0[5] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 8, 0, {0} },
    { 0.25f, -0.25f, 0.0f, {0}, 13, 0, {0} },
    { 0.75f, -0.75f, 0.0f, {0}, 18, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 23, 0, {0} },
};

AnimCurveKeyF32 lbl_8018BDCC[7] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { -1.4199999570846558f, 0.0f, 0.0f, {0}, 8, 0, {0} },
    { -0.23000000417232513f, 0.0f, 0.0f, {0}, 13, 0, {0} },
    { -0.7200000286102295f, 0.0f, 0.0f, {0}, 18, 0, {0} },
    { -0.4699999988079071f, 0.0f, 0.0f, {0}, 23, 0, {0} },
    { -0.4699999988079071f, 0.0f, 0.0f, {0}, 35, 1, {0} },
    { -7.199999809265137f, 0.0f, 0.2199999988079071f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018BF00[5] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 8, 0, {0} },
    { -0.25f, 0.25f, 0.0f, {0}, 13, 0, {0} },
    { -0.75f, 0.75f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 23, 0, {0} },
};

AnimCurveKeyF32 lbl_8018BFDC[5] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 8, 0, {0} },
    { 0.25f, 0.25f, 0.0f, {0}, 13, 0, {0} },
    { 0.75f, 0.75f, 0.0f, {0}, 18, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 23, 0, {0} },
};

AnimCurveKeyF32 lbl_8018C0B8[5] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 8, 0, {0} },
    { -0.25f, -0.25f, 0.0f, {0}, 13, 0, {0} },
    { -0.75f, -0.75f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 23, 0, {0} },
};

struct {
    AnimCurveKeyF32 selfCurve[5];
    AnimCurveNextTag nextTag;
    struct {
        AnimCurveKeyF32 *ptr0;
        AnimCurveNextTag nextTag;
    } entries[19];
    AnimCurveKeyF32 *p40;
} lbl_8018C194 = {
    {
        { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
        { 1.5f, -1.5f, 0.0f, {0}, 8, 0, {0} },
        { 0.25f, -0.25f, 0.0f, {0}, 13, 0, {0} },
        { 0.75f, -0.75f, 0.0f, {0}, 18, 0, {0} },
        { 0.5f, -0.5f, 0.0f, {0}, 23, 0, {0} },
    },
    { 8, 40 },
    {
        { (AnimCurveKeyF32*)lbl_8018AF88, { 5, 23 } },
        { (AnimCurveKeyF32*)lbl_8018B0E8, { 5, 23 } },
        { (AnimCurveKeyF32*)lbl_8018B1C4, { 5, 23 } },
        { (AnimCurveKeyF32*)lbl_8018B37C, { 5, 23 } },
        { (AnimCurveKeyF32*)lbl_8018B2A0, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018B458, { 5, 23 } },
        { (AnimCurveKeyF32*)lbl_8018B5B8, { 5, 23 } },
        { (AnimCurveKeyF32*)lbl_8018B694, { 5, 23 } },
        { (AnimCurveKeyF32*)lbl_8018B84C, { 5, 23 } },
        { (AnimCurveKeyF32*)lbl_8018B770, { 7, 40 } },
        { (AnimCurveKeyF32*)lbl_8018B928, { 5, 23 } },
        { (AnimCurveKeyF32*)lbl_8018BA5C, { 5, 23 } },
        { (AnimCurveKeyF32*)lbl_8018BB38, { 5, 23 } },
        { (AnimCurveKeyF32*)lbl_8018BCF0, { 5, 23 } },
        { (AnimCurveKeyF32*)lbl_8018BC14, { 7, 40 } },
        { (AnimCurveKeyF32*)lbl_8018BDCC, { 5, 23 } },
        { (AnimCurveKeyF32*)lbl_8018BF00, { 5, 23 } },
        { (AnimCurveKeyF32*)lbl_8018BFDC, { 5, 23 } },
        { (AnimCurveKeyF32*)&lbl_8018C194, { 5, 23 } },
    },
    (AnimCurveKeyF32*)lbl_8018C0B8,
};

AnimCurveKeyF32 lbl_8018C310[9] = {
    { 17.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 17.0f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { 3.0f, 0.0f, 0.0f, {0}, 18, 0, {0} },
    { 1.4500000476837158f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { 1.5f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { 8.5f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { 1.5f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { 1.5f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { 5.0f, 4.0f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_8018C49C[7] = {
    { -0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018C5D0[7] = {
    { 0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.4000000059604645f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018C704[7] = {
    { -0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018C838[7] = {
    { 0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.4000000059604645f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018C96C[10] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -1.0f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { -1.0f, 0.0f, 0.0f, {0}, 18, 1, {0} },
    { -2.700000047683716f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { -2.5f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { -7.5f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { -2.5f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { -2.5f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { -5.853000164031982f, 5.940000057220459f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_8018CB24[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018CC84[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.43299999833106995f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018CDE4[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018CF44[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.43299999833106995f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018D0A4[10] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 1.0f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { 1.0f, 0.0f, 0.0f, {0}, 18, 1, {0} },
    { -0.699999988079071f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { -0.5f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { -0.5f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { -1.0449999570846558f, 8.569999694824219f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_8018D25C[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018D3BC[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.30000001192092896f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018D51C[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018D67C[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.30000001192092896f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018D7DC[10] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -2.0f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { -2.0f, 0.0f, 0.0f, {0}, 18, 1, {0} },
    { -3.700000047683716f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { -3.5f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { -10.5f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { -3.5f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { -3.5f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { -7.545000076293945f, 4.099999904632568f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_8018D994[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018DAF4[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018DC54[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018DDB4[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018DF14[9] = {
    { 17.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 17.0f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { 5.0f, 0.0f, 0.0f, {0}, 18, 0, {0} },
    { 3.25f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { 3.490000009536743f, 0.0f, -0.0f, {0}, 30, 0, {0} },
    { 8.5f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { 3.490000009536743f, 0.0f, -0.0f, {0}, 40, 1, {0} },
    { 3.490000009536743f, 0.0f, -0.0f, {0}, 60, 1, {0} },
    { 6.439000129699707f, 6.159999847412109f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_8018E0A0[7] = {
    { -0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018E1D4[7] = {
    { 0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.30000001192092896f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018E308[7] = {
    { -0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018E43C[7] = {
    { 0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.30000001192092896f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018E570[10] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 2.0f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { 2.0f, 0.0f, 0.0f, {0}, 18, 1, {0} },
    { 0.15000000596046448f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { 0.5f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { 0.5f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { 1.2109999656677246f, 8.510000228881836f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_8018E728[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018E888[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.20000000298023224f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018E9E8[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018EB48[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.20000000298023224f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018ECA8[10] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 18, 1, {0} },
    { -1.7999999523162842f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { -1.5f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { -4.5f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { -1.5f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { -1.5f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { -3.6689999103546143f, 7.489999771118164f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_8018EE60[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018EFC0[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.550000011920929f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018F120[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018F280[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.550000011920929f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018F3E0[9] = {
    { 17.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 17.0f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { 4.0f, 0.0f, 0.0f, {0}, 18, 0, {0} },
    { 2.1500000953674316f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { 2.5f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { 5.5f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { 2.5f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { 2.5f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { 4.49399995803833f, 7.360000133514404f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_8018F56C[7] = {
    { -0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018F6A0[7] = {
    { 0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.30000001192092896f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018F7D4[7] = {
    { -0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

struct {
    AnimCurveKeyF32 selfCurve[7];
    AnimCurveNextTag nextTag;
    struct {
        AnimCurveKeyF32 *ptr0;
        AnimCurveNextTag nextTag;
    } entries[39];
    AnimCurveKeyF32 *p80;
} lbl_8018F908 = {
    {
        { 0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
        { 0.5f, -0.5f, 0.0f, {0}, 5, 0, {0} },
        { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
        { 0.30000001192092896f, -0.5f, 0.0f, {0}, 22, 0, {0} },
        { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
        { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
        { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
    },
    { 9, 65 },
    {
        { (AnimCurveKeyF32*)lbl_8018C310, { 7, 40 } },
        { (AnimCurveKeyF32*)lbl_8018C49C, { 7, 40 } },
        { (AnimCurveKeyF32*)lbl_8018C5D0, { 7, 40 } },
        { (AnimCurveKeyF32*)lbl_8018C838, { 7, 40 } },
        { (AnimCurveKeyF32*)lbl_8018C704, { 10, 65 } },
        { (AnimCurveKeyF32*)lbl_8018C96C, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018CB24, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018CC84, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018CF44, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018CDE4, { 10, 65 } },
        { (AnimCurveKeyF32*)lbl_8018D0A4, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018D25C, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018D3BC, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018D67C, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018D51C, { 10, 65 } },
        { (AnimCurveKeyF32*)lbl_8018D7DC, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018D994, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018DAF4, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018DDB4, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018DC54, { 9, 65 } },
        { (AnimCurveKeyF32*)lbl_8018DF14, { 7, 40 } },
        { (AnimCurveKeyF32*)lbl_8018E0A0, { 7, 40 } },
        { (AnimCurveKeyF32*)lbl_8018E1D4, { 7, 40 } },
        { (AnimCurveKeyF32*)lbl_8018E43C, { 7, 40 } },
        { (AnimCurveKeyF32*)lbl_8018E308, { 10, 65 } },
        { (AnimCurveKeyF32*)lbl_8018E570, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018E728, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018E888, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018EB48, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018E9E8, { 10, 65 } },
        { (AnimCurveKeyF32*)lbl_8018ECA8, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018EE60, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018EFC0, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018F280, { 8, 40 } },
        { (AnimCurveKeyF32*)lbl_8018F120, { 9, 65 } },
        { (AnimCurveKeyF32*)lbl_8018F3E0, { 7, 40 } },
        { (AnimCurveKeyF32*)lbl_8018F56C, { 7, 40 } },
        { (AnimCurveKeyF32*)lbl_8018F6A0, { 7, 40 } },
        { (AnimCurveKeyF32*)&lbl_8018F908, { 7, 40 } },
    },
    (AnimCurveKeyF32*)lbl_8018F7D4,
};

AnimCurveKeyF32 lbl_8018FB7C[9] = {
    { 17.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 17.0f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { 5.5f, 0.0f, 0.0f, {0}, 18, 0, {0} },
    { 2.7200000286102295f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { 1.2000000476837158f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { 3.5999999046325684f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { 1.2000000476837158f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { 1.2000000476837158f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { 3.0f, 6.800000190734863f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_8018FD08[7] = {
    { -0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018FE3C[7] = {
    { 0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.4000000059604645f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8018FF70[7] = {
    { -0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_801900A4[7] = {
    { 0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.4000000059604645f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_801901D8[10] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, 0.0f, 0.0f, {0}, 18, 1, {0} },
    { -3.4000000953674316f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { -4.0f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { -12.0f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { -4.0f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { -4.0f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { -7.599999904632568f, 3.299999952316284f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_80190390[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_801904F0[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.43299999833106995f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80190650[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_801907B0[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.43299999833106995f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80190910[10] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 1.5f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { 1.5f, 0.0f, 0.0f, {0}, 18, 1, {0} },
    { -1.3200000524520874f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { -2.0f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { -6.0f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { -2.0f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { -2.0f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { -5.0f, 6.199999809265137f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_80190AC8[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80190C28[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.30000001192092896f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80190D88[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80190EE8[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.30000001192092896f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80191048[10] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -1.5f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { -1.5f, 0.0f, 0.0f, {0}, 18, 1, {0} },
    { -4.400000095367432f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { -5.0f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { -15.0f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { -5.0f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { -5.0f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { -8.0f, 1.399999976158142f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_80191200[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80191360[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_801914C0[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80191620[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80191780[9] = {
    { 17.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 17.0f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { 4.5f, 0.0f, 0.0f, {0}, 18, 0, {0} },
    { 1.659999966621399f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { 0.3799999952316284f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { 1.2000000476837158f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { 0.3799999952316284f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { 0.3799999952316284f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { 1.0f, 7.0f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_8019190C[7] = {
    { -0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80191A40[7] = {
    { 0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.30000001192092896f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80191B74[7] = {
    { -0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80191CA8[7] = {
    { 0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.30000001192092896f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80191DDC[9] = {
    { 17.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 17.0f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { 2.5f, 0.0f, 0.0f, {0}, 18, 1, {0} },
    { -0.30000001192092896f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { -1.100000023841858f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { -3.0f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { -1.100000023841858f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { -1.100000023841858f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { -3.0f, 6.800000190734863f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_80191F68[8] = {
    { -0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_801920C8[8] = {
    { 0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.20000000298023224f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80192228[8] = {
    { -0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80192388[8] = {
    { 0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.20000000298023224f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_801924E8[10] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, 0.0f, 0.0f, {0}, 18, 1, {0} },
    { -2.4800000190734863f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { -3.0f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { -9.0f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { -3.0f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { -3.0f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { -6.800000190734863f, 5.199999809265137f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_801926A0[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80192800[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.550000011920929f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80192960[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80192AC0[8] = {
    { 0.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 0.0f, 0.0f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 10, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.550000011920929f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80192C20[9] = {
    { 17.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 17.0f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { 3.5f, 0.0f, 0.0f, {0}, 18, 0, {0} },
    { 0.6000000238418579f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { -0.44999998807907104f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { -1.2000000476837158f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { -0.44999998807907104f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { -0.44999998807907104f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { -1.0f, 7.0f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_80192DAC[7] = {
    { -0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80192EE0[7] = {
    { 0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.30000001192092896f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80193014[7] = {
    { -0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80193148[7] = {
    { 0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.30000001192092896f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8019327C[9] = {
    { 17.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 17.0f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { 6.5f, 0.0f, 0.0f, {0}, 18, 0, {0} },
    { 4.199999809265137f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { 2.0999999046325684f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { 6.300000190734863f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { 2.0999999046325684f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { 2.0999999046325684f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { 5.0f, 6.199999809265137f, 0.0f, {0}, 65, 0, {0} },
};

AnimCurveKeyF32 lbl_80193408[7] = {
    { -0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_8019353C[7] = {
    { 0.5f, 0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.30000001192092896f, 0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, 1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, 0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_80193670[7] = {
    { -0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 5, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { -1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { -0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_801937A4[7] = {
    { 0.5f, -0.5f, 0.0f, {0}, 0, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 5, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 18, 0, {0} },
    { 0.30000001192092896f, -0.5f, 0.0f, {0}, 22, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 30, 0, {0} },
    { 1.5f, -1.5f, 0.0f, {0}, 35, 0, {0} },
    { 0.5f, -0.5f, 0.0f, {0}, 40, 0, {0} },
};

AnimCurveKeyF32 lbl_801938D8[9] = {
    { 17.0f, 0.0f, 0.0f, {0}, 0, 0, {0} },
    { 17.0f, 0.0f, 0.0f, {0}, 10, 0, {0} },
    { 7.5f, 0.0f, 0.0f, {0}, 18, 0, {0} },
    { 5.199999809265137f, 0.0f, 0.0f, {0}, 22, 1, {0} },
    { 3.0799999237060547f, 0.0f, 0.0f, {0}, 30, 0, {0} },
    { 9.199999809265137f, 0.0f, 0.0f, {0}, 35, 0, {0} },
    { 3.0799999237060547f, 0.0f, 0.0f, {0}, 40, 1, {0} },
    { 3.0799999237060547f, 0.0f, 0.0f, {0}, 60, 1, {0} },
    { 6.800000190734863f, 5.199999809265137f, 0.0f, {0}, 65, 0, {0} },
};
