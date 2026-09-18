#include <dolphin/types.h>
#include <string.h>
#include <stdio.h>
#include "game/Message.h"
#include "game/PlayUISound.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/ActorManager.h"

/* Pooled sprintf format-string cluster - real bytes confirmed via direct
 * retail DOL read at .sdata2:0x8029EDCC/D0/D4/D8 ("%d\0\0" / "%u\0\0" /
 * "%c\0\0" / "%.3f\0", sizes 3/3/3/5 matching symbols.txt exactly). */
extern const char lbl_8029EDCC[3]; /* "%d" */
extern const char lbl_8029EDD0[3]; /* "%u" */
extern const char lbl_8029EDD4[3]; /* "%c" */
extern const char lbl_8029EDD8[5]; /* "%.3f" */

/* game/GetGlyphTableEntry.c - no dedicated header yet, only local extern
 * declarations exist at each of its (still few) call sites. */
extern u8 *GetGlyphTableEntry(FontAtlasContext *atlas, s32 charCode);

/**
 * @note Address: 0x800BA844
 * @note Size: 0x61C
 * @note Match: 73.5% fuzzy
 *
 * The record's own per-frame "reveal one more character" typewriter step
 * for the resource-load-record manager's text/message job type (see
 * game/fn_800BB594.c's own top comment for the shared manager layout -
 * this function is called as `AdvanceMessageTypewriter(record + 0x10,
 * flags, dt)` once that record's own countdown timer hits 0). `dt` is real per the
 * caller's own confirmed signature but is never actually read anywhere in
 * this function's body - confirmed via full ground-truth disasm (no `f1`
 * use anywhere except a local vararg's OWN `%f`-case float, unrelated to
 * the parameter).
 *
 * `arg0` points at a private, previously-unidentified typewriter/text-box
 * state block (distinct from the outer manager record's own fields the
 * caller reads - none of ITS offsets below are related to that record's
 * +0x30/+0x34/+0x40/etc fields the caller already documents):
 *   +0x10/+0x11: glyph-layout grid width/height (columns/rows)
 *   +0x12/+0x13: current column/row cursor into that grid
 *   +0x14: current row's character capacity (0 means "unset"; a control
 *     code can freeze/toggle it to the current column)
 *   +0x18: per-glyph pixel advance used for row pixel-width accounting
 *   +0x1e: max characters revealed per call (the "processed" budget)
 *   +0x1f: font atlas index, passed to SetFontAtlas every call
 *   +0x20: persistent bitfield flags (bits 0x2/0x200/0x400/0x4000/0x8000
 *     confirmed read/written here; real per-bit meaning beyond the
 *     control-code effects below unconfirmed)
 *   +0x22: mirrors +0x78 on every return (also used as transient control-
 *     code scratch mid-call)
 *   +0x24: row-major array of resolved glyph-table-entry pointers
 *     (rows*cols slots, 4 bytes each - the actual typewriter "reveal
 *     buffer" GetGlyphTableEntry's own results are stored into)
 *   +0x28: a raw, manually-advanced 4-byte-stride vararg cursor consumed
 *     by the %d/%u/%c/%f/%s/%S format codes below (not initialized here)
 *   +0x2c/+0x2e: current/saved read cursor into the active text buffer
 *   +0x30/+0x34: current/saved (one level of nesting) text buffer pointer
 *     - a %-format substitution pushes the current buffer here and swaps
 *     in either +0x84 (an internal sprintf scratch buffer) or a resolved
 *     string pointer; hitting that sub-buffer's own NUL pops back
 *   +0x82: accumulated row pixel width, checked against
 *     (+0x10 columns * +0x18 advance) for line-wrap
 *   +0x84: internal sprintf() scratch destination for the numeric/char
 *     format codes
 *
 * Reads one byte at a time from the active buffer (+0x30) at cursor
 * (+0x2c), advancing it, and dispatches on the byte value:
 *   - 0x00 (NUL): if a saved parent buffer (+0x34) exists, pops back to
 *     it (restoring +0x30/+0x2c from +0x34/+0x2e) and keeps going;
 *     otherwise this is real end-of-message - sets +0x20 bit 0x4000 and
 *     rewinds the cursor by 1 (so it re-hits this same NUL forever) the
 *     first time, or (once already marked, or once the caller's own
 *     `flags & 0xf70` is set) also handles a row/column overflow check
 *     (playing UI sound 0x181 via MaybePlayUISound if +0x12 > +0x14) and
 *     NULLs out +0x30.
 *   - 0x0b: a "wait for the caller's own `flags & 0x340`" gate control
 *     code - stalls (rewinds 1 byte and returns immediately) until that
 *     flag is set, then clears +0x20 bit 0x4000, optionally sets bit 0x2
 *     (if `flags & 0x200`), and does the same +0x12/+0x14 overflow check.
 *   - 0x0d: sets +0x20 bit 0x200, then falls through to the normal glyph
 *     render path below (still rendered as a visible character).
 *   - 0x0e: toggles the row-capacity freeze - if +0x14 is 0, sets it to
 *     the current column (+0x12); otherwise clears it back to 0.
 *   - 0x0f: reads one more control byte and dispatches: 0 stores it
 *     (sign-extended) into +0x22; 1 either continues (if `flags & 0xf70`)
 *     or un-reads both control bytes and stops; 2 clears the whole
 *     +0x24 glyph grid and resets column/row/+0x82 (clearing +0x20 bit
 *     0x200) then stops; 3 skips 2 more bytes then stops; anything else
 *     stops without side effects. "Stops" here means finishing this call
 *     without falling into the normal per-iteration budget accounting
 *     (goes straight to the shared +0x78->+0x22 sync-and-return tail).
 *   - 0x25 ('%'): a printf-style format-code prefix. A second '%' is a
 *     literal escaped percent (rendered as a glyph). Otherwise the next
 *     byte selects one of a real 35-entry (`'S'..'u'`) function-pointer
 *     jump table (jumptable_80250024): 'S' substitutes a raw `char*`
 *     vararg directly as the new active buffer (no formatting); 'd'/'u'/
 *     'c'/'f' sprintf() the next vararg into the +0x84 scratch buffer via
 *     the pooled "%d"/"%u"/"%c"/"%.3f" format strings above and swap it
 *     in; 's' resolves the next vararg through
 *     `ResolveRelOffsetEntry((s32) g_actorManager->eventRecords, arg)`
 *     and swaps in ITS return value directly as the new buffer (some
 *     kind of actor-name/label substitution); any other letter is
 *     unrecognized - the '%' itself is rendered as a literal glyph and
 *     the letter byte is un-read so the next call processes it fresh.
 *   - anything else (0x01-0x0a, 0x0c, and every unrecognized %-letter):
 *     falls into the shared glyph-render path - GetGlyphTableEntry(atlas,
 *     charCode); if it resolves, stores the entry pointer into the
 *     +0x24 grid at [row*cols+col], advances column, and accumulates the
 *     entry's own advance byte (`entry[3]`) into +0x82.
 *
 * After rendering (or skipping) a glyph, checks for line-wrap: unless
 * +0x20 bit 0x200 forces it, wraps only once +0x82 reaches (+0x10 *
 * +0x18); wrapping resets column to +0x14, resets +0x82 to
 * (+0x14 * +0x18), advances the row, and - once the row count overflows
 * +0x11 - shifts the whole +0x24 grid up by one row (memcpy) and clears
 * the new last row (memset). Whether or not a wrap happened, the
 * per-call "processed" iteration budget (bounded by +0x1e) either
 * increments normally, or resets to 0 (effectively granting another full
 * budget) whenever +0x20 bit 0x402 is set or the caller's own
 * `flags & 0x240` is nonzero - i.e. those conditions make this call
 * reveal characters continuously instead of pacing one (or +0x1e) at a
 * time. Every return path syncs +0x22 from +0x78 first, except the two
 * "stop early" exits noted above (real end-of-message, and the 0x0b
 * stall gate), which return directly without that sync.
 *
 * NonMatching (73.5% fuzzy per report.json): a large, mechanical
 * block-for-block transliteration of every branch in the real disasm
 * (including the exact rlwinm bit-clear masks and the real
 * jumptable_80250024 case set) - m2c could not decompile this function at
 * all (its own `bctr` jump-table decode fails without a matching context
 * entry for jumptable_80250024's cross-TU home in sweep_data_8024B138.c),
 * so this was hand-derived directly from ground-truth disasm. Every
 * branch target/callee/relocation is confirmed correct via raw_bytes_match
 * cross-checking against the real disasm; the residual is register
 * allocation (a systematic register-class shift throughout, e.g. self in
 * r24 vs r25) plus a handful of remaining instruction-selection/argument-
 * evaluation-order tie-breaks (e.g. the glyph-grid store uses a plain
 * `add`+`stw` here where retail folds it into one `stwx`) - not chased
 * further given the function's size and this project's own precedent for
 * accepting an honest partial match on a first-cut landing this large.
 */
void AdvanceMessageTypewriter(void *arg0, s32 flags, f32 dt) {
    u8 *self = (u8 *) arg0;
    void *atlas = SetFontAtlas(self[0x1f]);
    s32 flags340 = flags & 0x340;
    s32 flagsF70 = flags & 0xf70;
    s32 flags240 = flags & 0x240;
    s32 flags200 = flags & 0x200;
    s32 processed = 0;
    s32 curChar;

    goto L_800BAE38;

L_800BA880:
    {
        u16 cursor = *(u16 *) (self + 0x2c);
        u8 *buf = *(u8 **) (self + 0x30);
        *(u16 *) (self + 0x2c) = cursor + 1;
        curChar = buf[cursor];
    }
    switch (curChar) {
    case 0xd:
        goto L_800BA9EC;
    case 0xb:
        goto L_800BA97C;
    case 0:
        goto L_800BA8D8;
    case 0x25:
        goto L_800BAB08;
    case 0xf:
        goto L_800BAA20;
    case 0xe:
        goto L_800BA9FC;
    default:
        goto L_800BAD0C;
    }

L_800BA8D8:
    {
        u8 *pending = *(u8 **) (self + 0x34);
        u16 f;

        if (pending != NULL) {
            *(u8 **) (self + 0x30) = pending;
            *(u16 *) (self + 0x2c) = *(u16 *) (self + 0x2e);
            *(u8 **) (self + 0x34) = NULL;
            goto L_800BAE34;
        }

        f = *(u16 *) (self + 0x20);
        if (f & 0x8000) {
            goto L_800BA964;
        }
        if (flagsF70 == 0) {
            *(u16 *) (self + 0x20) = f | 0x4000;
            *(u16 *) (self + 0x2c) -= 1;
            return;
        } else {
            f &= ~0x4000;
            *(u16 *) (self + 0x20) = f;
            if (self[0x12] > self[0x14]) {
                *(u16 *) (self + 0x20) |= 0x200;
            }
            MaybePlayUISound(0x181);
            goto L_800BA964;
        }
    }

L_800BA964:
    *(u16 *) (self + 0x20) &= ~0x2;
    *(void **) (self + 0x30) = NULL;
    return;

L_800BA97C:
    {
        u16 f = *(u16 *) (self + 0x20);
        f &= ~0x2;
        *(u16 *) (self + 0x20) = f;

        if (flags340 == 0) {
            f = *(u16 *) (self + 0x20);
            *(u16 *) (self + 0x20) = f | 0x4000;
            *(u16 *) (self + 0x2c) -= 1;
            return;
        }

        f = *(u16 *) (self + 0x20);
        f &= ~0x4000;
        *(u16 *) (self + 0x20) = f;
        if (flags200 != 0) {
            *(u16 *) (self + 0x20) |= 0x2;
        }
    }
    if (self[0x12] > self[0x14]) {
        *(u16 *) (self + 0x20) |= 0x200;
    }
    goto L_800BAE34;

L_800BA9EC:
    *(u16 *) (self + 0x20) |= 0x200;
    goto L_800BAD0C;

L_800BA9FC:
    if (self[0x14] != 0) {
        self[0x14] = 0;
    } else {
        self[0x14] = self[0x12];
    }
    goto L_800BAE34;

L_800BAA20:
    {
        u16 cursor = *(u16 *) (self + 0x2c);
        u8 *buf = *(u8 **) (self + 0x30);
        s8 subOp;

        *(u16 *) (self + 0x2c) = cursor + 1;
        subOp = (s8) buf[cursor];

        switch (subOp) {
        case 0:
            goto L_800BAA60;
        case 1:
            goto L_800BAA80;
        case 2:
            goto L_800BAAA0;
        case 3:
            goto L_800BAAEC;
        default:
            goto L_800BAE44;
        }
    }

L_800BAA60:
    {
        u16 cursor = *(u16 *) (self + 0x2c);
        u8 *buf = *(u8 **) (self + 0x30);
        *(u16 *) (self + 0x2c) = cursor + 1;
        *(s16 *) (self + 0x22) = (s8) buf[cursor];
    }
    goto L_800BAE44;

L_800BAA80:
    if (flagsF70 == 0) {
        *(u16 *) (self + 0x2c) -= 2;
        goto L_800BAE44;
    } else {
        goto L_800BAE34;
    }

L_800BAAA0:
    memset(self + 0x24, 0, (s32) self[0x10] * self[0x11] * 4);
    self[0x12] = self[0x14];
    self[0x13] = 0;
    *(u16 *) (self + 0x82) = (u16) (self[0x14] * *(s16 *) (self + 0x18));
    *(u16 *) (self + 0x20) &= ~0x200;
    goto L_800BAE44;

L_800BAAEC:
    *(u16 *) (self + 0x2c) += 2;
    goto L_800BAE44;

L_800BAB08:
    {
        u16 cursor = *(u16 *) (self + 0x2c);
        u8 *buf = *(u8 **) (self + 0x30);
        s8 letter = (s8) buf[cursor];
        s32 letterIndex;

        *(u16 *) (self + 0x2c) = cursor + 1;

        if (letter == 0x25) {
            goto L_800BAD0C;
        }

        letterIndex = letter - 0x53;

        if ((u32) letterIndex > 0x22) {
            goto L_800BACE8;
        }

        switch (letterIndex) {
        case 0: /* 'S': raw string-pointer substitution */
        {
            u8 *argp = *(u8 **) (self + 0x28);
            char *arg = *(char **) argp;

            *(u8 **) (self + 0x28) = argp + 4;
            *(u16 *) (self + 0x2e) = *(u16 *) (self + 0x2c);
            *(u8 **) (self + 0x34) = *(u8 **) (self + 0x30);
            *(u16 *) (self + 0x2c) = 0;
            *(u8 **) (self + 0x30) = (u8 *) arg;
            goto L_800BAE34;
        }
        case 0x10: /* 'c' */
        {
            u8 *argp = *(u8 **) (self + 0x28);
            s32 arg = *(s32 *) argp;

            *(u8 **) (self + 0x28) = argp + 4;
            sprintf((char *) (self + 0x84), lbl_8029EDD4, arg);
            *(u16 *) (self + 0x2e) = *(u16 *) (self + 0x2c);
            *(u8 **) (self + 0x34) = *(u8 **) (self + 0x30);
            *(u16 *) (self + 0x2c) = 0;
            *(u8 **) (self + 0x30) = self + 0x84;
            goto L_800BAE34;
        }
        case 0x11: /* 'd' */
        {
            u8 *argp = *(u8 **) (self + 0x28);
            s32 arg = *(s32 *) argp;

            *(u8 **) (self + 0x28) = argp + 4;
            sprintf((char *) (self + 0x84), lbl_8029EDCC, arg);
            *(u16 *) (self + 0x2e) = *(u16 *) (self + 0x2c);
            *(u8 **) (self + 0x34) = *(u8 **) (self + 0x30);
            *(u16 *) (self + 0x2c) = 0;
            *(u8 **) (self + 0x30) = self + 0x84;
            goto L_800BAE34;
        }
        case 0x13: /* 'f' */
        {
            u8 *argp = *(u8 **) (self + 0x28);
            f32 arg = *(f32 *) argp;

            *(u8 **) (self + 0x28) = argp + 4;
            sprintf((char *) (self + 0x84), lbl_8029EDD8, arg);
            *(u16 *) (self + 0x2e) = *(u16 *) (self + 0x2c);
            *(u8 **) (self + 0x34) = *(u8 **) (self + 0x30);
            *(u16 *) (self + 0x2c) = 0;
            *(u8 **) (self + 0x30) = self + 0x84;
            goto L_800BAE34;
        }
        case 0x20: /* 's' */
        {
            u8 *argp = *(u8 **) (self + 0x28);
            s32 arg = *(s32 *) argp;
            u8 *resolved;

            *(u8 **) (self + 0x28) = argp + 4;
            resolved = (u8 *) ResolveRelOffsetEntry((s32) g_actorManager->eventRecords, arg);
            *(u16 *) (self + 0x2e) = *(u16 *) (self + 0x2c);
            *(u8 **) (self + 0x34) = *(u8 **) (self + 0x30);
            *(u16 *) (self + 0x2c) = 0;
            *(u8 **) (self + 0x30) = resolved;
            goto L_800BAE34;
        }
        case 0x22: /* 'u' */
        {
            u8 *argp = *(u8 **) (self + 0x28);
            s32 arg = *(s32 *) argp;

            *(u8 **) (self + 0x28) = argp + 4;
            sprintf((char *) (self + 0x84), lbl_8029EDD0, arg);
            *(u16 *) (self + 0x2e) = *(u16 *) (self + 0x2c);
            *(u8 **) (self + 0x34) = *(u8 **) (self + 0x30);
            *(u16 *) (self + 0x2c) = 0;
            *(u8 **) (self + 0x30) = self + 0x84;
            goto L_800BAE34;
        }
        default:
            goto L_800BACE8;
        }
    }

L_800BACE8:
    goto L_800BAD0C;

L_800BAD0C:
    {
        u8 *entry = GetGlyphTableEntry((FontAtlasContext *) atlas, curChar);

        if (entry != NULL) {
            u8 col = self[0x12];
            u8 row = self[0x13];
            u8 cols = self[0x10];
            void **grid = (void **) (self + 0x24);

            self[0x12] = col + 1;
            grid[row * cols + col] = entry;
            *(u16 *) (self + 0x82) += entry[3];
        }
    }

L_800BAD58:
    if (!(*(u16 *) (self + 0x20) & 0x200)) {
        u8 cols = self[0x10];
        s16 advance = *(s16 *) (self + 0x18);
        u16 accumWidth = *(u16 *) (self + 0x82);

        if (accumWidth < cols * advance) {
            goto L_800BAE1C;
        }
    }

    /* line-wrap */
    {
        u8 rowCap = self[0x14];
        u8 maxRows = self[0x11];
        u8 cols = self[0x10];
        s16 advance = *(s16 *) (self + 0x18);
        u8 row;

        self[0x12] = rowCap;
        *(u16 *) (self + 0x82) = (u16) (rowCap * advance);
        row = self[0x13] + 1;
        self[0x13] = row;

        if (row >= maxRows) {
            self[0x13] = maxRows - 1;
            memcpy(self + 0x24, self + 0x24 + cols * 4, (maxRows - 1) * cols * 4);
            memset(self + 0x24 + (maxRows - 1) * cols * 4, 0, cols * 4);
        }
    }

    *(u16 *) (self + 0x20) &= ~0x200;
    if (!(*(u16 *) (self + 0x20) & 0x402)) {
        goto L_800BAE44;
    }

L_800BAE1C:
    if (*(u16 *) (self + 0x20) & 0x402) {
        goto L_800BAE30;
    }
    if (flags240 == 0) {
        goto L_800BAE34;
    }
L_800BAE30:
    processed = 0;
L_800BAE34:
    processed++;
L_800BAE38:
    if (processed < self[0x1e]) {
        goto L_800BA880;
    }

L_800BAE44:
    *(u16 *) (self + 0x22) = *(u16 *) (self + 0x78);
}
