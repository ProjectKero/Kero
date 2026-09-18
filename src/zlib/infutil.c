/* inflate_util.c -- data and routines common to blocks and codes
 * Copyright (C) 1995-1998 Mark Adler
 * For conditions of distribution and use, see copyright notice in zlib.h
 */

/* Real, verbatim zlib 1.1.3 infutil.c source, wired up to confirmed
 * retail addresses. inflate_mask (a DATA symbol, not a function) is
 * upstream's first declaration and also retail's real layout order here
 * - no reordering needed, unlike this cluster's other files, since there
 * is exactly one function (inflate_flush) and one data object
 * (inflate_mask) and their relative order doesn't affect either's own
 * bytes.
 */

#include "zlib/zutil.h"
#include "zlib/infblock.h"
#include "zlib/inftrees.h"
#include "zlib/infcodes.h"
#include "zlib/infutil.h"

struct inflate_codes_state {int dummy;}; /* for buggy compilers */

/**
 * @note Address: 0x80261A80 (.data)
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Real zlib 1.1.3 inflate_mask - confirmed via direct DOL byte extraction
 * (matches this exact 17-entry table) and already renamed from its prior
 * placeholder "lbl_80261A80" in symbols.txt. The symbol's PRE-EXISTING
 * auto-derived size (0x48) was actually 4 bytes too large - direct DOL
 * byte extraction at 0x80261AC0-0x80261AC8 shows the real 17th entry
 * (0xffff) at +0x40 followed by one genuinely unclaimed zero padding word
 * at +0x44, with jumptable_80261AC8's own real content starting exactly
 * at +0x48 - so the true C array is 0x44 bytes and symbols.txt/splits.txt
 * were corrected to match (0x48 would have silently claimed 4 bytes past
 * this array's real end). Sits inside a larger previously-unclaimed
 * .data gap shared with several of this project's own anonymous jump-
 * table symbols (jumptable_802619F8/_80261A30/_80261A58/_80261AC8) used
 * by inflate.c/infblock.c/infcodes.c's own `switch` statements - only
 * this narrow 0x44-byte slice is claimed here, the jump tables and the
 * trailing pad word are left in their existing unclaimed placement.
 */
uInt inflate_mask[17] = {
    0x0000,
    0x0001, 0x0003, 0x0007, 0x000f, 0x001f, 0x003f, 0x007f, 0x00ff,
    0x01ff, 0x03ff, 0x07ff, 0x0fff, 0x1fff, 0x3fff, 0x7fff, 0xffff
};


/**
 * @note Address: 0x8013EC98
 * @note Size: 0x180
 * @note Match: 100% (fuzzy)
 *
 * NEWLY LANDED - real zlib 1.1.3 inflate_flush, copies as much as
 * possible from the sliding window to the caller's output buffer. Real
 * confirmed `bl` callers: inflate_blocks's own LEAVE macro expansion and
 * several of its FLUSH-macro call sites (src/zlib/infblock.c), and
 * inflate_codes's own LEAVE/FLUSH sites (src/zlib/infcodes.c) - both via
 * the shared LEAVE/FLUSH macros in include/zlib/infutil.h.
 */
int inflate_flush(s, z, r)
inflate_blocks_statef *s;
z_streamp z;
int r;
{
  uInt n;
  Bytef *p;
  Bytef *q;

  /* local copies of source and destination pointers */
  p = z->next_out;
  q = s->read;

  /* compute number of bytes to copy as far as end of window */
  n = (uInt)((q <= s->write ? s->write : s->end) - q);
  if (n > z->avail_out) n = z->avail_out;
  if (n && r == Z_BUF_ERROR) r = Z_OK;

  /* update counters */
  z->avail_out -= n;
  z->total_out += n;

  /* update check information */
  if (s->checkfn != Z_NULL)
    z->adler = s->check = (*s->checkfn)(s->check, q, n);

  /* copy as far as end of window */
  zmemcpy(p, q, n);
  p += n;
  q += n;

  /* see if more to copy at beginning of window */
  if (q == s->end)
  {
    /* wrap pointers */
    q = s->window;
    if (s->write == s->end)
      s->write = s->window;

    /* compute bytes to copy */
    n = (uInt)(s->write - q);
    if (n > z->avail_out) n = z->avail_out;
    if (n && r == Z_BUF_ERROR) r = Z_OK;

    /* update counters */
    z->avail_out -= n;
    z->total_out += n;

    /* update check information */
    if (s->checkfn != Z_NULL)
      z->adler = s->check = (*s->checkfn)(s->check, q, n);

    /* copy */
    zmemcpy(p, q, n);
    p += n;
    q += n;
  }

  /* update pointers */
  z->next_out = p;
  s->read = q;

  /* done */
  return r;
}
