#ifndef GAME_READSEARCHTABLEWORD_H
#define GAME_READSEARCHTABLEWORD_H

#include <dolphin/types.h>

struct LevelData;

/* Word `word` of record `record` of the table StartTableSearch searched,
 * or -1 past its last record. */
s32 ReadSearchTableWord(struct LevelData *level, s32 record, s32 word);

#endif
