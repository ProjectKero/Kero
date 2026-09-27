#include <dolphin/types.h>
#include "game/SoundGroupStack.h"
#include "game/SoundBankState.h"
#include "game/GameHeap.h"
#include "musyx/musyx.h"

/* The header of an ambient track's sound data: the byte offsets of the
 * four parts sndPushGroup takes. The samples come last. */
typedef struct SoundGroupData {
    u32 unk00;
    u32 projectOffset;
    u32 sampleDirOffset;
    u32 poolOffset;
    u32 samplesOffset;
} SoundGroupData;

/**
 * @note Address: 0x800CD5D4
 * @note Size: 0x2C
 *
 * The group id on top of the sound group stack, or -1 when it is empty.
 */
s32 GetTopSoundGroup(void) {
    SoundBankState *state = &g_songBankState;

    if (state->groupStackDepth != 0) {
        return state->groupStack[state->groupStackDepth - 1].groupId;
    }
    return -1;
}

/**
 * @note Address: 0x800CD600
 * @note Size: 0x60
 *
 * Pops the top sound group and frees its data.
 */
void PopSoundGroup(s32 groupId) {
    SoundGroupRecord *record = &g_songBankState.groupStack[g_songBankState.groupStackDepth - 1];

    g_songBankState.groupStackDepth--;

    sndPopGroup();
    g_songBankState.freeFn(record->data);
}

/**
 * @note Address: 0x800CD660
 * @note Size: 0xBC
 *
 * Pushes ambient track `trackId`'s sound data as a MusyX sound group,
 * then shrinks `data` to end where the samples begin (MusyX has copied
 * them out). Returns the new record's stack index.
 *
 * NonMatching: retail computes the (u16) group id argument before the
 * register saves and moves it into r4 afterwards; ours computes it
 * straight into r4.
 */
s32 PushSoundGroup(s32 trackId, void *data) {
    SoundGroupData *header = data;
    SoundGroupRecord *record;
    u8 index = g_songBankState.groupStackDepth;

    record = &g_songBankState.groupStack[index];
    g_songBankState.groupStackDepth++;

    record->groupId = trackId;
    record->project = (u8 *) header + header->projectOffset;
    record->sampleDir = (u8 *) header + header->sampleDirOffset;
    record->pool = (u8 *) header + header->poolOffset;
    record->samples = (u8 *) header + header->samplesOffset;
    sndPushGroup(record->project, trackId, record->samples, record->sampleDir, record->pool);
    record->data = Z_Realloc(data, header->samplesOffset);
    return index;
}
