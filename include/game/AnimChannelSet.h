#ifndef GAME_ANIMCHANNELSET_H
#define GAME_ANIMCHANNELSET_H

#include <dolphin/types.h>

/* Confirmed via SetAnimChannelNodeFlag.c (TRUE 100%): +2 u16 count,
 * +4 void** array of per-channel node pointers. Fields beyond these
 * (including +0) are unconfirmed - not the same object as
 * SwitchAnimChannel.c/SeekAnimChannel.c's own local "channelSet"
 * (that one is a separately-computed bank pointer, anim->0xD0's raw
 * value plus a 0x10/0x30 byte offset - a different base address, not
 * yet proven to share this same layout). */
typedef struct AnimChannelSet {
    u8 pad[2];
    u16 count;   /* @0x2 */
    void **nodes; /* @0x4 */
} AnimChannelSet;

#endif
