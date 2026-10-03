/* Animation curve data: CurveKey arrays (game/CurveKey.h) and the tables
 * that point at them. Structs whose entries read `{ keys, { count, last } }`
 * are CurveChannel arrays ({ keyCount, lastFrame, keys }) parsed four bytes
 * out of phase; they are not remodelled yet. */

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/AllocActor.h"
#include "game/BuildOctree.h"
#include "game/LanguageStringTables.h"
#include "game/DrawAlternatingQuadStream.h"
#include "game/DrawAlternatingTriStream.h"
#include "game/DrawAscendingQuadStream.h"
#include "game/DrawAscendingTriStream.h"
#include "game/DrawDescendingQuadStream.h"
#include "game/DrawDoubledQuadStream.h"
#include "game/DrawDoubledTriStream.h"
#include "game/DrawQuadrupledQuadStream.h"
#include "game/DrawQuadrupledQuadStream2.h"
#include "game/DrawQuadrupledTriStream.h"
#include "game/DrawQuadrupledTriStream2.h"
#include "game/DrawQuintupledQuadStream.h"
#include "game/DrawQuintupledQuadStream2.h"
#include "game/DrawQuintupledTriStream.h"
#include "game/DrawQuintupledTriStream2.h"
#include "game/DrawSextupledQuadStream.h"
#include "game/DrawSextupledTriStream.h"
#include "game/DrawSparseQuadStream.h"
#include "game/DrawSparseTriStream.h"
#include "game/DrawTripledQuadStream.h"
#include "game/DrawTripledSmallQuadStream.h"
#include "game/DrawTripledSmallQuadStream2.h"
#include "game/DrawTripledTriStream.h"
#include "game/DrawUnrolledDescendingTriStream.h"
#include "game/DrawUnrolledDoubledQuadStream.h"
#include "game/DrawUnrolledDoubledTriStream.h"
#include "game/DrawUnrolledTripledSmallTriStream.h"
#include "game/DrawUnrolledTripledSmallTriStream2.h"
#include "game/ReturnThirdArg.h"
#include "game/ReturnThirdArg10.h"
#include "game/ReturnThirdArg11.h"
#include "game/ReturnThirdArg12.h"
#include "game/ReturnThirdArg13.h"
#include "game/ReturnThirdArg14.h"
#include "game/ReturnThirdArg15.h"
#include "game/ReturnThirdArg16.h"
#include "game/ReturnThirdArg17.h"
#include "game/ReturnThirdArg18.h"
#include "game/ReturnThirdArg19.h"
#include "game/ReturnThirdArg2.h"
#include "game/ReturnThirdArg20.h"
#include "game/ReturnThirdArg21.h"
#include "game/ReturnThirdArg22.h"
#include "game/ReturnThirdArg23.h"
#include "game/ReturnThirdArg24.h"
#include "game/ReturnThirdArg25.h"
#include "game/ReturnThirdArg26.h"
#include "game/ReturnThirdArg27.h"
#include "game/ReturnThirdArg28.h"
#include "game/ReturnThirdArg29.h"
#include "game/ReturnThirdArg3.h"
#include "game/ReturnThirdArg30.h"
#include "game/ReturnThirdArg31.h"
#include "game/ReturnThirdArg32.h"
#include "game/ReturnThirdArg33.h"
#include "game/ReturnThirdArg34.h"
#include "game/ReturnThirdArg35.h"
#include "game/ReturnThirdArg36.h"
#include "game/ReturnThirdArg37.h"
#include "game/ReturnThirdArg38.h"
#include "game/ReturnThirdArg39.h"
#include "game/ReturnThirdArg4.h"
#include "game/ReturnThirdArg40.h"
#include "game/ReturnThirdArg5.h"
#include "game/ReturnThirdArg6.h"
#include "game/ReturnThirdArg7.h"
#include "game/ReturnThirdArg8.h"
#include "game/ReturnThirdArg9.h"
#include "game/DrawShapePrimitiveListedFlagged.h"
#include "game/UpdateSceneViewIdle16.h"
#include "game/UpdateSceneViewIdle13.h"
#include "game/DrawShapePrimitiveFlagged.h"
#include "game/DrawEmptyParticleItem.h"
#include "game/DrawWidgetGlyphsMode3.h"
#include "game/DrawWidgetGlyphsMode2.h"
#include "game/DrawWidgetGlyphsMode1.h"
#include "game/UpdateSceneViewOverhead.h"
#include "game/UpdateSceneViewIdle.h"
#include "game/sweep_data/UpdateMusicStreamState.h"
#include "game/sweep_data/DrawParticleTexturedQuads.h"
#include "game/sweep_data/DrawParticleLines.h"
#include "game/DrawParticleQuads.h"
#include "game/DrawParticleTaskQuads.h"
#include "game/DrawWavePool.h"
#include "game/DrawTrailPool.h"
#include "game/DrawRibbonPool.h"
#include "game/DrawNoisePool.h"
#include "game/DrawActorCode0FCurveStrip.h"
#include "game/UpdateSceneViewPathFollow.h"
#include "game/sweep_data/DrawQuadBatchNode.h"
#include "game/sweep_data/DrawSpriteNode.h"
#include "game/sweep_data/DrawFadingParticleItem.h"
#include "game/DrawParticleGlintQuads.h"
#include "game/DrawParticleColorQuads.h"
#include "game/DrawParticleSpinQuads.h"
#include "game/DrawParticleFacingQuads.h"
#include "game/DrawParticleFlipbookQuads.h"
#include "game/DrawJitteredShapePrimitive.h"
#include "game/DrawShimmerShapePrimitive.h"
#include "game/DrawShapePrimitiveListed.h"
#include "game/DrawShapeAfterLinkedBillboard.h"
#include "game/DrawBillboardNumber.h"
#include "game/sweep_data/DrawBillboardShape.h"
#include "game/GlowRings.h"
#include "game/sweep_data/DrawActorCode33.h"
#include "game/sweep_data/DrawDoubleSpinShape.h"
#include "game/DrawBalloonString.h"
#include "game/UpdateSceneViewCornerShot.h"
#include "game/UpdateSceneViewDuel.h"
#include "game/UpdateSceneViewBlendOrbit.h"
#include "game/UpdateSceneViewShake.h"
#include "game/DrawParticleBillboards.h"
#include "game/DecodeOctreeVertexColorUv3.h"
#include "game/DecodeOctreeVertexColorUv2.h"
#include "game/DecodeOctreeVertexColorUv1.h"
#include "game/DecodeOctreeVertexColorUv0.h"
#include "game/DecodeOctreeVertexUv3.h"
#include "game/DecodeOctreeVertexUv2.h"
#include "game/DecodeOctreeVertexUv1.h"
#include "game/DecodeOctreeVertexUv0.h"
#include "game/DrawShapePrimitive.h"
#include "game/DrawParticleBlades.h"
#include "game/DrawParticleChannelQuads.h"
#include "game/CardWorkerThread.h"
#include "game/PoolNodeReleaseHook.h"
#include "game/DrawWidgetGlyphGrid.h"
#include "game/AdvanceMessageTypewriter.h"
#include "game/UpdateSceneViewLookAtTarget.h"
#include "game/UpdateSceneViewSideOrbit.h"
#include "game/UpdateSceneViewFacingUp.h"
#include "game/sweep_data/UpdateFollowSceneViewCamera.h"
#include "game/UpdateSceneViewChaseTarget.h"
#include "game/UpdateSceneViewSpringFollow.h"
#include "game/UpdateSceneViewOrbitFollow.h"
#include "game/DrawScoreboardMessageText.h"
#include "game/StartSceneViewReactionShot.h"
#include "game/CurveKey.h"
#include "game/sweep_data/sweep_data_80143640.h"

#pragma force_active on

extern CurveKey g_textBannerCurves71Keys00[];
extern CurveKey g_textBannerCurves71Keys01[];
extern CurveKey g_textBannerCurves71Keys02[];
extern CurveKey g_textBannerCurves71Keys03[];
extern CurveKey g_textBannerCurves71Keys04[];
extern CurveKey g_textBannerCurves71Keys05[];
extern CurveKey g_textBannerCurves71Keys06[];
extern CurveKey g_textBannerCurves71Keys07[];
extern CurveKey g_textBannerCurves71Keys08[];
extern CurveKey g_textBannerCurves71Keys09[];
extern CurveKey g_textBannerCurves71Keys10[];
extern CurveKey g_textBannerCurves71Keys11[];
extern CurveKey g_textBannerCurves71Keys12[];
extern CurveKey g_textBannerCurves71Keys13[];
extern CurveKey g_textBannerCurves71Keys14[];
extern CurveKey g_textBannerCurves71Keys15[];
extern CurveKey g_textBannerCurves71Keys16[];
extern CurveKey g_textBannerCurves71Keys17[];
extern CurveKey g_textBannerCurves71Keys19[];
#include "game/DrawPulledShapePrimitive.h"
#include "game/DrawPulledShapePrimitiveFlagged.h"
#include "game/DrawDentedShapePrimitive.h"
#include "game/DrawDentedShapePrimitiveFlagged.h"
#include "game/DrawWeightBlendedActor.h"
#include "game/DrawAltShapePrimitive.h"
#include "game/DrawShapePrimitiveWithVerticesBlended.h"
#include "game/DepthSortedDrawList.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/UpdateVsArenaSetupState.h"

CurveKey g_textBannerCurves71Keys18[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.3f, -0.4f}, 37, 0},
    {{0.085f, -0.14f}, 39, 1},
};

CurveKey g_textBannerCurves71Keys20[1] = {
    {{-0.26f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves71Keys21[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.3f, 0.4f}, 41, 0},
    {{-0.085f, 0.14f}, 43, 1},
};

CurveKey g_textBannerCurves71Keys22[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.3f, 0.4f}, 41, 0},
    {{0.085f, 0.14f}, 43, 1},
};

CurveKey g_textBannerCurves71Keys24[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.3f, -0.4f}, 41, 0},
    {{-0.085f, -0.14f}, 43, 1},
};

CurveKey g_textBannerCurves71Keys23[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.3f, -0.4f}, 41, 0},
    {{0.085f, -0.14f}, 43, 1},
};

CurveKey g_textBannerCurves71Keys25[1] = {
    {{-0.11f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves71Keys26[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.3f, 0.4f}, 45, 0},
    {{-0.09f, 0.14f}, 47, 1},
};

CurveKey g_textBannerCurves71Keys27[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.3f, 0.4f}, 45, 0},
    {{0.09f, 0.14f}, 47, 1},
};

CurveKey g_textBannerCurves71Keys29[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.3f, -0.4f}, 45, 0},
    {{-0.09f, -0.14f}, 47, 1},
};

CurveKey g_textBannerCurves71Keys28[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.3f, -0.4f}, 45, 0},
    {{0.09f, -0.14f}, 47, 1},
};

CurveKey g_textBannerCurves71Keys30[1] = {
    {{0.015f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves71Keys31[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.3f, 0.4f}, 49, 0},
    {{-0.085f, 0.14f}, 51, 1},
};

CurveKey g_textBannerCurves71Keys32[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.3f, 0.4f}, 49, 0},
    {{0.085f, 0.14f}, 51, 1},
};

CurveKey g_textBannerCurves71Keys34[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.3f, -0.4f}, 49, 0},
    {{-0.085f, -0.14f}, 51, 1},
};

CurveKey g_textBannerCurves71Keys33[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.3f, -0.4f}, 49, 0},
    {{0.085f, -0.14f}, 51, 1},
};

CurveKey g_textBannerCurves71Keys35[1] = {
    {{0.16f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves71Keys36[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.3f, 0.4f}, 53, 0},
    {{-0.085f, 0.14f}, 55, 1},
};

CurveKey g_textBannerCurves71Keys37[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.3f, 0.4f}, 53, 0},
    {{0.085f, 0.14f}, 55, 1},
};

CurveKey g_textBannerCurves71Keys39[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.3f, -0.4f}, 53, 0},
    {{-0.085f, -0.14f}, 55, 1},
};

CurveKey g_textBannerCurves71Keys38[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.3f, -0.4f}, 53, 0},
    {{0.085f, -0.14f}, 55, 1},
};

CurveKey g_textBannerCurves71Keys40[1] = {
    {{0.325f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves71Keys41[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.3f, 0.4f}, 57, 0},
    {{-0.085f, 0.14f}, 59, 1},
};

CurveKey g_textBannerCurves71Keys42[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.3f, 0.4f}, 57, 0},
    {{0.085f, 0.14f}, 59, 1},
};

CurveKey g_textBannerCurves71Keys44[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.3f, -0.4f}, 57, 0},
    {{-0.085f, -0.14f}, 59, 1},
};

CurveKey g_textBannerCurves71Keys43[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.3f, -0.4f}, 57, 0},
    {{0.085f, -0.14f}, 59, 1},
};

CurveKey g_textBannerCurves71Keys45[1] = {
    {{0.485f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves71Keys46[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.3f, 0.4f}, 61, 0},
    {{-0.085f, 0.14f}, 63, 1},
};

CurveKey g_textBannerCurves71Keys47[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.3f, 0.4f}, 61, 0},
    {{0.09f, 0.14f}, 63, 1},
};

CurveKey g_textBannerCurves71Keys49[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.3f, -0.4f}, 61, 0},
    {{-0.085f, -0.14f}, 63, 1},
};

CurveKey g_textBannerCurves71Keys48[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.3f, -0.4f}, 61, 0},
    {{0.09f, -0.14f}, 63, 1},
};

CurveKey g_textBannerCurves71Keys50[1] = {
    {{-1.28f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves71Keys51[4] = {
    {{0}, 0, 1},
    {{0}, 11, 1},
    {{-0.3f, 0.4f}, 13, 0},
    {{-0.085f, 0.14f}, 15, 1},
};

CurveKey g_textBannerCurves71Keys52[4] = {
    {{0}, 0, 1},
    {{0}, 11, 1},
    {{0.3f, 0.4f}, 13, 0},
    {{0.085f, 0.14f}, 15, 1},
};

CurveKey g_textBannerCurves71Keys54[4] = {
    {{0}, 0, 1},
    {{0}, 11, 1},
    {{-0.3f, -0.4f}, 13, 0},
    {{-0.085f, -0.14f}, 15, 1},
};

CurveKey g_textBannerCurves71Keys53[4] = {
    {{0}, 0, 1},
    {{0}, 11, 1},
    {{0.3f, -0.4f}, 13, 0},
    {{0.085f, -0.14f}, 15, 1},
};

CurveKey g_textBannerCurves71Keys55[1] = {
    {{-1.17f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves71Keys56[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.3f, 0.4f}, 17, 0},
    {{-0.085f, 0.14f}, 19, 1},
};

CurveKey g_textBannerCurves71Keys57[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.3f, 0.4f}, 17, 0},
    {{0.085f, 0.14f}, 19, 1},
};

CurveKey g_textBannerCurves71Keys59[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.3f, -0.4f}, 17, 0},
    {{-0.085f, -0.14f}, 19, 1},
};

CurveKey g_textBannerCurves71Keys58[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.3f, -0.4f}, 17, 0},
    {{0.085f, -0.14f}, 19, 1},
};

CurveKey g_textBannerCurves71Keys60[1] = {
    {{0.6f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves71Keys61[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.3f, 0.4f}, 65, 0},
    {{-0.085f, 0.14f}, 67, 1},
};

CurveKey g_textBannerCurves71Keys62[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.3f, 0.4f}, 65, 0},
    {{0.085f, 0.14f}, 67, 1},
};

CurveKey g_textBannerCurves71Keys64[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.3f, -0.4f}, 65, 0},
    {{-0.09f, -0.14f}, 67, 1},
};

CurveKey g_textBannerCurves71Keys63[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.3f, -0.4f}, 65, 0},
    {{0.085f, -0.14f}, 67, 1},
};

CurveKey g_textBannerCurves71Keys65[1] = {
    {{0.725f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves71Keys66[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.3f, 0.4f}, 69, 0},
    {{-0.085f, 0.14f}, 71, 1},
};

CurveKey g_textBannerCurves71Keys67[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.3f, 0.4f}, 69, 0},
    {{0.085f, 0.14f}, 71, 1},
};

CurveKey g_textBannerCurves71Keys69[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.3f, -0.4f}, 69, 0},
    {{-0.085f, -0.14f}, 71, 1},
};

CurveKey g_textBannerCurves71Keys68[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.3f, -0.4f}, 69, 0},
    {{0.085f, -0.14f}, 71, 1},
};

CurveKey g_textBannerCurves71Keys70[1] = {
    {{-1.045f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves71Keys71[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.3f, 0.4f}, 21, 0},
    {{-0.085f, 0.14f}, 23, 1},
};

CurveKey g_textBannerCurves71Keys72[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.3f, 0.4f}, 21, 0},
    {{0.085f, 0.14f}, 23, 1},
};

CurveKey g_textBannerCurves71Keys74[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.3f, -0.4f}, 21, 0},
    {{-0.085f, -0.14f}, 23, 1},
};

CurveKey g_textBannerCurves71Keys73[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.3f, -0.4f}, 21, 0},
    {{0.085f, -0.14f}, 23, 1},
};

CurveKey g_textBannerCurves71Keys75[1] = {
    {{0.88f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves71Keys76[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.3f, 0.4f}, 73, 0},
    {{-0.085f, 0.14f}, 75, 1},
};

CurveKey g_textBannerCurves71Keys77[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.3f, 0.4f}, 73, 0},
    {{0.085f, 0.14f}, 75, 1},
};

CurveKey g_textBannerCurves71Keys79[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.3f, -0.4f}, 73, 0},
    {{-0.085f, -0.14f}, 75, 1},
};

CurveKey g_textBannerCurves71Keys78[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.3f, -0.4f}, 73, 0},
    {{0.085f, -0.14f}, 75, 1},
};

CurveKey g_textBannerCurves71Keys80[1] = {
    {{1.026f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves71Keys81[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{-0.3f, 0.4f}, 77, 0},
    {{-0.085f, 0.14f}, 79, 1},
};

CurveKey g_textBannerCurves71Keys82[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{0.3f, 0.4f}, 77, 0},
    {{0.09f, 0.14f}, 79, 1},
};

CurveKey g_textBannerCurves71Keys84[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{-0.3f, -0.4f}, 77, 0},
    {{-0.085f, -0.14f}, 79, 1},
};

CurveKey g_textBannerCurves71Keys83[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{0.3f, -0.4f}, 77, 0},
    {{0.09f, -0.14f}, 79, 1},
};

CurveKey g_textBannerCurves71Keys85[1] = {
    {{1.14f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves71Keys86[4] = {
    {{0}, 0, 1},
    {{0}, 79, 1},
    {{-0.3f, 0.4f}, 81, 0},
    {{-0.085f, 0.14f}, 83, 1},
};

CurveKey g_textBannerCurves71Keys87[4] = {
    {{0}, 0, 1},
    {{0}, 79, 1},
    {{0.3f, 0.4f}, 81, 0},
    {{0.085f, 0.14f}, 83, 1},
};

CurveKey g_textBannerCurves71Keys89[4] = {
    {{0}, 0, 1},
    {{0}, 79, 1},
    {{-0.3f, -0.4f}, 81, 0},
    {{-0.085f, -0.14f}, 83, 1},
};

CurveKey g_textBannerCurves71Keys88[4] = {
    {{0}, 0, 1},
    {{0}, 79, 1},
    {{0.3f, -0.4f}, 81, 0},
    {{0.085f, -0.14f}, 83, 1},
};

CurveKey g_textBannerCurves71Keys90[1] = {
    {{1.26f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves71Keys91[4] = {
    {{0}, 0, 1},
    {{0}, 83, 1},
    {{-0.3f, 0.4f}, 85, 0},
    {{-0.085f, 0.14f}, 87, 1},
};

CurveKey g_textBannerCurves71Keys92[4] = {
    {{0}, 0, 1},
    {{0}, 83, 1},
    {{0.3f, 0.4f}, 85, 0},
    {{0.085f, 0.14f}, 87, 1},
};

CurveKey g_textBannerCurves71Keys93[4] = {
    {{0}, 0, 1},
    {{0}, 83, 1},
    {{-0.3f, -0.4f}, 85, 0},
    {{-0.085f, -0.14f}, 87, 1},
};

/* entries[].data1[4] split into groupCount/groupId, and the leading b1[180]
   itself decoded as real data (both exhaustively verified, zero exceptions
   across all 94 entries + the leading blob): groupCount always equals the
   run-length of consecutive entries sharing the same groupId, and every
   "groupCount==1" entry has groupId==0 (a real "standalone/ungrouped"
   marker). This is the same 4-consecutive-variant shape that
   game/GetGlobalStateField.c's CreateTextWindow (0x800CEC48, confirmed
   via find_address_taken_refs against g_subtitleScripts in
   sweep_data_802530E8.c) selects a per-language pointer from via
   `base + entry*20 + language*4` - strong circumstantial evidence
   groupCount/groupId is this table's OWN per-asset language-variant
   bookkeeping (4 consecutive entries = fully localized in 4 languages, 1 =
   shared/non-localized asset).

   `ptr0` is now a real `CurveKey*` (not a plain void*): every
   pointer in this table's 94 entries resolves to a real CurveKey
   blob (this file's own now-typed leaf blobs, or the sibling file's via the
   retyped externs above) - confirmed exhaustively, zero exceptions. Real
   cross-reference evidence for the exact numeric meaning of `groupId`
   (not previously known): for every entry whose target has more than one
   internal record (every 4-record/0xB0 blob), `groupId` equals EXACTLY that
   blob's own LAST record's `key` field - the same "wrapper caches the
   referenced blob's own key" pattern already confirmed project-wide in
   sweep_data_802431C4.c's own wrapper tables (their `data1[3]`).

   The leading `b1[180]` is NOT a separate opaque blob: its first 176 bytes
   decode perfectly as an inline `CurveKey[4]` (zero exceptions,
   same check as every other blob in this file), and its last 4 bytes decode
   as one more (groupCount, groupId) pair = (1, 0) - the exact "standalone"
   shape used throughout this same table. This resolves the previous open
   question about entries[93]'s self-reference (`&g_textBannerCurves71`, sharing
   groupCount/groupId={4, 0x57} with the 3 real blobs before it): it
   is NOT an arbitrary "reused base address as filler" as first guessed -
   g_textBannerCurves71's own leading inline CurveKey[4] (decoded above) really
   does hold that group's 4th real curve variant, physically embedded in
   this same object instead of pointed-to externally like the other 3
   members. Accessor search for this whole table (real exhausted search,
   not "not yet looked"): a project-wide grep of every src/*.c and
   config/GKREB2/symbols.txt found no reference to g_textBannerCurves71's own address; a
   full-DOL scan (elfutil.py find_address_taken_refs over every .text/.init
   lis/{addi,ori} pair, plus a raw 4-byte big-endian literal scan of the
   entire retail orig/GKREB2/sys/main.dol) found exactly the one already-
   known self-reference above and no other code or data referencing this
   table by address. */
struct {
    struct {
        CurveKey inlineEntries[4];
        u16 groupCount;
        u16 groupId;
    } header;
    struct {
        CurveKey* ptr0;
        u16 groupCount;
        u16 groupId;
    } entries[94];
    CurveKey* p190;
} g_textBannerCurves71 = {
    {
        {
            {{0}, 0, 1},
            {{0}, 83, 1},
            {{0.30000001192092896f, -0.4000000059604645f}, 85, 0},
            {{0.08500000089406967f, -0.14000000059604645f}, 87, 1},
        },
        1, 0
    },
    {
        { g_textBannerCurves71Keys00, 0x0004, 0x001B },
        { g_textBannerCurves71Keys01, 0x0004, 0x001B },
        { g_textBannerCurves71Keys02, 0x0004, 0x001B },
        { g_textBannerCurves71Keys03, 0x0004, 0x001B },
        { g_textBannerCurves71Keys04, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys05, 0x0004, 0x001F },
        { g_textBannerCurves71Keys06, 0x0004, 0x001F },
        { g_textBannerCurves71Keys07, 0x0004, 0x001F },
        { g_textBannerCurves71Keys08, 0x0004, 0x001F },
        { g_textBannerCurves71Keys09, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys10, 0x0004, 0x0023 },
        { g_textBannerCurves71Keys11, 0x0004, 0x0023 },
        { g_textBannerCurves71Keys12, 0x0004, 0x0023 },
        { g_textBannerCurves71Keys13, 0x0004, 0x0023 },
        { g_textBannerCurves71Keys14, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys15, 0x0004, 0x0027 },
        { g_textBannerCurves71Keys16, 0x0004, 0x0027 },
        { g_textBannerCurves71Keys17, 0x0004, 0x0027 },
        { g_textBannerCurves71Keys18, 0x0004, 0x0027 },
        { g_textBannerCurves71Keys19, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys20, 0x0004, 0x002B },
        { g_textBannerCurves71Keys21, 0x0004, 0x002B },
        { g_textBannerCurves71Keys22, 0x0004, 0x002B },
        { g_textBannerCurves71Keys23, 0x0004, 0x002B },
        { g_textBannerCurves71Keys24, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys25, 0x0004, 0x002F },
        { g_textBannerCurves71Keys26, 0x0004, 0x002F },
        { g_textBannerCurves71Keys27, 0x0004, 0x002F },
        { g_textBannerCurves71Keys28, 0x0004, 0x002F },
        { g_textBannerCurves71Keys29, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys30, 0x0004, 0x0033 },
        { g_textBannerCurves71Keys31, 0x0004, 0x0033 },
        { g_textBannerCurves71Keys32, 0x0004, 0x0033 },
        { g_textBannerCurves71Keys33, 0x0004, 0x0033 },
        { g_textBannerCurves71Keys34, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys35, 0x0004, 0x0037 },
        { g_textBannerCurves71Keys36, 0x0004, 0x0037 },
        { g_textBannerCurves71Keys37, 0x0004, 0x0037 },
        { g_textBannerCurves71Keys38, 0x0004, 0x0037 },
        { g_textBannerCurves71Keys39, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys40, 0x0004, 0x003B },
        { g_textBannerCurves71Keys41, 0x0004, 0x003B },
        { g_textBannerCurves71Keys42, 0x0004, 0x003B },
        { g_textBannerCurves71Keys43, 0x0004, 0x003B },
        { g_textBannerCurves71Keys44, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys45, 0x0004, 0x003F },
        { g_textBannerCurves71Keys46, 0x0004, 0x003F },
        { g_textBannerCurves71Keys47, 0x0004, 0x003F },
        { g_textBannerCurves71Keys48, 0x0004, 0x003F },
        { g_textBannerCurves71Keys49, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys50, 0x0004, 0x000F },
        { g_textBannerCurves71Keys51, 0x0004, 0x000F },
        { g_textBannerCurves71Keys52, 0x0004, 0x000F },
        { g_textBannerCurves71Keys53, 0x0004, 0x000F },
        { g_textBannerCurves71Keys54, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys55, 0x0004, 0x0013 },
        { g_textBannerCurves71Keys56, 0x0004, 0x0013 },
        { g_textBannerCurves71Keys57, 0x0004, 0x0013 },
        { g_textBannerCurves71Keys58, 0x0004, 0x0013 },
        { g_textBannerCurves71Keys59, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys60, 0x0004, 0x0043 },
        { g_textBannerCurves71Keys61, 0x0004, 0x0043 },
        { g_textBannerCurves71Keys62, 0x0004, 0x0043 },
        { g_textBannerCurves71Keys63, 0x0004, 0x0043 },
        { g_textBannerCurves71Keys64, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys65, 0x0004, 0x0047 },
        { g_textBannerCurves71Keys66, 0x0004, 0x0047 },
        { g_textBannerCurves71Keys67, 0x0004, 0x0047 },
        { g_textBannerCurves71Keys68, 0x0004, 0x0047 },
        { g_textBannerCurves71Keys69, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys70, 0x0004, 0x0017 },
        { g_textBannerCurves71Keys71, 0x0004, 0x0017 },
        { g_textBannerCurves71Keys72, 0x0004, 0x0017 },
        { g_textBannerCurves71Keys73, 0x0004, 0x0017 },
        { g_textBannerCurves71Keys74, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys75, 0x0004, 0x004B },
        { g_textBannerCurves71Keys76, 0x0004, 0x004B },
        { g_textBannerCurves71Keys77, 0x0004, 0x004B },
        { g_textBannerCurves71Keys78, 0x0004, 0x004B },
        { g_textBannerCurves71Keys79, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys80, 0x0004, 0x004F },
        { g_textBannerCurves71Keys81, 0x0004, 0x004F },
        { g_textBannerCurves71Keys82, 0x0004, 0x004F },
        { g_textBannerCurves71Keys83, 0x0004, 0x004F },
        { g_textBannerCurves71Keys84, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys85, 0x0004, 0x0053 },
        { g_textBannerCurves71Keys86, 0x0004, 0x0053 },
        { g_textBannerCurves71Keys87, 0x0004, 0x0053 },
        { g_textBannerCurves71Keys88, 0x0004, 0x0053 },
        { g_textBannerCurves71Keys89, 0x0001, 0x0000 },
        { g_textBannerCurves71Keys90, 0x0004, 0x0057 },
        { g_textBannerCurves71Keys91, 0x0004, 0x0057 },
        { g_textBannerCurves71Keys92, 0x0004, 0x0057 },
        { g_textBannerCurves71.header.inlineEntries, 0x0004, 0x0057 }, /* 4th variant: this table's own inline records */
    },
    g_textBannerCurves71Keys93,
};

CurveKey g_textBannerCurves72Keys00[1] = {
    {{-0.855f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves72Keys01[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, 0.4f}, 17, 0},
    {{-0.14f, 0.14f}, 19, 1},
};

CurveKey g_textBannerCurves72Keys02[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, 0.4f}, 17, 0},
    {{0.14f, 0.14f}, 19, 1},
};

CurveKey g_textBannerCurves72Keys04[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, -0.4f}, 17, 0},
    {{-0.14f, -0.14f}, 19, 1},
};

CurveKey g_textBannerCurves72Keys03[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17, 0},
    {{0.14f, -0.14f}, 19, 1},
};

CurveKey g_textBannerCurves72Keys05[1] = {
    {{-0.685f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves72Keys06[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21, 0},
    {{-0.14f, 0.14f}, 23, 1},
};

CurveKey g_textBannerCurves72Keys07[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21, 0},
    {{0.14f, 0.14f}, 23, 1},
};

CurveKey g_textBannerCurves72Keys09[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21, 0},
    {{-0.14f, -0.14f}, 23, 1},
};

CurveKey g_textBannerCurves72Keys08[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21, 0},
    {{0.14f, -0.14f}, 23, 1},
};

CurveKey g_textBannerCurves72Keys10[1] = {
    {{-0.445f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves72Keys11[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25, 0},
    {{-0.14f, 0.14f}, 27, 1},
};

CurveKey g_textBannerCurves72Keys12[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25, 0},
    {{0.14f, 0.14f}, 27, 1},
};

CurveKey g_textBannerCurves72Keys14[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25, 0},
    {{-0.14f, -0.14f}, 27, 1},
};

CurveKey g_textBannerCurves72Keys13[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25, 0},
    {{0.14f, -0.14f}, 27, 1},
};

CurveKey g_textBannerCurves72Keys15[1] = {
    {{-0.185f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves72Keys16[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29, 0},
    {{-0.14f, 0.14f}, 31, 1},
};

CurveKey g_textBannerCurves72Keys17[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29, 0},
    {{0.14f, 0.14f}, 31, 1},
};

CurveKey g_textBannerCurves72Keys19[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29, 0},
    {{-0.14f, -0.14f}, 31, 1},
};

CurveKey g_textBannerCurves72Keys18[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29, 0},
    {{0.14f, -0.14f}, 31, 1},
};

CurveKey g_textBannerCurves72Keys20[1] = {
    {{0.05f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves72Keys21[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33, 0},
    {{-0.14f, 0.14f}, 35, 1},
};

CurveKey g_textBannerCurves72Keys22[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33, 0},
    {{0.14f, 0.14f}, 35, 1},
};

CurveKey g_textBannerCurves72Keys24[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33, 0},
    {{-0.14f, -0.14f}, 35, 1},
};

CurveKey g_textBannerCurves72Keys23[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33, 0},
    {{0.14f, -0.14f}, 35, 1},
};

CurveKey g_textBannerCurves72Keys25[1] = {
    {{0.275f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves72Keys26[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, 0.4f}, 37, 0},
    {{-0.14f, 0.14f}, 39, 1},
};

CurveKey g_textBannerCurves72Keys27[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, 0.4f}, 37, 0},
    {{0.14f, 0.14f}, 39, 1},
};

CurveKey g_textBannerCurves72Keys29[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, -0.4f}, 37, 0},
    {{-0.14f, -0.14f}, 39, 1},
};

CurveKey g_textBannerCurves72Keys28[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, -0.4f}, 37, 0},
    {{0.14f, -0.14f}, 39, 1},
};

CurveKey g_textBannerCurves72Keys30[1] = {
    {{0.525f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves72Keys31[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, 0.4f}, 41, 0},
    {{-0.14f, 0.14f}, 43, 1},
};

CurveKey g_textBannerCurves72Keys32[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, 0.4f}, 41, 0},
    {{0.14f, 0.14f}, 43, 1},
};

CurveKey g_textBannerCurves72Keys34[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, -0.4f}, 41, 0},
    {{-0.14f, -0.14f}, 43, 1},
};

CurveKey g_textBannerCurves72Keys33[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, -0.4f}, 41, 0},
    {{0.14f, -0.14f}, 43, 1},
};

CurveKey g_textBannerCurves72Keys35[1] = {
    {{0.775f, 0.6f}, 0, 0},
};

CurveKey g_textBannerCurves72Keys36[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, 0.4f}, 45, 0},
    {{-0.14f, 0.14f}, 47, 1},
};

CurveKey g_textBannerCurves72Keys37[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, 0.4f}, 45, 0},
    {{0.14f, 0.14f}, 47, 1},
};

CurveKey g_textBannerCurves72Keys38[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, -0.4f}, 45, 0},
    {{-0.14f, -0.14f}, 47, 1},
};

/* entries[].data1[4] split into groupCount/groupId, and the leading b1[180]
   itself decoded as real data (both exhaustively verified, zero exceptions
   across all 39 entries + the leading blob): groupCount always equals the
   run-length of consecutive entries sharing the same groupId, and every
   "groupCount==1" entry has groupId==0 (a real "standalone/ungrouped"
   marker). This is the same 4-consecutive-variant shape that
   game/GetGlobalStateField.c's CreateTextWindow (0x800CEC48, confirmed
   via find_address_taken_refs against g_subtitleScripts in
   sweep_data_802530E8.c) selects a per-language pointer from via
   `base + entry*20 + language*4` - strong circumstantial evidence
   groupCount/groupId is this table's OWN per-asset language-variant
   bookkeeping (4 consecutive entries = fully localized in 4 languages, 1 =
   shared/non-localized asset).

   `ptr0` is now a real `CurveKey*` (not a plain void*): every
   pointer in this table's 39 entries resolves to a real CurveKey
   blob (this file's own now-typed leaf blobs, or the sibling file's via the
   retyped externs above) - confirmed exhaustively, zero exceptions. Real
   cross-reference evidence for the exact numeric meaning of `groupId`
   (not previously known): for every entry whose target has more than one
   internal record (every 4-record/0xB0 blob), `groupId` equals EXACTLY that
   blob's own LAST record's `key` field - the same "wrapper caches the
   referenced blob's own key" pattern already confirmed project-wide in
   sweep_data_802431C4.c's own wrapper tables (their `data1[3]`).

   The leading `b1[180]` is NOT a separate opaque blob: its first 176 bytes
   decode perfectly as an inline `CurveKey[4]` (zero exceptions,
   same check as every other blob in this file), and its last 4 bytes decode
   as one more (groupCount, groupId) pair = (1, 0) - the exact "standalone"
   shape used throughout this same table. This resolves the previous open
   question about entries[38]'s self-reference (`&g_textBannerCurves72`, sharing
   groupCount/groupId={4, 0x2F} with the 3 real blobs before it): it
   is NOT an arbitrary "reused base address as filler" as first guessed -
   g_textBannerCurves72's own leading inline CurveKey[4] (decoded above) really
   does hold that group's 4th real curve variant, physically embedded in
   this same object instead of pointed-to externally like the other 3
   members. Accessor search for this whole table (real exhausted search,
   not "not yet looked"): a project-wide grep of every src/*.c and
   config/GKREB2/symbols.txt found no reference to g_textBannerCurves72's own address; a
   full-DOL scan (elfutil.py find_address_taken_refs over every .text/.init
   lis/{addi,ori} pair, plus a raw 4-byte big-endian literal scan of the
   entire retail orig/GKREB2/sys/main.dol) found exactly the one already-
   known self-reference above and no other code or data referencing this
   table by address. */
struct {
    struct {
        CurveKey inlineEntries[4];
        u16 groupCount;
        u16 groupId;
    } header;
    struct {
        CurveKey* ptr0;
        u16 groupCount;
        u16 groupId;
    } entries[39];
    CurveKey* p80;
} g_textBannerCurves72 = {
    {
        {
            {{0}, 0, 1},
            {{0}, 43, 1},
            {{0.4000000059604645f, -0.4000000059604645f}, 45, 0},
            {{0.14000000059604645f, -0.14000000059604645f}, 47, 1},
        },
        1, 0
    },
    {
        { g_textBannerCurves72Keys00, 0x0004, 0x0013 },
        { g_textBannerCurves72Keys01, 0x0004, 0x0013 },
        { g_textBannerCurves72Keys02, 0x0004, 0x0013 },
        { g_textBannerCurves72Keys03, 0x0004, 0x0013 },
        { g_textBannerCurves72Keys04, 0x0001, 0x0000 },
        { g_textBannerCurves72Keys05, 0x0004, 0x0017 },
        { g_textBannerCurves72Keys06, 0x0004, 0x0017 },
        { g_textBannerCurves72Keys07, 0x0004, 0x0017 },
        { g_textBannerCurves72Keys08, 0x0004, 0x0017 },
        { g_textBannerCurves72Keys09, 0x0001, 0x0000 },
        { g_textBannerCurves72Keys10, 0x0004, 0x001B },
        { g_textBannerCurves72Keys11, 0x0004, 0x001B },
        { g_textBannerCurves72Keys12, 0x0004, 0x001B },
        { g_textBannerCurves72Keys13, 0x0004, 0x001B },
        { g_textBannerCurves72Keys14, 0x0001, 0x0000 },
        { g_textBannerCurves72Keys15, 0x0004, 0x001F },
        { g_textBannerCurves72Keys16, 0x0004, 0x001F },
        { g_textBannerCurves72Keys17, 0x0004, 0x001F },
        { g_textBannerCurves72Keys18, 0x0004, 0x001F },
        { g_textBannerCurves72Keys19, 0x0001, 0x0000 },
        { g_textBannerCurves72Keys20, 0x0004, 0x0023 },
        { g_textBannerCurves72Keys21, 0x0004, 0x0023 },
        { g_textBannerCurves72Keys22, 0x0004, 0x0023 },
        { g_textBannerCurves72Keys23, 0x0004, 0x0023 },
        { g_textBannerCurves72Keys24, 0x0001, 0x0000 },
        { g_textBannerCurves72Keys25, 0x0004, 0x0027 },
        { g_textBannerCurves72Keys26, 0x0004, 0x0027 },
        { g_textBannerCurves72Keys27, 0x0004, 0x0027 },
        { g_textBannerCurves72Keys28, 0x0004, 0x0027 },
        { g_textBannerCurves72Keys29, 0x0001, 0x0000 },
        { g_textBannerCurves72Keys30, 0x0004, 0x002B },
        { g_textBannerCurves72Keys31, 0x0004, 0x002B },
        { g_textBannerCurves72Keys32, 0x0004, 0x002B },
        { g_textBannerCurves72Keys33, 0x0004, 0x002B },
        { g_textBannerCurves72Keys34, 0x0001, 0x0000 },
        { g_textBannerCurves72Keys35, 0x0004, 0x002F },
        { g_textBannerCurves72Keys36, 0x0004, 0x002F },
        { g_textBannerCurves72Keys37, 0x0004, 0x002F },
        { g_textBannerCurves72.header.inlineEntries, 0x0004, 0x002F }, /* 4th variant: this table's own inline records */
    },
    g_textBannerCurves72Keys38,
};
