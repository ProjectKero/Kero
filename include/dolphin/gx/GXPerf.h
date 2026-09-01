#ifndef _DOLPHIN_GXPERF_H
#define _DOLPHIN_GXPERF_H

#ifdef __cplusplus
extern "C" {
#endif

void GXClearGPMetric(void);
void GXSetGPMetric(s32 perf0, s32 perf1); /* real body not yet ported */

#ifdef __cplusplus
}
#endif

#endif
