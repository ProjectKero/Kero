/* Real Dolphin SDK functions, confirmed via __DSPRegs[0]/__DSPRegs[2]
 * (@ 0xCC005000/0xCC005004) bit 15 matching the reference decomps exactly. */
#include <dolphin/types.h>
#include "m2c_macros.h"

u32 DSPCheckMailToDSP(void) {
    return ((u16) *(u16 *)0xCC005000 >> 0xFU) & 1;
}

u32 DSPCheckMailFromDSP(void) {
    return ((u16) *(u16 *)0xCC005004 >> 0xFU) & 1;
}
