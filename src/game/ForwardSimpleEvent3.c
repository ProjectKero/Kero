#include <dolphin/types.h>

extern void fn_8011F6AC(void *passthrough, s32 a);

/**
 * @note Address: 0x8011FA60
 * @note Size: 0x24
 *
 * Confirmed via ground-truth disasm: this function's own first arg (r3)
 * is never read directly here, but IS forwarded through unchanged as
 * fn_8011F6AC's own first arg (also confirmed unused by fn_8011F6AC
 * itself via its own disasm - a dead-first-arg chain 2 levels deep). The
 * 2nd arg (r4) is genuinely unused by both functions. The real payload
 * (r6, this function's 4th arg) becomes fn_8011F6AC's 2nd arg. Not
 * independently byte-diffed against retail yet.
 */
void MaybeForwardSimpleEvent3(void *passthrough, void *unused1, void *unused2, s32 a) {
    fn_8011F6AC(passthrough, a);
}
