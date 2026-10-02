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
extern const f32 kGravityMagnitude; /* 9.81f */
extern const f32 lbl_8029EE40; /* 0.625f */
extern const f32 lbl_8029EE44; /* 1/120: a second copy of kArcStepFine in the camera code's pool */
extern const f32 lbl_8029EE48; /* 1.2f */
extern const f32 kDecalHalf; /* 0.5f: the decal drawers' UV half scale */
extern f32 kQuarter;
extern const f32 kHitReactionTimerZero;
extern const f32 kZeroInitDefault; /* 0.0f: the camera and effect setup code's zero */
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
extern const f32 lbl_8029E8C0; /* -0.5f: how far a turned part steps along its x axis */
/* stroke play power meter: the random target scale 0.05f * rand + 0.93f, the 0.02f stop margin and the
 * per-throw-kind level the meter auto-stops at when no pad is steering (UpdateStrokePlayPowerPhase) */
extern const f32 lbl_8029E904; /* 0.05f */
extern const f32 lbl_8029E938; /* 0.93f */
extern const f32 lbl_8029E93C; /* 0.97088f */
extern const f32 lbl_8029E940; /* 0.9f */
extern const f32 lbl_8029E944; /* 0.99f */
extern const f32 lbl_8029E948; /* 0.02f */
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
extern const f32 lbl_8029C918; /* 25.0f */
extern const f32 lbl_8029C934; /* 4 degrees per second of pitch */
extern const f32 lbl_8029C938; /* -10 degrees: highest pitch */
extern const f32 lbl_8029C93C; /* 1.5f */
extern const f32 lbl_8029C8F0; /* -0.5f */
extern const f32 lbl_8029C8F4; /* 8.0f: the camera-target billboard's depth in camera space */
extern const f32 lbl_8029C8F8; /* 524.0f: its corner viewport's x */
extern const f32 lbl_8029C8FC; /* 96.0f: and its width and height */
extern const f32 lbl_8029ED58;
/* segment/plane intersection tests (ClipSegmentAgainstAabbPlanes,
 * TestSphereVsOrientedBoxNode) */
extern const f32 kSegmentIntersectEpsilon;
extern const f32 kSegmentIntersectZero;
extern const f32 kSegmentIntersectOne;
extern const f32 lbl_8029ED5C;
extern const f32 kCollisionQueryPad; /* how far past an actor's box the collision tree is queried */
extern const f32 lbl_8029EEB0; /* 1.0f */
extern const f32 lbl_8029EEE0; /* 0.5f */
extern const f32 lbl_8029EEE4; /* 2.0f */
extern const f32 lbl_8029EF18; /* 255.0f: a fade fraction to a color byte */
extern const f32 lbl_8029EF1C; /* 24.0f */
extern const f32 lbl_8029EF20; /* 10.0f */
extern const f32 lbl_8029EF24; /* -52.0f */
extern const f32 lbl_8029EF28; /* -28.0f */
extern const f32 lbl_8029EF2C; /* 28.0f */
extern const f32 lbl_8029EF30; /* 52.0f */
extern const f32 lbl_8029EF34; /* 44.0f */
extern const f32 lbl_8029EF38; /* -36.0f */
extern const f32 lbl_8029EF3C; /* 36.0f */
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

/* Pool constants (.sdata2) declared by two or more files, hoisted from their local externs. */
extern const f32 kDegToRadAngle0x58;
extern const f32 kDegToRadAngle0x6C;
extern const f32 kFadeCountdownFloorZero;
extern const f32 kFadeJitterScale;
extern const f32 kFadeOne;
extern const f32 kFadeZero;
extern const f32 kFloatHalf;
extern const f32 kFloatZero;
extern const f32 kFltMax;
extern const f32 kHalfPi;
extern const f32 kHitReactionField0x28Zero;
extern const f32 kMeshParticleTemplateTimerZero;
extern const f32 kMinGapValue;
extern const f32 kNegFltMax;
extern const f32 kPointEight;
extern const f32 kPointTwo;
extern const f32 kRenderSlotDefaultScale;
extern const f32 kSpawnChildTimerZero;
extern const f32 kTwoPointFive;
extern const f32 kWobbleResetZero; /* 0.0f */
extern const f32 kZeroPointFiveInitDefault;
extern const f32 lbl_8029C8C4;
extern const f32 lbl_8029C8E0;
extern const f32 lbl_8029C91C;
extern const f32 lbl_8029C948;
extern const f32 lbl_8029C94C;
extern const f32 lbl_8029C950;
extern const f32 lbl_8029C96C;
extern const f32 lbl_8029CA1C;
extern const f32 lbl_8029CA5C;
extern const f32 lbl_8029CA84;
extern const f32 lbl_8029CA88;
extern const f32 lbl_8029CAD0;
extern const f32 lbl_8029CADC;
extern const f32 lbl_8029CAE8;
extern const f32 lbl_8029CAF0;
extern const f32 lbl_8029CAF4;
extern const f32 lbl_8029CAF8;
extern const f32 kProbeForwardScale; /* 1.5f: how far ahead of the actor, as a multiple of the reach, the first node probe reaches */
extern const f32 kProbeBoxScale; /* 4.0f: the first node probe's box is the actor's extents times this */
extern const f32 lbl_8029CB08;
extern const f32 lbl_8029CB10;
extern const f32 lbl_8029CB14;
extern const f32 lbl_8029CB18;
extern const f32 lbl_8029FD68; /* 0.0f */
extern const f32 lbl_8029FD6C; /* 1.0f */
extern const f32 lbl_8029FD70; /* -1.0f */
extern const f32 lbl_8029FD74; /* 1000.0f: animation time is in milliseconds */
extern const f32 lbl_8029CB34;
extern const f32 lbl_8029CB38;
extern const f32 lbl_8029CB3C;
extern const f32 lbl_8029CB40;
extern const f32 lbl_8029CB58; /* 0.99900f: how closely two directions have to agree to count as the same */
extern const f32 lbl_8029CB5C; /* -0.1f */
extern const f32 lbl_8029CB60; /* 120.0f: the range of the scroll-surface ride's looping sound */
extern const f32 lbl_8029CB64;
extern const f32 lbl_8029CB6C;
extern const f32 lbl_8029CB74;
extern const f32 lbl_8029CB78;
extern const f32 lbl_8029CB7C;
extern const f32 lbl_8029CB80;
extern const f32 lbl_8029D088;
extern const f32 lbl_8029D0A4;
extern const f32 lbl_8029D0A8;
extern const f32 lbl_8029D210;
extern const f32 lbl_8029D218;
extern const f32 lbl_8029D220;
extern const f32 lbl_8029D224;
extern const f32 lbl_8029D228;
extern const f32 lbl_8029D21C;
extern const f32 lbl_8029D240;
extern const f32 lbl_8029D244;
extern const f32 lbl_8029D248;
extern const f32 lbl_8029D24C;
extern const f32 lbl_8029D250;
extern const f32 lbl_8029D254;
extern const f32 lbl_8029D258;
extern const f32 lbl_8029D25C;
extern const f32 lbl_8029D260;
extern const f32 lbl_8029D22C;
extern const f32 lbl_8029D238;
extern const f32 lbl_8029D23C;
extern const f32 lbl_8029D278;
extern const f32 lbl_8029D27C;
extern const f32 lbl_8029D2A8; /* 1e-7f: smallest usable length, sin * cos or plane distance */
extern const f32 lbl_8029D2AC; /* -1e-7f */
extern const f32 lbl_8029D2CC;
extern const f32 lbl_8029D33C;
extern const f32 lbl_8029D354;
extern const f32 lbl_8029D428;
extern const f32 lbl_8029D42C;
extern const f32 lbl_8029D444;
extern const f32 lbl_8029D448;
extern const f32 lbl_8029D44C;
extern const f32 lbl_8029D450;
extern const f32 lbl_8029D454;
extern const f32 lbl_8029D458;
extern const f32 lbl_8029D45C;
extern const f32 lbl_8029D438;
extern const f32 lbl_8029D43C;
extern const f32 lbl_8029D440;
extern const f32 lbl_8029D460;
extern const f32 lbl_8029D464;
extern const f32 lbl_8029D468;
extern const f32 lbl_8029D46C;
extern const f32 lbl_8029D860;
extern const f32 lbl_8029D864;
extern const f32 lbl_8029D87C;
extern const f32 lbl_8029D88C;
extern const f32 lbl_8029D890;
extern const f32 lbl_8029D894;
extern const f32 lbl_8029D8B4;
extern const f32 lbl_8029D8B8;
extern const f32 lbl_8029D8D4;
extern const f32 lbl_8029D930;
extern const f32 lbl_8029D924;
extern const f32 lbl_8029EC50;
extern const f32 lbl_8029EB78;
extern const f32 lbl_8029EB7C;
extern const f32 lbl_8029EB80;
extern const f32 lbl_8029EB84;
extern const f32 lbl_8029EB88;
extern const f32 lbl_8029EB8C;
extern const f32 lbl_8029EB90;
extern const f32 lbl_8029EB94;
extern const f32 lbl_8029EB98;
extern const f32 lbl_8029EB9C;
extern const f32 lbl_8029EBA0;
extern const f32 lbl_8029EBA4;
extern const f32 lbl_8029EBA8;
extern const f32 lbl_8029EBAC;
extern const f32 lbl_8029EBB0;
extern const f32 lbl_8029EBB4;
extern const f32 lbl_8029EBB8;
extern const f32 lbl_8029EBBC;
extern const f32 lbl_8029EBC0;
extern const f32 lbl_8029EBC4;
extern const f32 lbl_8029EBC8;
extern const f32 lbl_8029EBCC;
extern const f32 lbl_8029EBD0;
extern const f32 lbl_8029EBD4;
extern const f32 lbl_8029EBD8;
extern const f32 lbl_8029EBDC;
extern const f32 lbl_8029EBE0;
extern const f32 lbl_8029EBE4;
extern const f32 lbl_8029EBE8;
extern const f32 lbl_8029EBEC;
extern const f32 lbl_8029D92C;
extern const f32 lbl_8029D934;
extern const f32 lbl_8029D938;
extern const f32 lbl_8029D93C;
extern const f32 lbl_8029D940;
extern const f32 lbl_8029D960;
extern const f32 lbl_8029D994;
extern const f32 lbl_8029D998;
extern const f32 lbl_8029D9A0;
extern const f32 lbl_8029D9D0;
extern const f32 lbl_8029DA20; /* 0.0f */
extern const f32 lbl_8029DA24; /* 1.0f */
extern const f32 lbl_8029DA28; /* 255.0f */
extern const f32 lbl_8029DA2C; /* 2.0f */
extern const f32 lbl_8029DA30; /* pi */
extern const f32 lbl_8029DA34; /* 20 degrees */
extern const f32 lbl_8029DA38;
extern const f32 lbl_8029DA3C;
extern const f32 kChannelMtxFieldZero; /* 0.0f */
extern const f32 lbl_8029DB9C;
extern const f32 lbl_8029DBA8;
extern const f32 lbl_8029DBF8;
extern const f32 lbl_8029DC04;
extern f32 lbl_8029BD18; /* the launcher gadget's grab radius: 2.0f, scaled by its actor at init */
extern const f32 kActorExtraDataDefaultZero;
extern const f32 kActorExtraDataDefaultTimeout;
extern const f32 lbl_8029DB10; /* 1.0f: the launcher's rest */
extern const f32 lbl_8029DB14; /* 1.4f */
extern const f32 lbl_8029DB18; /* 2.0f */
extern const f32 lbl_8029DB20; /* 100.0f */
extern const f32 lbl_8029DB24; /* 20.0f */
extern const f32 lbl_8029DB28; /* 0.733f: when the launcher lets go */
extern const f32 lbl_8029DB2C; /* 3.86f */
extern const f32 lbl_8029DB30; /* 1.2f */
extern const f32 lbl_8029DB34; /* -45.0f */
extern const f32 lbl_8029DB38; /* pi */
extern const f32 lbl_8029DB3C; /* 180.0f */
extern const f32 lbl_8029DB40; /* -0.785f */
extern const f32 lbl_8029FE60; /* 0.0f */
extern const f32 lbl_8029FE64; /* 2 pi: a rotation key given as an axis has an angle above it */
extern const f32 lbl_8029FE68; /* 1.0f */
extern const f32 lbl_8029FE6C; /* 0.5f */
extern const f32 lbl_8029FE70; /* 2.0f */
extern const f32 kGapEpsilon;
extern const f32 lbl_8029DBF4; /* 4.0f: a gadget's grab range squared */
extern const f32 lbl_8029DBFC; /* 40.0f */
extern const f32 lbl_8029DC00; /* 1.0f */
extern const f32 lbl_8029DC08; /* 2.4f: the gadget launch's range */
extern const f32 lbl_8029DC0C; /* -0.874f: and angle */
extern const f32 lbl_8029DC10; /* pi */
extern const f32 lbl_8029DC14; /* 180.0f */
extern const f32 lbl_8029DC1C; /* 10.0f */
extern const f32 lbl_8029DC20; /* pi / 2 */
extern const f32 lbl_8029DC6C;
extern const f32 lbl_8029DE60;
extern const f32 lbl_8029DEE8;
extern const f32 lbl_8029E290;
extern const f32 lbl_8029E508;
extern const f32 lbl_8029E50C;
extern const f32 lbl_8029E518;
extern const f32 lbl_8029E578;
extern const f32 lbl_8029E580;
extern const f32 lbl_8029E584;
extern const f32 lbl_8029E588;
extern const f32 lbl_8029E594;
extern const f32 lbl_8029E5A0;
extern const f32 lbl_8029E5A4;
extern const f32 lbl_8029E5A8;
extern const f32 lbl_8029E5AC;
extern const f32 lbl_8029E5B0;
extern const f32 lbl_8029E5B4;
extern const f32 lbl_8029E5B8;
extern const f32 lbl_8029E5BC;
extern const f32 lbl_8029E5C0;
extern const f32 lbl_8029E5C4;
extern const f32 lbl_8029E610;
extern const f32 lbl_8029E614;
extern const f32 lbl_8029E7A0;
extern const f32 lbl_8029E89C;
extern const f32 lbl_8029E8A0;
extern const f32 lbl_8029E8A4;
extern const f32 lbl_8029E8AC;
extern const f32 lbl_8029E8B0;
extern const f32 lbl_8029E898;
extern const f32 lbl_8029E8DC; /* 0.125f: pi/8 per second of turn */
extern const f32 lbl_8029E8F8;
extern const f32 lbl_8029E8FC;
extern const f32 lbl_8029E900;
extern const f32 lbl_8029E908;
extern const f32 lbl_8029E90C;
extern const f32 lbl_8029E910;
extern const f32 lbl_8029E914;
extern const f32 lbl_8029E918;
extern const f32 lbl_8029E91C;
extern const f32 lbl_8029E920;
extern const f32 lbl_8029E924;
extern const f32 lbl_8029E928;
extern const f32 lbl_8029E92C;
extern const f32 lbl_8029E930;
extern const f32 lbl_8029E934; /* "state 6" countdown cap, matches game/LevelStateUpdate.c's own lbl_8029C90C */
extern const f32 lbl_8029E8C4;
extern const f32 lbl_8029E8C8;
extern const f32 lbl_8029E8CC;
extern const f32 lbl_8029E94C;
extern const f32 lbl_8029E95C;
extern const f32 lbl_8029E960;
extern const f32 lbl_8029E964;
extern const f32 lbl_8029E968;
extern const f32 lbl_8029E96C;
extern const f32 lbl_8029E970;
extern const f32 lbl_8029E974;
extern const f32 lbl_8029E978;
extern const f32 lbl_8029E97C;
extern const f32 lbl_8029E980;
extern const f32 lbl_8029E984;
extern const f32 lbl_8029E988;
extern const f32 lbl_8029E98C;
extern const f32 lbl_8029E990;
extern const f32 lbl_8029E994;
extern const f32 lbl_8029E998;
extern const f32 lbl_8029E99C;
extern const f32 lbl_8029E9A0;
extern const f32 lbl_8029E9A4;
extern const f32 lbl_8029E9A8;
extern const f32 lbl_8029E9AC;
extern const f32 lbl_8029E9B0;
extern const f32 lbl_8029E9B4;
extern const f32 lbl_8029E9B8;
extern const f32 lbl_8029E9BC;
extern const f32 lbl_8029E9C0;
extern const f32 lbl_8029E9C4;
extern const f32 lbl_8029E9C8;
extern const f32 lbl_8029E9CC;
extern const f32 lbl_8029E9D0;
extern const f32 lbl_8029E8D0;
extern const f32 lbl_8029E8D4;
extern const f32 lbl_8029EB38;
extern const f32 lbl_8029ED48;
extern const f32 kCapBandSlack; /* 0.0001f: how far inside a capsule's top cap the Y band reaches */
extern const f32 kSweepTwo; /* 2.0f: the collision code's own copy */
extern const f32 kBottomCapNormalY; /* -1.0f: the bottom cap plane's normal, facing down */
extern const f32 lbl_8029ED80;
extern const f32 lbl_8029F140;
extern const f32 lbl_802A0094;
extern const f32 lbl_8029DFD0;
extern const f32 lbl_8029DFF8;
extern const f32 lbl_8029DFFC;
extern const f32 lbl_8029E000;
extern const f32 lbl_8029E004;
extern const f32 lbl_8029E008;
extern const f32 lbl_8029CB44;
extern const f32 lbl_8029CB48;
extern const f32 lbl_8029CB4C;
extern const f32 lbl_8029CB9C;
extern const f32 lbl_8029CBA0;
extern const f32 lbl_8029CBA4;
extern const f32 lbl_8029CBA8;

extern const f32 lbl_8029E2D8;
extern const f32 lbl_8029E2DC;
extern const f32 lbl_8029E2E4;
extern const f32 lbl_8029E2E8;
extern const f32 lbl_8029E2F0;
extern const f32 lbl_8029E308;
extern const f32 lbl_8029E30C;
extern const f32 lbl_8029E310;
extern const f32 lbl_8029E314;
extern const f32 lbl_8029E318;
extern const f32 lbl_8029E31C;
extern const f32 lbl_8029E320;
extern const f32 lbl_8029E324;
extern const f32 lbl_8029E328;
extern const f32 lbl_8029E338;
extern const f32 lbl_8029E33C;
extern const f32 lbl_8029E340;
extern const f32 lbl_8029E344;

extern const f32 lbl_8029C9C0;
extern const f32 lbl_8029C9C4;
extern const f32 lbl_8029C9F4;
extern const f32 lbl_8029C9F8;
extern const f32 lbl_8029C9FC;
extern const f32 lbl_8029CA00;
extern const f32 lbl_8029CA04;
extern const f32 lbl_8029CA08;
extern const f32 lbl_8029CA0C;
extern const f32 lbl_8029CA10;
extern const f32 lbl_8029CA14;

extern const f32 lbl_8029D964;
extern const f32 lbl_8029D968;
extern const f32 lbl_8029D978;
extern const f32 lbl_8029D98C;

extern const f32 lbl_8029D97C;
extern const f32 lbl_8029D980;
extern const f32 lbl_8029D984;
extern const f32 lbl_8029D988;

extern const f32 lbl_8029DDF8;
extern const f32 lbl_8029DDFC;
extern const f32 lbl_8029DE00;
extern const f32 lbl_8029DE04;
extern const f32 lbl_8029DE08;
extern const f32 lbl_8029DE0C;
extern const f32 lbl_8029DE10;
extern const f32 lbl_8029DE14;
extern const f32 lbl_8029DE18;
extern const f32 lbl_8029DE1C;
extern const f32 lbl_8029DE20;
extern const f32 lbl_8029DE24;
extern const f32 lbl_8029DE28;
extern const f32 lbl_8029DE2C;
extern const f32 lbl_8029DE30;
extern const f32 lbl_8029DE34;

extern const f32 lbl_8029DE38;
extern const f32 lbl_8029DE3C;
extern const f32 lbl_8029DE40;
extern const f32 lbl_8029DE44;
extern const f32 lbl_8029DE48;
extern const f32 lbl_8029DE58;
extern const f32 lbl_8029DE5C;

extern const f32 lbl_8029D1A0;
extern const f32 lbl_8029D1A4;
extern const f32 lbl_8029D1A8;
extern const f32 lbl_8029D1AC;
extern const f32 lbl_8029D1B0;
extern const f32 lbl_8029D1B4;
extern const f32 lbl_8029D1B8;
extern const f32 lbl_8029D1BC;
extern const f32 lbl_8029D1C0;
extern const f32 lbl_8029D1C4;
extern const f32 lbl_8029D1C8;
extern const f32 lbl_8029D1CC;
extern const f32 lbl_8029D1D0;
extern const f32 lbl_8029D1D4;
extern const f32 lbl_8029D1E4;
extern const f32 lbl_8029D1E8;
extern const f32 lbl_8029D1EC;
extern const f32 lbl_8029D1F0;
extern const f32 lbl_8029D1E0;

extern const f32 lbl_8029E878;
extern const f32 lbl_8029E87C;

extern const f32 lbl_8029E2EC;
extern const f32 lbl_8029E2F4;
extern const f32 lbl_8029E2F8;

extern const f32 lbl_8029C9A8;
extern const f32 lbl_8029C9B0;
extern const f32 lbl_8029C9B4;
extern const f32 lbl_8029C9B8;
extern const f32 lbl_8029C9BC;
extern const f32 lbl_8029C9C8;
extern const f32 lbl_8029C9CC;

extern const f32 lbl_8029E298;
extern const f32 lbl_8029E29C;
extern const f32 lbl_8029E2B0;
extern const f32 lbl_8029E2B4;
extern const f32 lbl_8029E2B8;
extern const f32 lbl_8029E2BC;
extern const f32 lbl_8029E2C0;
extern const f32 lbl_8029E2C4;
extern const f32 lbl_8029E2C8;
extern const f32 lbl_8029E2CC;

extern const f32 lbl_8029BD98;
extern const f32 lbl_8029EAD8;
extern const f32 lbl_8029EADC;
extern const f32 lbl_8029EAE0;
extern const f32 lbl_8029EAE4;
extern const f32 lbl_8029EAE8;
extern const f32 lbl_8029E258;
extern const f32 lbl_8029E268;
extern const f32 lbl_8029E26C;
extern const f32 lbl_8029E270;
extern const f32 lbl_8029E274;
extern const f32 lbl_8029E260;
extern const f32 lbl_8029E0E0;
extern const f32 lbl_8029E0EC;
extern const f32 lbl_8029E100;
extern const f32 lbl_8029E104;
extern const f32 lbl_8029E108;
extern const f32 lbl_8029E10C;
extern const f32 lbl_8029E2A0;
extern const f32 lbl_8029E2A4;
extern const f32 lbl_8029E2AC;
extern const f32 kSlotHeightThreshold;
extern const f32 lbl_8029E61C;
extern const f32 lbl_8029E620;
extern const f32 lbl_8029E624;
extern const f32 lbl_8029E880;
extern const f32 lbl_8029E890;
extern const f32 lbl_8029E894;
extern const f32 lbl_8029E848;
extern const f32 lbl_8029E84C;
extern const f32 lbl_8029E850;
extern const f32 lbl_8029E854;
extern const f32 lbl_8029E858;
extern const f32 lbl_8029E85C;
extern const f32 lbl_8029E860;
extern const f32 lbl_8029E864;
extern const f32 lbl_8029E868;
extern const f32 lbl_8029E86C;
extern const f32 lbl_8029E7F8;
extern const f32 lbl_8029E7FC;
extern const f32 lbl_8029E800;
extern const f32 lbl_8029E804;
extern const f32 lbl_8029E808;
extern const f32 lbl_8029E80C;
extern const f32 lbl_8029E810;
extern const f32 lbl_8029E814;
extern const f32 lbl_8029E818;
extern const f32 lbl_8029E81C;
extern const f32 lbl_8029E828;
extern const f32 lbl_8029E82C;
extern const f32 lbl_8029E830;
extern const f32 lbl_8029E834;
extern const f32 lbl_8029E840;
extern const f32 lbl_8029BD78;
extern const f32 lbl_8029BD7C;
extern const f32 lbl_8029D54C;
extern const f32 lbl_8029D550;
extern const f32 lbl_8029D554;
extern const f32 lbl_8029D558;
extern const f32 lbl_8029D55C;
extern const f32 lbl_8029D560;
extern const f32 lbl_8029D564;
extern const f32 lbl_8029D568;
extern const f32 lbl_8029D56C;
extern const f32 lbl_8029D570;
extern const f32 lbl_8029D574;
extern const f32 lbl_8029D578;
extern const f32 lbl_8029D2D0;
extern const f32 lbl_8029D2D4;
extern const f32 lbl_8029D2D8;
extern const f32 lbl_8029D2DC;
extern const f32 lbl_8029D2E0;
extern const f32 lbl_8029D2E4;
extern const f32 lbl_8029D2E8;
extern const f32 lbl_8029D2EC;
extern const f32 lbl_8029D2F0;
extern const f32 lbl_8029D2F4;
extern const f32 lbl_8029D2F8;
extern const f32 lbl_8029D2FC;
extern const f32 lbl_8029D300;
extern const f32 lbl_8029D304;
extern const f32 lbl_8029D308;
extern const f32 lbl_8029D364;
extern const f32 lbl_8029D368;
extern const f32 lbl_8029D36C;
extern const f32 lbl_8029D370;
extern const f32 lbl_8029E25C;
extern const f32 lbl_8029E264;
extern const f32 lbl_8029E278;
extern const f32 lbl_8029E27C;
extern const f32 lbl_8029E280;
extern const f32 lbl_8029E284;

#endif
