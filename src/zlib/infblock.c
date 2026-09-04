/* infblock.c -- interpret and process block types to last block
 * Copyright (C) 1995-1998 Mark Adler
 * For conditions of distribution and use, see copyright notice in zlib.h
 */

/* Real, verbatim zlib 1.1.3 infblock.c source, WIRED UP to confirmed
 * retail addresses. Functions are laid out below in RETAIL ADDRESS ORDER
 * (inflate_blocks_free, inflate_blocks, inflate_blocks_new,
 * inflate_blocks_reset) rather than upstream infblock.c's own top-to-
 * bottom order (reset, new, blocks, free, set_dictionary, sync_point) -
 * this is intentional and load-bearing, not a style choice.
 *
 * Real, confirmed-via-disasm evidence for why: inflate_blocks_free
 * (0x8013DB84) and inflate_blocks_new (0x8013EA30) both fully INLINE
 * inflate_blocks_reset's entire body in place (verified: neither contains
 * a `bl` to 0x8013EBD0 anywhere in their compiled bytes - every field
 * touched by inflate_blocks_reset's own logic, including its
 * `inflate_codes_free` call in the mode==CODES branch, is reproduced
 * in-line instead). MWCC's automatic inliner (`-inline auto`) can only
 * do this when the callee's real body is visible within the SAME
 * translation unit as the call site - so for retail's actual build to
 * have inlined inflate_blocks_reset at these 2 call sites, its
 * definition must have been compiled together with inflate_blocks_free/
 * inflate_blocks_new in one TU, i.e. these functions were NOT 4 separate
 * per-function compiles here. This file reproduces that by literally
 * putting all 4 real bodies in one C file/Object. Same-TU alone was NOT
 * sufficient though: with the project-wide default `-inline auto`, MWCC
 * still emitted real `bl`s here (it only auto-inlines calls to functions
 * already PARSED earlier in the file, and inflate_blocks_reset is defined
 * last, matching retail's own address order). This Object uses
 * `-inline deferred,auto` instead (already precedented in this project's
 * own MSL cflags) - "deferred" makes MWCC consider inlining decisions
 * across the WHOLE translation unit rather than only already-seen
 * functions, which is what actually closed inflate_blocks_free/
 * inflate_blocks_new/inflate_blocks_reset to TRUE 100% raw-byte-identical
 * (`-inline all` alone, tried first, did not help).
 *
 * IMPORTANT COUNTEREXAMPLE, also confirmed via direct disasm, that
 * narrows this finding rather than broadening it: inflateInit_
 * (0x8013C9AC, src/zlib/inflate.c) does NOT inline inflate_blocks_reset
 * - it makes a real `bl 0x8013ebd0` to it (confirmed: inflateInit_'s own
 * disasm shows 3 real `bl`s, to inflate_blocks_new/inflate_blocks_free/
 * inflate_blocks_reset, none inlined). The prior investigation's
 * "inflateInit_ inlines inflate_blocks_reset, therefore this whole
 * cluster (inflate.c+infblock.c+infcodes.c+inftrees.c+infutil.c+
 * inffast.c+zutil.c) was one big retail unity-build TU" conclusion does
 * NOT hold up: what inflateInit_ actually inlines is its own same-file
 * `inflateReset`/`inflateEnd` helpers (ordinary same-file inlining,
 * nothing cross-TU), whose OWN un-inlined tail then makes a perfectly
 * ordinary real `bl` to the separately-compiled inflate_blocks_reset -
 * exactly what today's separate-Object approach for inflate.c already
 * produces (confirmed: inflateInit_ is already 100% fuzzy-matched
 * against retail with all 3 of those bl targets correct, no combined-TU
 * needed there). So the real, narrow scope of the "combined TU" fix is
 * just these 4 infblock.c functions, not the whole inflate cluster -
 * inflate.c/adler32.c correctly remain their own separate Objects.
 *
 * inflate_blocks itself (0x8013DC7C) does NOT need this treatment - every
 * one of its own callees (inflate_codes_new/inflate_codes/
 * inflate_codes_free/inflate_trees_fixed/inflate_trees_bits/
 * inflate_trees_dynamic/inflate_flush) is called via a real confirmed
 * `bl`, never inlined. It's included in this same file/Object purely
 * because splits.txt/decomp-toolkit require one Object's claimed range to
 * be contiguous, and it sits directly between inflate_blocks_free and
 * inflate_blocks_new in retail's real address layout.
 */

#include "zlib/zutil.h"
#include "zlib/infblock.h"
#include "zlib/inftrees.h"
#include "zlib/infcodes.h"
#include "zlib/infutil.h"

struct inflate_codes_state {int dummy;}; /* for buggy compilers */

/* simplify the use of the inflate_huft type with some defines */
#define exop word.what.Exop
#define bits word.what.Bits

/* Table for deflate from PKZIP's appnote.txt. */
local const uInt border[] = { /* Order of the bit length code lengths */
        16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};

/*
   Notes beyond the 1.93a appnote.txt:

   1. Distance pointers never point before the beginning of the output
      stream.
   2. Distance pointers can point back across blocks, up to 32k away.
   3. There is an implied maximum of 7 bits for the bit length table and
      15 bits for the actual data.
   4. If only one code exists, then it is encoded using one bit.  (Zero
      would be more efficient, but perhaps a little confusing.)  If two
      codes exist, they are coded using one bit each (0 and 1).
   5. There is no way of sending zero distance codes--a dummy must be
      sent if there are none.  (History: a pre 2.0 version of PKZIP would
      store blocks with no distance codes, but this was discovered to be
      too harsh a criterion.)  Valid only for 1.93a.  2.04c does allow
      zero distance codes, which is sent as one code of zero bits in
      length.
   6. There are up to 286 literal/length codes.  Code 256 represents the
      end-of-block.  Note however that the static length tree defines
      288 codes just to fill out the Huffman codes.  Codes 286 and 287
      cannot be used though, since there is no length base or extra bits
      defined for them.  Similarily, there are up to 30 distance codes.
      However, static trees define 32 codes (all 5 bits) to fill out the
      Huffman codes, but the last two had better not show up in the data.
   7. Unzip can check dynamic Huffman blocks for complete code sets.
      The exception is that a single code would not be complete (see #4).
   8. The five bits following the block type is really the number of
      literal codes sent minus 257.
   9. Length codes 8,16,16 are interpreted as 13 length codes of 8 bits
      (1+6+6).  Therefore, to output three times the length, you output
      three codes (1+1+1), whereas to output four times the same length,
      you only need two codes (1+3).  Hmm.
  10. In the tree reconstruction algorithm, Code = Code + Increment
      only if BitLength(i) is not zero.  (Pretty obvious.)
  11. Correction: 4 Bits: # of Bit Length codes - 4     (4 - 19)
  12. Note: length code 284 can represent 227-258, but length code 285
      really is 258.  The last length deserves its own, short code
      since it gets used a lot in very redundant files.  The length
      258 is special since 258 - 3 (the min match length) is 255.
  13. The literal/length and distance code bit lengths are read as a
      single stream of lengths.  It is possible (and advantageous) for
      a repeat code (16, 17, or 18) to go across the boundary between
      the two sets of lengths.
 */


/**
 * @note Address: 0x8013DB84
 * @note Size: 0xF8
 *
 * Real zlib 1.1.3 inflate_blocks_free - see this file's own top comment
 * for why its `inflate_blocks_reset(s, z, Z_NULL);` call below is fully
 * inlined by MWCC rather than a real `bl`, confirmed via disasm. TRUE
 * 100% (raw-byte verified) - was previously a hand-modeled raw-offset-
 * cast reimplementation of this same real function, kept under the name
 * "MaybeReleaseQueueChannel"/`inflate_blocks_free` in game/AllocQueueNode.c;
 * this is that identity's real verbatim source, moved here alongside
 * inflate_blocks_reset so the compiler can genuinely reproduce the
 * inlining instead of it being hand-simulated.
 */
int inflate_blocks_free(s, z)
inflate_blocks_statef *s;
z_streamp z;
{
  inflate_blocks_reset(s, z, Z_NULL);
  ZFREE(z, s->window);
  ZFREE(z, s->hufts);
  ZFREE(z, s);
  Tracev((stderr, "inflate:   blocks freed\n"));
  return Z_OK;
}


/**
 * @note Address: 0x8013DC7C
 * @note Size: 0xDB4
 *
 * Real zlib 1.1.3 inflate_blocks - the main per-block decompression state
 * machine. Every callee (inflate_codes_new/inflate_codes/
 * inflate_codes_free/inflate_trees_fixed/inflate_trees_bits/
 * inflate_trees_dynamic/inflate_flush) is a real confirmed `bl` (not
 * inlined) - addresses cross-checked directly against retail disasm at
 * every one of this function's own call sites: inflate_trees_fixed
 * 0x8013BBBC, inflate_codes_new 0x8013DB00 (src/zlib/infcodes.c),
 * inflate_trees_bits 0x8013BDB8, inflate_trees_dynamic 0x8013BBEC,
 * inflate_codes 0x8013D1CC (src/zlib/infcodes.c), inflate_flush
 * 0x8013EC98, inflate_codes_free 0x8013D198 (src/zlib/infcodes.c) - all
 * renamed to their real zlib names in symbols.txt. NonMatching: real
 * logic is a verbatim port (raw_bytes_match's only complaints are
 * relocation-name mismatches, zero raw instruction-byte differences), but
 * retail's own literal pool visibly GROUPS the local `border[]` const
 * array into the SAME base-pointer-relative blob as this function's
 * several `z->msg = "..."` message-string literals (one shared base
 * register, border at +0, strings at other offsets from it) - a fresh
 * per-file compile instead gives border its own separate anonymous
 * symbol/base register. Same underlying MWCC-anonymous-literal-pool class
 * of gap as zlib/inflate.c's own documented residual, just a deeper
 * instance of it (pool GROUPING, not just naming) - very likely reflects
 * retail's original build batching more than one translation unit through
 * a single compiler invocation (letting the compiler's own pool span
 * files), which decomp-toolkit's always-one-file-per-invocation build
 * can't reproduce. Not a logic/codegen bug, and (per inflate.c's own
 * already-documented attempt) not something a splits.txt data-range claim
 * can force.
 */
int inflate_blocks(s, z, r)
inflate_blocks_statef *s;
z_streamp z;
int r;
{
  uInt t;               /* temporary storage */
  uLong b;              /* bit buffer */
  uInt k;               /* bits in bit buffer */
  Bytef *p;             /* input data pointer */
  uInt n;               /* bytes available there */
  Bytef *q;             /* output window write pointer */
  uInt m;               /* bytes to end of window or read pointer */

  /* copy input/output information to locals (UPDATE macro restores) */
  LOAD

  /* process input based on current state */
  while (1) switch (s->mode)
  {
    case TYPE:
      NEEDBITS(3)
      t = (uInt)b & 7;
      s->last = t & 1;
      switch (t >> 1)
      {
        case 0:                         /* stored */
          Tracev((stderr, "inflate:     stored block%s\n",
                 s->last ? " (last)" : ""));
          DUMPBITS(3)
          t = k & 7;                    /* go to byte boundary */
          DUMPBITS(t)
          s->mode = LENS;               /* get length of stored block */
          break;
        case 1:                         /* fixed */
          Tracev((stderr, "inflate:     fixed codes block%s\n",
                 s->last ? " (last)" : ""));
          {
            uInt bl, bd;
            inflate_huft *tl, *td;

            inflate_trees_fixed(&bl, &bd, &tl, &td, z);
            s->sub.decode.codes = inflate_codes_new(bl, bd, tl, td, z);
            if (s->sub.decode.codes == Z_NULL)
            {
              r = Z_MEM_ERROR;
              LEAVE
            }
          }
          DUMPBITS(3)
          s->mode = CODES;
          break;
        case 2:                         /* dynamic */
          Tracev((stderr, "inflate:     dynamic codes block%s\n",
                 s->last ? " (last)" : ""));
          DUMPBITS(3)
          s->mode = TABLE;
          break;
        case 3:                         /* illegal */
          DUMPBITS(3)
          s->mode = BAD;
          z->msg = (char*)"invalid block type";
          r = Z_DATA_ERROR;
          LEAVE
      }
      break;
    case LENS:
      NEEDBITS(32)
      if ((((~b) >> 16) & 0xffff) != (b & 0xffff))
      {
        s->mode = BAD;
        z->msg = (char*)"invalid stored block lengths";
        r = Z_DATA_ERROR;
        LEAVE
      }
      s->sub.left = (uInt)b & 0xffff;
      b = k = 0;                      /* dump bits */
      Tracev((stderr, "inflate:       stored length %u\n", s->sub.left));
      s->mode = s->sub.left ? STORED : (s->last ? DRY : TYPE);
      break;
    case STORED:
      if (n == 0)
        LEAVE
      NEEDOUT
      t = s->sub.left;
      if (t > n) t = n;
      if (t > m) t = m;
      zmemcpy(q, p, t);
      p += t;  n -= t;
      q += t;  m -= t;
      if ((s->sub.left -= t) != 0)
        break;
      Tracev((stderr, "inflate:       stored end, %lu total out\n",
              z->total_out + (q >= s->read ? q - s->read :
              (s->end - s->read) + (q - s->window))));
      s->mode = s->last ? DRY : TYPE;
      break;
    case TABLE:
      NEEDBITS(14)
      s->sub.trees.table = t = (uInt)b & 0x3fff;
#ifndef PKZIP_BUG_WORKAROUND
      if ((t & 0x1f) > 29 || ((t >> 5) & 0x1f) > 29)
      {
        s->mode = BAD;
        z->msg = (char*)"too many length or distance symbols";
        r = Z_DATA_ERROR;
        LEAVE
      }
#endif
      t = 258 + (t & 0x1f) + ((t >> 5) & 0x1f);
      if ((s->sub.trees.blens = (uIntf*)ZALLOC(z, t, sizeof(uInt))) == Z_NULL)
      {
        r = Z_MEM_ERROR;
        LEAVE
      }
      DUMPBITS(14)
      s->sub.trees.index = 0;
      Tracev((stderr, "inflate:       table sizes ok\n"));
      s->mode = BTREE;
    case BTREE:
      while (s->sub.trees.index < 4 + (s->sub.trees.table >> 10))
      {
        NEEDBITS(3)
        s->sub.trees.blens[border[s->sub.trees.index++]] = (uInt)b & 7;
        DUMPBITS(3)
      }
      while (s->sub.trees.index < 19)
        s->sub.trees.blens[border[s->sub.trees.index++]] = 0;
      s->sub.trees.bb = 7;
      t = inflate_trees_bits(s->sub.trees.blens, &s->sub.trees.bb,
                             &s->sub.trees.tb, s->hufts, z);
      if (t != Z_OK)
      {
        ZFREE(z, s->sub.trees.blens);
        r = t;
        if (r == Z_DATA_ERROR)
          s->mode = BAD;
        LEAVE
      }
      s->sub.trees.index = 0;
      Tracev((stderr, "inflate:       bits tree ok\n"));
      s->mode = DTREE;
    case DTREE:
      while (t = s->sub.trees.table,
             s->sub.trees.index < 258 + (t & 0x1f) + ((t >> 5) & 0x1f))
      {
        inflate_huft *h;
        uInt i, j, c;

        t = s->sub.trees.bb;
        NEEDBITS(t)
        h = s->sub.trees.tb + ((uInt)b & inflate_mask[t]);
        t = h->bits;
        c = h->base;
        if (c < 16)
        {
          DUMPBITS(t)
          s->sub.trees.blens[s->sub.trees.index++] = c;
        }
        else /* c == 16..18 */
        {
          i = c == 18 ? 7 : c - 14;
          j = c == 18 ? 11 : 3;
          NEEDBITS(t + i)
          DUMPBITS(t)
          j += (uInt)b & inflate_mask[i];
          DUMPBITS(i)
          i = s->sub.trees.index;
          t = s->sub.trees.table;
          if (i + j > 258 + (t & 0x1f) + ((t >> 5) & 0x1f) ||
              (c == 16 && i < 1))
          {
            ZFREE(z, s->sub.trees.blens);
            s->mode = BAD;
            z->msg = (char*)"invalid bit length repeat";
            r = Z_DATA_ERROR;
            LEAVE
          }
          c = c == 16 ? s->sub.trees.blens[i - 1] : 0;
          do {
            s->sub.trees.blens[i++] = c;
          } while (--j);
          s->sub.trees.index = i;
        }
      }
      s->sub.trees.tb = Z_NULL;
      {
        uInt bl, bd;
        inflate_huft *tl, *td;
        inflate_codes_statef *c;

        bl = 9;         /* must be <= 9 for lookahead assumptions */
        bd = 6;         /* must be <= 9 for lookahead assumptions */
        t = s->sub.trees.table;
        t = inflate_trees_dynamic(257 + (t & 0x1f), 1 + ((t >> 5) & 0x1f),
                                  s->sub.trees.blens, &bl, &bd, &tl, &td,
                                  s->hufts, z);
        ZFREE(z, s->sub.trees.blens);
        if (t != Z_OK)
        {
          if (t == (uInt)Z_DATA_ERROR)
            s->mode = BAD;
          r = t;
          LEAVE
        }
        Tracev((stderr, "inflate:       trees ok\n"));
        if ((c = inflate_codes_new(bl, bd, tl, td, z)) == Z_NULL)
        {
          r = Z_MEM_ERROR;
          LEAVE
        }
        s->sub.decode.codes = c;
      }
      s->mode = CODES;
    case CODES:
      UPDATE
      if ((r = inflate_codes(s, z, r)) != Z_STREAM_END)
        return inflate_flush(s, z, r);
      r = Z_OK;
      inflate_codes_free(s->sub.decode.codes, z);
      LOAD
      Tracev((stderr, "inflate:       codes end, %lu total out\n",
              z->total_out + (q >= s->read ? q - s->read :
              (s->end - s->read) + (q - s->window))));
      if (!s->last)
      {
        s->mode = TYPE;
        break;
      }
      s->mode = DRY;
    case DRY:
      FLUSH
      if (s->read != s->write)
        LEAVE
      s->mode = DONE;
    case DONE:
      r = Z_STREAM_END;
      LEAVE
    case BAD:
      r = Z_DATA_ERROR;
      LEAVE
    default:
      r = Z_STREAM_ERROR;
      LEAVE
  }
}


/**
 * @note Address: 0x8013EA30
 * @note Size: 0x1A0
 *
 * Real zlib 1.1.3 inflate_blocks_new - see this file's own top comment
 * for why its `inflate_blocks_reset(s, z, Z_NULL);` tail call is fully
 * inlined by MWCC rather than a real `bl`, confirmed via disasm (same
 * inlined shape as inflate_blocks_free above, including the dead-at-
 * first-call `if (s->mode == CODES) inflate_codes_free(...)` branch -
 * s->mode reads as 0/TYPE here since ZALLOC's real callee,
 * MaybeAllocZeroedByteBuffer, zeroes the block).
 */
inflate_blocks_statef *inflate_blocks_new(z, c, w)
z_streamp z;
check_func c;
uInt w;
{
  inflate_blocks_statef *s;

  if ((s = (inflate_blocks_statef *)ZALLOC
       (z,1,sizeof(struct inflate_blocks_state))) == Z_NULL)
    return s;
  if ((s->hufts =
       (inflate_huft *)ZALLOC(z, sizeof(inflate_huft), MANY)) == Z_NULL)
  {
    ZFREE(z, s);
    return Z_NULL;
  }
  if ((s->window = (Bytef *)ZALLOC(z, 1, w)) == Z_NULL)
  {
    ZFREE(z, s->hufts);
    ZFREE(z, s);
    return Z_NULL;
  }
  s->end = s->window + w;
  s->checkfn = c;
  s->mode = TYPE;
  Tracev((stderr, "inflate:   blocks allocated\n"));
  inflate_blocks_reset(s, z, Z_NULL);
  return s;
}


/**
 * @note Address: 0x8013EBD0
 * @note Size: 0xC8
 *
 * Real zlib 1.1.3 inflate_blocks_reset. TRUE 100% (raw-byte verified) -
 * was previously a hand-modeled raw-offset-cast reimplementation kept
 * under the name "MaybeCancelAndResetTask" in game/CancelAndResetTask.c;
 * this is that identity's real verbatim source, moved here so
 * inflate_blocks_free/inflate_blocks_new above can genuinely inline it
 * (see this file's own top comment) instead of it being hand-simulated
 * per call site. Its own real `bl` callers are inflate()'s BLOCKS-case
 * success path (0x8013C3DC) and inflateReset (inlined into inflateInit_'s
 * own tail, src/zlib/inflate.c) - both external, real function calls,
 * not inlined (confirmed via disasm of inflateInit_ - see this file's
 * top comment).
 */
void inflate_blocks_reset(s, z, c)
inflate_blocks_statef *s;
z_streamp z;
uLongf *c;
{
  if (c != Z_NULL)
    *c = s->check;
  if (s->mode == BTREE || s->mode == DTREE)
    ZFREE(z, s->sub.trees.blens);
  if (s->mode == CODES)
    inflate_codes_free(s->sub.decode.codes, z);
  s->mode = TYPE;
  s->bitk = 0;
  s->bitb = 0;
  s->read = s->write = s->window;
  if (s->checkfn != Z_NULL)
    z->adler = s->check = (*s->checkfn)(0L, (const Bytef *)Z_NULL, 0);
  Tracev((stderr, "inflate:   blocks reset\n"));
}
