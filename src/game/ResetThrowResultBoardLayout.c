#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/LevelTransitionParams.h"
#include "game/ThrowResultConstants.h"
#include "game/ResetThrowResultBoardLayout.h"

/**
 * @note Address: 0x8006D70C
 * @note Size: 0x4F4
 * @note Match: 93.72% (fuzzy)
 *
 * Sets the throw-result board `sub` (ctx+0x808) to its resting layout: the
 * screen positions, scales and fades of its widgets in pairs of a current
 * value and its target, followed by the eight tween slots from +0x558 (0x50
 * bytes each, the first five laid out 0x96 apart from x = 20, the rest
 * 0x118 apart from x = 40). Board layout kind (+0xA) is 1 when the active
 * player's record is in use or the level was left for reason 2, 4 or 5, and
 * 0 otherwise; the two kinds differ in the position and size of the top
 * widgets. Real field names are unconfirmed - kept as raw offsets.
 *
 * NonMatching: scheduling - retail loads a batch of the layout constants
 * ahead of the stores where this compile interleaves them - and the int to
 * float bias constant is this compile's own copy (the pool is shared with
 * ResetThrowResultLayoutPhases).
 */
void ResetThrowResultBoardLayout(void *sub) {
    u8 *s = sub;
    u8 *slot;
    s32 i;
    f32 x;

    if ((((u8 *) g_levelData) + ((u8 *) g_levelData)[0xE] * 0xA0)[0x14] != 0 || (u8) (g_levelTransitionParams.exitReason - 4) <= 1 || g_levelTransitionParams.exitReason == 2) {
        s[0xA] = 1;
        x = lbl_8029DEF0 + (f32) (s[0xC] * 0x43);
        *(f32 *) (s + 0x7DC) = x;
        *(f32 *) (s + 0x7D8) = x;
        *(f32 *) (s + 0x7EC) = lbl_8029DF68;
        *(f32 *) (s + 0x7E8) = lbl_8029DF68;
        *(f32 *) (s + 0x82C) = lbl_8029DE88;
        *(f32 *) (s + 0x828) = lbl_8029DE88;
        *(f32 *) (s + 0x83C) = lbl_8029DE8C;
        *(f32 *) (s + 0x838) = lbl_8029DE8C;
        *(f32 *) (s + 0x844) = lbl_8029DEEC;
        *(f32 *) (s + 0x834) = lbl_8029DEEC;
        *(f32 *) (s + 0x84C) = lbl_8029DE94;
        *(f32 *) (s + 0x848) = lbl_8029DE94;
        *(f32 *) (s + 0x85C) = lbl_8029DE98;
        *(f32 *) (s + 0x858) = lbl_8029DE98;
        *(f32 *) (s + 0x864) = lbl_8029DEEC;
        *(f32 *) (s + 0x854) = lbl_8029DEEC;
        *(f32 *) (s + 0x868) = lbl_8029DE94;
        *(f32 *) (s + 0x868) = lbl_8029DE94;
        *(f32 *) (s + 0x878) = lbl_8029DEC8;
        *(f32 *) (s + 0x878) = lbl_8029DEC8;
        *(f32 *) (s + 0x884) = lbl_8029DEEC;
        *(f32 *) (s + 0x874) = lbl_8029DEEC;
    } else {
        s[0xA] = 0;
        x = lbl_8029DED4 + (f32) (s[0xB] * 0x35);
        *(f32 *) (s + 0x7DC) = lbl_8029DEE4;
        *(f32 *) (s + 0x7D8) = lbl_8029DEE4;
        *(f32 *) (s + 0x7EC) = x;
        *(f32 *) (s + 0x7E8) = x;
        *(f32 *) (s + 0x82C) = lbl_8029DEBC;
        *(f32 *) (s + 0x828) = lbl_8029DEBC;
        *(f32 *) (s + 0x83C) = lbl_8029DEC0;
        *(f32 *) (s + 0x838) = lbl_8029DEC0;
        *(f32 *) (s + 0x844) = lbl_8029DEEC;
        *(f32 *) (s + 0x834) = lbl_8029DEEC;
        *(f32 *) (s + 0x84C) = lbl_8029DEC4;
        *(f32 *) (s + 0x848) = lbl_8029DEC4;
        *(f32 *) (s + 0x85C) = lbl_8029DEC8;
        *(f32 *) (s + 0x858) = lbl_8029DEC8;
        *(f32 *) (s + 0x864) = lbl_8029DEEC;
        *(f32 *) (s + 0x854) = lbl_8029DEEC;
        *(f32 *) (s + 0x86C) = lbl_8029DEC4;
        *(f32 *) (s + 0x868) = lbl_8029DEC4;
        *(f32 *) (s + 0x87C) = lbl_8029DEC8;
        *(f32 *) (s + 0x878) = lbl_8029DEC8;
        *(f32 *) (s + 0x884) = lbl_8029DEEC;
        *(f32 *) (s + 0x874) = lbl_8029DEEC;
    }
    *(f32 *) (s + 0x88C) = lbl_8029DE94;
    *(f32 *) (s + 0x888) = lbl_8029DE94;
    *(f32 *) (s + 0x89C) = lbl_8029DEA4;
    *(f32 *) (s + 0x898) = lbl_8029DEA4;
    *(f32 *) (s + 0x8A4) = lbl_8029DEEC;
    *(f32 *) (s + 0x894) = lbl_8029DEEC;
    *(f32 *) (s + 0x8EC) = lbl_8029DF4C;
    *(f32 *) (s + 0x8E8) = lbl_8029DF4C;
    *(f32 *) (s + 0x8FC) = lbl_8029DEA8;
    *(f32 *) (s + 0x8F8) = lbl_8029DEA8;
    *(f32 *) (s + 0x904) = lbl_8029DEEC;
    *(f32 *) (s + 0x8F4) = lbl_8029DEEC;
    *(f32 *) (s + 0x90C) = lbl_8029DF70;
    *(f32 *) (s + 0x908) = lbl_8029DF70;
    *(f32 *) (s + 0x91C) = lbl_8029DF74;
    *(f32 *) (s + 0x918) = lbl_8029DF74;
    *(f32 *) (s + 0x924) = lbl_8029DEEC;
    *(f32 *) (s + 0x914) = lbl_8029DEEC;
    *(f32 *) (s + 0x8CC) = lbl_8029DF70;
    *(f32 *) (s + 0x8C8) = lbl_8029DF70;
    *(f32 *) (s + 0x8DC) = lbl_8029DF74;
    *(f32 *) (s + 0x8D8) = lbl_8029DF74;
    *(f32 *) (s + 0x8E4) = lbl_8029DEEC;
    *(f32 *) (s + 0x8D4) = lbl_8029DEEC;
    *(f32 *) (s + 0x8AC) = lbl_8029DE94;
    *(f32 *) (s + 0x8A8) = lbl_8029DE94;
    *(f32 *) (s + 0x8BC) = lbl_8029DEA4;
    *(f32 *) (s + 0x8B8) = lbl_8029DEA4;
    *(f32 *) (s + 0x8C4) = lbl_8029DEEC;
    *(f32 *) (s + 0x8B4) = lbl_8029DEEC;
    *(f32 *) (s + 0x934) = lbl_8029DEB4;
    *(f32 *) (s + 0x930) = lbl_8029DEB4;
    *(f32 *) (s + 0x92C) = lbl_8029DEB4;
    *(f32 *) (s + 0x938) = lbl_8029DF78;
    s[0x928] = 0;
    *(f32 *) (s + 0x944) = lbl_8029DEB4;
    *(f32 *) (s + 0x940) = lbl_8029DEB4;
    *(f32 *) (s + 0x93C) = lbl_8029DEB4;
    *(f32 *) (s + 0x948) = lbl_8029DF78;
    s[0x929] = 0;
    *(f32 *) (s + 0x954) = lbl_8029DEB4;
    *(f32 *) (s + 0x950) = lbl_8029DEB4;
    *(f32 *) (s + 0x94C) = lbl_8029DEB4;
    *(f32 *) (s + 0x958) = lbl_8029DF78;
    s[0x92A] = 0;
    *(f32 *) (s + 0x930) = lbl_8029DECC;
    *(f32 *) (s + 0x934) = lbl_8029DE9C;
    slot = s + 0x558;
    for (i = 0; i < 5; i++, slot += 0x50) {
        x = (f32) (0x14 + i * 0x96);
        *(f32 *) (slot + 0x4) = x;
        *(f32 *) (slot + 0x0) = x;
        *(f32 *) (slot + 0x14) = lbl_8029DEB0;
        *(f32 *) (slot + 0x10) = lbl_8029DEB0;
        *(f32 *) (slot + 0x24) = lbl_8029DEB4;
        *(f32 *) (slot + 0x20) = lbl_8029DEB4;
        *(f32 *) (slot + 0x34) = lbl_8029DEB4;
        *(f32 *) (slot + 0x30) = lbl_8029DEB4;
        *(f32 *) (slot + 0x38) = lbl_8029DEB4;
        *(f32 *) (slot + 0x28) = lbl_8029DEB4;
        *(f32 *) (slot + 0x18) = lbl_8029DEB4;
        *(f32 *) (slot + 0x8) = lbl_8029DEB4;
        *(f32 *) (slot + 0x1C) = lbl_8029DEEC;
        *(f32 *) (slot + 0xC) = lbl_8029DEEC;
        *(f32 *) (slot + 0x2C) = lbl_8029DF7C;
        *(f32 *) (slot + 0x3C) = lbl_8029DF80;
    }
    for (; i < 8; i++, slot += 0x50) {
        x = (f32) ((i - 5) * 0x118 + 0x28);
        *(f32 *) (slot + 0x4) = x;
        *(f32 *) (slot + 0x0) = x;
        *(f32 *) (slot + 0x14) = lbl_8029DEF8;
        *(f32 *) (slot + 0x10) = lbl_8029DEF8;
        *(f32 *) (slot + 0x24) = lbl_8029DEB4;
        *(f32 *) (slot + 0x20) = lbl_8029DEB4;
        *(f32 *) (slot + 0x44) = lbl_8029DEB4;
        *(f32 *) (slot + 0x40) = lbl_8029DEB4;
        *(f32 *) (slot + 0x38) = lbl_8029DEB4;
        *(f32 *) (slot + 0x28) = lbl_8029DEB4;
        *(f32 *) (slot + 0x18) = lbl_8029DEB4;
        *(f32 *) (slot + 0x8) = lbl_8029DEB4;
        *(f32 *) (slot + 0x4C) = lbl_8029DEEC;
        *(f32 *) (slot + 0x1C) = lbl_8029DEEC;
        *(f32 *) (slot + 0xC) = lbl_8029DEEC;
        *(f32 *) (slot + 0x2C) = lbl_8029DF7C;
        *(f32 *) (slot + 0x3C) = lbl_8029DF80;
        *(f32 *) (slot + 0x48) = lbl_8029DE9C;
    }
    *(f32 *) (slot + 0x44) = lbl_8029DEB4;
    *(f32 *) (slot + 0x40) = lbl_8029DEB4;
    *(f32 *) (slot + 0x4C) = lbl_8029DEEC;
    *(f32 *) (slot + 0x1C) = lbl_8029DEEC;
    *(f32 *) (slot + 0xC) = lbl_8029DEEC;
    *(f32 *) (slot + 0x2C) = lbl_8029DF7C;
    *(f32 *) (slot + 0x3C) = lbl_8029DF80;
    *(f32 *) (slot + 0x20) = lbl_8029DEB4;
    *(f32 *) (slot + 0x24) = lbl_8029DEEC;
    *(f32 *) (slot + 0x18) = lbl_8029DE9C;
    *(f32 *) (slot + 0x8) = lbl_8029DE9C;
    *(f32 *) (slot + 0x38) = lbl_8029DEB4;
    *(f32 *) (slot + 0x28) = lbl_8029DE90;
    *(f32 *) (slot + 0x48) = lbl_8029DE9C;
}

