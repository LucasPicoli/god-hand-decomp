/* sn-2.95.3-136: texture TEX0 / MIPTBP1-2 setup and per-level upload (0x3092E0). */
#include "godhand/globals.h"
#include "godhand/tim2.h"

extern void func_003099D8(int psm, int tbp, int tbw, int w, int h, char *data);
extern int Tim2CalcBufSize(int psm, int w, int h);

__attribute__((section(".text.func_003092E0")))
int func_003092E0(Tim2PicHdr *t, int tbp)
{
    int psm;
    int w;
    int h;
    int tbw;
    int i;
    char *data;

    if (t->mipNum) {
        psm = D_004501D0[t->imageType - 1];
        w = t->width;
        h = t->height;
        data = (char *)t + t->headerSize;
        t->tex0.PSM = psm;
        tbw = Tim2CalcBufWidth(psm, w);
        t->tex0.TBP0 = tbp;
        t->tex0.TBW = tbw;
        t->tex0.TCC = 1;
        func_003099D8(psm, tbp, tbw, w, h, data);
        tbp += Tim2CalcBufSize(psm, w, h);
        if (t->mipNum >= 2) {
            unsigned long *mip = &t->mip1;

            data = (char *)t + t->headerSize;
            for (i = 1; i < t->mipNum; i++) {
                w /= 2;
                h /= 2;
                data += t->mipOfs[i - 1];
                tbw = Tim2CalcBufWidth(psm, w);
                if (i < 4)
                    mip[0] = mip[0] | ((unsigned long)(unsigned int)tbp << ((i - 1) * 20)) | ((unsigned long)tbw << ((i - 1) * 20 + 14));
                else
                    mip[1] = mip[1] | ((unsigned long)(unsigned int)tbp << ((i - 4) * 20)) | ((unsigned long)tbw << ((i - 4) * 20 + 14));
                func_003099D8(psm, tbp, tbw, w, h, data);
                tbp += Tim2CalcBufSize(psm, w, h);
            }
        }
    }
    return tbp;
}
