#ifndef GAME_CRC32_H
#define GAME_CRC32_H

#include <dolphin/types.h>

u32 Crc32(const u32 *table, u32 crc, const u8 *buf, s32 len);
void MakeCrc32Table(u32 *table);

#endif
