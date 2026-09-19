#ifndef _GAME_FN_80109248
#define _GAME_FN_80109248

#include <dolphin/types.h>

/* Real 1-arg signature, confirmed via this function's own now-landed body
 * (game/synthSendKeyOff.c) forwarding its argument straight into
 * vidGetInternalId's own confirmed 1-arg parameter. CORRECTED: an earlier
 * pass of this comment claimed a "confirmed 0-arg... not a
 * register-residency coincidence" signature based on game/
 * sndRemoveEmitter.c's own TRUE 100% call site calling
 * `synthSendKeyOff()` with no visible C-level argument - that reasoning was
 * wrong. A TRUE 100% match only proves the CALLER's own bytes are
 * correct; it says nothing about whether the callee has a real
 * parameter. Re-reading that caller's own disasm (0x80119C3C) shows r3
 * IS freshly loaded (from `node`'s own +0x3C field) immediately before
 * the `bl` - a real argument, not arbitrary/undefined data. dsp/
 * fn_80104F48.c/dsp/fn_80105FEC.c/dsp/s3dHandle.c all pass an extra
 * dead s32 argument at their own call sites instead - still not
 * independently reconciled against this real 1-arg signature. */
s32 synthSendKeyOff(s32 arg0);

#endif
