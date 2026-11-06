/* Converts the game's big-endian data files to native byte order after
 * they are loaded. Each function handles one file format, in place. */
#include <dolphin/types.h>

#include "game/Font.h"
#include "game/TexBindingCache.h"

static inline u16 Swap16(u16 v) { return __builtin_bswap16(v); }
static inline u32 Swap32(u32 v) { return __builtin_bswap32(v); }

#define SWAP16(field) ((field) = Swap16(field))
#define SWAP32(field) ((field) = Swap32(field))

void PortSwapTexImageDesc(TexImageDesc *image) {
    SWAP16(image->width);
    SWAP16(image->height);
    SWAP16(image->flags);
    SWAP32(image->size);
}

void PortSwapTexturePair(TexturePair *pair) {
    if (pair == NULL) {
        return;
    }
    SWAP32(pair->firstOffset);
    SWAP32(pair->secondOffset);
    SWAP32(pair->endOffset);
    PortSwapTexImageDesc(TexturePairFirst(pair));
    PortSwapTexImageDesc(TexturePairSecond(pair));
}
