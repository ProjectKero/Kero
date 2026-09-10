#ifndef _GAME_GAMEHEAP
#define _GAME_GAMEHEAP

#include <dolphin/types.h>
#include <dolphin/os.h>

/* Free-block header for the game's custom heap allocator. size/flag/magic/
 * prev/next offsets confirmed via disasm of both GameHeapAlloc and
 * InitGameHeap; the struct's total size (0x20) and the padding past `next`
 * are inferred from neither function touching bytes past offset 0xc in
 * either embedded block, not independently confirmed byte-by-byte. */
typedef struct GameHeapBlock {
    /* 0x00 */ u32 size;
    /* 0x04 */ u16 flag;
    /* 0x06 */ u16 magic;
    /* 0x08 */ struct GameHeapBlock *prev;
    /* 0x0C */ struct GameHeapBlock *next;
    /* 0x10 */ u8 pad[0x10];
} GameHeapBlock; /* size 0x20 */

typedef struct GameHeap {
    /* 0x00 */ u32 size;
    /* 0x04 */ u8 pad04[0x8];
    /* 0x0C */ GameHeapBlock *firstFreeBlock;
    /* 0x10 */ GameHeapBlock sentinel;
    /* 0x30 */ u8 pad30[0x10];
    /* 0x40 */ GameHeapBlock firstBlock;
} GameHeap;

/* Fixed OSMutex instance shared by InitGameHeap and GameHeapAlloc - real
 * address 0x80297590, size 0x18 (matches OSMutex exactly), confirmed via
 * disasm of both functions. Retail's own compiled reference to this global
 * is a bare lis/addi literal with no relocation at all (confirmed via
 * raw_bytes_match) rather than the normal relocated-symbol reference a
 * plain `extern OSMutex` produces here - an unexplained addressing-strategy
 * difference (same general class as other far-vs-literal-addressing gaps
 * elsewhere in this project), not chased further; a real named extern is
 * used regardless since a magic-number cast is certainly not what the
 * original source had. */
extern OSMutex g_gameHeapMutex;

/* real address 0x8029C858, .sbss, size 0x8 (only the first 4 bytes are
 * confirmed used - the pointer itself; the remaining 4 bytes' purpose is
 * unconfirmed). Holds the one live GameHeap instance. */
extern GameHeap *g_gameHeap;

void InitGameHeap(void);
void *GameHeapAlloc(u32 size);
void GameHeapFree(void *ptr); /* real: 8 real call sites all match the "GameHeapFree(ptr); ptr = 0;" idiom */
void *Z_Realloc(void *ptr, s32 newSize); /* was fn_80127D5C, see game/Z_Realloc.c */

#endif
