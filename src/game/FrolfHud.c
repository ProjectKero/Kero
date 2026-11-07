#include <stdio.h>

#include "game/ByteSwap.h"
#include "game/Planet.h"
#include "game/TextureCatalog.h"
#include "game/LocalizedText.h"
#include "game/RenderPipeline.h"
#include "game/Quads.h"
#include "game/FrolfHud.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/RenderPipelineState.h"
#include "game/ParticleTasks.h"
#include "game/ParticleBlades.h"
#include "game/FrontEnd.h"
#include "game/SaveSlotSelect.h"
#include "game/TexBindingCache.h"
#include "game/ResourceSlotTable.h"
#include "game/GameStates_3.h"
#include "game/GameState.h"
#include "game/Actor.h"
#include "game/ModelExtraData.h"
#include "game/TevSlotOption.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"
#include "game/MotionSweep.h"
#include "musyx/musyx.h"


/* Texture coordinates of the digit atlas cell that starts `x` along (64 per
 * cell), in the fixed-point units of FloatUvUvCorners (the cell is 4096
 * wide). */
#define DIGIT_CELL_U0(x) (((x) << 0xE) / 256)
#define DIGIT_CELL_U1(x) ((((x) + 0x40) << 0xE) / 256)
#include <string.h>

#include "game/TextBanner.h"
#include "game/Scene.h"
#include "game/TrigPoly.h"
#include "game/SaveSlotState.h"
#include "game/MathConstants.h"
#include "game/JitteredWaves.h"
#include "game/ShotMeter.h"
#include "game/SoundPlayback.h"
#include "doom/z_zone.h"
#include "game/AssetTables.h"
#include "game/LoadLevelThread.h"
#include "game/ChampionLevel.h"
#include "game/BindLevelTexture.h"
#include "game/VertexFormats.h"
#include "game/AlphaBlend.h"
#include "game/SfxIds.h"
#include "game/DrawItemList.h"
#include "game/ItemId.h"
#include "game/LevelTransitionParams.h"

/* Texture entry k of the level context (0xC bytes each from +0x488). */
#define LEVEL_TEX(k) (&level->textures[k])


extern u32 g_playerRingColors[8];

/* The frolf HUD's layout, drawn by DrawFrolfHud: the shot meter (frame, power fill and cursor; the
 * fourth is not drawn there), the HUD readouts, the character icons (by
 * model kind) and the frog portraits (by PlayerState.preset.energy). */
FloatUvRect g_shotMeterRects[4] = {
    { 96.0f, 400.0f, 560.0f, 448.0f, { 0x0000, 0x0000, 0x3A00, 0x1800 } },
    { 96.0f, 400.0f, 560.0f, 448.0f, { 0x0000, 0x1800, 0x3A00, 0x3000 } },
    { 102.0f, 390.0f, 126.0f, 414.0f, { 0x3A00, 0x0C00, 0x3D00, 0x1800 } },
    { 557.0f, 355.0f, 605.0f, 379.0f, { 0x3A00, 0x0000, 0x4000, 0x0C00 } },
};

FloatUvRect g_hudRects[34] = {
    { 558.0f, 384.0f, 630.0f, 448.0f, { 0x1400, 0x2000, 0x2600, 0x3000 } },
    { 7.0f, 19.0f, 143.0f, 123.0f, { 0x0000, 0x0000, 0x2200, 0x1A00 } },
    { 56.0f, 45.0f, 128.0f, 85.0f, { 0x2600, 0x2000, 0x3800, 0x2A00 } },
    { 56.0f, 45.0f, 128.0f, 85.0f, { 0x2600, 0x2A00, 0x3800, 0x3400 } },
    { 77.0f, 79.0f, 109.0f, 111.0f, { 0x3000, 0x1200, 0x3800, 0x1A00 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x2200, 0x0000, 0x2800, 0x0600 } },
    { 565.0f, 333.0f, 621.0f, 357.0f, { 0x2200, 0x1200, 0x3000, 0x1800 } },
    { 557.0f, 355.0f, 573.0f, 379.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 567.0f, 355.0f, 583.0f, 379.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 577.0f, 355.0f, 593.0f, 379.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 593.0f, 355.0f, 609.0f, 379.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 589.0f, 355.0f, 597.0f, 379.0f, { 0x3000, 0x1A00, 0x3200, 0x2000 } },
    { 602.0f, 355.0f, 626.0f, 379.0f, { 0x3200, 0x1A00, 0x3800, 0x2000 } },
    { 16.0f, 114.0f, 96.0f, 186.0f, { 0x0000, 0x2000, 0x1400, 0x3200 } },
    { 552.0f, 79.0f, 576.0f, 102.0f, { 0x2200, 0x0C40, 0x2800, 0x1200 } },
    { 570.0f, 79.0f, 594.0f, 102.0f, { 0x3A00, 0x0640, 0x4000, 0x0C00 } },
    { 568.0f, 409.0f, 584.0f, 433.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 578.0f, 409.0f, 594.0f, 433.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 590.0f, 409.0f, 598.0f, 433.0f, { 0x3000, 0x1A00, 0x3200, 0x2000 } },
    { 594.0f, 409.0f, 610.0f, 433.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 66.0f, 195.0f, 82.0f, 219.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 26.0f, 241.0f, 42.0f, 265.0f, { 0x0800, 0x1A00, 0x0C00, 0x2000 } },
    { 31.0f, 136.0f, 79.0f, 160.0f, { 0x2E00, 0x0600, 0x3A00, 0x0C00 } },
    { 77.0f, 79.0f, 109.0f, 111.0f, { 0x3000, 0x1200, 0x3800, 0x1A00 } },
    { 77.0f, 79.0f, 109.0f, 111.0f, { 0x3800, 0x1200, 0x4000, 0x1A00 } },
    { 77.0f, 79.0f, 109.0f, 111.0f, { 0x3800, 0x1A00, 0x4000, 0x2200 } },
    { 77.0f, 79.0f, 109.0f, 111.0f, { 0x3800, 0x2200, 0x4000, 0x2A00 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x2200, 0x0000, 0x2800, 0x0600 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x2800, 0x0000, 0x2E00, 0x0600 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x2E00, 0x0000, 0x3400, 0x0600 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x3400, 0x0000, 0x3A00, 0x0600 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x3A00, 0x0000, 0x4000, 0x0600 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x2200, 0x0600, 0x2800, 0x0C00 } },
    { 43.0f, 136.0f, 67.0f, 160.0f, { 0x2800, 0x0600, 0x2E00, 0x0C00 } },
};

FloatUvRect g_characterIconRects[20] = {
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0000, 0x0000, 0x0E00, 0x0C00 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0E00, 0x0000, 0x1C00, 0x0C00 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x1C00, 0x0000, 0x2A00, 0x0C00 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x2A00, 0x0000, 0x3800, 0x0C00 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0000, 0x0C00, 0x0E00, 0x1800 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0E00, 0x0C00, 0x1C00, 0x1800 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x1C00, 0x0C00, 0x2A00, 0x1800 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x2A00, 0x0C00, 0x3800, 0x1800 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0000, 0x1800, 0x0E00, 0x2400 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0E00, 0x1800, 0x1C00, 0x2400 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x1C00, 0x1800, 0x2A00, 0x2400 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x2A00, 0x1800, 0x3800, 0x2400 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0000, 0x2400, 0x0E00, 0x3000 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0E00, 0x2400, 0x1C00, 0x3000 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x1C00, 0x2400, 0x2A00, 0x3000 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x2A00, 0x2400, 0x3800, 0x3000 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0000, 0x3000, 0x0E00, 0x3C00 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x0E00, 0x3000, 0x1C00, 0x3C00 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x1C00, 0x3000, 0x2A00, 0x3C00 } },
    { 15.0f, 182.0f, 71.0f, 230.0f, { 0x2A00, 0x3000, 0x3800, 0x3C00 } },
};

/* The frog portrait of each FrogEnergy in its kind's sheet: a 256x128 image of eight 64x64 portraits,
 * four across, in colour order (image 11 + the model kind of gametex%s.cat, texture slot kind + 13).
 * Rainbow has spiral eyes, blue and cyan are narrowed, green is wide-eyed, yellow to red droop
 * further, and purple has a spiral and an X eye. */
FloatUvRect g_frogPortraitRects[8] = {
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x0000, 0x0000, 0x1000, 0x2000 } },
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x1000, 0x0000, 0x2000, 0x2000 } },
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x2000, 0x0000, 0x3000, 0x2000 } },
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x3000, 0x0000, 0x4000, 0x2000 } },
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x0000, 0x2000, 0x1000, 0x4000 } },
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x1000, 0x2000, 0x2000, 0x4000 } },
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x2000, 0x2000, 0x3000, 0x4000 } },
    { 23.0f, 390.0f, 87.0f, 454.0f, { 0x3000, 0x2000, 0x4000, 0x4000 } },
};

FloatUvUvCorners g_obBannerRectsJp[2] = {
    { 0x0000, 0x0000, 0x1C00, 0x3B6D },
    { 0x1C00, 0x0000, 0x3800, 0x3B6D },
};

FloatUvUvCorners g_obBannerRectsEs[1] = {
    { 0x0000, 0x0000, 0x3700, 0x3924 },
};

UvRectList g_obBannerRects[6] = {
    { g_obBannerRectsJp, 2 },
    { g_obBannerRectsJp, 2 },
    { g_obBannerRectsEs, 1 },
    { g_obBannerRectsJp, 2 },
    { g_obBannerRectsJp, 2 },
    { g_obBannerRectsJp, 2 },
};

FloatUvUvCorners g_frogInBannerRectsJp[6] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x0000, 0x2924, 0x1200, 0x3DB6 },
};

FloatUvUvCorners g_frogInBannerRectsEn[8] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x2400, 0x1492, 0x3600, 0x2924 },
    { 0x0000, 0x2924, 0x1200, 0x3DB6 },
    { 0x2400, 0x2924, 0x3600, 0x3DB6 },
};

FloatUvUvCorners g_frogInBannerRectsEs[11] = {
    { 0x0000, 0x0000, 0x1000, 0x1400 },
    { 0x1000, 0x0000, 0x2000, 0x1400 },
    { 0x2000, 0x0000, 0x3000, 0x1400 },
    { 0x1000, 0x0000, 0x2000, 0x1400 },
    { 0x3000, 0x0000, 0x4000, 0x1400 },
    { 0x3000, 0x1400, 0x4000, 0x2800 },
    { 0x0000, 0x1400, 0x1000, 0x2800 },
    { 0x2000, 0x0000, 0x3000, 0x1400 },
    { 0x0000, 0x2800, 0x1000, 0x3C00 },
    { 0x0000, 0x0000, 0x1000, 0x1400 },
    { 0x2000, 0x1400, 0x3000, 0x2800 },
};

FloatUvUvCorners g_frogInBannerRectsFr[4] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
};

FloatUvUvCorners g_frogInBannerRectsDe[9] = {
    { 0x0000, 0x0000, 0x1000, 0x1492 },
    { 0x1000, 0x0000, 0x2000, 0x1492 },
    { 0x2000, 0x0000, 0x3000, 0x1492 },
    { 0x3000, 0x0000, 0x4000, 0x1492 },
    { 0x0000, 0x1492, 0x1000, 0x2924 },
    { 0x1000, 0x1492, 0x2000, 0x2924 },
    { 0x2000, 0x1492, 0x3000, 0x2924 },
    { 0x3000, 0x1492, 0x4000, 0x2924 },
    { 0x0000, 0x2924, 0x1000, 0x3DB6 },
};

FloatUvUvCorners g_frogInBannerRectsIt[4] = {
    { 0x0000, 0x0000, 0x1280, 0x1524 },
    { 0x1280, 0x0000, 0x2500, 0x1524 },
    { 0x2500, 0x0000, 0x3780, 0x1524 },
    { 0x0000, 0x1524, 0x1280, 0x2A49 },
};

UvRectList g_frogInBannerRects[6] = {
    { g_frogInBannerRectsJp, 6 },
    { g_frogInBannerRectsEn, 8 },
    { g_frogInBannerRectsEs, 11 },
    { g_frogInBannerRectsFr, 4 },
    { g_frogInBannerRectsDe, 9 },
    { g_frogInBannerRectsIt, 4 },
};

FloatUvUvCorners g_frogInOneBannerRectsJp[8] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x2400, 0x1492, 0x3600, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x0000, 0x2924, 0x1200, 0x3DB6 },
};

FloatUvUvCorners g_frogInOneBannerRectsEn[12] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x2400, 0x1492, 0x3600, 0x2924 },
    { 0x0000, 0x2924, 0x1200, 0x3DB6 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x2924, 0x1200, 0x3DB6 },
    { 0x1200, 0x2924, 0x2400, 0x3DB6 },
    { 0x2400, 0x2924, 0x3600, 0x3DB6 },
};

FloatUvUvCorners g_frogInOneBannerRectsEs[13] = {
    { 0x2000, 0x2800, 0x3000, 0x3C00 },
    { 0x0000, 0x0000, 0x1000, 0x1400 },
    { 0x1000, 0x0000, 0x2000, 0x1400 },
    { 0x2000, 0x0000, 0x3000, 0x1400 },
    { 0x1000, 0x0000, 0x2000, 0x1400 },
    { 0x3000, 0x0000, 0x4000, 0x1400 },
    { 0x0000, 0x1400, 0x1000, 0x2800 },
    { 0x2000, 0x0000, 0x3000, 0x1400 },
    { 0x3000, 0x0000, 0x4000, 0x1400 },
    { 0x1000, 0x1400, 0x2000, 0x2800 },
    { 0x2000, 0x0000, 0x3000, 0x1400 },
    { 0x2000, 0x1400, 0x3000, 0x2800 },
    { 0x1000, 0x2800, 0x2000, 0x3C00 },
};

FloatUvUvCorners g_frogInOneBannerRectsFr[11] = {
    { 0x0000, 0x0000, 0x1200, 0x1492 },
    { 0x1200, 0x0000, 0x2400, 0x1492 },
    { 0x2400, 0x0000, 0x3600, 0x1492 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x0000, 0x2924, 0x1200, 0x3DB6 },
    { 0x1200, 0x2924, 0x2400, 0x3DB6 },
    { 0x1200, 0x1492, 0x2400, 0x2924 },
    { 0x0000, 0x1492, 0x1200, 0x2924 },
    { 0x1200, 0x2924, 0x2400, 0x3DB6 },
    { 0x2400, 0x2924, 0x3600, 0x3DB6 },
};

FloatUvUvCorners g_frogInOneBannerRectsDe[16] = {
    { 0x0000, 0x0000, 0x1000, 0x1492 },
    { 0x1000, 0x0000, 0x2000, 0x1492 },
    { 0x2000, 0x0000, 0x3000, 0x1492 },
    { 0x3000, 0x0000, 0x4000, 0x1492 },
    { 0x0000, 0x1492, 0x1000, 0x2924 },
    { 0x1000, 0x1492, 0x2000, 0x2924 },
    { 0x2000, 0x1492, 0x3000, 0x2924 },
    { 0x3000, 0x1492, 0x4000, 0x2924 },
    { 0x0000, 0x2924, 0x1000, 0x3DB6 },
    { 0x2000, 0x1492, 0x3000, 0x2924 },
    { 0x1000, 0x2924, 0x2000, 0x3DB6 },
    { 0x3000, 0x1492, 0x4000, 0x2924 },
    { 0x0000, 0x2924, 0x1000, 0x3DB6 },
    { 0x1000, 0x2924, 0x2000, 0x3DB6 },
    { 0x2000, 0x2924, 0x3000, 0x3DB6 },
    { 0x3000, 0x2924, 0x4000, 0x3DB6 },
};

FloatUvUvCorners g_frogInOneBannerRectsIt[10] = {
    { 0x0000, 0x0000, 0x1280, 0x1524 },
    { 0x1280, 0x0000, 0x2500, 0x1524 },
    { 0x2500, 0x0000, 0x3780, 0x1524 },
    { 0x0000, 0x1524, 0x1280, 0x2A49 },
    { 0x1280, 0x1524, 0x2500, 0x2A49 },
    { 0x2500, 0x1524, 0x3780, 0x2A49 },
    { 0x1280, 0x0000, 0x2500, 0x1524 },
    { 0x2500, 0x1524, 0x3780, 0x2A49 },
    { 0x0000, 0x2A49, 0x1280, 0x3F6D },
    { 0x1280, 0x2A49, 0x2500, 0x3F6D },
};

UvRectList g_frogInOneBannerRects[6] = {
    { g_frogInOneBannerRectsJp, 8 },
    { g_frogInOneBannerRectsEn, 12 },
    { g_frogInOneBannerRectsEs, 13 },
    { g_frogInOneBannerRectsFr, 11 },
    { g_frogInOneBannerRectsDe, 16 },
    { g_frogInOneBannerRectsIt, 10 },
};

FloatUvUvCorners g_giveUpBannerRectsJp[5] = {
    { 0x0000, 0x0000, 0x1200, 0x1E50 },
    { 0x1200, 0x0000, 0x2400, 0x1E50 },
    { 0x2400, 0x0000, 0x3600, 0x1E50 },
    { 0x0000, 0x1E50, 0x1200, 0x3CA1 },
    { 0x1200, 0x1E50, 0x2400, 0x3CA1 },
};

FloatUvUvCorners g_giveUpBannerRectsEn[6] = {
    { 0x0000, 0x0000, 0x1200, 0x1E50 },
    { 0x1200, 0x0000, 0x2400, 0x1E50 },
    { 0x2400, 0x0000, 0x3600, 0x1E50 },
    { 0x0000, 0x1E50, 0x1200, 0x3CA1 },
    { 0x1200, 0x1E50, 0x2400, 0x3CA1 },
    { 0x2400, 0x1E50, 0x3600, 0x3CA1 },
};

FloatUvUvCorners g_giveUpBannerRectsEs[8] = {
    { 0x0000, 0x0000, 0x1200, 0x1E50 },
    { 0x1200, 0x0000, 0x2400, 0x1E50 },
    { 0x2400, 0x0000, 0x3600, 0x1E50 },
    { 0x0000, 0x1E50, 0x1200, 0x3CA1 },
    { 0x1200, 0x1E50, 0x2400, 0x3CA1 },
    { 0x0000, 0x0000, 0x1200, 0x1E50 },
    { 0x2400, 0x1E50, 0x3600, 0x3CA1 },
    { 0x1200, 0x0000, 0x2400, 0x1E50 },
};

FloatUvUvCorners g_giveUpBannerRectsFr[10] = {
    { 0x0000, 0x0000, 0x1000, 0x1E50 },
    { 0x1000, 0x0000, 0x2000, 0x1E50 },
    { 0x0000, 0x0000, 0x1000, 0x1E50 },
    { 0x2000, 0x0000, 0x3000, 0x1E50 },
    { 0x3000, 0x0000, 0x4000, 0x1E50 },
    { 0x0000, 0x1E50, 0x1000, 0x3CA1 },
    { 0x2000, 0x0000, 0x3000, 0x1E50 },
    { 0x2000, 0x0000, 0x3000, 0x1E50 },
    { 0x1000, 0x1E50, 0x2000, 0x3CA1 },
    { 0x2000, 0x1E50, 0x3000, 0x3CA1 },
};

FloatUvUvCorners g_giveUpBannerRectsDe[8] = {
    { 0x0000, 0x0000, 0x1000, 0x1E50 },
    { 0x1000, 0x0000, 0x2000, 0x1E50 },
    { 0x2000, 0x0000, 0x3000, 0x1E50 },
    { 0x3000, 0x0000, 0x4000, 0x1E50 },
    { 0x0000, 0x1E50, 0x1000, 0x3CA1 },
    { 0x1000, 0x1E50, 0x2000, 0x3CA1 },
    { 0x0000, 0x1E50, 0x1000, 0x3CA1 },
    { 0x2000, 0x1E50, 0x3000, 0x3CA1 },
};

FloatUvUvCorners g_giveUpBannerRectsIt[8] = {
    { 0x0000, 0x0000, 0x1280, 0x1F28 },
    { 0x1280, 0x0000, 0x2500, 0x1F28 },
    { 0x2500, 0x0000, 0x3780, 0x1F28 },
    { 0x0000, 0x1F28, 0x1280, 0x3E50 },
    { 0x2500, 0x0000, 0x3780, 0x1F28 },
    { 0x1280, 0x1F28, 0x2500, 0x3E50 },
    { 0x1280, 0x0000, 0x2500, 0x1F28 },
    { 0x2500, 0x1F28, 0x3780, 0x3E50 },
};

UvRectList g_giveUpBannerRects[6] = {
    { g_giveUpBannerRectsJp, 5 },
    { g_giveUpBannerRectsEn, 6 },
    { g_giveUpBannerRectsEs, 8 },
    { g_giveUpBannerRectsFr, 10 },
    { g_giveUpBannerRectsDe, 8 },
    { g_giveUpBannerRectsIt, 8 },
};

FloatUvUvCorners g_courseNumberBannerRectsJp[4] = {
    { 0x0000, 0x1000, 0x1000, 0x2000 },
    { 0x1000, 0x1000, 0x2000, 0x2000 },
    { 0x2000, 0x1000, 0x3000, 0x2000 },
    { 0x0000, 0x0000, 0x1000, 0x1000 },
};

FloatUvUvCorners g_courseNumberBannerRectsEn[7] = {
    { 0x3000, 0x0000, 0x3C00, 0x0C00 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x1880, 0x0C00, 0x2480, 0x1800 },
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsEs[8] = {
    { 0x3000, 0x0000, 0x3C00, 0x0C00 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x1700, 0x0C00, 0x2300, 0x1800 },
    { 0x1700, 0x0C00, 0x2300, 0x1800 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsFr[9] = {
    { 0x3000, 0x0000, 0x3C00, 0x0C00 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x1800, 0x0C00, 0x2400, 0x1800 },
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsDe[6] = {
    { 0x3000, 0x0000, 0x3C00, 0x0C00 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x1800, 0x0C00, 0x2400, 0x1800 },
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsIt[6] = {
    { 0x3000, 0x0000, 0x3C00, 0x0C00 },
    { 0x0000, 0x0C00, 0x0C00, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x1800, 0x0C00, 0x2400, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

UvRectList g_courseNumberBannerRects[6] = {
    { g_courseNumberBannerRectsJp, 4 },
    { g_courseNumberBannerRectsEn, 7 },
    { g_courseNumberBannerRectsEs, 8 },
    { g_courseNumberBannerRectsFr, 9 },
    { g_courseNumberBannerRectsDe, 6 },
    { g_courseNumberBannerRectsIt, 6 },
};

FloatUvUvCorners g_courseNumberBannerRectsVsJp[4] = {
    { 0x3000, 0x1000, 0x4000, 0x2000 },
    { 0x0000, 0x2000, 0x1000, 0x3000 },
    { 0x2000, 0x1000, 0x3000, 0x2000 },
    { 0x0000, 0x0000, 0x1000, 0x1000 },
};

FloatUvUvCorners g_courseNumberBannerRectsVsEn[5] = {
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x1880, 0x0C00, 0x2480 },
    { 0x1800, 0x0C00, 0x2400, 0x1800 },
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsVsEs[5] = {
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x1800, 0x0C00, 0x2400 },
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsVsFr[5] = {
    { 0x0C00, 0x0C00, 0x1800, 0x1800 },
    { 0x0000, 0x1800, 0x0C00, 0x2400 },
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsVsDe[5] = {
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x1800, 0x0C00, 0x2400 },
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

FloatUvUvCorners g_courseNumberBannerRectsVsIt[5] = {
    { 0x2400, 0x0C00, 0x3000, 0x1800 },
    { 0x3000, 0x0C00, 0x3C00, 0x1800 },
    { 0x0000, 0x1800, 0x0C00, 0x2400 },
    { 0x1800, 0x0C00, 0x2400, 0x1800 },
    { 0x0000, 0x0000, 0x0C00, 0x0C00 },
};

UvRectList g_courseNumberBannerRectsVs[6] = {
    { g_courseNumberBannerRectsVsJp, 4 },
    { g_courseNumberBannerRectsVsEn, 5 },
    { g_courseNumberBannerRectsVsEs, 5 },
    { g_courseNumberBannerRectsVsFr, 5 },
    { g_courseNumberBannerRectsVsDe, 5 },
    { g_courseNumberBannerRectsVsIt, 5 },
};

FloatUvUvCorners g_nameBannerUvRects_00[5] = {
    { 0x1000, 0x2000, 0x2000, 0x3000 },
    { 0x2000, 0x2000, 0x3000, 0x3000 },
    { 0x3000, 0x2000, 0x4000, 0x3000 },
    { 0x0000, 0x3000, 0x1000, 0x4000 },
    { 0x1000, 0x3000, 0x2000, 0x4000 },
};

FloatUvUvCorners g_nameBannerUvRects_05[10] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_15[10] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
};

FloatUvUvCorners g_nameBannerUvRects_01[5] = {
    { 0x1000, 0x2000, 0x2000, 0x3000 },
    { 0x2000, 0x2000, 0x3000, 0x3000 },
    { 0x3000, 0x2000, 0x4000, 0x3000 },
    { 0x0000, 0x3000, 0x1000, 0x4000 },
    { 0x1000, 0x3000, 0x2000, 0x4000 },
};

FloatUvUvCorners g_nameBannerUvRects_06[14] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_11[15] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_16[8] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_21[14] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_26[15] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_03[6] = {
    { 0x1000, 0x2000, 0x2000, 0x3000 },
    { 0x2000, 0x2000, 0x3000, 0x3000 },
    { 0x3000, 0x2000, 0x4000, 0x3000 },
    { 0x0000, 0x3000, 0x1000, 0x4000 },
    { 0x1000, 0x3000, 0x2000, 0x4000 },
    { 0x2000, 0x3000, 0x3000, 0x4000 },
};

FloatUvUvCorners g_nameBannerUvRects_08[15] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
    { 0x1800, 0x3000, 0x2400, 0x3C00 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_13[16] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
    { 0x1800, 0x3000, 0x2400, 0x3C00 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_18[9] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
};

FloatUvUvCorners g_nameBannerUvRects_23[15] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
    { 0x1800, 0x3000, 0x2400, 0x3C00 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x2400, 0x3000, 0x3000, 0x3C00 },
    { 0x3000, 0x3000, 0x3C00, 0x3C00 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_28[19] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_02[8] = {
    { 0x1000, 0x2000, 0x2000, 0x3000 },
    { 0x2000, 0x2000, 0x3000, 0x3000 },
    { 0x3000, 0x2000, 0x4000, 0x3000 },
    { 0x0000, 0x3000, 0x1000, 0x4000 },
    { 0x1000, 0x3000, 0x2000, 0x4000 },
    { 0x2000, 0x3000, 0x3000, 0x4000 },
    { 0x3000, 0x3000, 0x4000, 0x4000 },
    { 0x0000, 0x3000, 0x1000, 0x4000 },
};

FloatUvUvCorners g_nameBannerUvRects_07[14] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_12[15] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_17[8] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_22[14] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3100, 0x1800, 0x3D00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x0C00, 0x3000, 0x1800, 0x3C00 },
    { 0x1800, 0x3000, 0x2400, 0x3C00 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_27[15] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x0000, 0x3000, 0x0C00, 0x3C00 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_04[9] = {
    { 0x1000, 0x2000, 0x2000, 0x3000 },
    { 0x2000, 0x2000, 0x3000, 0x3000 },
    { 0x3000, 0x2000, 0x4000, 0x3000 },
    { 0x0000, 0x3000, 0x1000, 0x4000 },
    { 0x1000, 0x3000, 0x2000, 0x4000 },
    { 0x2000, 0x3000, 0x3000, 0x4000 },
    { 0x3000, 0x3000, 0x4000, 0x4000 },
    { 0x0000, 0x4000, 0x1000, 0x5000 },
    { 0x1000, 0x4000, 0x2000, 0x5000 },
};

FloatUvUvCorners g_nameBannerUvRects_09[9] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
};

FloatUvUvCorners g_nameBannerUvRects_19[9] = {
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0x3000, 0x2400, 0x3C00, 0x3000 },
    { 0x1800, 0x2400, 0x2400, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
};

FloatUvUvCorners g_nameBannerUvRects_29[8] = {
    { 0x0C00, 0x1800, 0x1800, 0x2400 },
    { 0x1800, 0x1800, 0x2400, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x0000, 0x2400, 0x0C00, 0x3000 },
    { 0x0C00, 0x2400, 0x1800, 0x3000 },
    { 0x3000, 0x1800, 0x3C00, 0x2400 },
    { 0x2400, 0x1800, 0x3000, 0x2400 },
};

/* The runs DrawFrolfHud's results state draws after the header,
 * by language and course group. */
UvRectList g_courseNumberDigitRects[6][5] = {
    {
        { g_nameBannerUvRects_00, 5 },
        { g_nameBannerUvRects_01, 5 },
        { g_nameBannerUvRects_02, 8 },
        { g_nameBannerUvRects_03, 6 },
        { g_nameBannerUvRects_04, 9 },
    },
    {
        { g_nameBannerUvRects_05, 10 },
        { g_nameBannerUvRects_06, 14 },
        { g_nameBannerUvRects_07, 14 },
        { g_nameBannerUvRects_08, 15 },
        { g_nameBannerUvRects_09, 9 },
    },
    {
        { g_nameBannerUvRects_05, 10 },
        { g_nameBannerUvRects_11, 15 },
        { g_nameBannerUvRects_12, 15 },
        { g_nameBannerUvRects_13, 16 },
        { g_nameBannerUvRects_09, 9 },
    },
    {
        { g_nameBannerUvRects_15, 10 },
        { g_nameBannerUvRects_16, 14 },
        { g_nameBannerUvRects_17, 8 },
        { g_nameBannerUvRects_18, 9 },
        { g_nameBannerUvRects_19, 9 },
    },
    {
        { g_nameBannerUvRects_15, 10 },
        { g_nameBannerUvRects_21, 14 },
        { g_nameBannerUvRects_22, 14 },
        { g_nameBannerUvRects_23, 15 },
        { g_nameBannerUvRects_19, 9 },
    },
    {
        { g_nameBannerUvRects_05, 10 },
        { g_nameBannerUvRects_26, 15 },
        { g_nameBannerUvRects_27, 15 },
        { g_nameBannerUvRects_28, 19 },
        { g_nameBannerUvRects_29, 8 },
    },
};

/* The course name banner's quad tables, [language][planet]: the same 30 rect
 * tables as g_courseNumberDigitRects's runs, without their counts (those are
 * g_nameBannerQuadCounts). */
FloatUvUvCorners *g_nameBannerUvRects[6][5] = {
    { g_nameBannerUvRects_00, g_nameBannerUvRects_01, g_nameBannerUvRects_02, g_nameBannerUvRects_03, g_nameBannerUvRects_04 },
    { g_nameBannerUvRects_05, g_nameBannerUvRects_06, g_nameBannerUvRects_07, g_nameBannerUvRects_08, g_nameBannerUvRects_09 },
    { g_nameBannerUvRects_05, g_nameBannerUvRects_11, g_nameBannerUvRects_12, g_nameBannerUvRects_13, g_nameBannerUvRects_09 },
    { g_nameBannerUvRects_15, g_nameBannerUvRects_16, g_nameBannerUvRects_17, g_nameBannerUvRects_18, g_nameBannerUvRects_19 },
    { g_nameBannerUvRects_15, g_nameBannerUvRects_21, g_nameBannerUvRects_22, g_nameBannerUvRects_23, g_nameBannerUvRects_19 },
    { g_nameBannerUvRects_05, g_nameBannerUvRects_26, g_nameBannerUvRects_27, g_nameBannerUvRects_28, g_nameBannerUvRects_29 },
};

/* The quad count of each g_nameBannerUvRects table, [language][planet]. */
u8 g_nameBannerQuadCounts[6][5] = {
    { 0x05, 0x05, 0x08, 0x06, 0x09 },
    { 0x0a, 0x0e, 0x0e, 0x0f, 0x09 },
    { 0x0a, 0x0f, 0x0f, 0x10, 0x09 },
    { 0x0a, 0x0e, 0x08, 0x09, 0x09 },
    { 0x0a, 0x0e, 0x0e, 0x0f, 0x09 },
    { 0x0a, 0x0f, 0x0f, 0x13, 0x08 },
};

/* Six screen rects (position + UV corners), directly before g_levelBoxUvRects. */
FloatUvRect g_bonusCounterRects[6] = {
    { 267.0f, 76.0f, 399.0f, 130.0f, 0x0000, 0x0000, 0x2100, 0x3600 },
    { 389.0f, 78.0f, 437.0f, 132.0f, 0x0000, 0x0000, 0x1000, 0x1492 },
    { 261.0f, 133.0f, 309.0f, 187.0f, 0x0000, 0x0000, 0x1000, 0x1492 },
    { 298.0f, 133.0f, 346.0f, 187.0f, 0x0000, 0x0000, 0x1000, 0x1492 },
    { 343.0f, 133.0f, 391.0f, 187.0f, 0x0000, 0x0000, 0x1000, 0x1492 },
    { 388.0f, 133.0f, 436.0f, 187.0f, 0x0000, 0x0000, 0x1000, 0x1492 },
};

FloatUvRect g_levelBoxUvRects[2] = {
    { 191.0f, 219.0f, 447.0f, 259.0f, {  0x0000, 0x1800, 0x4000, 0x2C00 } },
    { 191.0f, 159.0f, 447.0f, 199.0f, {  0x0000, 0x2C00, 0x4000, 0x4000 } },
};

/* The nine pieces of the icon DrawFrolfHud draws at (522, 185): five
 * always, the last four blinking. */
FloatUvRect g_championBlinkRects[9] = {
    { 23.0f, 23.0f, 87.0f, 87.0f, {  0x0000, 0x0000, 0x2000, 0x2000 } },
    { 31.0f, 0.0f, 79.0f, 24.0f, {  0x1800, 0x2000, 0x3000, 0x2C00 } },
    { 31.0f, 86.0f, 79.0f, 110.0f, {  0x1800, 0x2C00, 0x3000, 0x3800 } },
    { 0.0f, 31.0f, 24.0f, 79.0f, {  0x0000, 0x2000, 0x0C00, 0x3800 } },
    { 86.0f, 31.0f, 110.0f, 79.0f, {  0x0C00, 0x2000, 0x1800, 0x3800 } },
    { 39.0f, 0.0f, 71.0f, 24.0f, {  0x2000, 0x0000, 0x3000, 0x0C00 } },
    { 39.0f, 86.0f, 71.0f, 110.0f, {  0x3000, 0x0000, 0x4000, 0x0C00 } },
    { 0.0f, 39.0f, 24.0f, 71.0f, {  0x2000, 0x0C00, 0x2C00, 0x1C00 } },
    { 86.0f, 39.0f, 110.0f, 71.0f, {  0x2C00, 0x0C00, 0x3800, 0x1C00 } },
};

/* The ring of each FrogEnergy, as 0xRRGGBB00: rainbow (computed instead), blue, cyan, green,
 * yellow, orange, salmon red and a dusky purple. */
u32 g_playerRingColors[8] = {
    0x00000000, 0x4373ff00, 0x00dcff00, 0x64ff6400, 0xffff6400, 0xffbe0000,
    0xff7c6e00, 0xaa78b400,
};

/* Texture coordinate of texel column `px` of a 256-texel-wide atlas, in the
 * 14-bit fixed point of FloatUvUvCorners. */
#define ATLAS_U(px) ((((px) * 16384) / 256))

/* One ring of DrawPlayerColorRings: `rect` (whose texture coordinates the
 * caller has set) grows with `phase` around (55, centreY) and fades out over
 * the last quarter. */
static inline void DrawColorRing(FloatUvRect *rect, u32 *packed, f32 phase, f32 centreY, f32 depth) {
    if (phase < 0.75f) {
        ((u8 *) packed)[KERO_COLOR_BYTE(3)] = 0xFF;
    } else {
        ((u8 *) packed)[KERO_COLOR_BYTE(3)] = (255.0f * (4.0f * (1.0f - phase)));
    }
    rect->x0 = 55.0f - 48.0f * phase;
    rect->y0 = centreY - 48.0f * phase;
    rect->x1 = 55.0f + 48.0f * phase;
    rect->y1 = centreY + 48.0f * phase;
    DrawColoredFloatUvRectQuad(rect, *packed, depth);
}

/* Texture stage 0 takes the texture's color and alpha as they are. */
static inline void UseTextureColorAndAlpha(void) {
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 1);
    SetChannelParams(0, CHANNEL_FIELD_MAT_SRC, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_MAT_SRC, GX_SRC_VTX);
}

/* Binds `texture` for the next UI quad: alpha blended, the texture's color
 * and alpha taken as they are. */
static inline void BindBlendedUiTexture(s32 texture) {
    BindTexture(texture);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
    UseTextureColorAndAlpha();
    FlushChannelState();
}

/* Sets the corners of the atlas cell for digit `digit`: the digits 1-4 and 5-8
 * are two rows of four cells, 9 and 0 start a third. */
static inline void SetDigitUv(FloatUvUvCorners *uv, s32 digit) {
    if (digit > 0 && digit < 5) {
        s32 x = (digit - 1) << 6;

        uv->u0 = DIGIT_CELL_U0(x);
        uv->v0 = 0;
        uv->u1 = DIGIT_CELL_U1(x);
        uv->v1 = 0x1492;
    } else if (digit > 0 && digit < 9) {
        s32 x = (digit - 5) << 6;

        uv->u0 = DIGIT_CELL_U0(x);
        uv->v0 = 0x1492;
        uv->u1 = DIGIT_CELL_U1(x);
        uv->v1 = 0x2924;
    } else {
        s32 column = (digit == 0) ? 0x40 : 0;

        uv->u0 = DIGIT_CELL_U0(column);
        uv->v0 = 0x2924;
        uv->u1 = DIGIT_CELL_U1(column);
        uv->v1 = 0x3DB6;
    }
}

/* The model table row a SpawnSceneModel actor was spawned from: the
 * character for a player's parts[0], the frog preset for its frog. */
static inline u16 GetModelKind(Actor *actor) {
    return ((ModelExtraData *) actor->extraData)->modelKind;
}

/* Draws rects[index], or while the shot HUD slides in or out (`slide` below
 * 1) a copy of it dropped by up to 100 pixels. */
static inline void DrawSlidingRect(FloatUvRect *rects, s32 index, f32 slide) {
    if (slide == 1.0f) {
        DrawFloatUvRectQuad(&rects[index], 1.0f);
    } else {
        FloatUvRect rect = rects[index];
        f32 drop = 100.0f * (1.0f - slide);

        rect.y0 += drop;
        rect.y1 += drop;
        DrawFloatUvRectQuad(&rect, 1.0f);
    }
}

/* Moves `rect`'s texture coordinates `du` along its atlas row. */
static inline void ShiftRectU(FloatUvRect *rect, s16 du) {
    rect->uv.u0 += du;
    rect->uv.u1 += du;
}

/* Draws `src` showing the atlas cell `du` along from its own (a digit). */
static inline void DrawShiftedRect(FloatUvRect *src, s16 du) {
    FloatUvRect rect = *src;

    ShiftRectU(&rect, du);
    DrawFloatUvRectQuad(&rect, 1.0f);
}

/* Draws a copy of `icon` shifted down by yShift and scaled about its own
 * centre by `scale`, tinted grey by the same factor (0.8 gives the dim
 * default 0xCCCCCCFF). */
static inline void DrawScaledColoredQuad(FloatUvRect *icon, f32 yShift, f32 scale) {
    FloatUvRect rect;
    f32 cx, hy, cy, hx;
    u8 grey;

    rect = *icon;
    rect.y0 += yShift;
    rect.y1 += yShift;
    hx = 0.5f * (rect.x1 - rect.x0);
    hy = (rect.y1 - rect.y0) * 0.5f;
    cx = 0.5f * (rect.x0 + rect.x1);
    cy = (rect.y0 + rect.y1) * 0.5f;
    grey = (255.0f * scale);
    rect.x0 = cx - hx * scale;
    rect.x1 = cx + hx * scale;
    rect.y0 = cy - hy * scale;
    rect.y1 = cy + hy * scale;
    DrawColoredFloatUvRectQuad(&rect, (grey << 24) | (grey << 16) | (grey << 8) | 0xFF, 1.0f);
}

/* DrawScaledColoredQuad with the half extents scaled in place. The 2-player
 * loop's growing icon is drawn with this copy; the other five icon quads use
 * DrawScaledColoredQuad. */
static inline void DrawScaledColoredQuadInPlace(FloatUvRect *icon, f32 yShift, f32 scale) {
    FloatUvRect rect;
    f32 cx, cy, hy, hx;
    u8 grey;

    rect = *icon;
    rect.y0 += yShift;
    rect.y1 += yShift;
    hx = 0.5f * (rect.x1 - rect.x0);
    hy = (rect.y1 - rect.y0) * 0.5f;
    cx = 0.5f * (rect.x0 + rect.x1);
    cy = (rect.y0 + rect.y1) * 0.5f;
    grey = (255.0f * scale);
    hx *= scale;
    hy *= scale;
    rect.x0 = cx - hx;
    rect.x1 = cx + hx;
    rect.y0 = cy - hy;
    rect.y1 = cy + hy;
    DrawColoredFloatUvRectQuad(&rect, (grey << 24) | (grey << 16) | (grey << 8) | 0xFF, 1.0f);
}

/**
 * @note Address: 0x80010238
 * @note Size: 0x2B0
 *
 * Loads the in-level texture sets for `level`. The game texture catalog is a
 * table of offsets (words i and i + 1 bound image i). For a variant above 0
 * (GetCoursePlanetIndex) that variant's own slice, whose offsets sit at +0x6C + 8 *
 * variant, is copied over the default one at +0x6C. The catalog is then
 * shrunk to fit and kept in textureCatalog, and its images become the
 * level's `textures`: entry 2 from the first image, entries 3-11 from the
 * next nine, 12 from the next, 13-27 from fifteen more, and entries 0 and 1
 * from the trimmed slices. The variant's own catalog (variantCatalog) gives
 * entry 28. Finally the HUD slide and highlight fields are reset.
 */
void LoadLevelTextureSets(LevelData *level) {
    s32 size;
    s32 variant = GetCoursePlanetIndex();
    TextureCatalog *catalog = LoadDvdAssetEntry(&g_gameTexCatPath, &size);
    void *variantCatalog;
    s32 keepFirst;
    s32 keepSecond;
    s32 *cursor; /* walks the catalogue's header words, starting at `count` */
    s32 i;

    KERO_BYTESWAP(TextureCatalog, catalog);
    if (catalog != NULL) {
        if (variant > 0) {
            // The length goes through `i` before `keepFirst`.
            i = catalog->offsets[variant * 2 + 26 + 1] - catalog->offsets[variant * 2 + 26];
            keepFirst = i;
            memcpy(TextureCatalogImage(catalog, 26), TextureCatalogImage(catalog, variant * 2 + 26), keepFirst);
            catalog->offsets[27] = catalog->offsets[26] + keepFirst;
            size = catalog->offsets[26] + keepFirst;
            keepSecond = catalog->offsets[variant * 2 + 28] - catalog->offsets[variant * 2 + 27];
            memcpy(TextureCatalogImage(catalog, 27), TextureCatalogImage(catalog, variant * 2 + 27), keepSecond);
            catalog->offsets[28] = catalog->offsets[27] + keepSecond;
            size += keepSecond;
        } else {
            size = catalog->offsets[28];
        }
        catalog = Z_Realloc(catalog, size);
        LoadTextureCacheEntryWithAlpha(LEVEL_TEX(2), TextureCatalogImage(catalog, 0), TextureCatalogImageSize(catalog, 0), 1, 0x520, 0, 0, 0.0f);
        for (i = 0, cursor = &catalog->count; i < 9; i++, cursor++) {
            LoadTextureCacheEntryWithAlpha(LEVEL_TEX(3 + i), (u8 *) catalog + cursor[2], cursor[3] - cursor[2], 1, 0x520, 0, 0, 0.0f);
        }
        LoadTextureCacheEntryWithAlpha(LEVEL_TEX(12), TextureCatalogImage(catalog, 10), TextureCatalogImageSize(catalog, 10), 1, 0x530, 0, 0, 0.5f);
        for (i = 0, cursor = &catalog->count; i < 15; i++, cursor++) {
            LoadTextureCacheEntryWithAlpha(LEVEL_TEX(13 + i), (u8 *) catalog + cursor[12], cursor[13] - cursor[12], 1, 0x530, 0, 0, 0.0f);
        }
        LoadTextureCacheEntryWithAlpha(LEVEL_TEX(0), TextureCatalogImage(catalog, 26), TextureCatalogImageSize(catalog, 26), 1, 0x520, 0, 0, 0.0f);
        LoadTextureCacheEntryWithAlpha(LEVEL_TEX(1), TextureCatalogImage(catalog, 27), TextureCatalogImageSize(catalog, 27), 1, 0x520, 0, 0, 0.0f);
    }
    level->textureCatalog = catalog;
    variantCatalog = LoadDvdAssetEntry(&g_planetVariantCatalogPaths[GetCoursePlanetIndex()], &size);
    KERO_BYTESWAP(TextureCatalog, variantCatalog);
    if (variantCatalog != NULL) {
        TextureCatalog *variantTextures = variantCatalog;
        LoadTextureCacheEntryWithAlpha(LEVEL_TEX(28), TextureCatalogImage(variantTextures, 0), TextureCatalogImageSize(variantTextures, 0), 1, 0x520, 0, 0, 0.0f);
    }
    level->variantCatalog = variantCatalog;
    level->shot.hudSlide = 0.0f;
    level->shot.mode = 0;
    level->shot.previousPlayer = 0xFF;
    level->shot.player = 0xFF;
    level->shot.swapTime = 0.0f;
    level->shot.unused10 = 1.0f;
}

/**
 * @note Address: 0x800101E4
 * @note Size: 0x54
 *
 * Frees `level`'s own `+0x5E4` and `+0x5E8` pointer fields (each only if
 * non-NULL) via Z_Free, then clears both to NULL.
 */
void FreeLevelTextureSets(LevelData *level) {
    if (level->textureCatalog != NULL) {
        Z_Free(level->textureCatalog);
    }
    if (level->variantCatalog != NULL) {
        Z_Free(level->variantCatalog);
    }

    level->textureCatalog = NULL;
    level->variantCatalog = NULL;
}

/**
 * @note Address: 0x8001013C
 * @note Size: 0xA8
 *
 * Starts charging: the power bounces up from 0 at a fill rate that falls as
 * the sweep's speed passes its maxSpeed (the ratio is kept), with the HUD
 * fully in. Plays SFX_MENU_SELECT.
 */
void StartShotMeterCharge(ShotMeter *meter, MotionSweep *sweep) {
    meter->maxSpeed = sweep->maxSpeed;
    meter->speedRatio = sweep->speed / sweep->maxSpeed;
    meter->power = 0.0f;
    if (meter->speedRatio > 1.0f) {
        meter->fillRate = 2.0f / (90.0f * (1.0f - meter->speedRatio) + 59.999996f);
    } else {
        meter->fillRate = 2.0f / (60.0f * (1.0f - meter->speedRatio) + 59.999996f);
    }
    meter->rising = 1;
    meter->hudSlide = 1.0f;
    meter->mode = SHOT_METER_CHARGING;
    PlayUISound(SFX_MENU_SELECT);
}

/**
 * @note Address: 0x80010130
 * @note Size: 0xC
 *
 * Stops the power where it is.
 */
void LockShotMeterPower(ShotMeter *meter) {
    meter->mode = SHOT_METER_LOCKED;
}

/**
 * @note Address: 0x8000FF20
 * @note Size: 0x210
 *
 * Steps the shot meter by `dt`: while charging, bounces the power between
 * 0 and 1 at fillRate (wavering with Jump-Pump (item 4) active or flags bit 21, slower
 * on event 8); while sliding, moves hudSlide to 1 or 0 at two per second
 * and then turns the mode off. swapTime runs up to 1 at four per second
 * and restarts whenever the level's active player changes, remembering
 * the last one.
 */
void UpdateShotMeter(ShotMeter *meter, f32 dt) {
    u8 mode = meter->mode;

    switch (mode) {
    case SHOT_METER_CHARGING: {
        f32 rate = meter->fillRate;
        u32 flags = g_levelData->flags;
        s32 pendingId = (flags & LEVEL_FLAG_ITEM_HIDDEN) ? -1 : g_levelData->activeItem;

        if (pendingId == ITEM_JUMP_PUMP || (flags & LEVEL_FLAG_LAUNCH_BOOST)) {
            rate = (0.8f * rate)
                + (rate * SampleJitteredSmoothWave(g_scene->elapsedTime, 0.0f, 0.8f, 0.75f));
        } else if (pendingId == ITEM_SLO_MO_MAKER) {
            rate *= 0.4f;
        }

        if (meter->rising != 0) {
            meter->power += rate;
            if (meter->power >= 1.0f) {
                meter->power = 1.0f;
                meter->rising = 0;
            }
        } else {
            meter->power -= rate;
            if (meter->power <= 0.0f) {
                meter->power = 0.0f;
                meter->rising = 1;
            }
        }
        break;
    }
    case SHOT_METER_SLIDE_IN:
        meter->hudSlide += 2.0f * dt;
        if (meter->hudSlide >= 1.0f) {
            meter->hudSlide = 1.0f;
            meter->mode = SHOT_METER_OFF;
        }
        break;
    case SHOT_METER_SLIDE_OUT:
        meter->hudSlide -= 2.0f * dt;
        if (meter->hudSlide <= 0.0f) {
            meter->hudSlide = 0.0f;
            meter->mode = SHOT_METER_OFF;
        }
        break;
    case SHOT_METER_LOCKED:
    case SHOT_METER_OFF:
    default:
        break;
    }

    if (meter->swapTime < 1.0f) {
        meter->swapTime = 2.0f * (2.0f * dt) + meter->swapTime;
        if (meter->swapTime >= 1.0f) {
            meter->swapTime = 1.0f;
        }
    }

    if (meter->player != g_levelData->activePlayer) {
        meter->previousPlayer = meter->player;
        meter->player = g_levelData->activePlayer;
        meter->swapTime = 0.0f;
    }
}

/**
 * @note Address: 0x8000FF00
 * @note Size: 0x20
 *
 * Slides the shot HUD in (`show` nonzero) or out.
 */
void SlideShotHud(ShotMeter *meter, s32 show) {
    if (show != 0) {
        meter->mode = SHOT_METER_SLIDE_IN;
        return;
    }
    meter->mode = SHOT_METER_SLIDE_OUT;
}

static void DrawBlinkingHudIcon(LevelData *level);

/* Binds HUD texture `texture` for alpha-tested quads of positions and
 * texture coordinates. */
static inline void BeginHudQuads(LevelData *level, s32 texture) {
    BindLevelTexture(level, texture);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    SetPosTexVtxFormat();
    FlushChannelState();
}

/* Draws a copy of `src` moved by (dx, dy) and showing the atlas cell `du`
 * along from its own (a score digit). */
static inline void DrawOffsetRect(FloatUvRect *src, f32 depth, f32 dx, f32 dy, s16 du) {
    FloatUvRect rect = *src;

    rect.x0 += dx;
    rect.x1 += dx;
    rect.y0 += dy;
    rect.y1 += dy;
    ShiftRectU(&rect, du);
    DrawFloatUvRectQuad(&rect, depth);
}

/* Draws `level`'s text banner from the atlas texture `texture`, laid out by
 * `lists`' entry for the current language. */
static inline void DrawLevelTextBanner(LevelData *level, s32 texture, UvRectList *lists) {
    DrawTextBanner(level->banner, &level->textures[texture], lists[GetLanguage()].rects, lists[GetLanguage()].count, 1.0f);
}

/* Starts `level`'s text banner animation `anim` if it isn't playing, then
 * draws the banner (DrawLevelTextBanner). */
static inline void ShowLevelTextBanner(LevelData *level, s32 anim, s32 texture, UvRectList *lists) {
    if (GetTextBannerAnim(level->banner) != anim) {
        SetTextBannerAnim(level->banner, anim, 0);
    }
    DrawLevelTextBanner(level, texture, lists);
}

/* The course-number banner: `number` gets the course's number within its
 * planet (0 for the tutorial), and the banner's last rect shows the hole. */
static inline void DrawCourseNumberBanner(LevelData *level, s32 *number) {
    s32 lang = GetLanguage();
    s32 texture = level->textures[28].boundIndex;

    if (level->courseIndex == COURSE_TUTORIAL) {
        *number = 0;
    } else {
        *number = (level->courseIndex - COURSE_FIRST) / COURSES_PER_PLANET;
    }
    if (*number + TEXT_BANNER_COURSE_NUMBER != GetTextBannerAnim(level->banner)) {
        UvRectList *list;

        SetTextBannerAnim(level->banner, *number + TEXT_BANNER_COURSE_NUMBER, level->levelMode == LEVEL_MODE_CHAMPION);
        if (level->levelMode == LEVEL_MODE_CHAMPION) {
            list = &g_courseNumberBannerRects[GetLanguage()];
        } else {
            list = &g_courseNumberBannerRectsVs[GetLanguage()];
        }
        list->rects[list->count - 1].u0 = ATLAS_U(g_currentSaveSlot->courseHole * 48);
        list->rects[list->count - 1].u1 = ATLAS_U(g_currentSaveSlot->courseHole * 48 + 48);
    }
    DrawTextBannerQuadRuns(level, texture,
                            level->levelMode == LEVEL_MODE_CHAMPION ? g_courseNumberBannerRects[lang].rects : g_courseNumberBannerRectsVs[lang].rects,
                            level->levelMode == LEVEL_MODE_CHAMPION ? g_courseNumberBannerRects[lang].count : g_courseNumberBannerRectsVs[lang].count,
                            g_courseNumberDigitRects[lang][*number].rects, g_courseNumberDigitRects[lang][*number].count, 1.0f);
}


/**
 * @note Address: 0x8000E3A4
 * @note Size: 0x1B5C
 *
 * The frolf HUD (Champion, Vs Stroke Play and the attract demo), drawn
 * every frame by the level states. Outside
 * LEVEL_PHASE_COURSE_INTRO and LEVEL_PHASE_FLYOVER it draws:
 *  - while the shot HUD is up (flags bit 31, sliding in with hudSlide): the
 *    shot meter's frame, its power fill (464 pixels at full power) and the
 *    cursor riding on it, then the panel behind the readouts and, with
 *    flags bit 30, the aim's distance to the target as xx.x; all of these
 *    drop off the bottom of the screen as the HUD slides away;
 *  - the active player's distance to the target as xxx.x;
 *  - the count of field2F4 (twice its whole part, at least 1 once it
 *    reaches 0.1) while below 10;
 *  - every player's score, two rows apart for two players;
 *  - outside Stroke Play, the active player's turn count (PlayerState
 *    strokeIndex, one cell each up to 6), the mode label (Champion's when
 *    levelMode is 1) and the hole;
 *  - the character icons, one row per player, the highlightUp player's
 *    pulsing larger and the highlightDown player's smaller;
 *  - while the HUD is up, the player colour rings and the frog's portrait
 *    inside them;
 *  - with flags bit 26, the icon at (522, 185), its last four pieces
 *    blinking twice a second.
 * Then, by overlayMode: the turn intro, the FROG-IN!, FROG-IN-ONE!, OB or
 * GIVE UP banner, or the course-number banner for the course group, its last
 * cell set to the current hole.
 *
 * Every slid draw and score digit is at depth 1, and the power fill widens
 * only its u1 texture coordinate.
 */
void DrawFrolfHud(LevelData *level) {
    PlayerState *player = &level->playerStates[level->activePlayer];
    FloatUvRect rect;
    f32 slide;
    f32 value;
    f32 fraction;
    s32 number;
    s32 i;

    if (level->subState != LEVEL_PHASE_FLYOVER && level->subState != LEVEL_PHASE_COURSE_INTRO) {
        if (level->flags & LEVEL_FLAG_SHOT_HUD) {
            slide = SinPoly(PI_F * level->shot.hudSlide / 2.0f);
        } else if (level->flags & LEVEL_FLAG_REST_HUD) {
            slide = SinPoly(PI_F * level->overlaySlide / 2.0f);
        } else {
            slide = 0.0f;
        }

        if ((level->flags & LEVEL_FLAG_SHOT_HUD) && slide > 0.0f) {
            BeginHudQuads(level, 0);
            DrawSlidingRect(g_shotMeterRects, 0, slide);
            if (level->shot.power > 0.0f) {
                rect = g_shotMeterRects[1];
                rect.x1 = 464.0f * level->shot.power + rect.x0;
                rect.uv.u1 = 16384.0f * (464.0f * level->shot.power) / 512.0f + rect.uv.u0;
                DrawSlidingRect(&rect, 0, slide);
            }
            {
                f32 cursorX;

                rect = g_shotMeterRects[2];
                cursorX = 446.0f * level->shot.power;
                rect.x0 += cursorX;
                rect.x1 += cursorX;
                DrawSlidingRect(&rect, 0, slide);
            }

            BindLevelTexture(level, 1);
            FlushChannelState();
            DrawSlidingRect(g_hudRects, 0, slide);
            if (level->flags & LEVEL_FLAG_AIMING) {
                value = 0.05f + level->aimDistance;
                if (value >= 100.0f) {
                    value = 99.99f;
                }
                fraction = SplitFloatToInt(&number, value);
                if (number >= 10) {
                    rect = g_hudRects[16];
                    ShiftRectU(&rect, ATLAS_U(number / 10 * 16));
                    DrawSlidingRect(&rect, 0, slide);
                    number %= 10;
                }
                rect = g_hudRects[17];
                ShiftRectU(&rect, ATLAS_U(number * 16));
                DrawSlidingRect(&rect, 0, slide);
                number = (10.0f * fraction);
                rect = g_hudRects[19];
                ShiftRectU(&rect, ATLAS_U(number * 16));
                DrawSlidingRect(&rect, 0, slide);
                DrawSlidingRect(g_hudRects, 18, slide);
            }
        } else {
            BeginHudQuads(level, 1);
        }

        /* The target distance: its label, unit and point, then the digits,
         * the tens shown whenever the hundreds are. */
        DrawFloatUvRectQuad(&g_hudRects[6], 1.0f);
        DrawFloatUvRectQuad(&g_hudRects[12], 1.0f);
        DrawFloatUvRectQuad(&g_hudRects[11], 1.0f);
        value = 0.05f + player->targetDistance;
        if (value >= 1000.0f) {
            value = 999.99f;
        }
        fraction = SplitFloatToInt(&number, value);
        if (number >= 100) {
            DrawShiftedRect(&g_hudRects[7], ATLAS_U(number / 100 * 16));
            number %= 100;
            goto tens;
        }
        if (number >= 10) {
        tens:
            DrawShiftedRect(&g_hudRects[8], ATLAS_U(number / 10 * 16));
            number %= 10;
        }
        DrawShiftedRect(&g_hudRects[9], ATLAS_U(number * 16));
        number = (10.0f * fraction);
        DrawShiftedRect(&g_hudRects[10], ATLAS_U(number * 16));
        DrawFloatUvRectQuad(&g_hudRects[15], 1.0f);

        if (level->windSpeed < 0.1f) {
            number = 0;
        } else {
            number = (s32) level->windSpeed * 2;
            if (number == 0) {
                number = 1;
            }
        }
        if (number < 10) {
            DrawShiftedRect(&g_hudRects[14], ATLAS_U(number * 24));
        }

        /* The scores, least significant digit first, right to left: the digit in
         * place p (from 0) is (5 - p) * spacing along the row. */
        if (level->playerCount == 2) {
            for (i = 0; i < 2; i++) {
                f32 rowY = i * 88;
                s32 place = 0;

                number = level->playerStates[i].score;
                do {
                    DrawOffsetRect(&g_hudRects[21], 1.0f, (5 - place) * 11.0f, rowY, ATLAS_U(number % 10 * 16));
                    number /= 10;
                    place++;
                } while (number > 0);
            }
        } else {
            for (i = 0; i < level->playerCount; i++) {
                f32 rowY = i * 48;
                s32 place = 0;

                number = level->playerStates[i].score;
                do {
                    DrawOffsetRect(&g_hudRects[20], 1.0f, (5 - place) * 10.0f, rowY, ATLAS_U(number % 10 * 16));
                    number /= 10;
                    place++;
                } while (number > 0);
            }
        }

        SetRenderOption(RENDER_OPTION_Z_COMP_LOC, TRUE);
        EnableAlphaBlend();
        FlushChannelState();
        if (g_gameStateIndex != GAME_STATE_STROKE_PLAY) {
            DrawFloatUvRectQuad(&g_hudRects[13], 1.0f);
            if (player->strokeIndex + 1 < 8) {
                DrawFloatUvRectQuad(&g_hudRects[27 + player->strokeIndex], 1.0f);
            } else {
                DrawFloatUvRectQuad(&g_hudRects[22], 1.0f);
            }
            DrawFloatUvRectQuad(&g_hudRects[1], 1.0f);
            if (level->levelMode == LEVEL_MODE_CHAMPION) {
                DrawFloatUvRectQuad(&g_hudRects[2], 1.0f);
            } else {
                DrawFloatUvRectQuad(&g_hudRects[3], 1.0f);
            }
            DrawFloatUvRectQuad(&g_hudRects[23 + g_currentSaveSlot->courseHole], 1.0f);
        }
        if ((level->flags & (LEVEL_FLAG_REST_HUD | LEVEL_FLAG_SHOT_HUD)) && slide > 0.0f) {
            DrawPlayerColorRings(level, level->playerStates[level->activePlayer].preset.energy, g_scene->elapsedTime, 1.1f, slide);
        }

        BindLevelTexture(level, 2);
        EnableAlphaBlend();
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
        FlushChannelState();
        if (level->playerCount == 2) {
            for (i = 0; i < 2; i++) {
                f32 yShift = 88.0f * i;
                FloatUvRect icon = g_characterIconRects[GetModelKind(level->playerStates[i].parts[0])];

                icon.x0 += 12.0f;
                icon.x1 += 12.0f;
                if (i == level->shot.player) {
                    DrawScaledColoredQuadInPlace(&icon, yShift, 0.2f * level->shot.swapTime + 0.8f);
                } else if (i == level->shot.previousPlayer) {
                    DrawScaledColoredQuad(&icon, yShift, 1.0f - 0.2f * level->shot.swapTime);
                } else {
                    DrawScaledColoredQuad(&icon, yShift, 0.8f);
                }
            }
        } else {
            for (i = 0; i < level->playerCount; i++) {
                FloatUvRect *icon = &g_characterIconRects[GetModelKind(level->playerStates[i].parts[0])];
                f32 yShift = 48.0f * i;

                if (i == level->shot.player) {
                    DrawScaledColoredQuad(icon, yShift, 0.2f * level->shot.swapTime + 0.8f);
                } else if (i == level->shot.previousPlayer) {
                    DrawScaledColoredQuad(icon, yShift, 1.0f - 0.2f * level->shot.swapTime);
                } else {
                    DrawScaledColoredQuad(icon, yShift, 0.8f);
                }
            }
        }

        if ((level->flags & (LEVEL_FLAG_REST_HUD | LEVEL_FLAG_SHOT_HUD)) && slide > 0.0f) {
            u8 cell;

            BindLevelTexture(level, GetModelKind(level->playerStates[level->activePlayer].frog) + 13);
            EnableAlphaBlend();
            SetPosTexVtxFormat();
            FlushChannelState();
            cell = level->playerStates[level->activePlayer].preset.energy;
            DrawSlidingRect(g_frogPortraitRects, cell, slide);
        }

        if (level->flags & LEVEL_FLAG_LAVA_BOUNCE) {
            DrawBlinkingHudIcon(level);
        }
    }

    switch (level->overlayMode) {
    case LEVEL_OVERLAY_TURN_INTRO:
        DrawTurnIntro(level, player);
        break;
    case LEVEL_OVERLAY_FROG_IN:
        ShowLevelTextBanner(level, TEXT_BANNER_FROG_IN, 6, g_frogInBannerRects);
        break;
    case LEVEL_OVERLAY_OB:
        ShowLevelTextBanner(level, TEXT_BANNER_OB, 8, g_obBannerRects);
        break;
    case LEVEL_OVERLAY_FROG_IN_ONE:
        ShowLevelTextBanner(level, TEXT_BANNER_FROG_IN_ONE, 6, g_frogInOneBannerRects);
        break;
    case LEVEL_OVERLAY_GIVE_UP:
        DrawLevelTextBanner(level, 7, g_giveUpBannerRects);
        break;
    case LEVEL_OVERLAY_COURSE_NUMBER:
        DrawCourseNumberBanner(level, &number);
        break;
    }
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
}

/**
 * @note Address: 0x8000E18C
 * @note Size: 0x218
 *
 * Draws the quads of the level's banner (its animated corners
 * from EvaluateTextBannerCorners) in two runs with `texture` bound: the
 * first `countA` quads take their UVs from `uvA` and the next `countB` from
 * `uvB`, all at depth `depth`.
 */
void DrawTextBannerQuadRuns(LevelData *ctx, s32 texture, FloatUvUvCorners *uvA, s32 countA, FloatUvUvCorners *uvB, s32 countB, f32 depth) {
    f32 corners[50][8];
    f32 *quad;
    s32 i;

    EvaluateTextBannerCorners(((LevelData *) ctx)->banner, corners[0]);
    BindTexture(texture);
    SetPosTexVtxFormat();
    FlushChannelState();
    GXBegin(GX_QUADS, GX_VTXFMT0, (countA + countB) * 4);
    quad = corners[0];
    for (i = 0; i < countA; i++) {
        GXPosition3f32(quad[0], quad[1], depth);
        GXTexCoord2s16(uvA->u0, uvA->v0);
        GXPosition3f32(quad[2], quad[3], depth);
        GXTexCoord2s16(uvA->u1, uvA->v0);
        GXPosition3f32(quad[4], quad[5], depth);
        GXTexCoord2s16(uvA->u1, uvA->v1);
        GXPosition3f32(quad[6], quad[7], depth);
        GXTexCoord2s16(uvA->u0, uvA->v1);
        quad += 8;
        uvA++;
    }
    for (i = 0; i < countB; i++) {
        GXPosition3f32(quad[0], quad[1], depth);
        GXTexCoord2s16(uvB->u0, uvB->v0);
        GXPosition3f32(quad[2], quad[3], depth);
        GXTexCoord2s16(uvB->u1, uvB->v0);
        GXPosition3f32(quad[4], quad[5], depth);
        GXTexCoord2s16(uvB->u1, uvB->v1);
        GXPosition3f32(quad[6], quad[7], depth);
        GXTexCoord2s16(uvB->u0, uvB->v1);
        quad += 8;
        uvB++;
    }
    GXEnd();
}

/**
 * @note Address: 0x8000DB20
 * @note Size: 0x66C
 *
 * The frolf HUD's draw for overlay mode 6, the start of a turn (the state
 * SetupLevelStateTurn enters): a banner with the active player's portrait,
 * faded in and out by `ctx->turnIntroTime` (up to 1 over its first second, back
 * down over the last one after 4), a number row that is the player's
 * `rec->strokeIndex` turn count for turns below 8 (drawn as an atlas cell), and the
 * decimal digits of `ctx->finishBonus` (the bonus that counts down by 100 each
 * turn), least significant first, right to left.
 *
 * Every digit cell, the turn's included, takes its u corners from `x`, the
 * cell's start in 64ths, as SetDigitUv's third row does.
 */
void DrawTurnIntro(LevelData *ctx, PlayerState *rec) {
    f32 fade = 1.0f;
    f32 phase = ctx->turnIntroTime;
    u32 color;
    FloatUvRect rect;
    FloatUvRect *src;
    FloatUvRect *digitRect;
    s32 bonus;

    if (phase < fade) {
        fade = phase;
    } else if (phase > 4.0f) {
        fade = 5.0f - phase;
    }
    color = (u8) (s32) (255.0f * fade) | 0xFFFFFF00;

    BindTexture(ctx->textures[2].boundIndex);
    EnableAlphaBlend();
    UseTextureColorAndAlpha();
    SetPosTexColorVtxFormat();
    src = &g_characterIconRects[GetModelKind(rec->parts[0])];
    rect = *src;
    rect.x0 = 183.0f;
    rect.y0 = 58.0f;
    rect.x1 = 267.0f;
    rect.y1 = 130.0f;
    DrawColoredFloatUvRectQuad(&rect, color, 1.0f);

    BindBlendedUiTexture(ctx->textures[1].boundIndex);
    src = &g_hudRects[13];
    rect = *src;
    rect.x0 = 188.0f;
    rect.y0 = 122.0f;
    rect.x1 = 268.0f;
    rect.y1 = 194.0f;
    DrawColoredFloatUvRectQuad(&rect, color, 1.0f);

    if (rec->strokeIndex < 8) {
        BindBlendedUiTexture(ctx->textures[5].boundIndex);
        DrawColoredFloatUvRectQuad(&g_bonusCounterRects[0], color, 1.0f);
        BindBlendedUiTexture(ctx->textures[3].boundIndex);
        rect = g_bonusCounterRects[1];
        {
            u8 turn = rec->strokeIndex;

            if (turn < 4) {
                s32 x = turn << 6;

                rect.uv.u0 = DIGIT_CELL_U0(x);
                rect.uv.v0 = 0;
                rect.uv.u1 = DIGIT_CELL_U1(x);
                rect.uv.v1 = 0x1492;
            } else {
                s32 x = (turn - 4) << 6;

                rect.uv.u0 = DIGIT_CELL_U0(x);
                rect.uv.v0 = 0x1492;
                rect.uv.u1 = DIGIT_CELL_U1(x);
                rect.uv.v1 = 0x2924;
            }
        }
        DrawColoredFloatUvRectQuad(&rect, color, 1.0f);
    } else {
        BindBlendedUiTexture(ctx->textures[3].boundIndex);
    }

    bonus = ctx->finishBonus;
    digitRect = &g_bonusCounterRects[6];
    do {
        s32 digit = bonus % 10;

        digitRect--;
        rect = *digitRect;
        SetDigitUv(&rect.uv, digit);
        DrawColoredFloatUvRectQuad(&rect, color, 1.0f);
        bonus /= 10;
    } while (bonus > 0);
}

/**
 * @note Address: 0x8000DA6C
 * @note Size: 0xB4
 *
 * Every caller passes `unused` (the level states a byte of their context, the
 * world hub -1), but it is never read.
 * Lazily kicks a resource load (`GetResourceSlot(8)` -> `LoadTextureCacheEntry`) the
 * first time `IsResourceSlotLoaded(8)` reports not-yet-loaded, then always sets
 * up a fixed TEV/texture render state and draws the `index`'th
 * `g_levelBoxUvRects` rect via `DrawFloatUvRectQuad`, bound through
 * `GetResourceSlotBinding(8)`.
 */
void DrawIndexedLevelBox(u32 index, s32 unused) {
    if (IsResourceSlotLoaded(8) == 0) {
        LoadTextureCacheEntry(GetResourceSlot(8), 1, DRAW_ITEM_LIST_FLAG_ALPHA_SOURCE | DRAW_ITEM_LIST_FLAG_ALPHA_TEST | DRAW_ITEM_LIST_FLAG_BLEND);
    }

    BindTexture(GetResourceSlotBinding(8));
    SetPosTexVtxFormat();
    FlushChannelState();

    DrawFloatUvRectQuad(&g_levelBoxUvRects[index], 1.0f);
}

/**
 * @note Address: 0x8000D988
 * @note Size: 0xE4
 *
 * Called once per frame from
 * `UpdateLevelState` as `DrawFormattedLevelMessage(ctx[
 * 0x861B], ctx[0x861A])`. A no-op unless `player >= 0`. Formats a
 * message string via `sprintf` using the current language's format
 * string (`g_levelMessageFormats[lang][0]`) and `g_playerNumberStrings[player]`, draws it,
 * then draws the current language's fixed line-1/line-2 text
 * (`g_levelMessageFormats[lang][1]`/`[2]`) - the line-2 draw is skipped
 * when that language's own line-2 string is empty (first byte 0). The
 * colour (`0xF2F264FF`, a packed RGBA value) is the same for all 3 lines.
 */
void DrawFormattedLevelMessage(s32 unused, s32 player) {
    char buf[0x100];
    s32 lang;
    char *line;

    if (player < 0) {
        return;
    }

    lang = GetLanguage();
    BindTextRenderState();

    sprintf(buf, g_levelMessageFormats[lang][0], g_playerNumberStrings[player]);
    DrawText(1.0f, 320.0f, 140.0f, buf, 0xF2F264FF);
    line = g_levelMessageFormats[lang][1];
    DrawText(1.0f, 320.0f, 160.0f, line, 0xF2F264FF);
    line = g_levelMessageFormats[lang][2];
    if (line[0] != 0) {
        DrawText(1.0f, 320.0f, 180.0f, line, 0xF2F264FF);
    }
}

/* The blinking cursor of the frolf HUD: five rects always, four more on
 * odd half-seconds. */
static void DrawBlinkingHudIcon(LevelData *level) {
    s32 blink = (2.0f * g_scene->elapsedTime);

    BindLevelTexture(level, 11);
    EnableAlphaBlend();
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
    SetPosTexVtxFormat();
    FlushChannelState();
    DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[0], 1.0f, 522.0f, 185.0f);
    DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[1], 1.0f, 522.0f, 185.0f);
    DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[2], 1.0f, 522.0f, 185.0f);
    DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[3], 1.0f, 522.0f, 185.0f);
    DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[4], 1.0f, 522.0f, 185.0f);
    if (blink & 1) {
        DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[5], 1.0f, 522.0f, 185.0f);
        DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[6], 1.0f, 522.0f, 185.0f);
        DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[7], 1.0f, 522.0f, 185.0f);
        DrawFloatUvRectQuadOffsetXY(&g_championBlinkRects[8], 1.0f, 522.0f, 185.0f);
    }
}

/**
 * @note Address: 0x8000D4C4
 * @note Size: 0x4C4
 *
 * Draws three rings, a third of a cycle (`time` over three seconds) apart,
 * each growing and fading as DrawColorRing says, on the left of the screen at
 * a height that rises with `fade` below 1. The ring colour is entry `slot`
 * of the player colour table; slot 0 is the rainbow instead, blending
 * between the table's entries 1-7 as `time` runs through them (seven in
 * seven seconds). The three rings share one rect whose texture coordinates
 * are set once.
 */
void DrawPlayerColorRings(LevelData *ctx, s32 slot, f32 time, f32 depth, f32 fade) {
    u32 packed = g_playerRingColors[slot];
    f32 phaseTime;
    f32 centreY;
    f32 phase;
    FloatUvRect rect;

    if (slot == 0) {
        u32 from;
        u32 to;
        s32 index;
        f32 frac;
        u8 *a;
        u8 *b;
        u8 *out;

        frac = SplitFloatToInt(&index, Fmodf(time, 7.0f));
        from = g_playerRingColors[1 + index];

        index += 1;
        if (index >= 7) {
            index = 0;
        }
        to = g_playerRingColors[1 + index];
        a = (u8 *) &from;
        b = (u8 *) &to;
        out = (u8 *) &packed;
        out[KERO_COLOR_BYTE(0)] = (frac * b[KERO_COLOR_BYTE(0)] + (1.0f - frac) * a[KERO_COLOR_BYTE(0)]);
        out[KERO_COLOR_BYTE(1)] = (frac * b[KERO_COLOR_BYTE(1)] + (1.0f - frac) * a[KERO_COLOR_BYTE(1)]);
        out[KERO_COLOR_BYTE(2)] = (frac * b[KERO_COLOR_BYTE(2)] + (1.0f - frac) * a[KERO_COLOR_BYTE(2)]);
    }
    BindTexture(NO_TEXTURE);
    SetTexObjByIndex(0, GetParticleTaskManagerSlotId(0));
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, GX_BL_SRCALPHA);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, GX_BL_ONE);
    SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_VTX);
    DisableTexCoordGen(0, 0, 4, 0x3C);
    SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    SetTexCoordGenCount(1);
    SetPosTexColorVtxFormat();

    phaseTime = Fmodf(time, 3.0f);
    if (fade < 1.0f) {
        centreY = 100.0f * (1.0f - fade) + 418.0f;
    } else {
        centreY = 418.0f;
    }
    phase = phaseTime / 3.0f;
    rect.uv.u0 = g_ringUvRows[1][0];
    rect.uv.v0 = g_ringUvRows[1][1];
    rect.uv.u1 = g_ringUvRows[2][2];
    rect.uv.v1 = g_ringUvRows[2][3];
    DrawColorRing(&rect, &packed, phase, centreY, depth);
    phaseTime += 1.0f;
    if (phaseTime >= 3.0f) {
        phaseTime -= 3.0f;
    }
    phase = phaseTime / 3.0f;
    DrawColorRing(&rect, &packed, phase, centreY, depth);
    phaseTime += 1.0f;
    if (phaseTime >= 3.0f) {
        phaseTime -= 3.0f;
    }
    phase = phaseTime / 3.0f;
    DrawColorRing(&rect, &packed, phase, centreY, depth);
}
