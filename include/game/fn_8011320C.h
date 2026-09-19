#ifndef GAME_FN_8011320C
#define GAME_FN_8011320C

#include <dolphin/types.h>

/* No caller found project-wide (0x80114ca8's own bl target, itself inside
 * a still-unclaimed function). Signature derived entirely from this
 * function's own ground-truth disasm: `arg0` is a real pointer, freshly
 * computed at its one known call site (`add r3, r30, r0` immediately
 * before the `bl`), never re-derived from a stale earlier computation -
 * dereferenced only via 16-bit loads (`lhz`) at +0x0/+0x2, so a raw
 * `void *` cursor into a packed u16 stream (see the .c file's own doc
 * comment for the stream's real encoding). */
void synthKillVoicesByMacroReferences(void *arg0);

#endif
