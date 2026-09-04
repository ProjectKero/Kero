#ifndef _DSP_DSPRINGBUFFERSTATE
#define _DSP_DSPRINGBUFFERSTATE

#include <dolphin/types.h>

/* DSP command-stream ring-buffer bookkeeping, shared between
 * dsp/BuildDspCommandBuffer.c (the producer) and dsp/DspCommand.c's
 * MaybeSendDspCommand (which mails the ring's base address and the
 * pending chunk length straight to the DSP) - a chain of 0x180-byte
 * chunks, each one's header patched with a link to the next once its
 * length is known. Used to be 2 separate, differently-typed (u32 vs
 * s32/u16) extern declarations in the 2 TUs; consolidated here. */
extern u16 lbl_8029C69C; /* pending length when there's no earlier chunk to backpatch */
extern u32 lbl_8029C6A0; /* ring buffer's fixed base address (also sent to the DSP directly as a mail value) */

#endif
