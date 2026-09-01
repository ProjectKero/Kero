#include <dolphin/types.h>

extern void fn_8011E530(s32 a);

/**
 * @note Address: 0x8011E0D4
 * @note Size: 0x24
 *
 * Confirmed via ground-truth disasm: first arg (r3) is a real argument at
 * the call site but never read here; forwards the second arg (r4) to
 * fn_8011E530. True 100%.
 */
void MaybeForwardSimpleEvent2(void *unused, s32 a) {
    fn_8011E530(a);
}
