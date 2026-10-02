#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/StateByte8029C142Cluster.h"

/**
 * @note Address: 0x80094BD0
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Reads the pending stroke-play throw kind (the value the throw result and
 * the auto-advance switch on); reached from the actor event VM.
 */
s32 GetStrokePlayThrowKind(void) {
    return g_strokePlayThrowKind;
}

/**
 * @note Address: 0x80094BD8
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Sets the pending stroke-play throw kind and resets the neighbouring
 * lbl_8029C154/lbl_8029C155 flags and the lbl_8029C150 timer.
 */
void SetStrokePlayThrowKind(s32 arg0) {
    extern f32 lbl_8029C150;
    extern s8 lbl_8029C154;
    extern s8 lbl_8029C155;

    g_strokePlayThrowKind = arg0;
    lbl_8029C155 = 0;
    lbl_8029C154 = 0;
    lbl_8029C150 = kStateFieldC150Zero;
}

/**
 * @note Address: 0x80094BF4
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Sets the gate byte that picks the direction of the lbl_8029C144 ramp in
 * StrokePlayLevelState (unrelated to the throw kind).
 */
void SetStrokePlayRampGate(s32 arg0) {
    extern s8 lbl_8029C148;
    lbl_8029C148 = arg0;
}
