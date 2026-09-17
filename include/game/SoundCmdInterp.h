#ifndef GAME_SOUNDCMDINTERP_H
#define GAME_SOUNDCMDINTERP_H

#include <dolphin/types.h>

/* Per-session state for the sound-effect/mixing command-stream
 * interpreter (game/fn_801202C4.c and its opcode-handler siblings). One
 * instance is bump-allocated (0x6BC bytes, DCZeroRange'd) out of a
 * caller-supplied scratch arena by MaybeParseSoundCommandStream at the
 * start of a parse, and freed implicitly when the arena itself is
 * reclaimed - there is no explicit teardown here.
 *
 * Field roles below +0x680 are only partially confirmed: `blockTable`
 * models the 0x680-byte prefix region as opaque bytes because its real
 * record layout (written by the still-undecompiled opcode-0xC4 helper
 * cluster fn_80120B60/fn_80120D40/fn_80120E30/fn_80120E98, consumed by
 * fn_801210A8) was not fully reverse engineered this pass - up to 4
 * 0xE0-byte block records starting at +0x300 were identified structurally
 * (index = a per-block header nibble pair), each addressed via raw
 * pointer-offset casts from those functions rather than through this
 * struct. */
typedef struct SoundCmdParseState {
    u8 blockTable[0x680];  /* +0x000 - see file comment above */
    u8 tag0;                /* +0x680 - a fixed marker byte read from the
                              * stream and stored back verbatim by
                              * MaybeParseSoundStreamHeader; must equal
                              * 0x22 */
    u8 chan0Hi;              /* +0x681 - channel-routing nibble pair 0
                               * (high), set by MaybeParseSoundChannelRouting,
                               * validated against builtBlockMask */
    u8 chan0Lo;              /* +0x682 */
    u8 pad683;
    u16 readPos0;             /* +0x684 - zeroed by
                                * MaybeParseSoundChannelRouting; not
                                * otherwise written/read by this cluster */
    u8 tag1;                   /* +0x686 - same as tag0, but must equal
                                 * 0x11 */
    u8 chan1Hi;                 /* +0x687 - channel-routing nibble pair 1 */
    u8 chan1Lo;                  /* +0x688 */
    u8 pad689;
    u16 readPos1;                  /* +0x68A */
    u8 tag2;                        /* +0x68C - same as tag0/tag1, must
                                      * equal 0x11 */
    u8 chan2Hi;                      /* +0x68D - channel-routing nibble
                                       * pair 2 */
    u8 chan2Lo;                       /* +0x68E */
    u8 pad68F;
    u16 readPos2;                      /* +0x690 */
    u16 sampleCount;            /* +0x692 - set by MaybeParseSoundStreamHeader
                                  * from 2 stream bytes; a format/sample-count
                                  * tag also compared against 0x200/0x280 by
                                  * MaybeRunSoundCommandStream to pick which
                                  * per-frame mixer to drive. */
    u16 endPos;                  /* +0x694 - set by MaybeParseSoundStreamHeader;
                                   * upper bound for MaybeRunSoundCommandStream's
                                   * startPos/endPos mixing loop. */
    u16 blockCount;               /* +0x696 - ceil(sampleCount/16), computed by
                                    * MaybeParseSoundChannelRouting */
    u16 startPos;                  /* +0x698 - zeroed at parse start; lower
                                     * bound for MaybeRunSoundCommandStream's
                                     * mixing loop */
    u8 pad69A[2];
    u8 *cursor;                      /* +0x69C - current read position in the
                                       * caller's command byte stream */
    s32 headerWordCache;               /* +0x6A0 - cached first word read via
                                         * cursor by fn_801210A8; real role
                                         * unconfirmed */
    s32 lazyInitValue;                  /* +0x6A4 - initialized to 0x21 at
                                          * parse start; fn_801210A8 branches
                                          * on whether it is still 0x21 */
    u8 builtBlockMask;                    /* +0x6A8 - bit N set once opcode
                                            * 0xC4 has built block-table
                                            * record N (fn_80120B60) */
    u8 unk6A9;                              /* +0x6A9 - set to 1 by
                                              * MaybeParseSoundStreamTrailer
                                              * (opcode 0xDD) */
    u16 unk6AA;                              /* +0x6AA - set by
                                               * MaybeParseSoundStreamTrailer
                                               * from 2 stream bytes */
    u16 unk6AC;                               /* +0x6AC - copy of unk6AA */
    u8 pad6AE[2];
    s32 outArg0;                                /* +0x6B0 - passthrough copy
                                                   * of MaybeParseSoundCommandStream's
                                                   * 2nd argument */
    s32 outArg1;                                  /* +0x6B4 - passthrough
                                                     * copy of the 3rd
                                                     * argument */
    s32 outArg2;                                    /* +0x6B8 - passthrough
                                                       * copy of the 4th
                                                       * argument */
} SoundCmdParseState;                                    /* total size 0x6BC,
                                                            * matches the real
                                                            * DCZeroRange call */

extern SoundCmdParseState *g_soundCmdParseState; /* lbl_8029C850 */
extern s32 g_soundCmdArenaCursor;                /* lbl_8029C84C - bump
                                                    * allocator cursor within
                                                    * the caller-supplied
                                                    * scratch arena */
extern BOOL g_soundCmdInterpEnabled;             /* lbl_8029C854 */

s32 MaybeParseSoundStreamHeader(void);
s32 MaybeParseSoundChannelRouting(void);
void MaybeParseSoundStreamTrailer(void);
s32 MaybeBuildSoundCommandBlockTable(void);
void MaybeRunSoundCommandStream(s32 arg0, s32 arg1, s32 arg2);

#endif
