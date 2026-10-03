#ifndef GAME_SHOTMETER_H
#define GAME_SHOTMETER_H

#include <dolphin/types.h>

struct MotionSweep;

/* ShotMeter.mode */
#define SHOT_METER_OFF 0
#define SHOT_METER_SLIDE_IN 1      /* the HUD slides in, then the mode returns to off */
#define SHOT_METER_SLIDE_OUT 2     /* the HUD slides out, then off */
#define SHOT_METER_CHARGING 3      /* the power is rising */
#define SHOT_METER_LOCKED 4        /* the power has been chosen */

/* The shot HUD's power meter (LevelData.shot). */
typedef struct ShotMeter {
    f32 maxSpeed;       /* 0x00: the sweep's maxSpeed when charging began */
    f32 speedRatio;     /* 0x04: its speed over maxSpeed */
    f32 power;          /* 0x08: 0 to 1 */
    f32 fillRate;       /* 0x0C: how fast the power rises, from speedRatio */
    f32 field10;        /* 0x10: the player preset's params[1] for the turn */
    f32 hudSlide;       /* 0x14: the shot HUD's slide-in, while flags bit 31 is set */
    f32 swapTime;       /* 0x18: 0 to 1 after a player change: grows the new player's icon, shrinks the last one's */
    u8 rising;          /* 0x1C: the power is rising (it bounces between 0 and 1) */
    u8 mode;            /* 0x1D: SHOT_METER_* */
    u8 player;          /* 0x1E: the active player last seen (0xFF for none) */
    u8 previousPlayer;  /* 0x1F: the one before (0xFF for none) */
} ShotMeter;

void SlideShotHud(ShotMeter *meter, s32 show);
void LockShotMeterPower(ShotMeter *meter);
void StartShotMeterCharge(ShotMeter *meter, struct MotionSweep *sweep);
void UpdateShotMeter(ShotMeter *meter, f32 dt);

#endif
