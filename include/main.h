#ifndef _MAIN_H
#define _MAIN_H

#include <dolphin/types.h>

extern volatile BOOL g_resetInProgress;
extern BOOL g_resetButtonPressed;
extern volatile BOOL g_resetHandled;
/* Set by the drive-status thread while the drive needs attention; MainLoop
 * then skips normal updates and draws the disc-error screen instead. */
extern volatile BOOL g_frameUpdateSuspended;
/* Set once the boot-time card read has loaded a save; lets START skip the
 * front end's timed waits. */
extern BOOL g_bootSaveLoaded;

void OnMovieDestroyed(void);
void OnMoviePrepared(void);

#endif /* _MAIN_H */
