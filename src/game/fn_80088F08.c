#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/EffectPresetConstants.h"
#include "game/GameState.h"
#include "game/MTRandomFloat.h"
#include "game/SinCosPoly.h"
#include "game/fn_80088F08.h"

extern const f32 lbl_8029E648; /* 0.5f */
extern const f32 lbl_8029E660;
extern const f32 lbl_8029E664;
extern const f32 lbl_8029E668;
extern const f32 lbl_8029E66C;
extern const f32 lbl_8029E670;
extern const f32 lbl_8029E674;
extern const f32 lbl_8029E678;
extern const f32 lbl_8029E67C;

/**
 * @note Address: 0x80088F08
 * @note Size: 0x160
 * @note Match: 96.53% (fuzzy)
 *
 * Fills an effect preset record with a random size (+0x4, +0x8), an
 * identity-like block of constants (+0x40 to +0x5C), a random spin (+0x60
 * to +0x6C) and a velocity (+0x28, +0x30): the ground-plane vector from
 * the owner's actor to the level's player (level data +0x294), turned by a
 * random small angle and scaled by a random amount.
 *
 * NonMatching: register numbering, and retail stores the spin (+0x60) one
 * instruction later.
 */
void fn_80088F08(void **owner, f32 *record) {
    f32 cosine;
    f32 sine;
    f32 speed;
    f32 spin;
    f32 dx;
    f32 dz;
    f32 turnedX;
    f32 turnedZ;
    Actor *target;
    Actor *player;
    void **effect;

    record[1] = lbl_8029E660;
    record[2] = lbl_8029E668 * MTRandomFloat() + lbl_8029E664;
    record[3] = kPresetField40Zero;
    record[0x10] = kPresetField3COne;
    record[0x14] = kPresetField40Zero;
    record[0x11] = kPresetField3COne;
    record[0x15] = kPresetField40Zero;
    record[0x12] = kPresetField3COne;
    record[0x16] = kPresetField40Zero;
    record[0x13] = kPresetField3COne;
    record[0x17] = kPresetField40Zero;
    effect = (void **) *owner;
    player = *(Actor **) ((u8 *) g_levelData + 0x294);
    target = (Actor *) *effect;
    spin = lbl_8029E66C * (MTRandomFloat() - lbl_8029E648);
    record[0x18] = spin;
    record[0x19] = lbl_8029E678 * (lbl_8029E674 * MTRandomFloat() + lbl_8029E670 - spin);
    record[0x1A] = kPresetField40Zero;
    record[0x1B] = kPresetField40Zero;
    speed = lbl_8029E67C * MTRandomFloat() + lbl_8029E648;
    SinCosPoly(&sine, &cosine, MTRandomFloat() - lbl_8029E648);
    dz = player->pos.z - target->pos.z;
    dx = player->pos.x - target->pos.x;
    turnedX = cosine * dx - sine * dz;
    turnedZ = sine * dx + cosine * dz;
    record[0xA] = -turnedX * speed;
    record[0xB] = kPresetField40Zero;
    record[0xC] = -turnedZ * speed;
}
