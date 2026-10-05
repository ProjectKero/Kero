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
#include "game/sweep_data/DrawFlySprite.h"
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
#include "game/DrawScaleRecordBanner.h"
#include "game/Message.h"            /* BindTextTexture */
#include "game/DrawEngineFlush.h"     /* ResetTevStage/SetTevStageParam/FlushChannelState */
#include "game/RenderPipelineState.h" /* SetRenderOption + RENDER_OPTION_* */
#include "game/ScaleRecord.h"
#include "game/AppendCurveSampleRef.h"
#include "game/GetScaleRecordType.h"
#include "game/GetLanguage.h"
#include "game/SetScaleRecordType.h"
#include "game/sweep_data/sweep_data_801733B0.h"
#include <string.h>
#include "doom/z_zone.h"
#include "game/AccumulateOptionalFloat.h"
#include "game/AllocScaleRecord.h"
#include "game/ConditionalHeapFree2.h"
#include "game/IsScaleRecordFinished.h"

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

/*
 * Draws a ScaleRecord's animated banner as `quadCount` textured quads.
 *
 * For each of the record's `count` channel sets, samples its 5 channels at
 * the record's current frame: sample 0 is the quad's position, samples 1-4
 * are its 4 corner offsets. The position is scaled by scaleX and offset by
 * (unk10, unk14) with y flipped; each corner is scaled by scaleY. Then
 * binds the texture named at `texture`+8 and draws one quad per UV rect.
 */
void DrawScaleRecordBanner(ScaleRecord *record, void *texture, FloatUvUvCorners *uvRects, s32 quadCount, f32 depth)
{
    f32 samples[5][6];
    f32 corners[50][8];
    f32 frame = 30.0f * record->elapsed;
    f32 *quad = corners[0];
    f32 x, y, scale;
    s32 i, j;

    for (i = 0; i < record->count; i++) {
        for (j = 0; j < 5; j++) {
            EvaluateCurveChannel(&record->records[i][j], 6, samples[j], frame);
        }
        x = samples[0][0] * record->scaleX + record->unk10;
        samples[0][0] = x;
        y = -samples[0][1] * record->scaleX + record->unk14;
        samples[0][1] = y;
        scale = record->scaleY;
        quad[0] = scale * samples[1][0] + x;
        quad[1] = y - scale * samples[1][1];
        quad[2] = scale * samples[2][0] + x;
        quad[3] = y - scale * samples[2][1];
        quad[4] = scale * samples[3][0] + x;
        quad[5] = y - scale * samples[3][1];
        quad[6] = scale * samples[4][0] + x;
        quad[7] = y - scale * samples[4][1];
        quad += 8;
    }

    BindTextTexture(((s32 *) texture)[2]);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0U);
    FlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
    quad = corners[0];
    for (i = 0; i < quadCount; i++) {
        GXPosition3f32(quad[0], quad[1], depth);
        GXTexCoord2s16(uvRects->u0, uvRects->v0);
        GXPosition3f32(quad[2], quad[3], depth);
        GXTexCoord2s16(uvRects->u1, uvRects->v0);
        GXPosition3f32(quad[4], quad[5], depth);
        GXTexCoord2s16(uvRects->u1, uvRects->v1);
        GXPosition3f32(quad[6], quad[7], depth);
        GXTexCoord2s16(uvRects->u0, uvRects->v1);
        quad += 8;
        uvRects++;
    }
    GXEnd();
}

/**
 * @note Address: 0x800A1E6C
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Returns TRUE if `arg0` is a live/in-use ScaleRecord: non-NULL, with a
 * nonzero `type` and a nonzero `count`. Used alongside
 * IsScaleRecordFinished below by callers such as ResultsStateUpdate.c's
 * per-player widget tick loop to gate "still animating" work on an
 * active-but-not-yet-finished record.
 */
s32 IsScaleRecordActive(ScaleRecord *arg0) {
    if ((arg0 != NULL) && (arg0->type != 0) && (arg0->count != 0)) {
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x800A1E9C
 * @note Size: 0xB0
 * @note Match: 100% (fuzzy)
 *
 * Retail never keeps `rec` live across all 5 checkpoint checks below:
 * it re-derives `arg0[i]->+0x20` from scratch for checks 2-5 instead
 * of reusing the pointer from check 1 - do not hoist that read.
 *
 * The "has this SetScaleRecordType/AppendCurveSampleRef descriptor's
 * pointer-list schedule finished?" check - the only consumer that reads
 * the contents of the records that descriptor family points at (both
 * SetScaleRecordType and AppendCurveSampleRef only ever collect/store the
 * raw pointers, never dereference them). Called from 6 sites project-wide
 * (game/UpdateChampionCompletionPhase.c among them), all passing the same
 * kind of "resolved course handle" pointer SetScaleRecordType fills.
 *
 * `arg0` NULL is treated as an automatic pass (returns TRUE). Otherwise:
 * reads the descriptor's own u16 "count" field (+0x1A, the same field
 * AppendCurveSampleRef increments) and a single f32 at +0x0 - a
 * plain per-frame elapsed-time accumulator living at the START of this
 * same "resolved course handle" blob (see game/AccumulateOptionalFloat.c),
 * incremented by delta-time every frame independent of this curve/
 * descriptor subsystem. Multiplying that elapsed-seconds value by
 * `30.0f` (30.0f) and truncating to an integer converts it to an
 * elapsed FRAME COUNT - i.e. this is a timed-schedule gate, not a curve
 * evaluation.
 *
 * If count <= 0, automatic pass. Otherwise walks the descriptor's own
 * capped pointer array (+0x20, one raw record pointer per entry, exactly
 * `count` of them) and, for EACH referenced record, checks 5 different
 * SIGNED 16-BIT fields at a fixed arithmetic offset sequence (+0x2, +0xA,
 * +0x12, +0x1A, +0x22 - each exactly 8 bytes past the last) against the
 * elapsed-frame-count threshold: if ANY of the 5 exceeds it, returns
 * FALSE immediately (schedule not yet complete). Only once every
 * referenced record's every one of its 5 checkpoints has elapsed does
 * this return TRUE.
 *
 * Each record is a set of 5 CurveChannels; the check is each channel's
 * lastFrame. */
s32 IsScaleRecordFinished(ScaleRecord *arg0) {
    if (arg0 != NULL) {
        s32 count = arg0->count;
        s32 threshold = (s32) (30.0f * arg0->elapsed);
        s32 i;

        for (i = 0; i < count; i++) {
            if (arg0->records[i][0].lastFrame > threshold) {
                return FALSE;
            }
            if (arg0->records[i][1].lastFrame > threshold) {
                return FALSE;
            }
            if (arg0->records[i][2].lastFrame > threshold) {
                return FALSE;
            }
            if (arg0->records[i][3].lastFrame > threshold) {
                return FALSE;
            }
            if (arg0->records[i][4].lastFrame > threshold) {
                return FALSE;
            }
        }
    }
    return TRUE;
}


/**
 * @note Address: 0x800A1F4C
 * @note Size: 0x168
 * @note Match: 100.00% (fuzzy)
 *
 * For each of `record`'s entries, evaluates its five curve channels at the
 * record's current frame and writes four (x, y) corners to `out` (eight
 * floats per entry). Channel 0 is the origin, scaled by `scaleX` and moved
 * by (`unk10`, `unk14`); channels 1-4 are the corners' offsets from it,
 * scaled by `scaleY`. Y is negated (curve space is Y-up).
 */
void EvaluateScaleRecordCorners(ScaleRecord *record, f32 *out) {
    f32 frame = 30.0f * record->elapsed;
    s32 i;

    for (i = 0; i < record->count; i++) {
        f32 values[5][6];
        s32 c;

        for (c = 0; c < 5; c++) {
            EvaluateCurveChannel(&record->records[i][c], 6, values[c], frame);
        }
        values[0][0] = values[0][0] * record->scaleX + record->unk10;
        values[0][1] = -values[0][1] * record->scaleX + record->unk14;

        out[0] = record->scaleY * values[1][0] + values[0][0];
        out[1] = -(record->scaleY * values[1][1] - values[0][1]);
        out[2] = record->scaleY * values[2][0] + values[0][0];
        out[3] = -(record->scaleY * values[2][1] - values[0][1]);
        out[4] = record->scaleY * values[3][0] + values[0][0];
        out[5] = -(record->scaleY * values[3][1] - values[0][1]);
        out[6] = record->scaleY * values[4][0] + values[0][0];
        out[7] = -(record->scaleY * values[4][1] - values[0][1]);
        out += 8;
    }
}

/**
 * @note Address: 0x800A20B4
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Adds `farg0` into `*arg0`, but only if `arg0` is non-NULL - a
 * null-safe float accumulator. Confirmed caller is
 * game/LevelStateUpdate.c, which passes a pointer read from
 * `ctx+0x85F4` and the per-frame delta time (0.03333334f).
 */
void AccumulateOptionalFloat(f32 *arg0, f32 farg0) {
    if (arg0 != NULL) {
        *arg0 += farg0;
    }
}

/**
 * @note Address: 0x800A20CC
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Sets the record's anchor point (its two +0x10 / +0x14 floats).
 */
void SetScaleRecordAnchor(ScaleRecord *record, f32 x, f32 y) {
    record->unk10 = x;
    record->unk14 = y;
}

/**
 * @note Address: 0x800A20D8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Appends a channel set (5 CurveChannels) to a ScaleRecord's list: returns
 * FALSE if the list is full (count == capacity), otherwise stores the
 * pointer, increments count and returns TRUE. SetScaleRecordType is the only
 * caller and ignores the result.
 */

BOOL AppendCurveSampleRef(ScaleRecord *dest, void *src) {
    u16 count = dest->count;
    u16 capacity = dest->capacity;

    if (count < capacity) {
        dest->count = count + 1;
        dest->records[count] = src;
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x800A210C
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Reads back the `type` tag SetScaleRecordType stores after (re)building a
 * ScaleRecord's curve-sample-reference list (see SetScaleRecordType.c's own header
 * for the full writeup, and game/ScaleRecord.h for the real struct) - lets
 * callers cheaply check "is this ScaleRecord already built as type N" before
 * paying to rebuild it (see the 4 real call sites in DrawChampionOverlay, all
 * `GetScaleRecordType(record) != <type>` guards immediately followed by
 * `SetScaleRecordType(record, <type>...)` on failure). `record` is the pointer this
 * project already calls a "ScaleRecord" (see game/ConditionalHeapFree2.c's
 * AllocScaleRecord) - NOT a plain integer id, correcting a stale caller-side
 * declaration that had mis-typed this same pointer as `s32 bannerId`.
 * Returns s32: both callers (DrawChampionOverlay, DrawResultsScreen) use the
 * zero-extended halfword straight from r3.
 */
s32 GetScaleRecordType(ScaleRecord *record) {
    return record->type;
}

/**
 * @note Address: 0x800A2114
 * @note Size: 0x299C
 * @note Match: 100.00% (fuzzy)
 *
 * Rebuilds a ScaleRecord for animation `arg1` (0-25):
 * for each recognized type it zero-fills the record, seeds its scale and
 * offset pairs (per type, some per language via kTextBannerLanguageScales), and appends
 * a fixed per-(type, language[, arg2]) list of channel sets (5 CurveChannels
 * each) with AppendCurveSampleRef; DrawScaleRecordBanner evaluates them.
 *
 * The 687 channel-set addresses are all formed as `(u8 *) g_textBannerCurveBase +
 * offset`: retail materializes g_textBannerCurveBase once and reaches every other
 * set with `addis` plus a displacement off that register. MWCC only does
 * that for data in the same translation unit, so the curve tables this
 * function references were defined in its own original source file; until
 * they are, the rows below reproduce the addressing.
 *
 * kTextBannerLanguageScales (declared `f32[12]` in game/sweep_data/sweep_data_80143640.c)
 * is a flat array of 6 (x,y) f32 pairs - one per GetLanguage() value
 * 0-5 - always copied onto the stack unconditionally at the top of this
 * function (matching retail's own 12 individual lwz/stw pairs, not a
 * memcpy), then used as a `local[language*2]`/`local[language*2+1]`
 * fallback (x,y) pair for the couple of record types that don't have a
 * fixed lbl_8029ECxx constant for unk4/unk8. Confirmed via a real DOL byte
 * dump: every pair's two floats are always identical to each other
 * (72,72 / 57.6,57.6 / 50.4,50.4 x4) - a genuine per-language scalar
 * default duplicated into both fields, not independently-varying data.
 *
 * NonMatching, but close: 96.6% fuzzy-matched (objdiff) after replacing
 * m2c's raw per-call `g_textBannerCurveBase + literal` expressions with 14 explicit
 * `row0`..`row13` locals (one per real `addis`/register in the ground-truth
 * disasm - row9/row10 are computed later than the rest, right around the
 * kTextBannerLanguageScales copy below, matching retail's own real reuse of r26/r27
 * right after their first job finishes) - this let MWCC rediscover the
 * same per-64KB-region shared-base-register addressing retail uses,
 * instead of recomputing a fresh address for all 687 calls independently
 * (which had produced a completely different, much smaller stack frame
 * and only ~16% match). The remaining gap is almost entirely
 * DIFF_ARG_MISMATCH on register names: MWCC allocates row0..row13 to
 * r30..r17 here (descending) instead of retail's r17..r30 (ascending), and
 * a couple of parameters land in swapped registers (r14/r16) - tried
 * reordering both the row declarations and their assignment order without
 * effect, so this is a real register-allocator tie-break for a live-range
 * pattern this large, not a logic gap (see kero_register_tiebreak_playbook
 * memory) - not chased further. A handful of real DIFF_REPLACE spots
 * remain too: retail copies kTextBannerLanguageScales's 12 words via integer lwz/stw
 * into a real stack buffer, then reads them back as floats later (the
 * memory round-trip IS the int->float bit-reinterpretation); our
 * equivalent `f32 local[12]` copy is faithful in VALUE but -O4 keeps it
 * entirely in FPRs (f5-f11) instead of round-tripping through memory,
 * since nothing here forces a spill - functionally identical, not
 * byte-identical. AppendCurveSampleRef (called 687 times here) is a
 * separate, smaller function, defined above; see its doc comment
 * for the full writeup. */

extern f32 kTextBannerLanguageScales[12];


void SetScaleRecordType(ScaleRecord *arg0, s32 arg1, s32 arg2) {
    /* real ground-truth disasm: one lis/addi pair materializes row0's
     * address once, then 13 more `addis` off that SAME register reach
     * row1..row13 (each exactly 0x10000 further than the last) - genuine
     * MWCC shared-base-register reuse, not real indexing inside
     * g_textBannerCurveBase's own declared 0x134-byte object. Declared here as 14
     * separate locals (matching retail's real r17-r30 register usage,
     * skipping r14/r15/r16/r31 which hold arg2/arg0/arg1/language) so
     * every AppendCurveSampleRef() call site below can reference the SAME base
     * pointer retail's own addi/subi immediate was relative to. */
    u8 *row0;
    u8 *row1;
    u8 *row2;
    u8 *row3;
    u8 *row4;
    u8 *row5;
    u8 *row6;
    u8 *row7;
    u8 *row8;
    u8 *row9;
    u8 *row10;
    u8 *row11;
    u8 *row12;
    u8 *row13;
    f32 local[12];
    s32 language;

    /* retail computes row0..row8 and row11..row13 first, then does the
     * 12-word kTextBannerLanguageScales copy below, then row9/row10 last - reusing the
     * same 2 registers that briefly held kTextBannerLanguageScales's own address and
     * the first loaded word, right after their last use. */
    row0 = (u8 *) g_textBannerCurveBase;
    row1 = (u8 *) g_textBannerCurveBase + 0x10000;
    row2 = (u8 *) g_textBannerCurveBase + 0x20000;
    row3 = (u8 *) g_textBannerCurveBase + 0x30000;
    row4 = (u8 *) g_textBannerCurveBase + 0x40000;
    row5 = (u8 *) g_textBannerCurveBase + 0x50000;
    row6 = (u8 *) g_textBannerCurveBase + 0x60000;
    row7 = (u8 *) g_textBannerCurveBase + 0x70000;
    row8 = (u8 *) g_textBannerCurveBase + 0x80000;
    row11 = (u8 *) g_textBannerCurveBase + 0xB0000;
    row12 = (u8 *) g_textBannerCurveBase + 0xC0000;
    row13 = (u8 *) g_textBannerCurveBase + 0xD0000;
    local[0] = kTextBannerLanguageScales[0];
    local[1] = kTextBannerLanguageScales[1];
    local[2] = kTextBannerLanguageScales[2];
    local[3] = kTextBannerLanguageScales[3];
    local[4] = kTextBannerLanguageScales[4];
    local[5] = kTextBannerLanguageScales[5];
    local[6] = kTextBannerLanguageScales[6];
    local[7] = kTextBannerLanguageScales[7];
    local[8] = kTextBannerLanguageScales[8];
    local[9] = kTextBannerLanguageScales[9];
    local[10] = kTextBannerLanguageScales[10];
    local[11] = kTextBannerLanguageScales[11];
    row9 = (u8 *) g_textBannerCurveBase + 0x90000;
    row10 = (u8 *) g_textBannerCurveBase + 0xA0000;
    language = GetLanguage();
    switch (arg1) {                                 /* switch 1 */
    case 1:                                         /* switch 1 */
        memset(arg0, 0, sizeof(ScaleRecord));
        arg0->capacity = 0x19;
        arg0->scaleY = 1.0f;
        arg0->scaleX = 1.0f;
        switch (language) {                         /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            AppendCurveSampleRef(arg0, row0 + 0x2e50);
            AppendCurveSampleRef(arg0, row0 + 0x2e00);
            AppendCurveSampleRef(arg0, row0 + 0x2ea0);
            AppendCurveSampleRef(arg0, row0 + 0x2e28);
            AppendCurveSampleRef(arg0, row0 + 0x2dd8);
            AppendCurveSampleRef(arg0, row0 + 0x2e78);
            break;
        case 1:                                     /* switch 2 */
            AppendCurveSampleRef(arg0, row0 + 0x55c0);
            AppendCurveSampleRef(arg0, row0 + 0x5570);
            AppendCurveSampleRef(arg0, row0 + 0x5610);
            AppendCurveSampleRef(arg0, row0 + 0x5598);
            AppendCurveSampleRef(arg0, row0 + 0x5548);
            AppendCurveSampleRef(arg0, row0 + 0x55e8);
            AppendCurveSampleRef(arg0, row0 + 0x5638);
            AppendCurveSampleRef(arg0, row0 + 0x5660);
            break;
        case 2:                                     /* switch 2 */
            AppendCurveSampleRef(arg0, row1 - 0x7370);
            AppendCurveSampleRef(arg0, row1 - 0x7410);
            AppendCurveSampleRef(arg0, row1 - 0x7460);
            AppendCurveSampleRef(arg0, row1 - 0x73c0);
            AppendCurveSampleRef(arg0, row1 - 0x7438);
            AppendCurveSampleRef(arg0, row1 - 0x7488);
            AppendCurveSampleRef(arg0, row1 - 0x73e8);
            AppendCurveSampleRef(arg0, row1 - 0x7398);
            AppendCurveSampleRef(arg0, row1 - 0x7348);
            AppendCurveSampleRef(arg0, row1 - 0x7320);
            AppendCurveSampleRef(arg0, row1 - 0x72f8);
            break;
        case 3:                                     /* switch 2 */
            AppendCurveSampleRef(arg0, row1 - 0x5fc0);
            AppendCurveSampleRef(arg0, row1 - 0x5f70);
            AppendCurveSampleRef(arg0, row1 - 0x5f98);
            AppendCurveSampleRef(arg0, row1 - 0x5fe8);
            break;
        case 4:                                     /* switch 2 */
            AppendCurveSampleRef(arg0, row1 - 0x3380);
            AppendCurveSampleRef(arg0, row1 - 0x33d0);
            AppendCurveSampleRef(arg0, row1 - 0x3330);
            AppendCurveSampleRef(arg0, row1 - 0x33a8);
            AppendCurveSampleRef(arg0, row1 - 0x33f8);
            AppendCurveSampleRef(arg0, row1 - 0x3358);
            AppendCurveSampleRef(arg0, row1 - 0x3308);
            AppendCurveSampleRef(arg0, row1 - 0x32e0);
            AppendCurveSampleRef(arg0, row1 - 0x32b8);
            break;
        case 5:                                     /* switch 2 */
            AppendCurveSampleRef(arg0, row1 - 0x1f80);
            AppendCurveSampleRef(arg0, row1 - 0x1f30);
            AppendCurveSampleRef(arg0, row1 - 0x1f58);
            AppendCurveSampleRef(arg0, row1 - 0x1fa8);
            break;
        }
        arg0->scaleX = local[language * 2];
        arg0->scaleY = local[language * 2 + 1];
        arg0->unk10 = 320.0f;
        arg0->unk14 = 240.0f;
        break;
    case 2:                                         /* switch 1 */
        memset(arg0, 0, sizeof(ScaleRecord));
        arg0->capacity = 0x19;
        arg0->scaleY = 1.0f;
        arg0->scaleX = 1.0f;
        switch (language) {                         /* switch 3; irregular */
        case 0:                                     /* switch 3 */
            AppendCurveSampleRef(arg0, row1 + 0x189c);
            AppendCurveSampleRef(arg0, row1 + 0x184c);
            AppendCurveSampleRef(arg0, row1 + 0x1914);
            AppendCurveSampleRef(arg0, row1 + 0x1874);
            AppendCurveSampleRef(arg0, row1 + 0x18ec);
            AppendCurveSampleRef(arg0, row1 + 0x1824);
            AppendCurveSampleRef(arg0, row1 + 0x193c);
            AppendCurveSampleRef(arg0, row1 + 0x18c4);
            break;
        case 1:                                     /* switch 3 */
            AppendCurveSampleRef(arg0, row1 + 0x6a4c);
            AppendCurveSampleRef(arg0, row1 + 0x69fc);
            AppendCurveSampleRef(arg0, row1 + 0x6ac4);
            AppendCurveSampleRef(arg0, row1 + 0x6a24);
            AppendCurveSampleRef(arg0, row1 + 0x6a9c);
            AppendCurveSampleRef(arg0, row1 + 0x6aec);
            AppendCurveSampleRef(arg0, row1 + 0x6a74);
            AppendCurveSampleRef(arg0, row1 + 0x69d4);
            AppendCurveSampleRef(arg0, row1 + 0x6b14);
            AppendCurveSampleRef(arg0, row1 + 0x6b3c);
            AppendCurveSampleRef(arg0, row1 + 0x6b64);
            AppendCurveSampleRef(arg0, row1 + 0x6b8c);
            break;
        case 2:                                     /* switch 3 */
            AppendCurveSampleRef(arg0, row2 - 0x3b74);
            AppendCurveSampleRef(arg0, row2 - 0x3d2c);
            AppendCurveSampleRef(arg0, row2 - 0x3c64);
            AppendCurveSampleRef(arg0, row2 - 0x3d04);
            AppendCurveSampleRef(arg0, row2 - 0x3c8c);
            AppendCurveSampleRef(arg0, row2 - 0x3c3c);
            AppendCurveSampleRef(arg0, row2 - 0x3cb4);
            AppendCurveSampleRef(arg0, row2 - 0x3d54);
            AppendCurveSampleRef(arg0, row2 - 0x3c14);
            AppendCurveSampleRef(arg0, row2 - 0x3bec);
            AppendCurveSampleRef(arg0, row2 - 0x3bc4);
            AppendCurveSampleRef(arg0, row2 - 0x3b9c);
            AppendCurveSampleRef(arg0, row2 - 0x3cdc);
            break;
        case 3:                                     /* switch 3 */
            AppendCurveSampleRef(arg0, row2 + 0xf40);
            AppendCurveSampleRef(arg0, row2 + 0xef0);
            AppendCurveSampleRef(arg0, row2 + 0xfb8);
            AppendCurveSampleRef(arg0, row2 + 0xf18);
            AppendCurveSampleRef(arg0, row2 + 0xf90);
            AppendCurveSampleRef(arg0, row2 + 0xfe0);
            AppendCurveSampleRef(arg0, row2 + 0xf68);
            AppendCurveSampleRef(arg0, row2 + 0xec8);
            AppendCurveSampleRef(arg0, row2 + 0x1008);
            AppendCurveSampleRef(arg0, row2 + 0x1030);
            AppendCurveSampleRef(arg0, row2 + 0x1058);
            break;
        case 4:                                     /* switch 3 */
            AppendCurveSampleRef(arg0, row3 - 0x7920);
            AppendCurveSampleRef(arg0, row3 - 0x7970);
            AppendCurveSampleRef(arg0, row3 - 0x78a8);
            AppendCurveSampleRef(arg0, row3 - 0x7948);
            AppendCurveSampleRef(arg0, row3 - 0x78d0);
            AppendCurveSampleRef(arg0, row3 - 0x7880);
            AppendCurveSampleRef(arg0, row3 - 0x78f8);
            AppendCurveSampleRef(arg0, row3 - 0x7998);
            AppendCurveSampleRef(arg0, row3 - 0x7858);
            AppendCurveSampleRef(arg0, row3 - 0x7830);
            AppendCurveSampleRef(arg0, row3 - 0x7808);
            AppendCurveSampleRef(arg0, row3 - 0x77e0);
            AppendCurveSampleRef(arg0, row3 - 0x77b8);
            AppendCurveSampleRef(arg0, row3 - 0x7790);
            AppendCurveSampleRef(arg0, row3 - 0x7768);
            AppendCurveSampleRef(arg0, row3 - 0x7740);
            break;
        case 5:                                     /* switch 3 */
            AppendCurveSampleRef(arg0, row3 - 0x33c0);
            AppendCurveSampleRef(arg0, row3 - 0x3410);
            AppendCurveSampleRef(arg0, row3 - 0x3370);
            AppendCurveSampleRef(arg0, row3 - 0x33e8);
            AppendCurveSampleRef(arg0, row3 - 0x3348);
            AppendCurveSampleRef(arg0, row3 - 0x3398);
            AppendCurveSampleRef(arg0, row3 - 0x3320);
            AppendCurveSampleRef(arg0, row3 - 0x32f8);
            AppendCurveSampleRef(arg0, row3 - 0x32d0);
            AppendCurveSampleRef(arg0, row3 - 0x32a8);
            break;
        }
        arg0->scaleX = local[language * 2];
        arg0->scaleY = local[language * 2 + 1];
        arg0->unk10 = 320.0f;
        arg0->unk14 = 240.0f;
        break;
    case 4:                                         /* switch 1 */
        memset(arg0, 0, sizeof(ScaleRecord));
        arg0->capacity = 0x19;
        arg0->scaleY = 1.0f;
        arg0->scaleX = 1.0f;
        switch (language) {                         /* switch 4; irregular */
        case 0:                                     /* switch 4 */
            AppendCurveSampleRef(arg0, row3 - 0xd4);
            AppendCurveSampleRef(arg0, row3 - 0xac);
            AppendCurveSampleRef(arg0, row3 - 0x84);
            AppendCurveSampleRef(arg0, row3 - 0x5c);
            AppendCurveSampleRef(arg0, row3 - 0x34);
            arg0->scaleX = 72.0f;
            arg0->scaleY = 72.0f;
            arg0->unk10 = 320.0f;
            arg0->unk14 = 240.0f;
            break;
        case 1:                                     /* switch 4 */
            AppendCurveSampleRef(arg0, row3 + 0x3bc4);
            AppendCurveSampleRef(arg0, row3 + 0x3bec);
            AppendCurveSampleRef(arg0, row3 + 0x3c14);
            AppendCurveSampleRef(arg0, row3 + 0x3c3c);
            AppendCurveSampleRef(arg0, row3 + 0x3c64);
            AppendCurveSampleRef(arg0, row3 + 0x3c8c);
            arg0->scaleX = 72.0f;
            arg0->scaleY = 72.0f;
            arg0->unk10 = 320.0f;
            arg0->unk14 = 240.0f;
            break;
        case 2:                                     /* switch 4 */
            AppendCurveSampleRef(arg0, row4 - 0x7334);
            AppendCurveSampleRef(arg0, row4 - 0x730c);
            AppendCurveSampleRef(arg0, row4 - 0x72e4);
            AppendCurveSampleRef(arg0, row4 - 0x72bc);
            AppendCurveSampleRef(arg0, row4 - 0x7294);
            AppendCurveSampleRef(arg0, row4 - 0x726c);
            AppendCurveSampleRef(arg0, row4 - 0x7244);
            AppendCurveSampleRef(arg0, row4 - 0x721c);
            arg0->scaleX = 72.0f;
            arg0->scaleY = 72.0f;
            arg0->unk10 = 320.0f;
            arg0->unk14 = 240.0f;
            break;
        case 3:                                     /* switch 4 */
            AppendCurveSampleRef(arg0, row4 - 0xd94);
            AppendCurveSampleRef(arg0, row4 - 0xd6c);
            AppendCurveSampleRef(arg0, row4 - 0xd44);
            AppendCurveSampleRef(arg0, row4 - 0xd1c);
            AppendCurveSampleRef(arg0, row4 - 0xcf4);
            AppendCurveSampleRef(arg0, row4 - 0xccc);
            AppendCurveSampleRef(arg0, row4 - 0xca4);
            AppendCurveSampleRef(arg0, row4 - 0xc7c);
            AppendCurveSampleRef(arg0, row4 - 0xc54);
            AppendCurveSampleRef(arg0, row4 - 0xc2c);
            arg0->scaleX = local[language * 2];
            arg0->scaleY = local[language * 2 + 1];
            arg0->unk10 = 320.0f;
            arg0->unk14 = 240.0f;
            break;
        case 4:                                     /* switch 4 */
            AppendCurveSampleRef(arg0, row4 + 0x4414);
            AppendCurveSampleRef(arg0, row4 + 0x443c);
            AppendCurveSampleRef(arg0, row4 + 0x4464);
            AppendCurveSampleRef(arg0, row4 + 0x448c);
            AppendCurveSampleRef(arg0, row4 + 0x44b4);
            AppendCurveSampleRef(arg0, row4 + 0x44dc);
            AppendCurveSampleRef(arg0, row4 + 0x4504);
            AppendCurveSampleRef(arg0, row4 + 0x452c);
            arg0->scaleX = local[language * 2];
            arg0->scaleY = local[language * 2 + 1];
            arg0->unk10 = 320.0f;
            arg0->unk14 = 240.0f;
            break;
        case 5:                                     /* switch 4 */
            AppendCurveSampleRef(arg0, row5 - 0x6a94);
            AppendCurveSampleRef(arg0, row5 - 0x6a6c);
            AppendCurveSampleRef(arg0, row5 - 0x6a44);
            AppendCurveSampleRef(arg0, row5 - 0x6a1c);
            AppendCurveSampleRef(arg0, row5 - 0x69f4);
            AppendCurveSampleRef(arg0, row5 - 0x69cc);
            AppendCurveSampleRef(arg0, row5 - 0x69a4);
            AppendCurveSampleRef(arg0, row5 - 0x697c);
            arg0->scaleX = local[language * 2];
            arg0->scaleY = local[language * 2 + 1];
            arg0->unk10 = 320.0f;
            arg0->unk14 = 240.0f;
            break;
        }
        break;
    case 3:                                         /* switch 1 */
        if (language != 2) {
            if (language < 2) {
                if (language < 0) {

                } else {
                    goto block_54;
                }
            } else if (language < 6) {
block_54:
                memset(arg0, 0, sizeof(ScaleRecord));
                arg0->capacity = 0x19;
                arg0->scaleY = 1.0f;
                arg0->scaleX = 1.0f;
                AppendCurveSampleRef(arg0, row0 + 0xb2c);
                AppendCurveSampleRef(arg0, row0 + 0xb54);
                arg0->scaleX = 128.0f;
                arg0->scaleY = 112.0f;
                arg0->unk10 = 320.0f;
                arg0->unk14 = 240.0f;
            }
        } else {
            memset(arg0, 0, sizeof(ScaleRecord));
            arg0->capacity = 0x19;
            arg0->scaleY = 1.0f;
            arg0->scaleX = 1.0f;
            AppendCurveSampleRef(arg0, row0 + 0x1128);
            arg0->scaleX = 128.0f;
            arg0->scaleY = 112.0f;
            arg0->unk10 = 320.0f;
            arg0->unk14 = 290.0f;
        }
        break;
    case 10:                                        /* switch 1 */
    case 11:                                        /* switch 1 */
    case 12:                                        /* switch 1 */
    case 13:                                        /* switch 1 */
    case 14:                                        /* switch 1 */
        memset(arg0, 0, sizeof(ScaleRecord));
        arg0->capacity = 0x19;
        arg0->scaleY = 1.0f;
        arg0->scaleX = 1.0f;
        switch (language) {                         /* switch 5; irregular */
        case 0:                                     /* switch 5 */
            AppendCurveSampleRef(arg0, row5 + 0x2e5c);
            AppendCurveSampleRef(arg0, row5 + 0x2e84);
            AppendCurveSampleRef(arg0, row5 + 0x2eac);
            AppendCurveSampleRef(arg0, row5 + 0x2ed4);
            break;
        case 1:                                     /* switch 5 */
            if (arg2 != 0) {
                AppendCurveSampleRef(arg0, row5 + 0xfc8);
                AppendCurveSampleRef(arg0, row5 + 0xfa0);
                AppendCurveSampleRef(arg0, row5 + 0xf78);
                AppendCurveSampleRef(arg0, row5 + 0xed8);
                AppendCurveSampleRef(arg0, row5 + 0xf00);
                AppendCurveSampleRef(arg0, row5 + 0xf28);
                AppendCurveSampleRef(arg0, row5 + 0xf50);
            } else {
                AppendCurveSampleRef(arg0, row5 - 0x750);
                AppendCurveSampleRef(arg0, row5 - 0x7f0);
                AppendCurveSampleRef(arg0, row5 - 0x7c8);
                AppendCurveSampleRef(arg0, row5 - 0x7a0);
                AppendCurveSampleRef(arg0, row5 - 0x778);
            }
            break;
        case 2:                                     /* switch 5 */
            if (arg2 != 0) {
                AppendCurveSampleRef(arg0, row6 - 0xacc);
                AppendCurveSampleRef(arg0, row6 - 0xaf4);
                AppendCurveSampleRef(arg0, row6 - 0xb1c);
                AppendCurveSampleRef(arg0, row6 - 0xb44);
                AppendCurveSampleRef(arg0, row6 - 0xbe4);
                AppendCurveSampleRef(arg0, row6 - 0xbbc);
                AppendCurveSampleRef(arg0, row6 - 0xb94);
                AppendCurveSampleRef(arg0, row6 - 0xb6c);
            } else {
                AppendCurveSampleRef(arg0, row6 + 0x808);
                AppendCurveSampleRef(arg0, row6 + 0x768);
                AppendCurveSampleRef(arg0, row6 + 0x790);
                AppendCurveSampleRef(arg0, row6 + 0x7b8);
                AppendCurveSampleRef(arg0, row6 + 0x7e0);
            }
            break;
        case 3:                                     /* switch 5 */
            if (arg2 != 0) {
                AppendCurveSampleRef(arg0, row6 + 0x7088);
                AppendCurveSampleRef(arg0, row6 + 0x7060);
                AppendCurveSampleRef(arg0, row6 + 0x7038);
                AppendCurveSampleRef(arg0, row6 + 0x7010);
                AppendCurveSampleRef(arg0, row6 + 0x6fe8);
                AppendCurveSampleRef(arg0, row6 + 0x6f48);
                AppendCurveSampleRef(arg0, row6 + 0x6f70);
                AppendCurveSampleRef(arg0, row6 + 0x6f98);
                AppendCurveSampleRef(arg0, row6 + 0x6fc0);
            } else {
                AppendCurveSampleRef(arg0, row6 + 0x4efc);
                AppendCurveSampleRef(arg0, row6 + 0x4e5c);
                AppendCurveSampleRef(arg0, row6 + 0x4e84);
                AppendCurveSampleRef(arg0, row6 + 0x4eac);
                AppendCurveSampleRef(arg0, row6 + 0x4ed4);
            }
            break;
        case 4:                                     /* switch 5 */
            if (arg2 != 0) {
                AppendCurveSampleRef(arg0, row7 - 0x78e0);
                AppendCurveSampleRef(arg0, row7 - 0x7908);
                AppendCurveSampleRef(arg0, row7 - 0x79a8);
                AppendCurveSampleRef(arg0, row7 - 0x7980);
                AppendCurveSampleRef(arg0, row7 - 0x7958);
                AppendCurveSampleRef(arg0, row7 - 0x7930);
            } else {
                AppendCurveSampleRef(arg0, row7 - 0x660c);
                AppendCurveSampleRef(arg0, row7 - 0x66ac);
                AppendCurveSampleRef(arg0, row7 - 0x6684);
                AppendCurveSampleRef(arg0, row7 - 0x665c);
                AppendCurveSampleRef(arg0, row7 - 0x6634);
            }
            break;
        case 5:                                     /* switch 5 */
            if (arg2 != 0) {
                AppendCurveSampleRef(arg0, row7 + 0x900);
                AppendCurveSampleRef(arg0, row7 + 0x8d8);
                AppendCurveSampleRef(arg0, row7 + 0x838);
                AppendCurveSampleRef(arg0, row7 + 0x860);
                AppendCurveSampleRef(arg0, row7 + 0x888);
                AppendCurveSampleRef(arg0, row7 + 0x8b0);
            } else {
                AppendCurveSampleRef(arg0, row5 - 0x750);
                AppendCurveSampleRef(arg0, row5 - 0x7f0);
                AppendCurveSampleRef(arg0, row5 - 0x7c8);
                AppendCurveSampleRef(arg0, row5 - 0x7a0);
                AppendCurveSampleRef(arg0, row5 - 0x778);
            }
            break;
        }
        switch ((s32) arg1) {                       /* switch 6; irregular */
        case 10:                                    /* switch 6 */
            if (language == 0) {
                AppendCurveSampleRef(arg0, row5 - 0x5328);
                AppendCurveSampleRef(arg0, row5 - 0x5300);
                AppendCurveSampleRef(arg0, row5 - 0x52d8);
                AppendCurveSampleRef(arg0, row5 - 0x52b0);
                AppendCurveSampleRef(arg0, row5 - 0x5288);
            } else if (language > 0 && language < 6) {
                AppendCurveSampleRef(arg0, row5 - 0x12f8);
                AppendCurveSampleRef(arg0, row5 - 0x1320);
                AppendCurveSampleRef(arg0, row5 - 0x12d0);
                AppendCurveSampleRef(arg0, row5 - 0x12a8);
                AppendCurveSampleRef(arg0, row5 - 0x1280);
                AppendCurveSampleRef(arg0, row5 - 0x1258);
                AppendCurveSampleRef(arg0, row5 - 0x1230);
                AppendCurveSampleRef(arg0, row5 - 0x1208);
                AppendCurveSampleRef(arg0, row5 - 0x11e0);
                AppendCurveSampleRef(arg0, row5 - 0x11b8);
            }
            break;
        case 11:                                    /* switch 6 */
            switch (language) {                     /* switch 7; irregular */
            case 0:                                 /* switch 7 */
                AppendCurveSampleRef(arg0, row5 + 0x2efc);
                AppendCurveSampleRef(arg0, row5 + 0x2f24);
                AppendCurveSampleRef(arg0, row5 + 0x2f4c);
                AppendCurveSampleRef(arg0, row5 + 0x2f74);
                AppendCurveSampleRef(arg0, row5 + 0x2f9c);
                break;
            case 4:                                 /* switch 7 */
            case 1:                                 /* switch 7 */
                AppendCurveSampleRef(arg0, row6 - 0x7f4c);
                AppendCurveSampleRef(arg0, row6 - 0x7f74);
                AppendCurveSampleRef(arg0, row6 - 0x7f24);
                AppendCurveSampleRef(arg0, row6 - 0x7efc);
                AppendCurveSampleRef(arg0, row6 - 0x7ed4);
                AppendCurveSampleRef(arg0, row6 - 0x7eac);
                AppendCurveSampleRef(arg0, row6 - 0x7e84);
                AppendCurveSampleRef(arg0, row6 - 0x7e5c);
                AppendCurveSampleRef(arg0, row6 - 0x7e34);
                AppendCurveSampleRef(arg0, row6 - 0x7e0c);
                AppendCurveSampleRef(arg0, row6 - 0x7de4);
                AppendCurveSampleRef(arg0, row6 - 0x7dbc);
                AppendCurveSampleRef(arg0, row6 - 0x7d94);
                AppendCurveSampleRef(arg0, row6 - 0x7d6c);
                break;
            case 2:                                 /* switch 7 */
                AppendCurveSampleRef(arg0, row6 - 0x2700);
                AppendCurveSampleRef(arg0, row6 - 0x2728);
                AppendCurveSampleRef(arg0, row6 - 0x26d8);
                AppendCurveSampleRef(arg0, row6 - 0x26b0);
                AppendCurveSampleRef(arg0, row6 - 0x2688);
                AppendCurveSampleRef(arg0, row6 - 0x2660);
                AppendCurveSampleRef(arg0, row6 - 0x2638);
                AppendCurveSampleRef(arg0, row6 - 0x2610);
                AppendCurveSampleRef(arg0, row6 - 0x25e8);
                AppendCurveSampleRef(arg0, row6 - 0x25c0);
                AppendCurveSampleRef(arg0, row6 - 0x2598);
                AppendCurveSampleRef(arg0, row6 - 0x2570);
                AppendCurveSampleRef(arg0, row6 - 0x2548);
                AppendCurveSampleRef(arg0, row6 - 0x2520);
                AppendCurveSampleRef(arg0, row6 - 0x24f8);
                break;
            case 3:                                 /* switch 7 */
                AppendCurveSampleRef(arg0, row6 + 0x3a60);
                AppendCurveSampleRef(arg0, row6 + 0x3a88);
                AppendCurveSampleRef(arg0, row6 + 0x3ab0);
                AppendCurveSampleRef(arg0, row6 + 0x3ad8);
                AppendCurveSampleRef(arg0, row6 + 0x3b00);
                AppendCurveSampleRef(arg0, row6 + 0x3b28);
                AppendCurveSampleRef(arg0, row6 + 0x3b50);
                AppendCurveSampleRef(arg0, row6 + 0x3b78);
                break;
            case 5:                                 /* switch 7 */
                AppendCurveSampleRef(arg0, row7 - 0xfa0);
                AppendCurveSampleRef(arg0, row7 - 0xfc8);
                AppendCurveSampleRef(arg0, row7 - 0xf78);
                AppendCurveSampleRef(arg0, row7 - 0xf50);
                AppendCurveSampleRef(arg0, row7 - 0xf28);
                AppendCurveSampleRef(arg0, row7 - 0xf00);
                AppendCurveSampleRef(arg0, row7 - 0xed8);
                AppendCurveSampleRef(arg0, row7 - 0xeb0);
                AppendCurveSampleRef(arg0, row7 - 0xe88);
                AppendCurveSampleRef(arg0, row7 - 0xe60);
                AppendCurveSampleRef(arg0, row7 - 0xe38);
                AppendCurveSampleRef(arg0, row7 - 0xe10);
                AppendCurveSampleRef(arg0, row7 - 0xde8);
                AppendCurveSampleRef(arg0, row7 - 0xdc0);
                AppendCurveSampleRef(arg0, row7 - 0xd98);
                break;
            }
            break;
        case 13:                                    /* switch 6 */
            switch (language) {                     /* switch 8; irregular */
            case 0:                                 /* switch 8 */
                AppendCurveSampleRef(arg0, row7 + 0x23a0);
                AppendCurveSampleRef(arg0, row7 + 0x23c8);
                AppendCurveSampleRef(arg0, row7 + 0x23f0);
                AppendCurveSampleRef(arg0, row7 + 0x2418);
                AppendCurveSampleRef(arg0, row7 + 0x2440);
                AppendCurveSampleRef(arg0, row7 + 0x2468);
                break;
            case 4:                                 /* switch 8 */
            case 1:                                 /* switch 8 */
                AppendCurveSampleRef(arg0, row7 + 0x7ad4);
                AppendCurveSampleRef(arg0, row7 + 0x7aac);
                AppendCurveSampleRef(arg0, row7 + 0x7afc);
                AppendCurveSampleRef(arg0, row7 + 0x7b24);
                AppendCurveSampleRef(arg0, row7 + 0x7b4c);
                AppendCurveSampleRef(arg0, row7 + 0x7b74);
                AppendCurveSampleRef(arg0, row7 + 0x7b9c);
                AppendCurveSampleRef(arg0, row7 + 0x7bc4);
                AppendCurveSampleRef(arg0, row7 + 0x7bec);
                AppendCurveSampleRef(arg0, row7 + 0x7c14);
                AppendCurveSampleRef(arg0, row7 + 0x7c3c);
                AppendCurveSampleRef(arg0, row7 + 0x7c64);
                AppendCurveSampleRef(arg0, row7 + 0x7c8c);
                AppendCurveSampleRef(arg0, row7 + 0x7cb4);
                AppendCurveSampleRef(arg0, row7 + 0x7cdc);
                break;
            case 2:                                 /* switch 8 */
                AppendCurveSampleRef(arg0, row8 - 0x26e0);
                AppendCurveSampleRef(arg0, row8 - 0x2708);
                AppendCurveSampleRef(arg0, row8 - 0x26b8);
                AppendCurveSampleRef(arg0, row8 - 0x2690);
                AppendCurveSampleRef(arg0, row8 - 0x2668);
                AppendCurveSampleRef(arg0, row8 - 0x2640);
                AppendCurveSampleRef(arg0, row8 - 0x2618);
                AppendCurveSampleRef(arg0, row8 - 0x25f0);
                AppendCurveSampleRef(arg0, row8 - 0x24b0);
                AppendCurveSampleRef(arg0, row8 - 0x25c8);
                AppendCurveSampleRef(arg0, row8 - 0x25a0);
                AppendCurveSampleRef(arg0, row8 - 0x2578);
                AppendCurveSampleRef(arg0, row8 - 0x2550);
                AppendCurveSampleRef(arg0, row8 - 0x2528);
                AppendCurveSampleRef(arg0, row8 - 0x2500);
                AppendCurveSampleRef(arg0, row8 - 0x24d8);
                break;
            case 3:                                 /* switch 8 */
                AppendCurveSampleRef(arg0, row8 + 0x1458);
                AppendCurveSampleRef(arg0, row8 + 0x1430);
                AppendCurveSampleRef(arg0, row8 + 0x1480);
                AppendCurveSampleRef(arg0, row8 + 0x14a8);
                AppendCurveSampleRef(arg0, row8 + 0x14d0);
                AppendCurveSampleRef(arg0, row8 + 0x14f8);
                AppendCurveSampleRef(arg0, row8 + 0x1520);
                AppendCurveSampleRef(arg0, row8 + 0x1548);
                AppendCurveSampleRef(arg0, row8 + 0x1570);
                break;
            case 5:                                 /* switch 8 */
                AppendCurveSampleRef(arg0, row8 + 0x639c);
                AppendCurveSampleRef(arg0, row8 + 0x6374);
                AppendCurveSampleRef(arg0, row8 + 0x63c4);
                AppendCurveSampleRef(arg0, row8 + 0x63ec);
                AppendCurveSampleRef(arg0, row8 + 0x6414);
                AppendCurveSampleRef(arg0, row8 + 0x643c);
                AppendCurveSampleRef(arg0, row8 + 0x6464);
                AppendCurveSampleRef(arg0, row8 + 0x648c);
                AppendCurveSampleRef(arg0, row8 + 0x65cc);
                AppendCurveSampleRef(arg0, row8 + 0x64b4);
                AppendCurveSampleRef(arg0, row8 + 0x64dc);
                AppendCurveSampleRef(arg0, row8 + 0x6504);
                AppendCurveSampleRef(arg0, row8 + 0x652c);
                AppendCurveSampleRef(arg0, row8 + 0x6554);
                AppendCurveSampleRef(arg0, row8 + 0x657c);
                AppendCurveSampleRef(arg0, row8 + 0x65a4);
                AppendCurveSampleRef(arg0, row8 + 0x65f4);
                AppendCurveSampleRef(arg0, row8 + 0x661c);
                AppendCurveSampleRef(arg0, row8 + 0x6644);
                break;
            }
            break;
        case 12:                                    /* switch 6 */
            switch (language) {                     /* switch 9; irregular */
            case 0:                                 /* switch 9 */
                AppendCurveSampleRef(arg0, row9 - 0x75a8);
                AppendCurveSampleRef(arg0, row9 - 0x7580);
                AppendCurveSampleRef(arg0, row9 - 0x7558);
                AppendCurveSampleRef(arg0, row9 - 0x7530);
                AppendCurveSampleRef(arg0, row9 - 0x7508);
                AppendCurveSampleRef(arg0, row9 - 0x74e0);
                AppendCurveSampleRef(arg0, row9 - 0x74b8);
                AppendCurveSampleRef(arg0, row9 - 0x7490);
                break;
            case 4:                                 /* switch 9 */
            case 1:                                 /* switch 9 */
                AppendCurveSampleRef(arg0, row9 - 0x2378);
                AppendCurveSampleRef(arg0, row9 - 0x23a0);
                AppendCurveSampleRef(arg0, row9 - 0x2350);
                AppendCurveSampleRef(arg0, row9 - 0x2328);
                AppendCurveSampleRef(arg0, row9 - 0x2300);
                AppendCurveSampleRef(arg0, row9 - 0x22d8);
                AppendCurveSampleRef(arg0, row9 - 0x22b0);
                AppendCurveSampleRef(arg0, row9 - 0x2288);
                AppendCurveSampleRef(arg0, row9 - 0x2260);
                AppendCurveSampleRef(arg0, row9 - 0x2238);
                AppendCurveSampleRef(arg0, row9 - 0x2210);
                AppendCurveSampleRef(arg0, row9 - 0x21e8);
                AppendCurveSampleRef(arg0, row9 - 0x21c0);
                AppendCurveSampleRef(arg0, row9 - 0x2198);
                break;
            case 2:                                 /* switch 9 */
                AppendCurveSampleRef(arg0, row9 + 0x34d4);
                AppendCurveSampleRef(arg0, row9 + 0x34ac);
                AppendCurveSampleRef(arg0, row9 + 0x34fc);
                AppendCurveSampleRef(arg0, row9 + 0x3524);
                AppendCurveSampleRef(arg0, row9 + 0x354c);
                AppendCurveSampleRef(arg0, row9 + 0x3574);
                AppendCurveSampleRef(arg0, row9 + 0x359c);
                AppendCurveSampleRef(arg0, row9 + 0x35c4);
                AppendCurveSampleRef(arg0, row9 + 0x35ec);
                AppendCurveSampleRef(arg0, row9 + 0x3614);
                AppendCurveSampleRef(arg0, row9 + 0x363c);
                AppendCurveSampleRef(arg0, row9 + 0x3664);
                AppendCurveSampleRef(arg0, row9 + 0x368c);
                AppendCurveSampleRef(arg0, row9 + 0x36b4);
                AppendCurveSampleRef(arg0, row9 + 0x36dc);
                break;
            case 3:                                 /* switch 9 */
                AppendCurveSampleRef(arg0, row9 + 0x6934);
                AppendCurveSampleRef(arg0, row9 + 0x695c);
                AppendCurveSampleRef(arg0, row9 + 0x6984);
                AppendCurveSampleRef(arg0, row9 + 0x69ac);
                AppendCurveSampleRef(arg0, row9 + 0x69d4);
                AppendCurveSampleRef(arg0, row9 + 0x69fc);
                AppendCurveSampleRef(arg0, row9 + 0x6a24);
                AppendCurveSampleRef(arg0, row9 + 0x6a4c);
                break;
            case 5:                                 /* switch 9 */
                AppendCurveSampleRef(arg0, row10 - 0x3e08);
                AppendCurveSampleRef(arg0, row10 - 0x3e30);
                AppendCurveSampleRef(arg0, row10 - 0x3de0);
                AppendCurveSampleRef(arg0, row10 - 0x3db8);
                AppendCurveSampleRef(arg0, row10 - 0x3d90);
                AppendCurveSampleRef(arg0, row10 - 0x3d68);
                AppendCurveSampleRef(arg0, row10 - 0x3d40);
                AppendCurveSampleRef(arg0, row10 - 0x3f70);
                AppendCurveSampleRef(arg0, row10 - 0x3f48);
                AppendCurveSampleRef(arg0, row10 - 0x3f20);
                AppendCurveSampleRef(arg0, row10 - 0x3ef8);
                AppendCurveSampleRef(arg0, row10 - 0x3ed0);
                AppendCurveSampleRef(arg0, row10 - 0x3ea8);
                AppendCurveSampleRef(arg0, row10 - 0x3e80);
                AppendCurveSampleRef(arg0, row10 - 0x3e58);
                break;
            }
            break;
        case 14:                                    /* switch 6 */
            switch (language) {                     /* switch 10; irregular */
            case 0:                                 /* switch 10 */
                AppendCurveSampleRef(arg0, row10 - 0x1430);
                AppendCurveSampleRef(arg0, row10 - 0x1408);
                AppendCurveSampleRef(arg0, row10 - 0x13e0);
                AppendCurveSampleRef(arg0, row10 - 0x13b8);
                AppendCurveSampleRef(arg0, row10 - 0x1390);
                AppendCurveSampleRef(arg0, row10 - 0x1368);
                AppendCurveSampleRef(arg0, row10 - 0x1340);
                AppendCurveSampleRef(arg0, row10 - 0x1318);
                AppendCurveSampleRef(arg0, row10 - 0x12f0);
                break;
            default:                                /* switch 10 */
                AppendCurveSampleRef(arg0, row10 + 0x2618);
                AppendCurveSampleRef(arg0, row10 + 0x25f0);
                AppendCurveSampleRef(arg0, row10 + 0x2640);
                AppendCurveSampleRef(arg0, row10 + 0x2668);
                AppendCurveSampleRef(arg0, row10 + 0x2690);
                AppendCurveSampleRef(arg0, row10 + 0x26b8);
                AppendCurveSampleRef(arg0, row10 + 0x26e0);
                AppendCurveSampleRef(arg0, row10 + 0x2708);
                AppendCurveSampleRef(arg0, row10 + 0x2730);
                break;
            case 5:                                 /* switch 10 */
                AppendCurveSampleRef(arg0, row10 + 0x5988);
                AppendCurveSampleRef(arg0, row10 + 0x59b0);
                AppendCurveSampleRef(arg0, row10 + 0x59d8);
                AppendCurveSampleRef(arg0, row10 + 0x5a00);
                AppendCurveSampleRef(arg0, row10 + 0x5a28);
                AppendCurveSampleRef(arg0, row10 + 0x5a50);
                AppendCurveSampleRef(arg0, row10 + 0x5a78);
                AppendCurveSampleRef(arg0, row10 + 0x5aa0);
                break;
            }
            break;
        }
        arg0->scaleX = 160.0f;
        arg0->scaleY = 160.0f;
        arg0->unk10 = 320.0f;
        arg0->unk14 = 240.0f;
        break;
    case 15:                                        /* switch 1 */
        memset(arg0, 0, sizeof(ScaleRecord));
        arg0->capacity = 0x19;
        arg0->scaleY = 1.0f;
        arg0->scaleX = 1.0f;
        AppendCurveSampleRef(arg0, row10 + 0x5d30);
        arg0->scaleX = 168.0f;
        arg0->scaleY = 72.0f;
        arg0->unk10 = 0.0f;
        arg0->unk14 = 0.0f;
        break;
    case 16:                                        /* switch 1 */
        memset(arg0, 0, sizeof(ScaleRecord));
        arg0->capacity = 0x19;
        arg0->scaleY = 1.0f;
        arg0->scaleX = 1.0f;
        AppendCurveSampleRef(arg0, row10 + 0x6070);
        arg0->scaleX = 216.0f;
        arg0->scaleY = 72.0f;
        arg0->unk10 = 0.0f;
        arg0->unk14 = 0.0f;
        break;
    case 17:                                        /* switch 1 */
        memset(arg0, 0, sizeof(ScaleRecord));
        arg0->capacity = 0x19;
        arg0->scaleY = 1.0f;
        arg0->scaleX = 1.0f;
        AppendCurveSampleRef(arg0, row10 + 0x63dc);
        arg0->scaleX = 120.0f;
        arg0->scaleY = 72.0f;
        arg0->unk10 = 0.0f;
        arg0->unk14 = 0.0f;
        break;
    case 18:                                        /* switch 1 */
        memset(arg0, 0, sizeof(ScaleRecord));
        arg0->capacity = 0x19;
        arg0->scaleY = 1.0f;
        arg0->scaleX = 1.0f;
        AppendCurveSampleRef(arg0, row10 + 0x63dc);
        arg0->scaleX = 150.0f;
        arg0->scaleY = 72.0f;
        arg0->unk10 = 0.0f;
        arg0->unk14 = 0.0f;
        break;
    case 19:                                        /* switch 1 */
        memset(arg0, 0, sizeof(ScaleRecord));
        arg0->capacity = 0x19;
        arg0->scaleY = 1.0f;
        arg0->scaleX = 1.0f;
        AppendCurveSampleRef(arg0, row10 + 0x63dc);
        arg0->scaleX = 136.0f;
        arg0->scaleY = 72.0f;
        arg0->unk10 = 0.0f;
        arg0->unk14 = 0.0f;
        break;
    case 20:                                        /* switch 1 */
        memset(arg0, 0, sizeof(ScaleRecord));
        arg0->capacity = 0x19;
        arg0->scaleY = 1.0f;
        arg0->scaleX = 1.0f;
        AppendCurveSampleRef(arg0, row10 + 0x63dc);
        arg0->scaleX = 136.0f;
        arg0->scaleY = 72.0f;
        arg0->unk10 = 0.0f;
        arg0->unk14 = 0.0f;
        break;
    case 21:                                        /* switch 1 */
    case 22:                                        /* switch 1 */
    case 23:                                        /* switch 1 */
    case 24:                                        /* switch 1 */
    case 25:                                        /* switch 1 */
        memset(arg0, 0, sizeof(ScaleRecord));
        arg0->capacity = 0x19;
        arg0->scaleY = 1.0f;
        arg0->scaleX = 1.0f;
        switch ((s32) arg1) {                       /* switch 11; irregular */
        case 21:                                    /* switch 11 */
            switch (language) {                     /* switch 12; irregular */
            case 0:                                 /* switch 12 */
                AppendCurveSampleRef(arg0, row11 - 0x32bc);
                AppendCurveSampleRef(arg0, row11 - 0x3294);
                AppendCurveSampleRef(arg0, row11 - 0x326c);
                AppendCurveSampleRef(arg0, row11 - 0x3244);
                AppendCurveSampleRef(arg0, row11 - 0x321c);
                break;
            default:                                /* switch 12 */
                AppendCurveSampleRef(arg0, row11 - 0x14bc);
                AppendCurveSampleRef(arg0, row11 - 0x1494);
                AppendCurveSampleRef(arg0, row11 - 0x146c);
                AppendCurveSampleRef(arg0, row11 - 0x1444);
                AppendCurveSampleRef(arg0, row11 - 0x141c);
                AppendCurveSampleRef(arg0, row11 - 0x13f4);
                AppendCurveSampleRef(arg0, row11 - 0x13cc);
                AppendCurveSampleRef(arg0, row11 - 0x13a4);
                AppendCurveSampleRef(arg0, row11 - 0x137c);
                AppendCurveSampleRef(arg0, row11 - 0x1354);
                break;
            case 5:                                 /* switch 12 */
                AppendCurveSampleRef(arg0, row11 - 0x14bc);
                AppendCurveSampleRef(arg0, row11 - 0x1494);
                AppendCurveSampleRef(arg0, row11 - 0x146c);
                AppendCurveSampleRef(arg0, row11 - 0x1444);
                AppendCurveSampleRef(arg0, row11 - 0x141c);
                AppendCurveSampleRef(arg0, row11 - 0x13f4);
                AppendCurveSampleRef(arg0, row11 - 0x13cc);
                AppendCurveSampleRef(arg0, row11 - 0x13a4);
                AppendCurveSampleRef(arg0, row11 - 0x137c);
                AppendCurveSampleRef(arg0, row11 - 0x1354);
                break;
            }
            break;
        case 22:                                    /* switch 11 */
            switch (language) {                     /* switch 13; irregular */
            case 0:                                 /* switch 13 */
                AppendCurveSampleRef(arg0, row11 - 0x4220);
                AppendCurveSampleRef(arg0, row11 - 0x41f8);
                AppendCurveSampleRef(arg0, row11 - 0x41d0);
                AppendCurveSampleRef(arg0, row11 - 0x41a8);
                AppendCurveSampleRef(arg0, row11 - 0x4180);
                break;
            case 4:                                 /* switch 13 */
            case 1:                                 /* switch 13 */
                AppendCurveSampleRef(arg0, row11 + 0x174c);
                AppendCurveSampleRef(arg0, row11 + 0x17c4);
                AppendCurveSampleRef(arg0, row11 + 0x15bc);
                AppendCurveSampleRef(arg0, row11 + 0x15e4);
                AppendCurveSampleRef(arg0, row11 + 0x160c);
                AppendCurveSampleRef(arg0, row11 + 0x1634);
                AppendCurveSampleRef(arg0, row11 + 0x165c);
                AppendCurveSampleRef(arg0, row11 + 0x1684);
                AppendCurveSampleRef(arg0, row11 + 0x16ac);
                AppendCurveSampleRef(arg0, row11 + 0x16d4);
                AppendCurveSampleRef(arg0, row11 + 0x16fc);
                AppendCurveSampleRef(arg0, row11 + 0x1724);
                AppendCurveSampleRef(arg0, row11 + 0x1774);
                AppendCurveSampleRef(arg0, row11 + 0x179c);
                break;
            case 2:                                 /* switch 13 */
                AppendCurveSampleRef(arg0, row12 - 0x45b8);
                AppendCurveSampleRef(arg0, row12 - 0x4590);
                AppendCurveSampleRef(arg0, row12 - 0x4518);
                AppendCurveSampleRef(arg0, row12 - 0x4748);
                AppendCurveSampleRef(arg0, row12 - 0x4720);
                AppendCurveSampleRef(arg0, row12 - 0x46f8);
                AppendCurveSampleRef(arg0, row12 - 0x4680);
                AppendCurveSampleRef(arg0, row12 - 0x46a8);
                AppendCurveSampleRef(arg0, row12 - 0x4630);
                AppendCurveSampleRef(arg0, row12 - 0x4658);
                AppendCurveSampleRef(arg0, row12 - 0x46d0);
                AppendCurveSampleRef(arg0, row12 - 0x4608);
                AppendCurveSampleRef(arg0, row12 - 0x45e0);
                AppendCurveSampleRef(arg0, row12 - 0x4568);
                AppendCurveSampleRef(arg0, row12 - 0x4540);
                break;
            case 3:                                 /* switch 13 */
                AppendCurveSampleRef(arg0, row12 + 0x31dc);
                AppendCurveSampleRef(arg0, row12 + 0x3204);
                AppendCurveSampleRef(arg0, row12 + 0x322c);
                AppendCurveSampleRef(arg0, row12 + 0x3254);
                AppendCurveSampleRef(arg0, row12 + 0x327c);
                AppendCurveSampleRef(arg0, row12 + 0x32a4);
                AppendCurveSampleRef(arg0, row12 + 0x32cc);
                AppendCurveSampleRef(arg0, row12 + 0x32f4);
                break;
            case 5:                                 /* switch 13 */
                AppendCurveSampleRef(arg0, row13 - 0x6b00);
                AppendCurveSampleRef(arg0, row13 - 0x6ad8);
                AppendCurveSampleRef(arg0, row13 - 0x6a60);
                AppendCurveSampleRef(arg0, row13 - 0x6c90);
                AppendCurveSampleRef(arg0, row13 - 0x6c68);
                AppendCurveSampleRef(arg0, row13 - 0x6c40);
                AppendCurveSampleRef(arg0, row13 - 0x6bc8);
                AppendCurveSampleRef(arg0, row13 - 0x6bf0);
                AppendCurveSampleRef(arg0, row13 - 0x6b78);
                AppendCurveSampleRef(arg0, row13 - 0x6ba0);
                AppendCurveSampleRef(arg0, row13 - 0x6c18);
                AppendCurveSampleRef(arg0, row13 - 0x6b50);
                AppendCurveSampleRef(arg0, row13 - 0x6b28);
                AppendCurveSampleRef(arg0, row13 - 0x6ab0);
                AppendCurveSampleRef(arg0, row13 - 0x6a88);
                break;
            }
            break;
        case 23:                                    /* switch 11 */
            switch (language) {                     /* switch 14; irregular */
            case 0:                                 /* switch 14 */
                AppendCurveSampleRef(arg0, row11 - 0x6db0);
                AppendCurveSampleRef(arg0, row11 - 0x6d88);
                AppendCurveSampleRef(arg0, row11 - 0x6d60);
                AppendCurveSampleRef(arg0, row11 - 0x6d38);
                AppendCurveSampleRef(arg0, row11 - 0x6d10);
                AppendCurveSampleRef(arg0, row11 - 0x6ce8);
                AppendCurveSampleRef(arg0, row11 - 0x6cc0);
                AppendCurveSampleRef(arg0, row11 - 0x6c98);
                break;
            case 4:                                 /* switch 14 */
            case 1:                                 /* switch 14 */
                AppendCurveSampleRef(arg0, row12 - 0x73bc);
                AppendCurveSampleRef(arg0, row12 - 0x7344);
                AppendCurveSampleRef(arg0, row12 - 0x754c);
                AppendCurveSampleRef(arg0, row12 - 0x7524);
                AppendCurveSampleRef(arg0, row12 - 0x74fc);
                AppendCurveSampleRef(arg0, row12 - 0x74d4);
                AppendCurveSampleRef(arg0, row12 - 0x74ac);
                AppendCurveSampleRef(arg0, row12 - 0x7484);
                AppendCurveSampleRef(arg0, row12 - 0x745c);
                AppendCurveSampleRef(arg0, row12 - 0x7434);
                AppendCurveSampleRef(arg0, row12 - 0x740c);
                AppendCurveSampleRef(arg0, row12 - 0x73e4);
                AppendCurveSampleRef(arg0, row12 - 0x7394);
                AppendCurveSampleRef(arg0, row12 - 0x736c);
                break;
            case 2:                                 /* switch 14 */
                AppendCurveSampleRef(arg0, row12 + 0x19b4);
                AppendCurveSampleRef(arg0, row12 + 0x19dc);
                AppendCurveSampleRef(arg0, row12 + 0x1a54);
                AppendCurveSampleRef(arg0, row12 + 0x1824);
                AppendCurveSampleRef(arg0, row12 + 0x184c);
                AppendCurveSampleRef(arg0, row12 + 0x1874);
                AppendCurveSampleRef(arg0, row12 + 0x189c);
                AppendCurveSampleRef(arg0, row12 + 0x18c4);
                AppendCurveSampleRef(arg0, row12 + 0x18ec);
                AppendCurveSampleRef(arg0, row12 + 0x1914);
                AppendCurveSampleRef(arg0, row12 + 0x193c);
                AppendCurveSampleRef(arg0, row12 + 0x1964);
                AppendCurveSampleRef(arg0, row12 + 0x198c);
                AppendCurveSampleRef(arg0, row12 + 0x1a04);
                AppendCurveSampleRef(arg0, row12 + 0x1a2c);
                break;
            case 3:                                 /* switch 14 */
                AppendCurveSampleRef(arg0, row12 + 0x6630);
                AppendCurveSampleRef(arg0, row12 + 0x6658);
                AppendCurveSampleRef(arg0, row12 + 0x6680);
                AppendCurveSampleRef(arg0, row12 + 0x66a8);
                AppendCurveSampleRef(arg0, row12 + 0x66d0);
                AppendCurveSampleRef(arg0, row12 + 0x66f8);
                AppendCurveSampleRef(arg0, row12 + 0x6720);
                AppendCurveSampleRef(arg0, row12 + 0x6748);
                break;
            case 5:                                 /* switch 14 */
                AppendCurveSampleRef(arg0, row13 - 0x3ca8);
                AppendCurveSampleRef(arg0, row13 - 0x3c80);
                AppendCurveSampleRef(arg0, row13 - 0x3c08);
                AppendCurveSampleRef(arg0, row13 - 0x3e38);
                AppendCurveSampleRef(arg0, row13 - 0x3e10);
                AppendCurveSampleRef(arg0, row13 - 0x3de8);
                AppendCurveSampleRef(arg0, row13 - 0x3dc0);
                AppendCurveSampleRef(arg0, row13 - 0x3d98);
                AppendCurveSampleRef(arg0, row13 - 0x3d70);
                AppendCurveSampleRef(arg0, row13 - 0x3d48);
                AppendCurveSampleRef(arg0, row13 - 0x3d20);
                AppendCurveSampleRef(arg0, row13 - 0x3cf8);
                AppendCurveSampleRef(arg0, row13 - 0x3cd0);
                AppendCurveSampleRef(arg0, row13 - 0x3c58);
                AppendCurveSampleRef(arg0, row13 - 0x3c30);
                break;
            }
            break;
        case 24:                                    /* switch 11 */
            switch (language) {                     /* switch 15; irregular */
            case 0:                                 /* switch 15 */
                AppendCurveSampleRef(arg0, row10 + 0x7a00);
                AppendCurveSampleRef(arg0, row10 + 0x7a28);
                AppendCurveSampleRef(arg0, row10 + 0x7a50);
                AppendCurveSampleRef(arg0, row10 + 0x7a78);
                AppendCurveSampleRef(arg0, row10 + 0x7aa0);
                AppendCurveSampleRef(arg0, row10 + 0x7ac8);
                break;
            case 4:                                 /* switch 15 */
            case 1:                                 /* switch 15 */
                AppendCurveSampleRef(arg0, row11 + 0x4550);
                AppendCurveSampleRef(arg0, row11 + 0x4578);
                AppendCurveSampleRef(arg0, row11 + 0x45f0);
                AppendCurveSampleRef(arg0, row11 + 0x43c0);
                AppendCurveSampleRef(arg0, row11 + 0x43e8);
                AppendCurveSampleRef(arg0, row11 + 0x4410);
                AppendCurveSampleRef(arg0, row11 + 0x4438);
                AppendCurveSampleRef(arg0, row11 + 0x4460);
                AppendCurveSampleRef(arg0, row11 + 0x4488);
                AppendCurveSampleRef(arg0, row11 + 0x44b0);
                AppendCurveSampleRef(arg0, row11 + 0x44d8);
                AppendCurveSampleRef(arg0, row11 + 0x4500);
                AppendCurveSampleRef(arg0, row11 + 0x4528);
                AppendCurveSampleRef(arg0, row11 + 0x45a0);
                AppendCurveSampleRef(arg0, row11 + 0x45c8);
                break;
            case 2:                                 /* switch 15 */
                AppendCurveSampleRef(arg0, row12 - 0x14a0);
                AppendCurveSampleRef(arg0, row12 - 0x1478);
                AppendCurveSampleRef(arg0, row12 - 0x1400);
                AppendCurveSampleRef(arg0, row12 - 0x1630);
                AppendCurveSampleRef(arg0, row12 - 0x1608);
                AppendCurveSampleRef(arg0, row12 - 0x15e0);
                AppendCurveSampleRef(arg0, row12 - 0x15b8);
                AppendCurveSampleRef(arg0, row12 - 0x1590);
                AppendCurveSampleRef(arg0, row12 - 0x1568);
                AppendCurveSampleRef(arg0, row12 - 0x1540);
                AppendCurveSampleRef(arg0, row12 - 0x1518);
                AppendCurveSampleRef(arg0, row12 - 0x14f0);
                AppendCurveSampleRef(arg0, row12 - 0x14c8);
                AppendCurveSampleRef(arg0, row12 - 0x1450);
                AppendCurveSampleRef(arg0, row12 - 0x1428);
                AppendCurveSampleRef(arg0, row12 - 0x13d8);
                break;
            case 3:                                 /* switch 15 */
                AppendCurveSampleRef(arg0, row12 + 0x4d68);
                AppendCurveSampleRef(arg0, row12 + 0x4d90);
                AppendCurveSampleRef(arg0, row12 + 0x4db8);
                AppendCurveSampleRef(arg0, row12 + 0x4de0);
                AppendCurveSampleRef(arg0, row12 + 0x4e08);
                AppendCurveSampleRef(arg0, row12 + 0x4e30);
                AppendCurveSampleRef(arg0, row12 + 0x4e58);
                AppendCurveSampleRef(arg0, row12 + 0x4e80);
                AppendCurveSampleRef(arg0, row12 + 0x4ea8);
                break;
            case 5:                                 /* switch 15 */
                AppendCurveSampleRef(arg0, row13 - 0x2cc);
                AppendCurveSampleRef(arg0, row13 - 0x2a4);
                AppendCurveSampleRef(arg0, row13 - 0x22c);
                AppendCurveSampleRef(arg0, row13 - 0x45c);
                AppendCurveSampleRef(arg0, row13 - 0x434);
                AppendCurveSampleRef(arg0, row13 - 0x40c);
                AppendCurveSampleRef(arg0, row13 - 0x3e4);
                AppendCurveSampleRef(arg0, row13 - 0x3bc);
                AppendCurveSampleRef(arg0, row13 - 0x394);
                AppendCurveSampleRef(arg0, row13 - 0x36c);
                AppendCurveSampleRef(arg0, row13 - 0x344);
                AppendCurveSampleRef(arg0, row13 - 0x31c);
                AppendCurveSampleRef(arg0, row13 - 0x2f4);
                AppendCurveSampleRef(arg0, row13 - 0x27c);
                AppendCurveSampleRef(arg0, row13 - 0x254);
                AppendCurveSampleRef(arg0, row13 - 0x204);
                AppendCurveSampleRef(arg0, row13 - 0x1dc);
                AppendCurveSampleRef(arg0, row13 - 0x1b4);
                AppendCurveSampleRef(arg0, row13 - 0x18c);
                break;
            }
            break;
        case 25:                                    /* switch 11 */
            switch (language) {                     /* switch 16; irregular */
            case 0:                                 /* switch 16 */
                AppendCurveSampleRef(arg0, row11 - 0x5224);
                AppendCurveSampleRef(arg0, row11 - 0x51fc);
                AppendCurveSampleRef(arg0, row11 - 0x51d4);
                AppendCurveSampleRef(arg0, row11 - 0x51ac);
                AppendCurveSampleRef(arg0, row11 - 0x5184);
                AppendCurveSampleRef(arg0, row11 - 0x515c);
                AppendCurveSampleRef(arg0, row11 - 0x5134);
                AppendCurveSampleRef(arg0, row11 - 0x510c);
                AppendCurveSampleRef(arg0, row11 - 0x50e4);
                break;
            default:                                /* switch 16 */
                AppendCurveSampleRef(arg0, row11 + 0x6064);
                AppendCurveSampleRef(arg0, row11 + 0x608c);
                AppendCurveSampleRef(arg0, row11 + 0x60b4);
                AppendCurveSampleRef(arg0, row11 + 0x60dc);
                AppendCurveSampleRef(arg0, row11 + 0x6104);
                AppendCurveSampleRef(arg0, row11 + 0x612c);
                AppendCurveSampleRef(arg0, row11 + 0x6154);
                AppendCurveSampleRef(arg0, row11 + 0x617c);
                AppendCurveSampleRef(arg0, row11 + 0x61a4);
                break;
            case 5:                                 /* switch 16 */
                AppendCurveSampleRef(arg0, row13 + 0x15fc);
                AppendCurveSampleRef(arg0, row13 + 0x1624);
                AppendCurveSampleRef(arg0, row13 + 0x164c);
                AppendCurveSampleRef(arg0, row13 + 0x1674);
                AppendCurveSampleRef(arg0, row13 + 0x169c);
                AppendCurveSampleRef(arg0, row13 + 0x16c4);
                AppendCurveSampleRef(arg0, row13 + 0x16ec);
                AppendCurveSampleRef(arg0, row13 + 0x1714);
                break;
            }
            break;
        }
        arg0->scaleX = 160.0f;
        arg0->scaleY = 160.0f;
        arg0->unk10 = 320.0f;
        arg0->unk14 = 240.0f;
        break;
    }
    arg0->type = arg1;
}

/**
 * @note Address: 0x800A4AB0
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to DestroyTypewriterText
 * (game/TypewriterText.c), just at a different address.
 */
void ConditionalHeapFree2(void *ptr) {
    if (ptr != 0) {
        Z_Free(ptr);
    }
}

/**
 * @note Address: 0x800A4AD8
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Allocates and zero-initializes a real `ScaleRecord` (0x88 bytes, see
 * game/ScaleRecord.h for the full confirmed field layout and lifecycle
 * writeup), then sets its `capacity` to 0x19 (25) and its `scaleX`/ `scaleY`
 * to 1.0f each. Real logic:s, auto_01_800901FC_text.s,
 * auto_01_80094F40_text.s) in addition to the many already-landed
 * `ScaleRecord *ctx->...` allocation sites project-wide
 * (game/LevelStateAttractMode.c/LevelStateStrokePlay.c/ResultsState.c).
 */
ScaleRecord *AllocScaleRecord(void) {
    ScaleRecord *record = (ScaleRecord *) Z_Malloc(sizeof(ScaleRecord));

    if (record != NULL) {
        memset(record, 0, sizeof(ScaleRecord));
        record->capacity = 0x19;
        record->scaleY = 1.0f;
        record->scaleX = 1.0f;
    }
    return record;
}
