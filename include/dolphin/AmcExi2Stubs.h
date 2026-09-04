#ifndef _DOLPHIN_AMCEXI2STUBS_H
#define _DOLPHIN_AMCEXI2STUBS_H

#include <dolphin/types.h>
#include <dolphin/os.h>
#ifdef __cplusplus
extern "C" {
#endif // ifdef __cplusplus

// EXI callback function pointer type
typedef __OSInterruptHandler AmcEXICallback;

// EXI error codes
typedef enum {
	AMC_EXI_NO_ERROR = 0,
	AMC_EXI_UNSELECTED

} AmcExiError;

/* EXI2_Init/EXI2_Poll/EXI2_ReadN/EXI2_WriteN/EXI2_Reserve/EXI2_Unreserve/
 * AMC_IsStub are NOT declared here even though this looks like their
 * natural home (this file's own AmcEXICallback/AmcExiError types match a
 * real fuller SDK EXI2 driver signature) - this retail build's actual
 * compiled bodies (src/amcstubs/AmcExi2Stubs.c) are all trivial no-op
 * stubs with plain (void)/s32 shapes, not these richer real-SDK
 * signatures - see include/amcstubs/AmcExi2Stubs.h, the header that
 * actually matches what's compiled. Every real caller (TRK_MINNOW_DOLPHIN/
 * Portable/dolphin_trk_glue_3.c) only ever takes these functions'
 * addresses through an explicit cast to a 3rd, different function-pointer
 * type anyway (gDBCommTable's fields), so neither header's parameter
 * types affect codegen - declaring them twice with disagreeing
 * signatures was simply a redeclaration conflict waiting to happen
 * whenever both headers ended up included together (which is exactly
 * what surfaced this - db.h below pulls this file in for AmcEXICallback,
 * while dolphin_trk_glue_3.c separately includes amcstubs/AmcExi2Stubs.h
 * for the real stub declarations). */

#ifdef __cplusplus
};
#endif // ifdef __cplusplus

#endif
