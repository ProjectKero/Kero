#include <dolphin/types.h>

/* g_useSyncDvdRead (0x8029C054) selects between ServiceStreamBuffer's sync
 * vs async DVD read path (see game/StreamBuffer.c). Both true 100% - each
 * body is a single trivial store, self-evident from the code alone, so
 * dropping the "Maybe" prefix here (unlike most other descriptively-named
 * functions in this project, where the prefix stays even at true 100%
 * because the semantic role is still somewhat inferred - see
 * MaybeSetChannelParams/MaybeSetRenderOption). Graduated out of
 * game/sweep/sweep_8012E548.c per this project's sweep-file-graduation
 * convention. */
extern s32 g_useSyncDvdRead;

void SetAsyncDvdRead(void) {
    g_useSyncDvdRead = 0;
}

void SetDvdReadMode(s32 useSync) {
    g_useSyncDvdRead = useSync;
}
