/* sn-2.95.3-136 matched TU. */
#include "godhand/cMovie.h"
#include "godhand/eeRegs.h"

/* DMA registers: channel 9 copies memory to the scratchpad, channel 8 the scratchpad to memory. */
#define SPR_ADDR 0x70000000

/* Copy one 16x16 block of 32-bit pixels from src to dst, in an image width pixels wide: all 0x40
 * quadwords into the scratchpad, then 16 rows of 4 quadwords out.
 * track is only passed on to func_002D4DA0, which doesn't read it either, as a method's unused
 * `this` is; it is const as `this` is. Retail still has it in a0 at the first call (0x2D4CF4);
 * with a plain pointer it is reloaded there, 17 words of 96 differ. */
__attribute__((section(".text.func_002D4C20")))
void func_002D4C20(cMovieTrack *const track, int dst, int src, int width)
{
    int i;

    D_PCR = 0xFFFFFC00;
    D_STAT = 0x200;
    D9_MADR = src;
    D9_QWC = 0x40;
    D9_SADR = SPR_ADDR;
    D_PCR |= 0x200;
    D9_CHCR = 0x101;
    func_002D4DA0(track);

    for (i = 0; i < 16; i++) {
        D_PCR = 0xFFFFFC00;
        D_STAT = 0x100;
        D8_MADR = dst + i * width * 4;
        D8_QWC = 4;
        D8_SADR = SPR_ADDR + i * 0x40;
        D_PCR |= 0x100;
        D8_CHCR = 0x100;
        func_002D4DA0(track);
    }
}
