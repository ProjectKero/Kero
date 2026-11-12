#ifndef GAME_COMBOSCORETABLE_H
#define GAME_COMBOSCORETABLE_H

#include <dolphin/types.h>

/* One scoring event. OpScoreComboEvent awards
 * points[variant] times (combo + 1); bit `variant` of breakMask resets the
 * combo, otherwise bit `variant` of comboMask raises it (up to 3). A
 * negative points value marks a penalty. */
typedef struct ComboScoreEntry {
    u8 comboMask;  /* 0x0 */
    u8 breakMask;  /* 0x1 */
    s16 points[6]; /* 0x2 */
} ComboScoreEntry;

/* The g_comboScoreTable entries the event scripts' call sites identify.
 * The other indices are used too, from scripts that do not show what
 * they score. */
typedef enum ComboScoreEvent {
    COMBO_SCORE_FLY_EATEN = 1,            /* variant: the fly's kind */
    COMBO_SCORE_CONVEYOR_SECOND = 7,      /* each second on a conveyor belt */
    COMBO_SCORE_ICE_CONVEYOR_SECOND = 9,  /* each second on an ice course's conveyor belt */
    COMBO_SCORE_TUBE_RIDE_SECOND = 10,    /* each second riding a tube */
    COMBO_SCORE_FROG_TELEPORTER = 11,     /* a Frog Teleporter's event */
    COMBO_SCORE_SALAMANDER_SECOND = 15,   /* each second on a salamander */
    COMBO_SCORE_WIGGLE_ESCAPE = 16,       /* escaping a snake or Bubble Ghost; variant: how fast */
    COMBO_SCORE_DINO_BIRD_RIDE = 32,      /* a ride on a dino bird */
    COMBO_SCORE_FLYING_WHALE_SECOND = 33, /* each second on a flying whale */
    COMBO_SCORE_SWIM_SECOND = 41,         /* each second swimming */
    COMBO_SCORE_WALL_SPLAT = 43,          /* the frog splats on a wall */
    COMBO_SCORE_MYSTERY_SPACE = 46,       /* a Mystery Space's event */
    COMBO_SCORE_SHOT_LOST = 47,           /* the shot is lost */
    COMBO_SCORE_COUNT = 48
} ComboScoreEvent;

extern ComboScoreEntry g_comboScoreTable[COMBO_SCORE_COUNT];

#endif
