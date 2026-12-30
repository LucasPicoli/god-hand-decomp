/* sn-2.95.3-136: func_0030A200, when entry n is ready, sync and send its two GIF packets (+0x8, +0xC). */
#include "godhand/sceDma.h"
#include "godhand/TexChan.h"

typedef struct {
    unsigned char pad0;
    unsigned char ready;
    char pad2[0x08 - 0x02];
    void *pkt0;
    void *pkt1;
    char pad10[0xB0 - 0x10];
} GifPktEnt;

__attribute__((section(".text.func_0030A200")))
void func_0030A200(int n)
{
    /* (GifPktEnt *): this file's view of the TexChan record, with the packets at 0x8 and 0xC */
    GifPktEnt *e = (GifPktEnt *)&D_00747BA0[n];

    if (e->ready == 1) {
        sceDmaSync(DMA_GIF_CHAN, 0, 0);
        sceDmaSend(DMA_GIF_CHAN, e->pkt0);
        sceDmaSync(DMA_GIF_CHAN, 0, 0);
        sceDmaSend(DMA_GIF_CHAN, e->pkt1);
    }
}
