#ifndef GAME_MAIN_H
#define GAME_MAIN_H

#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/DvdDriveStatusThread.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include <dolphin/mtx.h>

void PollForResetOrDiscError(s32 dvdState);

void *DvdDriveStatusThreadMain(DvdDriveStatusThreadState *state);

void ShowDiscErrorMessage(s32 code);

extern char kStrEndOfKeroKeroKingDX[];

extern volatile BOOL g_resetInProgress;
extern BOOL g_resetButtonPressed;
extern volatile BOOL g_resetHandled;
/* Set by the drive-status thread while the drive needs attention; MainLoop
 * then skips normal updates and draws the disc-error screen instead. */
extern volatile BOOL g_frameUpdateSuspended;
/* Set once the boot-time card read has loaded a save; lets START skip the
 * front end's timed waits. */
extern BOOL g_bootSaveLoaded;

void main(void);
void OnMovieDestroyed(void);
void OnMoviePrepared(void);

/* The DVD drive-status thread's state, control block and stack. */
extern DvdDriveStatusThreadState g_dvdDriveStatusThreadState;

s32 StartDvdDriveStatusThread(void);

#endif
