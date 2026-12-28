/* cygnus-2.96: AC3LINK_ExecOneAc3, per-frame stream decoder step: start it in state 1, then track the
 * decoded sample count in state 2 until the decoder reports done (3). */
#include "godhand/adxbObj.h"

extern int func_003BA800(int dec);
extern void AC3CNV_Stop(int dec);
extern void AC3CNV_Start(int dec);
extern void AC3CNV_ExecHndl(int dec);
extern void AC3CNV_GetNumByteCnv(int dec, int *pos, int *bytes);

__attribute__((section(".text.AC3LINK_ExecOneAc3")))
void AC3LINK_ExecOneAc3(ADX_BASIC *adxb)
{
    int dec = adxb->ac3;
    int pos, bytes;

    if (func_003BA800(dec) == 0) {
        adxb->total_ndecsmpl = 0;
        AC3CNV_Stop(dec);
    }
    if (adxb->stat == 1) {
        adxb->total_ndecsmpl = 0;
        AC3CNV_Start(dec);
        adxb->stat = 2;
    } else if (adxb->stat == 2) {
        AC3CNV_ExecHndl(dec);
        AC3CNV_GetNumByteCnv(dec, &pos, &bytes);
        adxb->ndeclen = pos;
        adxb->ndecsmpl = bytes / 4 - adxb->total_ndecsmpl;
        adxb->total_ndecsmpl += adxb->ndecsmpl;
        if (func_003BA800(dec) == 3) {
            AC3CNV_Stop(dec);
            adxb->stat = 0;
            adxb->total_nsmpl = bytes / 4;
        }
    }
}
