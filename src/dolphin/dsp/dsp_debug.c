#include <dolphin/dsp.h>

#include "__dsp.h"

/**
 * @note Match: 100%
 */
void __DSP_debug_printf(const char* fmt, ...) {}

DSPTaskInfo* __DSPGetCurrentTask(void) {
    return __DSP_curr_task;
}
