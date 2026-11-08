#ifndef GAME_SFXIDS_H
#define GAME_SFXIDS_H

/* Sound effect ids, as passed to PlayUISound, PlaySfx, PlaySfxAtPositionB,
 * SpawnSfxEmitterActor and the rest of the sound calls.
 *
 * The ids are one space shared by every sound bank (g_sfxBanks): each bank
 * owns its own range, so an id means the same sound wherever it is played,
 * but it only sounds while its bank is loaded.
 *   0x000-0x00F  vbu.sfx, vki.sfx      character voices
 *   0x010-0x03E  awd.sfx               awards
 *   0x03F-0x04F  shp.sfx               the hub ship, shop and Gashapon
 *   0x050-0x0C9  vnu.sfx .. vmc.sfx    character voices
 *   0x0CA-0x0E0  spc.sfx               Hypnotron
 *   0x0E1-0x0F1  ice.sfx               Frosticle
 *   0x0F2-0x100  fir.sfx               Lavatron
 *   0x101-0x115  cty.sfx               Techtron
 *   0x116-0x129  grn.sfx               Ribbetopia
 *   0x12A-0x176  krf.sfx               shared course sounds
 *   0x177-0x18F  sys.sfx               menus and other system sounds
 *
 * Only the ids the game code names are listed; scripts play others. */
enum SfxId {
    SFX_SHOP_PURCHASE = 0x3F,                /* shop: the purchase starts */
    SFX_COIN = 0x42,                         /* paying: Gashapon coin, shop money counting down */
    SFX_GASHAPON_CRANK = 0x43,
    SFX_GASHAPON_TILT = 0x44,
    SFX_GASHAPON_PRIZE = 0x45,
    SFX_SHOP_ITEM_PLACED = 0x46,             /* shop: the bought item is back in place */
    SFX_HUB_IDLE = 0x49,                     /* the hub player's idle animation */
    SFX_FOLLOWER_STEP_1 = 0x4A,              /* the hub follower's footsteps */
    SFX_FOLLOWER_STEP_2 = 0x4B,
    SFX_COURSE_SELECT_OPEN = 0x4D,
    SFX_COURSE_SELECT_CLOSE = 0x4E,
    SFX_PLANET_TURNED_IN = 0x4F,             /* course select: the planet has turned in */
    SFX_HYPNOTRON_LAND = 0xCA,
    SFX_METEOR_CRATER_GRAB = 0xCB,
    SFX_UFO_HOLD = 0xCC,                     /* loops while the UFO holds the frog */
    SFX_UFO_RELEASE = 0xCD,                  /* UFO: the hold ends */
    SFX_SLIMY_GRAB = 0xCE,
    SFX_SLIMY_APPEAR = 0xCF,                 /* Slimy: shows itself when the frog leaves, or throws the frog */
    SFX_TUBE_GRAB = 0xD0,
    SFX_TUBE_SLIDE = 0xD1,
    SFX_TUBE_LEAVE = 0xD2,
    SFX_BLACK_HOLE_ACTIVE = 0xD3,
    SFX_BLACK_HOLE_ENTER = 0xD4,
    SFX_BLACK_HOLE_EXIT = 0xD5,
    SFX_UFO_HUM = 0xD6,
    SFX_BUBBLE_POST_HIT = 0xD8,
    SFX_ELEVATOR_RUN = 0xD9,
    SFX_SLIMY_PULL = 0xDA,                   /* Slimy: starts pulling */
    SFX_HYPNOTRON_WALL_SPLAT = 0xDB,
    SFX_HYPNOTRON_TELEPORT = 0xDC,
    SFX_HYPNOTRON_TELEPORT_LAUNCH = 0xDD,
    SFX_ELEVATOR_STOP = 0xDE,
    SFX_HYPNOTRON_SWITCH_CATCH = 0xDF,
    SFX_HYPNOTRON_SWITCH_FLIP = 0xE0,
    SFX_FROSTICLE_LAND = 0xE1,
    SFX_FROSTICLE_WALL_SPLAT = 0xE3,
    SFX_FROSTICLE_TRAMPOLINE_PRESS = 0xE4,
    SFX_FROSTICLE_TRAMPOLINE_LAUNCH = 0xE5,
    SFX_BLIZZARD_WAIT_LOOP = 0xE6,           /* Blizzard Monster: loops while it waits */
    SFX_BLIZZARD_CHASE_LOOP = 0xE7,          /* Blizzard Monster: loops once it goes for the frog */
    SFX_FROSTICLE_TELEPORT = 0xE8,
    SFX_FROSTICLE_TELEPORT_LAUNCH = 0xE9,
    SFX_FROZO_GRAB = 0xEA,
    SFX_FROZO_SWING = 0xEB,
    SFX_FLYING_WHALE_STOP_WAIT = 0xEC,       /* Flying Whale: stops waiting */
    SFX_FLYING_WHALE_CALL = 0xED,            /* now and then while it waits */
    SFX_FROSTICLE_CONVEYOR = 0xEE,
    SFX_TARGET_CATCH = 0xEF,
    SFX_FLYING_WHALE_HOLD = 0xF0,            /* loops while it holds the frog */
    SFX_LAVATRON_LAND = 0xF2,
    SFX_LAVATRON_NO_GROUND_LAND = 0xF3,      /* Lavatron's no-ground landing, which Lavatron never plays */
    SFX_LAVA_BOUNCE = 0xF4,
    SFX_CHOMP = 0xF5,                        /* Chomp */
    SFX_CHOMP_LOOP = 0xF6,                   /* Chomp, looping */
    SFX_CHOMP_THROW = 0xF7,
    SFX_SMUSHY = 0xF8,                       /* Smushy */
    SFX_SMUSHY_THROW = 0xF9,
    SFX_LAVATRON_TELEPORT = 0xFA,
    SFX_LAVATRON_TELEPORTER_LAUNCH = 0xFB,   /* Lavatron teleporter launch; Clod */
    SFX_BUBBLE_GHOST = 0xFD,                 /* Bubble Ghost */
    SFX_BUBBLE_GHOST_SPIN = 0xFE,
    SFX_BUBBLE_GHOST_SPIN_END = 0xFF,        /* Bubble Ghost: the spin ends; its effect starts */
    SFX_LAVATRON_WALL_SPLAT = 0x100,
    SFX_TECHTRON_LAND = 0x101,
    SFX_TECHTRON_LAND_COURSE_11 = 0x102,     /* Techtron's landing on course 0x11 */
    SFX_TECHTRON_NO_GROUND_LAND = 0x103,     /* Techtron's no-ground landing */
    SFX_SPIDER_WEB_CATCH_INNER = 0x105,
    SFX_SPIDER_WEB_CATCH_OUTER = 0x106,
    SFX_SPIDER_WEB_LAUNCH = 0x107,
    SFX_TECHTRON_WALL_SPLAT = 0x108,
    SFX_SPIN_SWITCH_HIT = 0x109,
    SFX_TECHTRON_CONVEYOR = 0x10A,
    SFX_FROG_LAUNCHER_AIM_SHOWN = 0x10B,     /* Frog Launcher: the aim curve shows */
    SFX_FROG_LAUNCHER_AIM_STEP = 0x10D,      /* Frog Launcher: later aim curve steps */
    SFX_CRANE_ARM_START = 0x10E,
    SFX_CRANE_ARM_TWO_SECONDS = 0x10F,       /* Crane Arm: two seconds after it starts */
    SFX_TECHTRON_SWITCH_CATCH = 0x110,
    SFX_TECHTRON_SWITCH_FLIP = 0x111,
    SFX_BUBBLE_TOWER_LOOP = 0x112,
    SFX_BUBBLE_TOWER_TURN_END = 0x113,       /* Bubble Tower: a turn ends */
    SFX_LAUNCH_PAD_FINISH = 0x114,           /* Launch Pad */
    SFX_LAUNCH_PAD_BUBBLES_START = 0x115,      /* Launch Pad: its bubbles start */
    SFX_RIBBETOPIA_LAND = 0x116,
    SFX_RIBBETOPIA_LAND_GROUND_100 = 0x117,  /* Ribbetopia's landing on ground kind 0x100 */
    SFX_RIBBETOPIA_NO_GROUND_LAND = 0x118, /* the shot-lost splat: Ribbetopia's entry of g_landingSurfaceSfxIds' no-ground row */
    SFX_RIBBETOPIA_WALL_SPLAT = 0x119,
    SFX_RIBBETOPIA_TELEPORT = 0x11A,
    SFX_RIBBETOPIA_TELEPORT_LAUNCH = 0x11B,
    SFX_LILY_PAD_LAND = 0x11C,
    SFX_DINO_BIRD_TAKE_OFF = 0x11D,          /* Dino Bird: takes off with the frog */
    SFX_DINO_BIRD_CATCH = 0x11E,
    SFX_DINO_BIRD_CALL = 0x11F,              /* now and then while it carries */
    SFX_SALAMANDER_PICK_UP = 0x120,
    SFX_SALAMANDER_CARRY = 0x121,
    SFX_SALAMANDER_THROW = 0x122,
    SFX_TINY_TEE_STEP_ON = 0x123,            /* Tiny Tee: the frog steps on */
    SFX_TINY_TEE_HOLD_LOOP = 0x124,          /* Tiny Tee: loops while it holds the frog */
    SFX_MAMMOTH_STATE_2 = 0x126,             /* Mammoth */
    SFX_MAMMOTH_ANIM_MARK = 0x127,           /* Mammoth */
    SFX_SALAMANDER_RELEASE = 0x128,          /* Salamander */
    SFX_DIRT_CLOD_PUFF = 0x129,
    SFX_AIM_UP_DOWN = 0x12B,                 /* aiming: up or down pressed */
    SFX_AIM_LEFT_RIGHT = 0x12C,              /* aiming: left or right pressed */
    SFX_LAUNCH = 0x12E,
    SFX_LAUNCH_WEAK = 0x12F,
    SFX_LAUNCH_PERFECT = 0x130,
    SFX_FROG_EAT_LOW_COLOR = 0x131,          /* frog color 0-3 taken on landing; an item fed to the frog */
    SFX_FROG_EAT_HIGH_COLOR = 0x132,         /* frog color 4 and up taken on landing */
    SFX_COMBO_1 = 0x133,
    SFX_COMBO_2 = 0x134,
    SFX_COMBO_3 = 0x135,
    SFX_COMBO_4 = 0x136,                     /* and every combo after */
    SFX_COUNTDOWN_3 = 0x138,
    SFX_COUNTDOWN_2 = 0x139,
    SFX_COUNTDOWN_1 = 0x13A,
    SFX_COUNTDOWN_0 = 0x13B,
    SFX_FROG_LANDED = 0x13C,                 /* the frog has landed */
    SFX_FROG_STRIKE = 0x140,                /* the thrown frog leaves the hand; most frogs */
    SFX_FROG_STRIKE_POUNCER_FLIPPY = 0x141, /* frog release: Pouncer and Flippy */
    SFX_FROG_STRIKE_LIL_LUNK = 0x142,
    SFX_FROG_STRIKE_WADSWORTH = 0x143,
    SFX_PUTT = 0x144,           /* a putt (LEVEL_FLAG_PUTT) */
    SFX_LAUNCHED_FROG_NORMAL = 0x145,          /* launched frog, normal launch */
    SFX_LAUNCHED_FROG_WEAK = 0x146,            /* launched frog, weak launch */
    SFX_LAUNCHED_FROG_PERFECT = 0x147,         /* launched frog, perfect launch */
    SFX_GROUND_TOUCH = 0x148,                /* first touch of the ground; Wadsworth's is 0x149 */
    SFX_GROUND_TOUCH_WADSWORTH = 0x149,
    SFX_LANDING_BOUNCE = 0x14A,              /* an accepted landing bounce; MOVEMENT_POSE_LAUNCH_LOCKED and MOVEMENT_POSE_LAUNCH; Wadsworth's is 0x14B */
    SFX_LANDING_BOUNCE_WADSWORTH = 0x14B,
    SFX_TRACK_ENTER = 0x14C,
    SFX_LAVA_BOUNCE_EXTRA = 0x14D,           /* with SFX_LAVA_BOUNCE */
    SFX_LAND_ROUGH_GROUND = 0x14E,           /* landing on ground kinds 0x200, 0x800 and 0xA00; Lavatron teleporter entry */
    SFX_MOVEMENT_LOOP = 0x14F,
    SFX_SPLASH = 0x150,                      /* the frog splashes into a liquid (StartSplash) */
    SFX_FROG_SWIM = 0x152,              /* played on starting to swim; Dipsy's is 0x153 */
    SFX_FROG_SWIM_DIPSY = 0x153,
    SFX_FROG_LET_GO_BIRD_WHALE = 0x154,      /* Dino Bird and Flying Whale let the frog go */
    SFX_ITEM_USE_GUARD_GROUP = 0x155,        /* items: Frog-Guard, Super-Spring, Frocket, Scuba-Frog, Rock */
    SFX_ITEM_USE_WING_GROUP = 0x156,         /* items: Wing, Insta-Ice, Fly-Bye, De-Bouncer, Lucky Plaque */
    SFX_ITEM_USE_PUMP_GROUP = 0x157,         /* items: Jump-Pump, FlyDar, Slo-Mo Maker */
    SFX_ITEM_USE_POWER_STAR = 0x158,         /* item: Power-Star */
    SFX_EAT_FLY = 0x159,
    SFX_MYSTERY_SPACE_EVENT = 0x15D,         /* Mystery Space */
    SFX_HIT_BOMB_LAUNCH_PAD_UFO = 0x15E,     /* Bomb, Launch Pad, UFO hit */
    SFX_METEOR_CRATER_LAUNCH = 0x15F,        /* Meteor Crater */
    SFX_HOLD_RELEASE = 0x160,                /* Clod, Launch Pad, Mammoth, Frozo */
    SFX_CLOUD_CATCH = 0x161,
    SFX_CLOUD_CATCH_2 = 0x162,               /* the cloud catch on cloud 2 */
    SFX_CLOUD_LIGHTNING = 0x163,
    SFX_FLY_0 = 0x165,                       /* fly kind 0, near the frog */
    SFX_FLY_1 = 0x166,
    SFX_FLY_2 = 0x167,
    SFX_BONUS_BUBBLE_HIT = 0x168,
    SFX_COMBO_PENALTY = 0x169,
    SFX_GLOW_RINGS_MARKER = 0x16A,           /* walker animation marker, with the glow rings */
    SFX_TRAMPOLINE_PRESS = 0x16D,
    SFX_TRAMPOLINE_LAUNCH = 0x16E,
    SFX_PIECE_BURST = 0x16F,
    SFX_SNAKE_BITE = 0x170,
    SFX_SNAKE_HOLD = 0x171,
    SFX_GIVE_UP = 0x174,                     /* Champion mode: the GIVE UP banner (stroke limit) */
    SFX_MYSTERY_SPACE_GRAB = 0x176,
    SFX_MENU_CURSOR = 0x177,
    SFX_MENU_SELECT = 0x178,
    SFX_MENU_DECIDE = 0x179,                 /* a choice that moves on to the next screen */
    SFX_MENU_CANCEL = 0x17B,
    SFX_MENU_NOT_ALLOWED = 0x17C,            /* menus: not allowed; Frosticle and Hypnotron no-ground landings; Clod */
    SFX_PAUSE = 0x180,
    SFX_MESSAGE_CLOSE = 0x181,
    SFX_UNLOCK_NOTICE_OPEN = 0x182,
    SFX_WIDGET_CLOSE = 0x183,                /* a widget closes; a scorecard row comes in */
    SFX_MENU_CHANGE = 0x184,                 /* grid cursor moves (Picwick, shop, Vs), setting changes */
    SFX_OVERHEAD_VIEW = 0x185,
    SFX_PANEL_OPEN = 0x187,
    SFX_PANEL_CLOSE = 0x188,
    SFX_TALLY_START = 0x189,
    SFX_TALLY_END = 0x18B,
    SFX_MYSTERY_SPACE_TURN = 0x18C,          /* Mystery Space */
    SFX_HUB_STEP_1 = 0x18D,                  /* the hub player's footsteps */
    SFX_HUB_STEP_2 = 0x18E,
    SFX_TALLY_ROLL = 0x18F
};

#endif
