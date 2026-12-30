/* cygnus-2.96 matched TU. */
#include "godhand/sceDma.h"

typedef struct D {
    char pad0[0x80];
    void *sadr;                 /* 0x80 scratchpad address */
} D;

/* Copy size bytes from scratchpad to dst over DMA channel 8 (fromSPR). */
__attribute__((section(".text.MWSPR_SaveSprByDma")))
int MWSPR_SaveSprByDma(void *sprAddr, int size, void *dst)
{
    D *d;

    d = sceDmaGetChan(8);
    d->sadr = sprAddr;
    /* (sceDmaChan *): D is this file's own type for the sceDmaChan */
    sceDmaRecvN((sceDmaChan *)d, dst, size / 16);
    return 0;
}
