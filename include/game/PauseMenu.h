#ifndef GAME_PAUSEMENU_H
#define GAME_PAUSEMENU_H

/* The pause menu's steps (WorldHubState.pauseMenuStep, LevelData.pauseMenuStep). */
typedef enum PauseMenuStep {
    PAUSE_MENU_PAUSED = 0,       /* the plain PAUSED box; START resumes */
    PAUSE_MENU_OPEN_CHOICES = 1, /* opens the CONTINUE/QUIT popup */
    PAUSE_MENU_CHOOSE = 2,       /* waits for CONTINUE or QUIT */
    PAUSE_MENU_CONFIRM_QUIT = 3, /* the "Quit Game?" Yes/No popup */
} PauseMenuStep;

/* DrawPauseBox's boxes (g_pauseBoxUvRects). */
typedef enum PauseBox {
    PAUSE_BOX_PAUSED = 0,    /* "PAUSED" */
    PAUSE_BOX_QUIT_GAME = 1, /* "Quit Game?" */
} PauseBox;

#endif
