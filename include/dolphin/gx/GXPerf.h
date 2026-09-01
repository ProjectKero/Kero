#ifndef _DOLPHIN_GXPERF_H
#define _DOLPHIN_GXPERF_H

#include <dolphin/gx/GXEnum.h>

#ifdef __cplusplus
extern "C" {
#endif

void GXClearGPMetric(void);
void GXSetGPMetric(GXPerf0 perf0, GXPerf1 perf1);

#ifdef __cplusplus
}
#endif

#endif
