#ifndef _MUSYX_CREVERB
#define _MUSYX_CREVERB

#include "musyx/musyx.h"

#ifdef __cplusplus
extern "C" {
#endif

bool ReverbSTDCreate(_SND_REVSTD_WORK* rv, float coloration, float time, float mix, float damping,
                     float predelay);
void ReverbSTDFree(_SND_REVSTD_WORK* rv);
void ReverbSTDCallback(s32* left, s32* right, s32* surround, _SND_REVSTD_WORK* rv);
bool ReverbSTDModify(_SND_REVSTD_WORK* rv, float coloration, float time, float mix, float damping,
                     float predelay);

#ifdef __cplusplus
}
#endif

#endif // _MUSYX_CREVERB
