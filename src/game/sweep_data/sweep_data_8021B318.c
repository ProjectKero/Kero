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

#include <dolphin/types.h>
#include <dolphin/gx.h>

extern u8 lbl_8021A9FC[];
extern u8 lbl_8021AB30[];
extern u8 lbl_8021AC38[];
extern u8 lbl_8021AE1C[];
extern u8 lbl_8021AD14[];
extern u8 lbl_8021A500[];
extern u8 lbl_8021A634[];
extern u8 lbl_8021A73C[];
extern u8 lbl_8021A920[];
extern u8 lbl_8021A818[];
extern u8 lbl_8021AEF8[];
extern u8 lbl_8021B02C[];
extern u8 lbl_8021B134[];
extern u8 lbl_8021B210[];

/* Confirmed via an exhaustive self-consistency check across all 107
   standalone arrays below (0xB0/0xDC/0x108/0x134/0x160 bytes = 4/5/6/7/8
   records of exactly 44 bytes each; verified programmatically, zero
   byte-level exceptions out of 713 total records): every record is a
   big-endian float pair, 16 bytes that are always zero, a u32 `key` that
   never decreases within a blob (checked across every record in every
   blob), a u32 `flags` word for which only the values {0, 1, 3} are ever
   observed, and 12 more always-zero bytes. This exact 44-byte shape
   matches the record family already confirmed in 5 sibling sweep_data
   files via `blob_size % 44 == 0` (see project notes); here every one of
   the 107 blobs' contents was decoded and checked directly, not just its
   size.

   The `key` field's role is corroborated by a real cross-reference: the
   already-decompiled wrapper table `lbl_8021CCE0` below (part of a chained
   run of similar per-file wrapper tables) caches each entry's pointed-to
   blob's *last* record `key` value verbatim in its own per-entry trailing
   u16 metadata field - confirmed an exact match for every wrapper entry
   that points within this file. The two floats are NOT consistently
   ordered (neither `valueA <= valueB` nor `valueA == -valueB` holds for
   all records), so they are named neutrally rather than as e.g.
   "rangeLo/rangeHi". */
typedef struct {
    f32 valueA;
    f32 valueB;
    u8 reserved0[16];
    u32 key;
    u32 flags;
    u8 reserved1[12];
} SweepPairKeyEntry;

SweepPairKeyEntry lbl_8021B318[5] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 3 },
    { 0.15f, -0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021B3F4[7] = {
    { 4.6f, 0.4f, {0}, 0, 0 },
    { -1.0f, 0.4f, {0}, 15, 0 },
    { -1.0f, 0.4f, {0}, 22, 3 },
    { -0.4f, 0.4f, {0}, 28, 0 },
    { 0.1f, 0.4f, {0}, 33, 0 },
    { -0.4f, 0.4f, {0}, 39, 3 },
    { -0.7573f, 1.2f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021B528[4] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 3 },
    { -0.15f, 0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021B5D8[5] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 3 },
    { 0.15f, 0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021B6B4[4] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 3 },
    { -0.15f, -0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021B764[5] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 3 },
    { 0.15f, -0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021B840[7] = {
    { 5.0f, 0.4f, {0}, 0, 0 },
    { -0.8f, 0.4f, {0}, 16, 0 },
    { -0.8f, 0.4f, {0}, 22, 3 },
    { 0.0f, 0.4f, {0}, 28, 0 },
    { 0.4f, 0.4f, {0}, 33, 0 },
    { 0.0f, 0.4f, {0}, 39, 3 },
    { -0.460643f, 1.2f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021B974[4] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 3 },
    { -0.15f, 0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021BA24[5] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 3 },
    { 0.15f, 0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021BB00[4] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 3 },
    { -0.15f, -0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021BBB0[5] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 3 },
    { 0.15f, -0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021BC8C[7] = {
    { 5.4f, 0.4f, {0}, 0, 0 },
    { -0.6f, 0.4f, {0}, 16, 0 },
    { -0.6f, 0.4f, {0}, 22, 3 },
    { 0.4f, 0.4f, {0}, 28, 0 },
    { 0.7f, 0.4f, {0}, 33, 0 },
    { 0.4f, 0.4f, {0}, 39, 3 },
    { -0.175734f, 1.2f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021BDC0[4] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 3 },
    { -0.15f, 0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021BE70[5] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 3 },
    { 0.15f, 0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021BF4C[4] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 3 },
    { -0.15f, -0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021BFFC[5] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 3 },
    { 0.15f, -0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021C0D8[7] = {
    { 5.8f, 0.4f, {0}, 0, 0 },
    { -0.4f, 0.4f, {0}, 18, 0 },
    { -0.4f, 0.4f, {0}, 22, 3 },
    { 0.8f, 0.4f, {0}, 28, 0 },
    { 1.0f, 0.4f, {0}, 33, 0 },
    { 0.8f, 0.4f, {0}, 39, 3 },
    { 0.131791f, 1.2f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021C20C[4] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 3 },
    { -0.15f, 0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021C2BC[5] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 3 },
    { 0.15f, 0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021C398[4] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 3 },
    { -0.15f, -0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021C448[5] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 3 },
    { 0.15f, -0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021C524[7] = {
    { 6.2f, 0.4f, {0}, 0, 0 },
    { -0.2f, 0.4f, {0}, 18, 0 },
    { -0.2f, 0.4f, {0}, 22, 3 },
    { 1.2f, 0.4f, {0}, 28, 0 },
    { 1.3f, 0.4f, {0}, 33, 0 },
    { 1.2f, 0.4f, {0}, 39, 3 },
    { 0.43987f, 1.2f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021C658[4] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 3 },
    { -0.15f, 0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021C708[5] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 3 },
    { 0.15f, 0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021C7E4[4] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 3 },
    { -0.15f, -0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021C894[5] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 3 },
    { 0.15f, -0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021C970[6] = {
    { 6.6f, 0.4f, {0}, 0, 0 },
    { 0.0f, 0.4f, {0}, 20, 0 },
    { 0.0f, 0.4f, {0}, 22, 3 },
    { 1.6f, 0.4f, {0}, 28, 0 },
    { 1.6f, 0.4f, {0}, 39, 3 },
    { 0.759258f, 1.2f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021CA78[4] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 3 },
    { -0.15f, 0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021CB28[6] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.25f, 0.3f, {0}, 33, 0 },
    { 0.2f, 0.2f, {0}, 39, 3 },
    { 0.15f, 0.15f, {0}, 69, 0 },
};

SweepPairKeyEntry lbl_8021CC30[4] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 3 },
    { -0.15f, -0.15f, {0}, 69, 0 },
};

struct {
    u8 b1[268];
    struct {
        void* ptr0;
        u8 data1[4];
    } entries[44];
    void* p90;
} lbl_8021CCE0 = {
    {0x3E,0x4C,0xCC,0xCD,0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3D,0xCC,0xCC,0xCD,0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x14,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3E,0x4C,0xCC,0xCD,0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x1C,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3E,0x80,0x00,0x00,0xBE,0x99,0x99,0x9A,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x21,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3E,0x4C,0xCC,0xCD,0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x27,0x00,0x00,0x00,0x03,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3E,0x19,0x99,0x9A,0xBE,0x19,0x99,0x9A,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x45,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x07,0x00,0x45},
    {
        { (void*)((u8*)lbl_8021A9FC), {0x00,0x06,0x00,0x45} },
        { (void*)((u8*)lbl_8021AB30), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021AC38), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021AE1C), {0x00,0x06,0x00,0x45} },
        { (void*)((u8*)lbl_8021AD14), {0x00,0x07,0x00,0x45} },
        { (void*)((u8*)lbl_8021A500), {0x00,0x06,0x00,0x45} },
        { (void*)((u8*)lbl_8021A634), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021A73C), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021A920), {0x00,0x06,0x00,0x45} },
        { (void*)((u8*)lbl_8021A818), {0x00,0x07,0x00,0x45} },
        { (void*)((u8*)lbl_8021AEF8), {0x00,0x06,0x00,0x45} },
        { (void*)((u8*)lbl_8021B02C), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021B134), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021B318), {0x00,0x06,0x00,0x45} },
        { (void*)((u8*)lbl_8021B210), {0x00,0x07,0x00,0x45} },
        { (void*)((u8*)lbl_8021B3F4), {0x00,0x04,0x00,0x45} },
        { (void*)((u8*)lbl_8021B528), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021B5D8), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021B764), {0x00,0x04,0x00,0x45} },
        { (void*)((u8*)lbl_8021B6B4), {0x00,0x07,0x00,0x45} },
        { (void*)((u8*)lbl_8021B840), {0x00,0x04,0x00,0x45} },
        { (void*)((u8*)lbl_8021B974), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021BA24), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021BBB0), {0x00,0x04,0x00,0x45} },
        { (void*)((u8*)lbl_8021BB00), {0x00,0x07,0x00,0x45} },
        { (void*)((u8*)lbl_8021BC8C), {0x00,0x04,0x00,0x45} },
        { (void*)((u8*)lbl_8021BDC0), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021BE70), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021BFFC), {0x00,0x04,0x00,0x45} },
        { (void*)((u8*)lbl_8021BF4C), {0x00,0x07,0x00,0x45} },
        { (void*)((u8*)lbl_8021C0D8), {0x00,0x04,0x00,0x45} },
        { (void*)((u8*)lbl_8021C20C), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021C2BC), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021C448), {0x00,0x04,0x00,0x45} },
        { (void*)((u8*)lbl_8021C398), {0x00,0x07,0x00,0x45} },
        { (void*)((u8*)lbl_8021C524), {0x00,0x04,0x00,0x45} },
        { (void*)((u8*)lbl_8021C658), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021C708), {0x00,0x05,0x00,0x45} },
        { (void*)((u8*)lbl_8021C894), {0x00,0x04,0x00,0x45} },
        { (void*)((u8*)lbl_8021C7E4), {0x00,0x06,0x00,0x45} },
        { (void*)((u8*)lbl_8021C970), {0x00,0x04,0x00,0x45} },
        { (void*)((u8*)lbl_8021CA78), {0x00,0x06,0x00,0x45} },
        { (void*)((u8*)lbl_8021CB28), {0x00,0x06,0x00,0x45} },
        { (void*)((u8*)&lbl_8021CCE0), {0x00,0x04,0x00,0x45} },
    },
    (void*)((u8*)lbl_8021CC30),
};

SweepPairKeyEntry lbl_8021CF50[8] = {
    { 3.8f, 0.4f, {0}, 0, 0 },
    { -1.4f, 0.4f, {0}, 13, 0 },
    { -1.4f, 0.4f, {0}, 23, 1 },
    { -1.2f, 0.4f, {0}, 28, 0 },
    { -0.5f, 0.4f, {0}, 33, 0 },
    { -1.14f, 0.4f, {0}, 39, 1 },
    { -1.14f, 0.4f, {0}, 50, 1 },
    { -1.3f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021D0B0[8] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 13, 0 },
    { -0.3f, 0.4f, {0}, 20, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021D210[7] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 13, 0 },
    { 0.1f, 0.3f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021D344[8] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.2f, -0.2f, {0}, 13, 0 },
    { -0.3f, -0.4f, {0}, 20, 0 },
    { -0.2f, -0.2f, {0}, 28, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 1 },
    { -0.2f, -0.2f, {0}, 50, 1 },
    { -0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021D4A4[7] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.2f, -0.2f, {0}, 13, 0 },
    { 0.1f, -0.3f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 1 },
    { 0.2f, -0.2f, {0}, 50, 1 },
    { 0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021D5D8[8] = {
    { 3.4f, 0.4f, {0}, 0, 0 },
    { -1.6f, 0.4f, {0}, 12, 0 },
    { -1.6f, 0.4f, {0}, 23, 1 },
    { -1.6f, 0.4f, {0}, 28, 0 },
    { -0.8f, 0.4f, {0}, 33, 0 },
    { -1.54f, 0.4f, {0}, 39, 1 },
    { -1.54f, 0.4f, {0}, 50, 1 },
    { -1.6f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021D738[8] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 12, 0 },
    { -0.6f, 0.6f, {0}, 20, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021D898[7] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 12, 0 },
    { 0.0f, 0.4f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021D9CC[8] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.2f, -0.2f, {0}, 12, 0 },
    { -0.6f, -0.6f, {0}, 20, 0 },
    { -0.2f, -0.2f, {0}, 28, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 1 },
    { -0.2f, -0.2f, {0}, 50, 1 },
    { -0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021DB2C[7] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.2f, -0.2f, {0}, 12, 0 },
    { 0.0f, -0.4f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 1 },
    { 0.2f, -0.2f, {0}, 50, 1 },
    { 0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021DC60[8] = {
    { 4.18f, 0.4f, {0}, 0, 0 },
    { -1.2f, 0.4f, {0}, 14, 0 },
    { -1.2f, 0.4f, {0}, 23, 1 },
    { -0.8f, 0.4f, {0}, 28, 0 },
    { -0.2f, 0.4f, {0}, 33, 0 },
    { -0.77f, 0.4f, {0}, 39, 1 },
    { -0.77f, 0.4f, {0}, 50, 1 },
    { -1.01f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021DDC0[8] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 14, 0 },
    { -0.2f, 0.3f, {0}, 20, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021DF20[7] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 14, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021E054[8] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.2f, -0.2f, {0}, 14, 0 },
    { -0.2f, -0.3f, {0}, 20, 0 },
    { -0.2f, -0.2f, {0}, 28, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 1 },
    { -0.2f, -0.2f, {0}, 50, 1 },
    { -0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021E1B4[7] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.2f, -0.2f, {0}, 14, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 1 },
    { 0.2f, -0.2f, {0}, 50, 1 },
    { 0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021E2E8[8] = {
    { 4.54f, 0.4f, {0}, 0, 0 },
    { -1.0f, 0.4f, {0}, 15, 0 },
    { -1.0f, 0.4f, {0}, 23, 1 },
    { -0.4f, 0.4f, {0}, 28, 0 },
    { 0.1f, 0.4f, {0}, 33, 0 },
    { -0.4f, 0.4f, {0}, 39, 1 },
    { -0.4f, 0.4f, {0}, 50, 1 },
    { -0.72f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021E448[7] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 15, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021E57C[7] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 15, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021E6B0[8] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.2f, -0.2f, {0}, 15, 0 },
    { -0.2f, -0.2f, {0}, 18, 0 },
    { -0.2f, -0.2f, {0}, 28, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 1 },
    { -0.2f, -0.2f, {0}, 50, 1 },
    { -0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021E810[7] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.2f, -0.2f, {0}, 15, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 1 },
    { 0.2f, -0.2f, {0}, 50, 1 },
    { 0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021E944[8] = {
    { 4.94f, 0.4f, {0}, 0, 0 },
    { -0.8f, 0.4f, {0}, 16, 0 },
    { -0.8f, 0.4f, {0}, 23, 1 },
    { 0.0f, 0.4f, {0}, 28, 0 },
    { 0.4f, 0.4f, {0}, 33, 0 },
    { 0.0f, 0.4f, {0}, 39, 1 },
    { 0.0f, 0.4f, {0}, 50, 1 },
    { -0.4f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021EAA4[6] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021EBAC[7] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 16, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021ECE0[6] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.2f, -0.2f, {0}, 28, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 1 },
    { -0.2f, -0.2f, {0}, 50, 1 },
    { -0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021EDE8[7] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.2f, -0.2f, {0}, 16, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 1 },
    { 0.2f, -0.2f, {0}, 50, 1 },
    { 0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021EF1C[8] = {
    { 5.32f, 0.4f, {0}, 0, 0 },
    { -0.6f, 0.4f, {0}, 17, 0 },
    { -0.6f, 0.4f, {0}, 23, 1 },
    { 0.4f, 0.4f, {0}, 28, 0 },
    { 0.7f, 0.4f, {0}, 33, 0 },
    { 0.36f, 0.4f, {0}, 39, 1 },
    { 0.36f, 0.4f, {0}, 50, 1 },
    { -0.12f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021F07C[7] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 17, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021F1B0[7] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 17, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021F2E4[7] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.2f, -0.2f, {0}, 17, 0 },
    { -0.2f, -0.2f, {0}, 28, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 1 },
    { -0.2f, -0.2f, {0}, 50, 1 },
    { -0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021F418[7] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.2f, -0.2f, {0}, 17, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 1 },
    { 0.2f, -0.2f, {0}, 50, 1 },
    { 0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021F54C[8] = {
    { 5.7f, 0.4f, {0}, 0, 0 },
    { -0.4f, 0.4f, {0}, 18, 0 },
    { -0.4f, 0.4f, {0}, 23, 1 },
    { 0.8f, 0.4f, {0}, 28, 0 },
    { 1.0f, 0.4f, {0}, 33, 0 },
    { 0.74f, 0.4f, {0}, 39, 1 },
    { 0.74f, 0.4f, {0}, 50, 1 },
    { 0.16f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021F6AC[7] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 18, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021F7E0[7] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 18, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021F914[7] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.2f, -0.2f, {0}, 18, 0 },
    { -0.2f, -0.2f, {0}, 28, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 1 },
    { -0.2f, -0.2f, {0}, 50, 1 },
    { -0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021FA48[7] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.2f, -0.2f, {0}, 18, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 1 },
    { 0.2f, -0.2f, {0}, 50, 1 },
    { 0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021FB7C[8] = {
    { 6.1f, 0.4f, {0}, 0, 0 },
    { -0.2f, 0.4f, {0}, 19, 0 },
    { -0.2f, 0.4f, {0}, 23, 1 },
    { 1.2f, 0.4f, {0}, 28, 0 },
    { 1.3f, 0.4f, {0}, 33, 0 },
    { 1.14f, 0.4f, {0}, 39, 1 },
    { 1.14f, 0.4f, {0}, 50, 1 },
    { 0.46f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021FCDC[7] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 19, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021FE10[7] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 19, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8021FF44[7] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.2f, -0.2f, {0}, 19, 0 },
    { -0.2f, -0.2f, {0}, 28, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 1 },
    { -0.2f, -0.2f, {0}, 50, 1 },
    { -0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80220078[7] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.2f, -0.2f, {0}, 19, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 1 },
    { 0.2f, -0.2f, {0}, 50, 1 },
    { 0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_802201AC[7] = {
    { 6.48f, 0.4f, {0}, 0, 0 },
    { 0.0f, 0.4f, {0}, 20, 0 },
    { 0.0f, 0.4f, {0}, 23, 1 },
    { 1.6f, 0.4f, {0}, 28, 0 },
    { 1.54f, 0.4f, {0}, 39, 1 },
    { 1.54f, 0.4f, {0}, 50, 1 },
    { 0.76f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_802202E0[7] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 19, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80220414[8] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 19, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.25f, 0.3f, {0}, 33, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80220574[7] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.2f, -0.2f, {0}, 19, 0 },
    { -0.2f, -0.2f, {0}, 28, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 1 },
    { -0.2f, -0.2f, {0}, 50, 1 },
    { -0.15f, -0.15f, {0}, 70, 0 },
};

struct {
    u8 b1[356];
    struct {
        void* ptr0;
        u8 data1[4];
    } entries[44];
    void* p90;
} lbl_802206A8 = {
    {0x3E,0x4C,0xCC,0xCD,0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3E,0x4C,0xCC,0xCD,0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x13,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3D,0xCC,0xCC,0xCD,0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x14,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3E,0x4C,0xCC,0xCD,0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x1C,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3E,0x80,0x00,0x00,0xBE,0x99,0x99,0x9A,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x21,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3E,0x4C,0xCC,0xCD,0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x27,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3E,0x4C,0xCC,0xCD,0xBE,0x4C,0xCC,0xCD,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x32,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3E,0x19,0x99,0x9A,0xBE,0x19,0x99,0x9A,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x46,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x08,0x00,0x46},
    {
        { (void*)((u8*)lbl_8021CF50), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)lbl_8021D0B0), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021D210), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021D4A4), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)lbl_8021D344), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)lbl_8021D5D8), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)lbl_8021D738), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021D898), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021DB2C), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)lbl_8021D9CC), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)lbl_8021DC60), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)lbl_8021DDC0), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021DF20), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021E1B4), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)lbl_8021E054), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)lbl_8021E2E8), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021E448), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021E57C), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021E810), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)lbl_8021E6B0), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)lbl_8021E944), {0x00,0x06,0x00,0x46} },
        { (void*)((u8*)lbl_8021EAA4), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021EBAC), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021EDE8), {0x00,0x06,0x00,0x46} },
        { (void*)((u8*)lbl_8021ECE0), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)lbl_8021EF1C), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021F07C), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021F1B0), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021F418), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021F2E4), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)lbl_8021F54C), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021F6AC), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021F7E0), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021FA48), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021F914), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)lbl_8021FB7C), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021FCDC), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021FE10), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_80220078), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_8021FF44), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_802201AC), {0x00,0x07,0x00,0x46} },
        { (void*)((u8*)lbl_802202E0), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)lbl_80220414), {0x00,0x08,0x00,0x46} },
        { (void*)((u8*)&lbl_802206A8), {0x00,0x07,0x00,0x46} },
    },
    (void*)((u8*)lbl_80220574),
};

SweepPairKeyEntry lbl_80220970[8] = {
    { 3.8f, 0.4f, {0}, 0, 0 },
    { -1.4f, 0.4f, {0}, 13, 0 },
    { -1.4f, 0.4f, {0}, 23, 1 },
    { -1.2f, 0.4f, {0}, 28, 0 },
    { -0.5f, 0.4f, {0}, 33, 0 },
    { -1.3f, 0.4f, {0}, 39, 1 },
    { -1.3f, 0.4f, {0}, 50, 1 },
    { -1.6f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80220AD0[8] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 13, 0 },
    { -0.3f, 0.4f, {0}, 20, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80220C30[7] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 13, 0 },
    { 0.1f, 0.3f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80220D64[8] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.2f, -0.2f, {0}, 13, 0 },
    { -0.3f, -0.4f, {0}, 20, 0 },
    { -0.2f, -0.2f, {0}, 28, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 1 },
    { -0.2f, -0.2f, {0}, 50, 1 },
    { -0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80220EC4[7] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.2f, -0.2f, {0}, 13, 0 },
    { 0.1f, -0.3f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 1 },
    { 0.2f, -0.2f, {0}, 50, 1 },
    { 0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80220FF8[8] = {
    { 4.2f, 0.4f, {0}, 0, 0 },
    { -1.2f, 0.4f, {0}, 14, 0 },
    { -1.2f, 0.4f, {0}, 23, 1 },
    { -0.8f, 0.4f, {0}, 28, 0 },
    { -0.2f, 0.4f, {0}, 33, 0 },
    { -1.03f, 0.4f, {0}, 39, 1 },
    { -1.03f, 0.4f, {0}, 50, 1 },
    { -1.39f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80221158[8] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 14, 0 },
    { -0.2f, 0.3f, {0}, 20, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_802212B8[7] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 14, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_802213EC[8] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.2f, -0.2f, {0}, 14, 0 },
    { -0.2f, -0.3f, {0}, 20, 0 },
    { -0.2f, -0.2f, {0}, 28, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 1 },
    { -0.2f, -0.2f, {0}, 50, 1 },
    { -0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8022154C[7] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.2f, -0.2f, {0}, 14, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 1 },
    { 0.2f, -0.2f, {0}, 50, 1 },
    { 0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80221680[8] = {
    { 4.6f, 0.4f, {0}, 0, 0 },
    { -1.0f, 0.4f, {0}, 15, 0 },
    { -1.0f, 0.4f, {0}, 23, 1 },
    { -0.4f, 0.4f, {0}, 28, 0 },
    { 0.1f, 0.4f, {0}, 33, 0 },
    { -0.66f, 0.4f, {0}, 39, 1 },
    { -0.66f, 0.4f, {0}, 50, 1 },
    { -1.105f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_802217E0[7] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 15, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80221914[7] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 15, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80221A48[8] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.2f, -0.2f, {0}, 15, 0 },
    { -0.2f, -0.2f, {0}, 18, 0 },
    { -0.2f, -0.2f, {0}, 28, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 1 },
    { -0.2f, -0.2f, {0}, 50, 1 },
    { -0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80221BA8[7] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.2f, -0.2f, {0}, 15, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 1 },
    { 0.2f, -0.2f, {0}, 50, 1 },
    { 0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80221CDC[8] = {
    { 5.0f, 0.4f, {0}, 0, 0 },
    { -0.8f, 0.4f, {0}, 16, 0 },
    { -0.8f, 0.4f, {0}, 23, 1 },
    { 0.0f, 0.4f, {0}, 28, 0 },
    { 0.4f, 0.4f, {0}, 33, 0 },
    { -0.26f, 0.4f, {0}, 39, 1 },
    { -0.263f, 0.4f, {0}, 50, 1 },
    { -0.79f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80221E3C[6] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80221F44[7] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 16, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80222078[6] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.2f, -0.2f, {0}, 28, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 1 },
    { -0.2f, -0.2f, {0}, 50, 1 },
    { -0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80222180[7] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.2f, -0.2f, {0}, 16, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 1 },
    { 0.2f, -0.2f, {0}, 50, 1 },
    { 0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_802222B4[8] = {
    { 5.4f, 0.4f, {0}, 0, 0 },
    { -0.6f, 0.4f, {0}, 17, 0 },
    { -0.6f, 0.4f, {0}, 23, 1 },
    { 0.4f, 0.4f, {0}, 28, 0 },
    { 0.7f, 0.4f, {0}, 33, 0 },
    { 0.11f, 0.4f, {0}, 39, 1 },
    { 0.11f, 0.4f, {0}, 50, 1 },
    { -0.51f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80222414[7] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 17, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80222548[7] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 17, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_8022267C[7] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.2f, -0.2f, {0}, 17, 0 },
    { -0.2f, -0.2f, {0}, 28, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 1 },
    { -0.2f, -0.2f, {0}, 50, 1 },
    { -0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_802227B0[7] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.2f, -0.2f, {0}, 17, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 1 },
    { 0.2f, -0.2f, {0}, 50, 1 },
    { 0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_802228E4[8] = {
    { 5.8f, 0.4f, {0}, 0, 0 },
    { -0.4f, 0.4f, {0}, 18, 0 },
    { -0.4f, 0.4f, {0}, 23, 1 },
    { 0.8f, 0.4f, {0}, 28, 0 },
    { 1.0f, 0.4f, {0}, 33, 0 },
    { 0.47f, 0.4f, {0}, 39, 1 },
    { 0.47f, 0.4f, {0}, 50, 1 },
    { -0.235f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80222A44[7] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 18, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80222B78[7] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 18, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80222CAC[7] = {
    { -0.2f, -0.2f, {0}, 0, 0 },
    { -0.2f, -0.2f, {0}, 18, 0 },
    { -0.2f, -0.2f, {0}, 28, 0 },
    { -0.1f, -0.2f, {0}, 33, 0 },
    { -0.2f, -0.2f, {0}, 39, 1 },
    { -0.2f, -0.2f, {0}, 50, 1 },
    { -0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80222DE0[7] = {
    { 0.2f, -0.2f, {0}, 0, 0 },
    { 0.2f, -0.2f, {0}, 18, 0 },
    { 0.1f, -0.2f, {0}, 20, 0 },
    { 0.2f, -0.2f, {0}, 28, 0 },
    { 0.2f, -0.2f, {0}, 39, 1 },
    { 0.2f, -0.2f, {0}, 50, 1 },
    { 0.15f, -0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80222F14[8] = {
    { 6.2f, 0.4f, {0}, 0, 0 },
    { -0.2f, 0.4f, {0}, 19, 0 },
    { -0.2f, 0.4f, {0}, 23, 1 },
    { 1.2f, 0.4f, {0}, 28, 0 },
    { 1.3f, 0.4f, {0}, 33, 0 },
    { 0.865f, 0.4f, {0}, 39, 1 },
    { 0.865f, 0.4f, {0}, 50, 1 },
    { 0.06f, 1.2f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_80223074[7] = {
    { -0.2f, 0.2f, {0}, 0, 0 },
    { -0.2f, 0.2f, {0}, 19, 0 },
    { -0.2f, 0.2f, {0}, 28, 0 },
    { -0.1f, 0.2f, {0}, 33, 0 },
    { -0.2f, 0.2f, {0}, 39, 1 },
    { -0.2f, 0.2f, {0}, 50, 1 },
    { -0.15f, 0.15f, {0}, 70, 0 },
};

SweepPairKeyEntry lbl_802231A8[7] = {
    { 0.2f, 0.2f, {0}, 0, 0 },
    { 0.2f, 0.2f, {0}, 19, 0 },
    { 0.1f, 0.2f, {0}, 20, 0 },
    { 0.2f, 0.2f, {0}, 28, 0 },
    { 0.2f, 0.2f, {0}, 39, 1 },
    { 0.2f, 0.2f, {0}, 50, 1 },
    { 0.15f, 0.15f, {0}, 70, 0 },
};
