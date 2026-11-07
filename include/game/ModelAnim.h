#ifndef GAME_MODELANIM_H
#define GAME_MODELANIM_H

/*
 * Animation channels of the game's models: the index passed to
 * SwitchAnimChannel and kept in ModelExtraData.animIndex/pendingAnim. Every
 * .msf model lists its animations by name; each comment gives the
 * model's own name for the channel.
 */

/* The frogs (f_*.msf). Every frog has these 25 channels; a few frogs
 * reuse one animation for two slots. */
typedef enum FrogAnim {
    FROG_ANIM_STAND = 0,          /* fr_stand_0 */
    FROG_ANIM_STAND_1 = 1,        /* fr_stand_1 */
    FROG_ANIM_STAND_2 = 2,        /* fr_stand_2 */
    FROG_ANIM_SHOT_JUMP = 3,      /* fr_shot_jump: struck by the catapult */
    FROG_ANIM_JUMP = 4,           /* fr_jump */
    FROG_ANIM_RUN_JUMP = 5,       /* fr_runjump */
    FROG_ANIM_PUTT_JUMP = 6,      /* fr_puttjump: putted */
    FROG_ANIM_PUTT_RUN_JUMP = 7,  /* fr_puttrunjump */
    FROG_ANIM_FRONT_DAMAGE = 8,   /* fr_front_damage */
    FROG_ANIM_CRASH = 9,          /* fr_crach */
    FROG_ANIM_CRASH_2 = 10,       /* fr_crach_2 */
    FROG_ANIM_ROLL_S = 11,        /* fr_roll_s */
    FROG_ANIM_ROLL_V = 12,        /* fr_roll_v */
    FROG_ANIM_JUMP_SWIM = 13,     /* fr_jump_swim: diving into the water */
    FROG_ANIM_SWIM = 14,          /* fr_swim */
    FROG_ANIM_SWIM_UP = 15,       /* fr_swim_up: climbing out */
    FROG_ANIM_AWAY = 16,          /* fr_away: carried off */
    FROG_ANIM_BUNKER = 17,        /* fr_bunker */
    FROG_ANIM_BUNKER_RE = 18,     /* fr_bunker_re */
    FROG_ANIM_TURN = 19,          /* fr_turn */
    FROG_ANIM_HOT = 20,           /* fr_achi ("hot!"): bouncing off lava */
    FROG_ANIM_FACEDOWN_RE = 21,   /* fr_facedown_re */
    FROG_ANIM_THUNDER = 22,       /* fr_thunder: struck by lightning */
    FROG_ANIM_FLY_JUMP = 23,      /* fr_fry_jump: jumping up to a fly */
    FROG_ANIM_DIVE = 24           /* fr_dive */
} FrogAnim;

/* The characters on the courses (g_*.msf), driven by UpdateActorWalker and
 * SetModelPose. Some characters reuse stand or hold for walk. */
typedef enum CourseCharacterAnim {
    CHARACTER_ANIM_STAND = 0,      /* *_stand */
    CHARACTER_ANIM_WALK = 1,       /* *_walk_loop */
    CHARACTER_ANIM_HOLD = 2,       /* *_hold */
    CHARACTER_ANIM_N_SHOT = 3,     /* *_n_shot: a normal launch */
    CHARACTER_ANIM_S_SHOT = 4,     /* *_s_shot: a perfect launch */
    CHARACTER_ANIM_M_SHOT = 5,     /* *_m_shot: a weak launch (a whiff, LEVEL_FLAG_WEAK_LAUNCH) */
    CHARACTER_ANIM_PUTT = 6,       /* *_p_shot: a putt (LEVEL_FLAG_PUTT) */
    CHARACTER_ANIM_HAPPY = 7,      /* *_happy */
    CHARACTER_ANIM_VERY_HAPPY = 8, /* *_veryhappy */
    CHARACTER_ANIM_GOOD = 9,       /* *_good */
    CHARACTER_ANIM_BAD = 10,       /* *_bad */
    CHARACTER_ANIM_VERY_BAD = 11   /* *_verybad */
} CourseCharacterAnim;

/* The world hub's player (s_puri.msf). The followers (s_bask.msf,
 * s_bwba.msf) share channels 0-4, as walks. */
typedef enum HubCharacterAnim {
    HUB_ANIM_STAND = 0,       /* mc_stand */
    HUB_ANIM_STAND_RUN = 1,   /* mc_stand_run: setting off */
    HUB_ANIM_RUN_LOOP = 2,    /* mc_run_loop */
    HUB_ANIM_RUN_STOP = 3,    /* mc_run_stop */
    HUB_ANIM_RUN_STOP_2 = 4,  /* mc_run_stop again (same name and length); never queued */
    HUB_ANIM_FALL_ASLEEP = 5, /* man_stand_sleep */
    HUB_ANIM_SLEEP = 6,       /* man_sleep, followed by SFX_HUB_IDLE */
    HUB_ANIM_SLEEP_2 = 7,     /* man_sleep_2: the sleep loop */
    HUB_ANIM_WAKE_UP = 8      /* man_sleep2stand */
} HubCharacterAnim;

/* Sluggy in the world hub (s_nulp.msf), posed by SetActorPose. Channels
 * 0-4 are all re_spase_stand. */
typedef enum HubSluggyAnim {
    HUB_SLUGGY_ANIM_STAND = 0,        /* re_spase_stand */
    HUB_SLUGGY_ANIM_NOD = 5,          /* re_nod */
    HUB_SLUGGY_ANIM_SHAKE = 6,        /* re_shake */
    HUB_SLUGGY_ANIM_SURPRISE = 7,     /* re_surprise */
    HUB_SLUGGY_ANIM_UP_DOWN = 8,      /* re_up_down */
    HUB_SLUGGY_ANIM_FINGERNAILS = 9,  /* re_tume (爪): looking at its fingernails */
    HUB_SLUGGY_ANIM_BORED_IN = 10,    /* re_hima_in */
    HUB_SLUGGY_ANIM_BORED = 11,       /* re_hima_loop */
    HUB_SLUGGY_ANIM_BORED_OUT = 12,   /* re_hima_out */
    HUB_SLUGGY_ANIM_ANNOYED_IN = 13,  /* re_ira_in */
    HUB_SLUGGY_ANIM_ANNOYED = 14,     /* re_ira_ioop */
    HUB_SLUGGY_ANIM_ANNOYED_OUT = 15, /* re_ira_out */
    HUB_SLUGGY_ANIM_DODGE = 16,       /* re_s_yoke */
    HUB_SLUGGY_ANIM_DODGE_RETURN = 17 /* re_s_yoke_re */
} HubSluggyAnim;

/* The Snake (*_snake.msf). */
typedef enum SnakeAnim {
    SNAKE_ANIM_WALK = 0,      /* sn_walk_loop */
    SNAKE_ANIM_AC_LOOP = 1,   /* sn_ac_loop */
    SNAKE_ANIM_ENTER = 2,     /* sn_enter */
    SNAKE_ANIM_HOLD = 3,      /* sn_hold */
    SNAKE_ANIM_HOLD_LOOP = 4, /* sn_hold_loop */
    SNAKE_ANIM_THROW = 5,     /* sn_throw */
    SNAKE_ANIM_IN = 6         /* sn_in */
} SnakeAnim;

/* The UFO's alien (gm_alien.msf). */
typedef enum UfoAlienAnim {
    UFO_ALIEN_ANIM_STAND = 0,      /* gm_al_stand */
    UFO_ALIEN_ANIM_STAND_CALL = 1, /* gm_al_stand_call */
    UFO_ALIEN_ANIM_CALL = 2,       /* gm_al_call_loop */
    UFO_ALIEN_ANIM_CALL_STAND = 3, /* gm_al_call_stand */
    UFO_ALIEN_ANIM_STAND_BAD = 4,  /* gm_al_stand_bad */
    UFO_ALIEN_ANIM_BAD = 5,        /* gm_al_bad_loop */
    UFO_ALIEN_ANIM_BAD_STAND = 6   /* gm_al_bad_stand */
} UfoAlienAnim;

/* The Dino Bird (putera.msf). */
typedef enum DinoBirdAnim {
    DINO_BIRD_ANIM_FLY = 0,          /* fly */
    DINO_BIRD_ANIM_AC = 1,           /* ac: swooping on the frog */
    DINO_BIRD_ANIM_HOLD_FLY = 2,     /* hold_fly */
    DINO_BIRD_ANIM_HOLD_FLY_FREE = 3 /* hold_fly_free: letting go */
} DinoBirdAnim;

/* The Flying Whale (kujira.msf). */
typedef enum FlyingWhaleAnim {
    FLYING_WHALE_ANIM_STAND = 0,   /* kujira_stand */
    FLYING_WHALE_ANIM_EAT = 1,     /* kujira_eat */
    FLYING_WHALE_ANIM_FLY = 2,     /* kujira_fly */
    FLYING_WHALE_ANIM_SPIT = 3,    /* kujira_pe */
    FLYING_WHALE_ANIM_SPIT_FLY = 4 /* kujira_pe_fly */
} FlyingWhaleAnim;

/* The Salamander (sansyo.msf). */
typedef enum SalamanderAnim {
    SALAMANDER_ANIM_STAND = 0,      /* sansyou_stand */
    SALAMANDER_ANIM_STAND_SWIM = 1, /* sansyou_stand_swim */
    SALAMANDER_ANIM_SWIM = 2,       /* sansyou_swim: walking with the frog */
    SALAMANDER_ANIM_EAT = 3,        /* sansyou_eat */
    SALAMANDER_ANIM_SPIT = 4,       /* sansyou_pe */
    SALAMANDER_ANIM_BACK = 5        /* sansyou_senaka */
} SalamanderAnim;

/* Frozo (snowman.msf). */
typedef enum FrozoAnim {
    FROZO_ANIM_STAND = 0,    /* stand_loop */
    FROZO_ANIM_STAND_A = 1,  /* sno_stand_a */
    FROZO_ANIM_STAND_B = 2,  /* sno_stand_b */
    FROZO_ANIM_RADIO = 3,    /* sno_radio_a */
    FROZO_ANIM_STAND_AC = 4, /* stand_ac: grabbing the frog */
    FROZO_ANIM_AC = 5        /* ac: the swing */
} FrozoAnim;

/* The Mammoth (mammoth.msf). */
typedef enum MammothAnim {
    MAMMOTH_ANIM_STAND = 0, /* moth_stand */
    MAMMOTH_ANIM_AC = 1     /* moth_ac2 */
} MammothAnim;

/* The gashapon machine (gashpong.msf). */
typedef enum GashaponMachineAnim {
    GASHAPON_ANIM_STAND = 0, /* stand */
    GASHAPON_ANIM_SHAKE = 1, /* yusuri */
    GASHAPON_ANIM_AC = 2     /* ac */
} GashaponMachineAnim;

/* The shop's hand (hand.msf). */
typedef enum ShopHandAnim {
    SHOP_HAND_ANIM_STAND = 0,   /* stand_loop */
    SHOP_HAND_ANIM_AC = 1,      /* ac */
    SHOP_HAND_ANIM_STAND_2 = 2, /* stand_loop2 */
    SHOP_HAND_ANIM_PUSH = 3     /* push1 */
} ShopHandAnim;

/* The characters on the results screens (a_*.msf). A few add a sixth,
 * *_bad_loop. */
typedef enum AwardAnim {
    AWARD_ANIM_STAND = 0,      /* *_stand */
    AWARD_ANIM_VERY_HAPPY = 1, /* *_veryhappy */
    AWARD_ANIM_HAPPY = 2,      /* *_happy */
    AWARD_ANIM_BAD = 3,        /* *_bad */
    AWARD_ANIM_VERY_BAD = 4,   /* *_verybad */
    AWARD_ANIM_BAD_LOOP = 5    /* *_bad_loop */
} AwardAnim;

/* Sluggy as the results screens' referee (a_nulp.msf): the award set,
 * then calling the winner. */
typedef enum AwardSluggyAnim {
    AWARD_SLUGGY_ANIM_STAND = 0,           /* re_stand */
    AWARD_SLUGGY_ANIM_VERY_HAPPY = 1,      /* re_veryhappy */
    AWARD_SLUGGY_ANIM_HAPPY = 2,           /* re_happy */
    AWARD_SLUGGY_ANIM_BAD = 3,             /* re_bad */
    AWARD_SLUGGY_ANIM_VERY_BAD = 4,        /* re_verybad */
    AWARD_SLUGGY_ANIM_STAND_N = 5,         /* re_stand_n */
    AWARD_SLUGGY_ANIM_WIN_RIGHT_IN = 6,    /* re_stand_win_R */
    AWARD_SLUGGY_ANIM_WIN_RIGHT = 7,       /* re_win_R_loop */
    AWARD_SLUGGY_ANIM_WIN_RIGHT_OUT = 8,   /* re_win_R_stand */
    AWARD_SLUGGY_ANIM_WIN_LEFT_IN = 9,     /* re_stand_win_L */
    AWARD_SLUGGY_ANIM_WIN_LEFT = 10,       /* re_win_L_loop */
    AWARD_SLUGGY_ANIM_WIN_LEFT_OUT = 11,   /* re_win_L_stand */
    AWARD_SLUGGY_ANIM_DRAW_IN = 12,        /* re_stand_draw */
    AWARD_SLUGGY_ANIM_DRAW = 13,           /* re_draw_loop */
    AWARD_SLUGGY_ANIM_DRAW_OUT = 14,       /* re_draw_stand */
    AWARD_SLUGGY_ANIM_HIDE_IN = 15,        /* re_hide_stand */
    AWARD_SLUGGY_ANIM_HIDE_IN_LOOP = 16,   /* re_hide_stand_loop */
    AWARD_SLUGGY_ANIM_HIDE = 17,           /* re_hide_loop */
    AWARD_SLUGGY_ANIM_HIDE_OUT = 18        /* re_hide_loop_stand */
} AwardSluggyAnim;

#endif
