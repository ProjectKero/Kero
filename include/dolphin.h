#ifndef _DOLPHIN_H_
#define _DOLPHIN_H_

#include <dolphin/types.h>

/* dolsdk2004 gets these through its types.h; Kero keeps types.h lean and
 * gives SDK sources (which all include this header) the libc here. */
#include <stdio.h>
#include <stdarg.h>
#include <stddef.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#include <dolphin/os.h>
#include <dolphin/dsp.h>
#include <dolphin/dvd.h>
#include <dolphin/gx.h>
#include <dolphin/hio.h>
#include <dolphin/mtx.h>
#include <dolphin/vi.h>
#include <dolphin/card.h>
#include <dolphin/perf.h>
#include <dolphin/ar.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/db.h>
#include <dolphin/pad.h>
#include <dolphin/dtk.h>
#include <dolphin/ai.h>
#include <dolphin/exi.h>
#include <dolphin/si.h>

#endif
