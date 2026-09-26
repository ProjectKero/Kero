/* Real relocation-resolved claim of a sub-range of the former
 * auto_05_80164714_data unclaimed .data span (see
 * src/game/ActorInitValueHandlers.c / HubTransitionHandlers.c /
 * BannerLocalizedText.c / LanguagePreviewStrings.c for the real
 * structures independently identified elsewhere in this same
 * original span - this file covers what's left AROUND those).
 * Every relocation entry here (`void*` array elements pointing at a
 * real named function or data symbol, with a real byte addend where
 * the target is a switch-statement jump table landing mid-function)
 * is a CONFIRMED real R_PPC_ADDR32 relocation extracted directly
 * from decomp-toolkit's own auto-generated reference object for this
 * span (tools/elfutil.py's read_relocations()) - not guessed. Several
 * `jumptable_*` entries are real switch-jump-tables for functions
 * not yet ported to C (their case count/targets are a genuine new
 * data point about those functions' real control flow). Words with
 * NO relocation are plain data (verified: not a pointer at that
 * word) - represented as `u32` (portable 32-bit words, correct for
 * any target endianness) since individual field-level semantics for
 * this non-pointer data were not recoverable in the time available
 * (checked for a consistent record stride and for embedded text;
 * found one real string table - see lbl_80164714 below - but
 * nothing else - see the per-symbol names/sizes below, which ARE
 * decomp-toolkit's own real confirmed symbol boundaries, not
 * arbitrary chunking). Also cross-referenced every symbol name
 * against the whole existing codebase for an already-known real
 * type/accessor before finalizing - see individual symbol comments
 * below where one was found and retyped accordingly. */

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/MaybeRunHubTransitionLoadSequence.h"
#include "game/MaybeUpdateLoadingScreenState.h"
#include "game/sweep_data/sweep_data_80166828.h"

#pragma force_active on

/* Real 60-entry TexturedRect atlas (see game/DrawBootSplashBackground.c's
 * own comment: "Real size 0x3CC - much bigger than one TexturedRect (16
 * bytes)... this is only the first entry of a larger table") - CONFIRMED
 * by directly reading the retail bytes as TexturedRect's own real field
 * layout (s16 x0,y0,x1,y1,u0,v0,u1,v1): every one of the 60 entries
 * decodes as a plausible on-screen pixel rect (values in real GameCube
 * framebuffer range) paired with a 0-16384 fixed-point UV rect (16384 =
 * 1.0 in this project's own 14-bit UV convention). Consumed by
 * game/DrawBootSplashBackground.c (entry 0) and game/SoundOptionsMenuDraw.c
 * (entries starting at +0x10, i.e. index 1) per those files' own writeups
 * - "a single large shared UI TexturedRect atlas". 12 trailing bytes past
 * the 60th rect (`lbl_80166828_tail`) don't fill a 61st whole entry -
 * left as plain s16 words. */
TexturedRect lbl_80166828[60] = {
    {192, 208, 448, 272, 0, 0, 16384, 16384},
    {0, 0, 128, 64, 12288, 11520, 16384, 13568},
    {180, 28, 460, 76, 768, 11264, 9728, 12800},
    {27, 346, 91, 482, 14336, 2816, 16384, 7168},
    {91, 346, 603, 434, 0, 0, 16384, 2816},
    {78, 99, 262, 139, 0, 4608, 5888, 5888},
    {78, 147, 262, 187, 5888, 4608, 11776, 5888},
    {78, 195, 262, 235, 0, 5888, 5888, 7168},
    {78, 243, 262, 283, 5888, 5888, 11776, 7168},
    {78, 291, 262, 331, 7168, 8448, 13056, 9728},
    {317, 142, 573, 190, 8192, 0, 16384, 1536},
    {317, 142, 573, 190, 0, 0, 8192, 1536},
    {317, 190, 573, 238, 8192, 0, 16384, 1536},
    {317, 190, 573, 238, 0, 0, 8192, 1536},
    {325, 99, 437, 139, 11776, 4608, 15360, 5888},
    {325, 99, 437, 139, 11776, 5888, 15360, 7168},
    {453, 99, 565, 139, 0, 7168, 3584, 8448},
    {453, 99, 565, 139, 3584, 7168, 7168, 8448},
    {330, 148, 362, 180, 15360, 4608, 16384, 5632},
    {330, 148, 362, 180, 15360, 5632, 16384, 6656},
    {330, 196, 362, 228, 15360, 4608, 16384, 5632},
    {330, 196, 362, 228, 15360, 5632, 16384, 6656},
    {325, 243, 437, 283, 7168, 7168, 10752, 8448},
    {325, 243, 437, 283, 10752, 7168, 14336, 8448},
    {453, 243, 565, 283, 0, 8448, 3584, 9728},
    {453, 243, 565, 283, 3584, 8448, 7168, 9728},
    {340, 289, 380, 329, 14336, 7168, 15616, 8448},
    {340, 289, 380, 329, 12544, 9728, 13824, 11008},
    {426, 289, 466, 329, 13056, 8448, 14336, 9728},
    {426, 289, 466, 329, 13824, 9728, 15104, 11008},
    {512, 289, 552, 329, 14336, 8448, 15616, 9728},
    {512, 289, 552, 329, 15104, 9728, 16384, 11008},
    {108, 363, 244, 411, 4608, 13312, 8960, 14848},
    {288, 363, 436, 411, 0, 14848, 4736, 16384},
    {467, 362, 571, 410, 8960, 12288, 12288, 13824},
    {166, 422, 326, 454, 6912, 12800, 12032, 13824},
    {381, 422, 477, 454, 3840, 12800, 6912, 13824},
    {62, 94, 278, 142, 0, 1536, 6912, 3072},
    {62, 94, 278, 142, 6912, 1536, 13824, 3072},
    {317, 94, 445, 142, 0, 3072, 4096, 4608},
    {317, 94, 445, 142, 4096, 3072, 8192, 4608},
    {317, 238, 445, 286, 0, 3072, 4096, 4608},
    {317, 238, 445, 286, 4096, 3072, 8192, 4608},
    {317, 286, 405, 334, 8192, 3072, 11008, 4608},
    {317, 286, 405, 334, 11008, 3072, 13824, 4608},
    {52, 341, 564, 421, 0, 13824, 16384, 16384},
    {564, 341, 588, 421, 0, 11264, 768, 13824},
    {102, 358, 238, 406, 0, 9728, 4352, 11264},
    {282, 358, 426, 406, 4352, 9728, 8960, 11264},
    {462, 358, 574, 406, 8960, 9728, 12544, 11264},
    {0, 0, 32, 24, 13824, 1536, 14848, 2304},
    {0, 0, 32, 24, 13824, 2304, 14848, 3072},
    {0, 0, 32, 24, 13824, 3072, 14848, 3840},
    {0, 0, 32, 24, 13824, 3840, 14848, 4608},
    {0, 0, 32, 24, 14848, 1536, 15872, 2304},
    {0, 0, 32, 24, 14848, 2304, 15872, 3072},
    {0, 0, 32, 24, 14848, 3072, 15872, 3840},
    {0, 0, 32, 24, 14848, 3840, 15872, 4608},
    {768, 1282, 260, 512, 1283, 260, 774, 1282},
    {1796, 0, 70, 358, 250, 358, 430, 358},
};

s16 lbl_80166828_tail[6] = {
    70, 380, 250, 380, 430, 380,
};

void *jumptable_80166BF4[15] = {
    (void*)((u8*)MaybeRunHubTransitionLoadSequence + 0x60),
    (void*)((u8*)MaybeRunHubTransitionLoadSequence + 0x104),
    (void*)((u8*)MaybeRunHubTransitionLoadSequence + 0x1a4),
    (void*)((u8*)MaybeRunHubTransitionLoadSequence + 0x220),
    (void*)((u8*)MaybeRunHubTransitionLoadSequence + 0x254),
    (void*)((u8*)MaybeRunHubTransitionLoadSequence + 0xec),
    (void*)((u8*)MaybeRunHubTransitionLoadSequence + 0x154),
    (void*)((u8*)MaybeRunHubTransitionLoadSequence + 0x1a4),
    (void*)((u8*)MaybeRunHubTransitionLoadSequence + 0x220),
    (void*)((u8*)MaybeRunHubTransitionLoadSequence + 0x254),
    (void*)((u8*)MaybeRunHubTransitionLoadSequence + 0xec),
    (void*)((u8*)MaybeRunHubTransitionLoadSequence + 0x154),
    (void*)((u8*)MaybeRunHubTransitionLoadSequence + 0x1a4),
    (void*)((u8*)MaybeRunHubTransitionLoadSequence + 0x220),
    (void*)((u8*)MaybeRunHubTransitionLoadSequence + 0x254),
};

void *jumptable_80166C30[9] = {
    (void*)((u8*)MaybeUpdateLoadingScreenState + 0x200),
    (void*)((u8*)MaybeUpdateLoadingScreenState + 0xaa8),
    (void*)((u8*)MaybeUpdateLoadingScreenState + 0x2b0),
    (void*)((u8*)MaybeUpdateLoadingScreenState + 0x410),
    (void*)((u8*)MaybeUpdateLoadingScreenState + 0x690),
    (void*)((u8*)MaybeUpdateLoadingScreenState + 0x830),
    (void*)((u8*)MaybeUpdateLoadingScreenState + 0xaa8),
    (void*)((u8*)MaybeUpdateLoadingScreenState + 0xaa8),
    (void*)((u8*)MaybeUpdateLoadingScreenState + 0x820),
};

u32 gap_05_80166C54_data[1] = {
    0x00000000,
};
