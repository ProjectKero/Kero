#ifndef GAME_ACTOREVENTVOICEHANDLERCLUSTER_8010D730
#define GAME_ACTOREVENTVOICEHANDLERCLUSTER_8010D730

#include <dolphin/types.h>

void mcmdStartSample(void *arg0, void *arg1);
void mcmdVibrato(void *arg0, void *arg1);
void DoSetPitch(void *arg0);
void mcmdSetADSR(void *arg0, u32 *arg1);
void mcmdSetADSRFromCtrl(void *arg0, void *arg1);
void mcmdSetPitchADSR(void *arg0, void *arg1);
void mcmdSetPanning(void *arg0, void *arg1);
void mcmdSetSurroundPanning(void *arg0, void *arg1);
void mcmdScaleVolume(void *arg0, void *arg1);
void mcmdEnvelope(void *arg0, void *arg1);
void mcmdFadeIn(void *arg0, void *arg1);
void mcmdRandomKey(void *arg0, void *arg1);

#endif
