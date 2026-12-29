/* sn-2.95.3-136 matched TU. */
#include "godhand/cMovie.h"

/* DMA registers: channel 9 copies memory to the scratchpad, channel 8 the scratchpad to memory. */
#define D8_CHCR (*(volatile unsigned int *)0x1000D000) /* cast: channel 8 control register */
#define D8_MADR (*(volatile unsigned int *)0x1000D010) /* cast: channel 8 memory address register */
#define D8_QWC  (*(volatile unsigned int *)0x1000D020) /* cast: channel 8 size register */
#define D8_SADR (*(volatile unsigned int *)0x1000D080) /* cast: channel 8 SADR register */
#define D9_CHCR (*(volatile unsigned int *)0x1000D400) /* cast: channel 9 control register */
#define D9_MADR (*(volatile unsigned int *)0x1000D410) /* cast: channel 9 memory address register */
#define D9_QWC  (*(volatile unsigned int *)0x1000D420) /* cast: channel 9 size register */
#define D9_SADR (*(volatile unsigned int *)0x1000D480) /* cast: channel 9 SADR register */
#define D_STAT  (*(volatile unsigned int *)0x1000E010) /* cast: DMA status register */
#define D_PCR   (*(volatile unsigned int *)0x1000E020) /* cast: DMA priority control register */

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
