#ifndef GAME_VSSETUPWIZARDSTATE_H
#define GAME_VSSETUPWIZARDSTATE_H

#include <dolphin/types.h>
#include "game/ApproachValue.h"
#include "game/LayoutGlyphCells.h"
#include "game/CatalogDisplay.h"
#include "game/LayoutCatalogDisplay.h"
#include "game/ReleaseObjectPoolNodes.h"

struct PadSlot;

/* An icon that eases to its place and size. */
typedef struct VsWizardIcon {
    ApproachValue x;     /* 0x00 */
    ApproachValue y;     /* 0x10 */
    ApproachValue scale; /* 0x20 */
} VsWizardIcon;

/* Where an icon rests: g_vsWizardIconPos holds one per entry of
 * VsSetupWizard.icons. */
typedef struct VsWizardIconPos {
    u16 x, y;
} VsWizardIconPos;

/* A choice that grows and brightens while highlighted. */
typedef struct VsWizardChoice {
    ApproachValue scale; /* 0x00 */
    ApproachValue alpha; /* 0x10 */
} VsWizardChoice;

/* VsSetupWizard.phase: the wizard's pages, in order. */
typedef enum VsWizardPhase {
    VS_WIZARD_PHASE_IDLE = 0,
    VS_WIZARD_PHASE_RULESET = 1,          /* the scoring choice: total score or hole match */
    VS_WIZARD_PHASE_OPTIONS = 2,          /* how many players (optionCursor 0-3) */
    VS_WIZARD_PHASE_ASSIGN_PLAYERS = 3,   /* controllers to players; refuses a game with no human player */
    VS_WIZARD_PHASE_SELECT_CHARACTER = 4, /* SELECT A CHARACTER AND FROG, one player at a time */
    VS_WIZARD_PHASE_TRANSITION = 5,       /* a short delay (startDelay) before GET READY */
    VS_WIZARD_PHASE_GET_READY = 6         /* each player picks up to five items */
} VsWizardPhase;

/* VsSetupWizard.subState during GET READY */
#define VS_WIZARD_SUB_PICK_LIST 1
#define VS_WIZARD_SUB_ITEM_GRID 2

/* The Vs setup wizard (game state 13), 0x9170 bytes, allocated by
 * InitVsSetupState and freed by ExitVsSetupState. Its icon positions
 * follow g_vsWizardIconPos: each player's 17 items, each player's 5
 * picks, then the list cursor. */
typedef struct VsSetupWizard {
    struct PadSlot *pads[4];       /* 0x000 */
    s32 stickXAccum[4];            /* 0x010: StickToDpad's tilt accumulators */
    s32 stickYAccum[4];            /* 0x020 */
    u8 phase;                      /* 0x030: a VsWizardPhase */
    u8 pickingFrog;                /* 0x031: the picker is on the frog list (1) rather than the character list (0) */
    s8 unused32;                   /* 0x032: set to 1 when a button decides, never read */
    u8 scoringMode;                /* 0x033: which of the two scoring choices is highlighted */
    u8 optionCursor;               /* 0x034: 0-3 */
    u8 slotCursor;                 /* 0x035: 0 to optionCursor */
    u8 pickerValue;                /* 0x036: the character or frog the picker is on */
    u8 activePlayer;               /* 0x037: the player whose items and picks are being set */
    u8 subState;                   /* 0x038: 1 the pick list, 2 the item grid */
    u8 listCursor;                 /* 0x039 */
    u8 gridCursor;                 /* 0x03A: row-major over 5 columns */
    u8 pickCount;                  /* 0x03B */
    u8 playerOrder[4];             /* 0x03C: BuildVsPlayerOrder's pad indices, 4 for none */
    u8 character[4];               /* 0x040: each player character */
    u8 frogKind[4];                /* 0x044: and frog */
    u8 itemEnabled[17];            /* 0x048 */
    u8 picks[4][5];                /* 0x059: per player, item number + 1, 0 for none */
    u8 pickMarkers[4][5];          /* 0x06D */
    u8 textLineCounts[3];          /* 0x081: lines laid out in each of textCells */
    GlyphCell textCells[3][64];    /* 0x084: total score, hole match and no human player texts */
    union {
        ApproachValue tweens[25];  /* 0x984 */
        struct {
            ApproachValue panelX[4];       /* 0x984: the pages slide in from x = 640 */
            ApproachValue playerPanelX[4]; /* 0x9C4 */
            VsWizardChoice scoringChoices[2]; /* 0xA04 */
            ApproachValue optionScale[4];  /* 0xA44 */
            ApproachValue optionAlpha[4];  /* 0xA84 */
            ApproachValue slotScale[4];    /* 0xAC4 */
            ApproachValue gridScale;       /* 0xB04: the item grid, 0.7 while a player picks */
        };
    };
    f32 startDelay;                /* 0xB14: phase 5 counts it down from 1 before the level starts */
    u8 frameCount;                 /* 0xB18 */
    u8 setupPlayer;                /* 0xB19: the player being set up, up to optionCursor */
    u8 unused1A;                   /* 0xB1A: a second frame counter, never read */
    u8 noHumanPlayer;              /* 0xB1B: no player has a controller */
    s32 unlockedCharacters;             /* 0xB1C: bits from the save slot's unlock flags */
    s32 unlockedFrogs;            /* 0xB20 */
    union {
        VsWizardIcon icons[89];    /* 0xB24 */
        struct {
            VsWizardIcon itemIcons[4][17]; /* 0xB24 */
            VsWizardIcon pickIcons[4][5];  /* 0x17E4 */
            VsWizardIcon cursorIcon;       /* 0x1BA4 */
        };
    };
    u8 pad1BD4[0x1CE4 - 0x1BD4];
    CatalogDisplay catalog;        /* 0x1CE4 */
} VsSetupWizard;

/* NULL outside the Vs setup wizard. */
extern VsSetupWizard *g_vsSetupState;

#endif
