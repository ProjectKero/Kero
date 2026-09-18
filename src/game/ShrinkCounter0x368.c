#include <dolphin/types.h>

extern s32 lbl_8029C708;

/**
 * @note Address: 0x8011EBF8
 * @note Size: 0x18
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; real first arg (r3) is
 * dead - real data arrives in r4 (the dispatch-wrapper "dead first arg"
 * pattern seen elsewhere this session). Shrinks a global counter/
 * watermark by `size` rounded up to a 32-byte boundary.
 */
void ShrinkCounter0x368(s32 unused, s32 size) {
    lbl_8029C708 -= (size + 0x1F) & ~0x1F;
}
