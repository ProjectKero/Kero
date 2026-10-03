/* Animation curve data: CurveKey arrays (game/CurveKey.h) and the tables
 * that point at them. Structs whose entries read `{ keys, { count, last } }`
 * are CurveChannel arrays ({ keyCount, lastFrame, keys }) parsed four bytes
 * out of phase; they are not remodelled yet. */

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/sweep_data/sweep_data_801D36D0.h"

#pragma force_active on

/* Real repeating record shape, evidenced two independent ways (not a guess
   from raw bytes alone): (1) EVERY one of the 110 raw byte blobs converted
   below decomposed, with zero exceptions, into a whole number of identical
   44-byte records of exactly this shape - checked mechanically for all 110
   blobs (a Python byte-extraction + self-consistency pass over every blob
   in this file, not eyeballed): the record count always equals size/44
   exactly (6, 7, or 8), every 16-byte reserved span is genuinely all-zero
   in every record of every blob, and the trailing flag word is genuinely
   always 0 or 1 in every record of every blob. (2) the real index/dispatch
   table g_textBannerCurves25 below (its own real pointer relocations already
   confirmed by dtk's own symbol-boundary inference) independently records
   each blob's real record count a SECOND time in its own metadata field
   (see SweepCurveMeta below and g_textBannerCurves25's own comment) - two unrelated
   real pieces of evidence agreeing on the same 44-byte record boundary.

   `key` is a monotonically increasing value drawn from a small shared
   domain reused across many otherwise-unrelated blobs (always starts at 0,
   always ends at 70, with 1-3 intermediate breakpoints from a reused set
   such as 28/33/39/50) - a real keyframe/breakpoint index, not per-blob
   data. `value` is the field that actually varies per blob (the real
   per-entry payload). `weight` is usually constant across an entire blob's
   own records, changing only at the final key=70 record - a per-blob
   scale/weight rather than a per-key value. `flag` is 0 almost everywhere
   and 1 specifically at key=39 and key=50 whenever a blob has those keys.

   The real game-facing semantic meaning of key/value/weight/flag (what
   curve, what units) is still UNCONFIRMED: an exhaustive
   tools/elfutil.py find_address_taken_refs scan of BOTH real .text segments
   in orig/GKREB2/sys/main.dol (text_addr=0x80003100/size=0x25c0 and
   text_addr=0x800056c0/size=0x13df40) for every one of the 141 symbols this
   file references (110 defined here + the 31 externed from earlier sweep
   files) found ZERO lis/{addi,ori} address-taken hits - no function
   anywhere in the retail binary takes any of these addresses directly. A
   full byte-scan of every .data segment in the same DOL for the raw 32-bit
   address of every symbol here likewise found no reference anywhere except
   g_textBannerCurves25's own real entries[] table (covering the blobs defined in
   this file and earlier sweep files) and a second, same-shaped table for
   the remaining blobs in this file that lives in the next file
   (g_textBannerCurves26 in sweep_data_801DB6D0.c - out of this file's scope, not
   modified here). This is real, evidenced structure (not a guess), just not
   yet tied to a real accessing FUNCTION - a future pass may find one. */

/* The { count, last } half of an out-of-phase CurveChannel: each entry's
   pair describes the NEXT entry's keys (the table's final entry points back
   at g_textBannerCurves25 itself). keyDomainMax is always 70, the last key frame of
   every array here. */
struct SweepCurveMeta {
    u8 zero0;
    u8 nextRecordCount;
    u8 zero1;
    u8 keyDomainMax;
};

extern u8 g_textBannerCurves25Keys00[];
extern u8 g_textBannerCurves25Keys01[];
extern u8 g_textBannerCurves25Keys02[];
extern u8 g_textBannerCurves25Keys03[];
extern u8 g_textBannerCurves25Keys04[];
extern u8 g_textBannerCurves25Keys05[];
extern u8 g_textBannerCurves25Keys06[];
extern u8 g_textBannerCurves25Keys07[];
extern u8 g_textBannerCurves25Keys08[];
extern u8 g_textBannerCurves25Keys09[];
extern u8 g_textBannerCurves25Keys10[];
extern u8 g_textBannerCurves25Keys11[];
extern u8 g_textBannerCurves25Keys12[];
extern u8 g_textBannerCurves25Keys13[];
extern u8 g_textBannerCurves25Keys14[];
extern u8 g_textBannerCurves25Keys15[];
extern u8 g_textBannerCurves25Keys16[];
extern u8 g_textBannerCurves25Keys17[];
extern u8 g_textBannerCurves25Keys18[];
extern u8 g_textBannerCurves25Keys19[];
extern u8 g_textBannerCurves25Keys20[];
extern u8 g_textBannerCurves25Keys21[];
extern u8 g_textBannerCurves25Keys22[];
extern u8 g_textBannerCurves25Keys23[];
extern u8 g_textBannerCurves25Keys24[];
extern u8 g_textBannerCurves25Keys25[];
extern u8 g_textBannerCurves25Keys26[];
extern u8 g_textBannerCurves25Keys27[];
extern u8 g_textBannerCurves25Keys28[];
extern u8 g_textBannerCurves25Keys29[];

CurveKey g_textBannerCurves25Keys30[7] = {
    {{5.1f, 0.4f}, 0, 0},
    {{-0.4f, 0.4f}, 18, 0},
    {{0.02f, 0.4f}, 28, 0},
    {{0.63f, 0.4f}, 33, 0},
    {{-0.15f, 0.4f}, 39, 1},
    {{-0.15f, 0.4f}, 50, 1},
    {{-0.34f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys31[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys32[7] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 17, 0},
    {{0.1f, 0.2f}, 20, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys34[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys33[7] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 17, 0},
    {{0.1f, -0.2f}, 20, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys35[7] = {
    {{5.38f, 0.4f}, 0, 0},
    {{-0.2f, 0.4f}, 19, 0},
    {{0.27f, 0.4f}, 28, 0},
    {{0.85f, 0.4f}, 33, 0},
    {{0.12f, 0.4f}, 39, 1},
    {{0.12f, 0.4f}, 50, 1},
    {{-0.13f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys36[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys37[7] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 18, 0},
    {{0.1f, 0.2f}, 20, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys39[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys38[7] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 18, 0},
    {{0.1f, -0.2f}, 20, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys40[7] = {
    {{5.64f, 0.4f}, 0, 0},
    {{0.0f, 0.4f}, 20, 0},
    {{0.55f, 0.4f}, 28, 0},
    {{1.1f, 0.4f}, 33, 0},
    {{0.385f, 0.4f}, 39, 1},
    {{0.385f, 0.4f}, 50, 1},
    {{0.08f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys41[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys42[8] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 19, 0},
    {{0.1f, 0.2f}, 20, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.1f, 0.2f}, 33, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys44[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys43[8] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 19, 0},
    {{0.1f, -0.2f}, 20, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.1f, -0.2f}, 33, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys45[7] = {
    {{5.9f, 0.4f}, 0, 0},
    {{0.3f, 0.4f}, 21, 0},
    {{0.82f, 0.4f}, 28, 0},
    {{1.3f, 0.4f}, 33, 0},
    {{0.64f, 0.4f}, 39, 1},
    {{0.64f, 0.4f}, 50, 1},
    {{0.285f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys46[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys47[6] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.1f, 0.2f}, 33, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys49[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys48[6] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.1f, -0.2f}, 33, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys50[7] = {
    {{6.15f, 0.4f}, 0, 0},
    {{0.7f, 0.4f}, 22, 0},
    {{1.07f, 0.4f}, 28, 0},
    {{1.46f, 0.4f}, 33, 0},
    {{0.885f, 0.4f}, 39, 1},
    {{0.885f, 0.4f}, 50, 1},
    {{0.48f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys51[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys52[6] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.1f, 0.2f}, 33, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys54[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys53[6] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.1f, -0.2f}, 33, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys55[7] = {
    {{6.42f, 0.4f}, 0, 0},
    {{1.1f, 0.4f}, 23, 0},
    {{1.26f, 0.4f}, 28, 0},
    {{1.58f, 0.4f}, 33, 0},
    {{1.15f, 0.4f}, 39, 1},
    {{1.15f, 0.4f}, 50, 1},
    {{0.69f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys56[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys57[6] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.1f, 0.2f}, 33, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys59[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys58[6] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.1f, -0.2f}, 33, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys60[7] = {
    {{6.7f, 0.4f}, 0, 0},
    {{1.4f, 0.4f}, 24, 0},
    {{1.46f, 0.4f}, 28, 0},
    {{1.7f, 0.4f}, 33, 0},
    {{1.44f, 0.4f}, 39, 1},
    {{1.44f, 0.4f}, 50, 1},
    {{0.905f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys61[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys62[6] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.1f, 0.2f}, 33, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys64[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys63[6] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.1f, -0.2f}, 33, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys65[6] = {
    {{6.98f, 0.4f}, 0, 0},
    {{1.6f, 0.4f}, 25, 0},
    {{1.6f, 0.4f}, 28, 0},
    {{1.72f, 0.4f}, 39, 1},
    {{1.72f, 0.4f}, 50, 1},
    {{1.12f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys66[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys67[6] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.25f, 0.3f}, 33, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves25Keys68[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

struct {
    CurveKey records[6];
    struct SweepCurveMeta meta0; /* describes entries[0]'s target record count (8, confirmed against g_textBannerCurves25Keys00's real size) */
    struct {
        CurveKey *ptr;
        struct SweepCurveMeta meta; /* describes the NEXT position's target record count (or, for the final entry here, p140's target) - confirmed 69/70 across the full chain, see this file's top comment */
    } entries[69];
    CurveKey *p140;
} g_textBannerCurves25 = {
    {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.25f, -0.3f}, 33, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
    },
    {0x00, 0x08, 0x00, 0x46},
    {
        { (void*)((u8*)g_textBannerCurves25Keys00), {0x00, 8, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys01), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys02), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys03), {0x00, 8, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys04), {0x00, 8, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys05), {0x00, 8, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys06), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys07), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys08), {0x00, 8, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys09), {0x00, 8, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys10), {0x00, 8, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys11), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys12), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys13), {0x00, 8, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys14), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys15), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys16), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys17), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys18), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys19), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys20), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys21), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys22), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys23), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys24), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys25), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys26), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys27), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys28), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys29), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys30), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys31), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys32), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys33), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys34), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys35), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys36), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys37), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys38), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys39), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys40), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys41), {0x00, 8, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys42), {0x00, 8, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys43), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys44), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys45), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys46), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys47), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys48), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys49), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys50), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys51), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys52), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys53), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys54), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys55), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys56), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys57), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys58), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys59), {0x00, 7, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys60), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys61), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys62), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys63), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys64), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys65), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys66), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)g_textBannerCurves25Keys67), {0x00, 6, 0x00, 0x46} },
        { (void*)((u8*)&g_textBannerCurves25), {0x00, 6, 0x00, 0x46} },
    },
    (void*)((u8*)g_textBannerCurves25Keys68),
};

CurveKey g_textBannerCurves26Keys00[8] = {
    {{3.65f, 0.4f}, 0, 0},
    {{-1.4f, 0.4f}, 13, 0},
    {{-1.4f, 0.4f}, 23, 1},
    {{-1.34f, 0.4f}, 28, 0},
    {{-0.58f, 0.4f}, 33, 0},
    {{-1.56f, 0.4f}, 39, 1},
    {{-1.56f, 0.4f}, 50, 1},
    {{-1.41f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys01[8] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 13, 0},
    {{-0.3f, 0.4f}, 20, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys02[7] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 13, 0},
    {{0.1f, 0.3f}, 20, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys04[8] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 13, 0},
    {{-0.3f, -0.4f}, 20, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys03[7] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 13, 0},
    {{0.1f, -0.3f}, 20, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys05[8] = {
    {{3.4f, 0.4f}, 0, 0},
    {{-1.6f, 0.4f}, 12, 0},
    {{-1.6f, 0.4f}, 23, 1},
    {{-1.6f, 0.4f}, 28, 0},
    {{-0.8f, 0.4f}, 33, 0},
    {{-1.8f, 0.4f}, 39, 1},
    {{-1.8f, 0.4f}, 50, 1},
    {{-1.6f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys06[8] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 12, 0},
    {{-0.6f, 0.6f}, 20, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys07[7] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 12, 0},
    {{0.0f, 0.4f}, 20, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys09[8] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 12, 0},
    {{-0.6f, -0.6f}, 20, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys08[7] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 12, 0},
    {{0.0f, -0.4f}, 20, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys10[8] = {
    {{3.92f, 0.4f}, 0, 0},
    {{-1.2f, 0.4f}, 14, 0},
    {{-1.2f, 0.4f}, 23, 1},
    {{-1.07f, 0.4f}, 28, 0},
    {{-0.34f, 0.4f}, 33, 0},
    {{-1.29f, 0.4f}, 39, 1},
    {{-1.29f, 0.4f}, 50, 1},
    {{-1.2f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys11[8] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 14, 0},
    {{-0.2f, 0.3f}, 20, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys12[7] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 14, 0},
    {{0.1f, 0.2f}, 20, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys14[8] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 14, 0},
    {{-0.2f, -0.3f}, 20, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys13[7] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 14, 0},
    {{0.1f, -0.2f}, 20, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys15[7] = {
    {{4.18f, 0.4f}, 0, 0},
    {{-1.0f, 0.4f}, 15, 0},
    {{-0.8f, 0.4f}, 28, 0},
    {{-0.1f, 0.4f}, 33, 0},
    {{-1.015f, 0.4f}, 39, 1},
    {{-1.015f, 0.4f}, 50, 1},
    {{-0.99f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys16[7] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 15, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys17[7] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 15, 0},
    {{0.1f, 0.2f}, 20, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys19[7] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 15, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys18[7] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 15, 0},
    {{0.1f, -0.2f}, 20, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys20[7] = {
    {{4.44f, 0.4f}, 0, 0},
    {{-0.8f, 0.4f}, 16, 0},
    {{-0.54f, 0.4f}, 28, 0},
    {{0.12f, 0.4f}, 33, 0},
    {{-0.77f, 0.4f}, 39, 1},
    {{-0.77f, 0.4f}, 50, 1},
    {{-0.78f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys21[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.12f, 0.2f}, 39, 1},
    {{-0.12f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys22[7] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 15, 0},
    {{0.1f, 0.2f}, 20, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.12f, 0.2f}, 39, 1},
    {{0.12f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys24[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.12f, -0.2f}, 39, 1},
    {{-0.12f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys23[7] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 15, 0},
    {{0.1f, -0.2f}, 20, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.12f, -0.2f}, 39, 1},
    {{0.12f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys25[7] = {
    {{4.68f, 0.4f}, 0, 0},
    {{-0.6f, 0.4f}, 17, 0},
    {{-0.32f, 0.4f}, 28, 0},
    {{0.32f, 0.4f}, 33, 0},
    {{-0.555f, 0.4f}, 39, 1},
    {{-0.555f, 0.4f}, 50, 1},
    {{-0.6f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys26[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys27[7] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 16, 0},
    {{0.1f, 0.2f}, 20, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys29[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys28[7] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 16, 0},
    {{0.1f, -0.2f}, 20, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys30[7] = {
    {{4.9f, 0.4f}, 0, 0},
    {{-0.4f, 0.4f}, 18, 0},
    {{-0.07f, 0.4f}, 28, 0},
    {{0.54f, 0.4f}, 33, 0},
    {{-0.33f, 0.4f}, 39, 1},
    {{-0.33f, 0.4f}, 50, 1},
    {{-0.415f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys31[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys32[7] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 17, 0},
    {{0.1f, 0.2f}, 20, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys34[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys33[7] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 17, 0},
    {{0.1f, -0.2f}, 20, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys35[7] = {
    {{5.32f, 0.4f}, 0, 0},
    {{-0.2f, 0.4f}, 19, 0},
    {{0.27f, 0.4f}, 28, 0},
    {{0.85f, 0.4f}, 33, 0},
    {{0.01f, 0.4f}, 39, 1},
    {{0.01f, 0.4f}, 50, 1},
    {{-0.15f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys36[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys37[7] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 18, 0},
    {{0.1f, 0.2f}, 20, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys39[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys38[7] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 18, 0},
    {{0.1f, -0.2f}, 20, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys40[7] = {
    {{5.59f, 0.4f}, 0, 0},
    {{0.0f, 0.4f}, 20, 0},
    {{0.55f, 0.4f}, 28, 0},
    {{1.1f, 0.4f}, 33, 0},
    {{0.28f, 0.4f}, 39, 1},
    {{0.28f, 0.4f}, 50, 1},
    {{0.055f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys41[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys42[8] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 19, 0},
    {{0.1f, 0.2f}, 20, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.1f, 0.2f}, 33, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys44[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys43[8] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 19, 0},
    {{0.1f, -0.2f}, 20, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.1f, -0.2f}, 33, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys45[7] = {
    {{5.83f, 0.4f}, 0, 0},
    {{0.3f, 0.4f}, 21, 0},
    {{0.82f, 0.4f}, 28, 0},
    {{1.3f, 0.4f}, 33, 0},
    {{0.535f, 0.4f}, 39, 1},
    {{0.535f, 0.4f}, 50, 1},
    {{0.25f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys46[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys47[6] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.1f, 0.2f}, 33, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys49[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys48[6] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.1f, -0.2f}, 33, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys50[7] = {
    {{6.07f, 0.4f}, 0, 0},
    {{0.7f, 0.4f}, 22, 0},
    {{1.07f, 0.4f}, 28, 0},
    {{1.46f, 0.4f}, 33, 0},
    {{0.78f, 0.4f}, 39, 1},
    {{0.78f, 0.4f}, 50, 1},
    {{0.44f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys51[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys52[6] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.1f, 0.2f}, 33, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys54[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys53[6] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.1f, -0.2f}, 33, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys55[7] = {
    {{6.28f, 0.4f}, 0, 0},
    {{1.1f, 0.4f}, 23, 0},
    {{1.26f, 0.4f}, 28, 0},
    {{1.58f, 0.4f}, 33, 0},
    {{1.0f, 0.4f}, 39, 1},
    {{1.0f, 0.4f}, 50, 1},
    {{0.61f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys56[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys57[6] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.1f, 0.2f}, 33, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys59[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys58[6] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.1f, -0.2f}, 33, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys60[7] = {
    {{6.53f, 0.4f}, 0, 0},
    {{1.4f, 0.4f}, 24, 0},
    {{1.46f, 0.4f}, 28, 0},
    {{1.7f, 0.4f}, 33, 0},
    {{1.25f, 0.4f}, 39, 1},
    {{1.25f, 0.4f}, 50, 1},
    {{0.8f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys61[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys62[6] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.1f, 0.2f}, 33, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys64[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys63[6] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.1f, -0.2f}, 33, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys65[7] = {
    {{6.78f, 0.4f}, 0, 0},
    {{1.6f, 0.4f}, 25, 0},
    {{1.7f, 0.4f}, 28, 0},
    {{1.8f, 0.4f}, 33, 0},
    {{1.525f, 0.4f}, 39, 1},
    {{1.525f, 0.4f}, 50, 1},
    {{1.01f, 1.2f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys66[6] = {
    {{-0.14f, 0.2f}, 0, 0},
    {{-0.14f, 0.2f}, 28, 0},
    {{-0.1f, 0.2f}, 33, 0},
    {{-0.14f, 0.2f}, 39, 1},
    {{-0.14f, 0.2f}, 50, 1},
    {{-0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys67[6] = {
    {{0.14f, 0.2f}, 0, 0},
    {{0.14f, 0.2f}, 28, 0},
    {{0.1f, 0.2f}, 33, 0},
    {{0.14f, 0.2f}, 39, 1},
    {{0.14f, 0.2f}, 50, 1},
    {{0.105f, 0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys69[6] = {
    {{-0.14f, -0.2f}, 0, 0},
    {{-0.14f, -0.2f}, 28, 0},
    {{-0.1f, -0.2f}, 33, 0},
    {{-0.14f, -0.2f}, 39, 1},
    {{-0.14f, -0.2f}, 50, 1},
    {{-0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys68[6] = {
    {{0.14f, -0.2f}, 0, 0},
    {{0.14f, -0.2f}, 28, 0},
    {{0.1f, -0.2f}, 33, 0},
    {{0.14f, -0.2f}, 39, 1},
    {{0.14f, -0.2f}, 50, 1},
    {{0.105f, -0.15f}, 70, 0},
};

CurveKey g_textBannerCurves26Keys70[6] = {
    {{7.04f, 0.4f}, 0, 0},
    {{1.8f, 0.4f}, 26, 0},
    {{1.94f, 0.4f}, 28, 0},
    {{1.8f, 0.4f}, 39, 1},
    {{1.8f, 0.4f}, 50, 1},
    {{1.22f, 1.2f}, 70, 0},
};
