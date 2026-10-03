#ifndef GAME_ADVANCERUMBLEWAVEFORMS_H
#define GAME_ADVANCERUMBLEWAVEFORMS_H

#include <dolphin/types.h>

/* `a`'s real parameter type is a pointer (game/InitRumbleChannelPattern.c's own
 * 4-entry channel array base) - ground-truth disasm shows both the
 * `!= 0` null check AND the per-channel `+0x4` address computation
 * scheduled differently (matching retail) only once this is a real
 * pointer type, not a scalar `s32`. */
void AdvanceRumbleWaveforms(void *a, f32 dt);

#endif
