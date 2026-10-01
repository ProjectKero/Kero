#ifndef _GAME_SHAREDCONSTANTS
#define _GAME_SHAREDCONSTANTS

#include <dolphin/types.h>

extern u8 kQuatNextAxis[3]; /* {1, 2, 0}: the axis after each, for matrix-to-quaternion */
extern f32 kFloatOne;
extern f32 kMathTwo; /* 2.0f, in the .sdata math table after kFloatOne */
extern const f32 kRsqrtNRCoeffs;   /* {3.0f, 0.5f}: one Newton-Raphson rsqrt step */
extern const f32 lbl_8029C898; /* 0.0f (.sbss, never written): a squared length of exactly this skips the rsqrt */
extern const f32 kNormalizeEpsilon; /* 1e-7f: shorter vectors are not normalized */
extern const f32 kHalf;
extern const f32 kDecalHalf; /* 0.5f: the decal drawers' UV half scale */
extern f32 kQuarter;
extern const f32 kHitReactionTimerZero;
extern const f32 kZeroInitDefault; /* 0.0f: the camera and effect setup code's zero */
extern const f32 kZeroDuration;
extern const f32 lbl_8029C8C8;
extern const f32 lbl_8029C8CC;
extern const f32 lbl_8029C8D0;
extern const f32 lbl_8029C8D8;
extern const f32 lbl_8029C9AC;
extern const f32 lbl_8029C9D8;
extern const f32 lbl_8029CA20;
extern const f32 lbl_8029CAD4;
extern const f32 lbl_8029CAE4;
extern const f32 lbl_8029CB0C;
extern const f32 lbl_8029CFE0;
extern const f32 lbl_8029D010;
extern const f32 lbl_8029D014;
extern const f32 lbl_8029D858;
extern const f32 lbl_8029D85C;
extern const f32 kFrogGlowAlphaScale255; /* 255.0f: alpha scale for the Picwick screen's translucent quads */
/* stroke play's copies of attract mode's 0.5f and 0.1f (StrokePlayLevelState,
 * UpdateStrokePlayDialogPhase) */
extern const f32 lbl_8029E8B8;
/* stroke play's own 0.0f and 1.0f (StrokePlayLevelState, ApplyStrokePlayAimInput) */
extern const f32 kStateFieldC150Zero;
extern const f32 lbl_8029E8B4;
extern const f32 lbl_8029E8BC;
/* Champion mode's own constants (ChampionLevelState and its phases, ApplyChampionAimInput) */
extern const f32 lbl_8029C8C0; /* 0.2f */
extern const f32 lbl_8029C8D4; /* 74.0f: stick deflection for full input */
extern const f32 lbl_8029C8DC; /* 1.0f */
extern const f32 lbl_8029C900; /* 2.0f */
extern const f32 lbl_8029C924; /* -85 degrees: lowest pitch */
extern const f32 lbl_8029C92C; /* 0.25f */
extern const f32 lbl_8029C930; /* 0.125f */
extern const f32 lbl_8029C908; /* pi */
extern const f32 lbl_8029C90C; /* 2.5f */
extern const f32 lbl_8029C934; /* 4 degrees per second of pitch */
extern const f32 lbl_8029C938; /* -10 degrees: highest pitch */
extern const f32 lbl_8029C93C; /* 1.5f */
extern const f32 lbl_8029C8F0; /* -0.5f */
extern const f32 lbl_8029ED58;
/* segment/plane intersection tests (ClipSegmentAgainstAabbPlanes,
 * TestSphereVsOrientedBoxNode) */
extern const f32 kSegmentIntersectEpsilon;
extern const f32 kSegmentIntersectZero;
extern const f32 kSegmentIntersectOne;
extern const f32 lbl_8029ED5C;
extern const f32 lbl_8029EEB0;
extern const f32 lbl_8029EED0;
extern const f32 lbl_8029EEE8;
extern const f32 lbl_8029FD90;
extern const f32 lbl_8029CAE0;
extern const f32 lbl_8029CB1C;
extern const f32 lbl_8029CB20;
extern const f32 lbl_8029D8F4;
extern const f32 kFrogGlowHalfHeight24;
extern const f32 lbl_8029E4E8;
extern const f32 lbl_8029E4EC;
extern const f32 lbl_8029E4F8;
extern const f32 lbl_8029CB04;

#endif
