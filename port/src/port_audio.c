/* Audio stand-ins until the MusyX banks are converted to native byte order.
 * Pushing a big-endian group makes the synth walk garbage offsets, so for
 * now groups are refused and the game plays silence. */
#include <stdbool.h>
#include <stdio.h>

#include <musyx/musyx.h>

bool __wrap_sndPushGroup(void *prj_data, SND_GROUPID gid, void *samples, void *sampdir, void *pool) {
    static bool logged;

    (void) prj_data;
    (void) samples;
    (void) sampdir;
    (void) pool;
    if (!logged) {
        printf("[kero] audio: sound groups not loaded yet (group %d)\n", gid);
        logged = true;
    }
    return false;
}

/* No group was pushed, so there is none to pop. */
bool __wrap_sndPopGroup(void) {
    return true;
}
