#include <dolphin/types.h>

/**
 * @note Address: 0x8012A4AC
 * @note Size: 0x8
 *
 * Sets the global g_poolNodeListHead to arg0. True 100%. Graduated out
 * of the sweep pile.
 */
void MaybeSetPoolNodeListHead(s32 arg0) {
    extern s32 g_poolNodeListHead;

    g_poolNodeListHead = arg0;
}
