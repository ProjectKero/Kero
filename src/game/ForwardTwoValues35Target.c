#include <dolphin/types.h>

extern void fn_800CD9C0(void);

/**
 * @note Address: 0x800CBC24
 * @note Size: 0x20
 *
 * Target of game/ForwardTwoValues35.c's MaybeForwardTwoValues35:
 * ignores both incoming argSlot values and tail-calls fn_800CD9C0 (not
 * independently decompiled) with no arguments of its own. Same shape
 * as game/ForwardTwoValuesHandlerCluster_800CB970.c's cluster. True
 * 100%. Graduated out of the sweep pile.
 */
void Thunk_800CBC24(void) {
    fn_800CD9C0();
}
