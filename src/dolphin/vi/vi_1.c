#include <dolphin/types.h>
#include <dolphin/vi.h>

extern u32 retraceCount;

u32 VIGetRetraceCount(void)
{
    return retraceCount;
}
