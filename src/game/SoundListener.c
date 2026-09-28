#include <dolphin/types.h>
#include "musyx/musyx.h"
#include "game/SoundListener.h"
#include "game/SoundBankState.h"

extern const f32 lbl_8029F150; /* 0.0f */

static inline void RemoveListener(SoundBankState *sound) {
    if (sound->listenerOwner != NULL) {
        sound->listenerOwner = NULL;
        sndRemoveListener(&sound->listener);
    }
}

/**
 * @note Address: 0x800CD028
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 *
 * Removes the game's 3D sound listener from MusyX, if it was added.
 */
void RemoveSoundListener(void) {
    RemoveListener(&g_songBankState);
}

/**
 * @note Address: 0x800CD068
 * @note Size: 0x198
 * @note Match: 100.00% (fuzzy)
 *
 * Places the game's 3D sound listener for `owner` at `pos`, facing
 * `heading` with `up` up (MusyX's y axis points the other way, so every y
 * is negated). While the owner stays the same the listener moves, with the
 * distance `pos` travelled since the last update, times `dt`, as its
 * velocity; a new owner replaces the listener with a motionless one, and a
 * NULL owner removes it.
 */
void UpdateSoundListener(void *owner, Vec *pos, Vec *heading, Vec *up, f32 dt) {
    SoundBankState *sound = &g_songBankState;
    SND_FVECTOR sndPos;
    SND_FVECTOR sndVelocity;
    SND_FVECTOR sndHeading;
    SND_FVECTOR sndUp;

    if (owner == NULL) {
        RemoveListener(sound);
        return;
    }

    sndHeading.x = heading->x;
    sndHeading.y = -heading->y;
    sndHeading.z = heading->z;
    sndUp.x = up->x;
    sndUp.y = -up->y;
    sndUp.z = up->z;
    sndPos.x = pos->x;
    sndPos.y = -pos->y;
    sndPos.z = pos->z;

    if (owner == sound->listenerOwner) {
        sndVelocity.x = dt * (pos->x - sound->listenerPos.x);
        sndVelocity.y = -(dt * (pos->y - sound->listenerPos.y));
        sndVelocity.z = dt * (pos->z - sound->listenerPos.z);
        sndUpdateListener(&sound->listener, &sndPos, &sndVelocity, &sndHeading, &sndUp, 0x7F, NULL);
    } else {
        RemoveListener(sound);
        sound->listenerOwner = owner;
        sndVelocity.x = sndVelocity.y = sndVelocity.z = lbl_8029F150;
        sndAddListenerEx(&sound->listener, &sndPos, &sndVelocity, &sndHeading, &sndUp, sound->listenerFrontSurround,
                         sound->listenerBackSurround, sound->listenerSoundSpeed, sound->listenerVolPosOffset, 1,
                         0x7F, NULL);
    }

    sound->listenerPos.x = pos->x;
    sound->listenerPos.y = pos->y;
    sound->listenerPos.z = pos->z;
}
