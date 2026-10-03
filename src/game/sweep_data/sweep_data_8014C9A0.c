/* Tail of the former sweep_data_80143640.c .rodata catch-all, split off at
   0x8014C9A0 so game/Crc32.c can own its polynomial-terms table at
   0x8014C990. */

#include <dolphin/types.h>
#include <dolphin/mtx.h>

#pragma force_active on

/* Real shape confirmed via SetScaleRecordType (game/SetScaleRecordType.c): 6 (x,y) f32
   pairs indexed by GetLanguage() (0-5); every pair's two floats are
   always identical (a per-language scalar default, not independently-
   varying data). Retyped from an opaque `char[48]` - every literal below
   round-trips (Python struct.pack) to the exact original big-endian bits. */
f32 kTextBannerLanguageScales[12] = {
    72.0f, 72.0f,
    57.60000228881836f, 57.60000228881836f,
    50.39999771118164f, 50.39999771118164f,
    50.39999771118164f, 50.39999771118164f,
    50.39999771118164f, 50.39999771118164f,
    50.39999771118164f, 50.39999771118164f,
};

Vec g_sceneViewUp = {0.0f, 1.0f, 0.0f};

Vec g_sceneViewTarget = {0.0f, 0.0f, 0.0f};
