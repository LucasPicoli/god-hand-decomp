/* cygnus-2.96 matched TU. */
#include "godhand/sceDma.h"

typedef struct D {
    char pad0[0x80];
    void *sadr;                 /* 0x80 scratchpad address */
} D;

/* Copy size bytes from src into scratchpad over DMA channel 9 (toSPR). */
__attribute__((section(".text.MWSPR_RestoreSprByDma")))
int MWSPR_RestoreSprByDma(void *src, int size, void *sprAddr)
{
    D *d;

    d = sceDmaGetChan(9);
    d->sadr = sprAddr;
    /* (sceDmaChan *): D is this file's own type for the sceDmaChan */
    sceDmaSendN((sceDmaChan *)d, src, size / 16);
    return 0;
}
