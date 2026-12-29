/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/sceMpeg.h"

/* ee-2.9-991111 — SCE libmpeg 3.0.2, output.o :: _cpr8 */

#define D8_CHCR (*(volatile unsigned int *)0x1000D000)
#define D8_MADR (*(volatile unsigned int *)0x1000D010)
#define D8_QWC  (*(volatile unsigned int *)0x1000D020)
#define D8_SADR (*(volatile unsigned int *)0x1000D080)
#define D9_CHCR (*(volatile unsigned int *)0x1000D400)
#define D9_MADR (*(volatile unsigned int *)0x1000D410)
#define D9_QWC  (*(volatile unsigned int *)0x1000D420)
#define D9_SADR (*(volatile unsigned int *)0x1000D480)

__attribute__((section(".text._cpr8")))
void _cpr8(MpegDec *dec, MpegPic *pic)
{
    int np;
    int off;
    int p;
    int q;
    int step;
    int ystep;
    int qwc;
    int i;
    int j;

    p = pic->data & 0x0FFFFFFF;
    off = dec->outBuf & 0x0FFFFFFF;
    if (dec->picture_structure == MPEG_FRAME_PICTURE || dec->maxHeight == 0) {
        ystep = pic->mbHeight * 0x180;
        qwc = ystep >> 4;
        if (dec->maxHeight != 0)
            step = (dec->maxHeight >> 4) * 0x180;
        else
            step = ystep;
        np = 1;
    } else {
        step = (dec->maxHeight >> 4) * 0xC0;
        ystep = (pic->mbHeight >> 1) * 0x180;
        qwc = ystep >> 4;
        np = 2;
    }
    for (j = 0; j < np; j++) {
        q = off;
        for (i = 0; i < pic->mbWidth; i++) {
            int st;
            int p2;
            int q2;

            st = DIntr();
            D9_SADR = 0;
            D9_MADR = p;
            D9_QWC = qwc;
            D9_CHCR = 0x101;
            if (st)
                EIntr();
            p2 = p + ystep;
            q2 = q + step;
            while (D9_CHCR & 0x100)
                ;
            st = DIntr();
            D8_SADR = 0;
            D8_MADR = q;
            D8_QWC = qwc;
            D8_CHCR = 0x100;
            if (st)
                EIntr();
            while (D8_CHCR & 0x100)
                ;
            while (D8_QWC)
                ;
            q = q2;
            p = p2;
        }
        off += dec->maxMbs * 0xC0;
    }
}
