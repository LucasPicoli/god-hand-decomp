/* cygnus-2.96 matched TU. */

#include "godhand/adxPly.h"
#include "godhand/lsc.h"
#include "godhand/newlibString.h"

#define ADXT_IBUF_XLEN      0x24
#define ADXT_IBUF_MARGIN    0x124   /* kept free past the input buffer when sizing it */
#define ADXT_OBUF_SIZE      0x2000
#define ADXT_OBUF_DIST      0x2060
#define ADXT_PAN_AUTO       (-128)

extern char D_00451FB8[];               /* "parameter error" message */
extern char D_00451FE0[];               /* "no free handle" message */
extern int D_003D1410;                  /* server frequency */

extern AdxSjd *AdxSjd_create(SjObj *sjf, int maxnch, SjObj **sjo);
extern struct RnaObj *Obj3260_Tramp_00337DE0_D2C0(SjObj **sjo, int maxnch);

extern void func_00335580(LSC_OBJ *lsc, ADXStm *stm);

/* Take a free ADXT handle, carve the 64-byte-aligned work area into the
 * output and input buffers, and build its joints, decoder, output and
 * stream. Returns 0 on a bad argument, no free handle or a failed part. */
__attribute__((section(".text.adxt_Create")))
AdxPly *adxt_Create(int maxnch, char *work, int worksize)
{
    AdxPly *adxt;
    int no;
    int i;
    char *wk64;
    int wk64size;

    wk64 = (char *)(((unsigned int)work + 0x3F) & ~0x3F);
    wk64size = worksize - (wk64 - work);
    if (maxnch < 0 || work == 0 || worksize < 0) {
        func_0033F130(D_00451FB8);
        return 0;
    }
    for (no = 0; no < ADXPLY_NUM; no++) {
        if (D_003C7420[no].used == 0) {
            break;
        }
    }
    if (no == ADXPLY_NUM) {
        func_0033F130(D_00451FE0);
        return 0;
    }
    adxt = &D_003C7420[no];
    func_003A52F0(adxt, 0, sizeof(AdxPly));
    adxt->maxnch = maxnch;
    adxt->ibuflen = ((wk64size - maxnch * ADXT_OBUF_DIST * 2) - ADXT_IBUF_MARGIN) / 2048 * 2048;
    adxt->ibuf = wk64 + maxnch * ADXT_OBUF_DIST * 2;
    adxt->obuf = (short *)wk64;
    adxt->obufsize = ADXT_OBUF_SIZE;
    adxt->ibufxlen = ADXT_IBUF_XLEN;
    adxt->obufdist = ADXT_OBUF_DIST;
    adxt->fnameBuf = adxt->ibuf + (adxt->ibuflen + adxt->ibufxlen);
    adxt->sji = 0;
    adxt->sjf = (void *)func_003395A0((int)adxt->ibuf, adxt->ibuflen, ADXT_IBUF_XLEN);
    if (adxt->sjf == 0) {
        adxt_Destroy(adxt);
        return 0;
    }
    adxt->stm = (void *)func_00327D00((int)adxt->sjf, 0);
    if (adxt->stm == 0) {
        adxt_Destroy(adxt);
        return 0;
    }
    for (i = 0; i < maxnch; i++) {
        adxt->sjo[i] =
            (void *)func_003395A0((int)&adxt->obuf[adxt->obufdist * i], adxt->obufsize * 2,
                                  (adxt->obufdist - adxt->obufsize) * 2);
        if (adxt->sjo[i] == 0) {
            adxt_Destroy(adxt);
            return 0;
        }
    }
    adxt->sjd = AdxSjd_create(adxt->sjf, maxnch, adxt->sjo);
    if (adxt->sjd == 0) {
        adxt_Destroy(adxt);
        return 0;
    }
    adxt->rna = Obj3260_Tramp_00337DE0_D2C0(adxt->sjo, maxnch);
    if (adxt->rna == 0) {
        adxt_Destroy(adxt);
        return 0;
    }
    adxt->lsc = (void *)func_003353C0((int)adxt->sjf);
    if (adxt->lsc == 0) {
        adxt_Destroy(adxt);
        return 0;
    }
    func_00335580(adxt->lsc, adxt->stm);
    Forward33B658_33E678();
    adxt->maxsct = adxt->ibuflen / 2048;
    adxt->svrfreq = D_003D1410;
    adxt->outvol = 0;
    adxt->minsct = adxt->maxsct * 0.85f;
    for (i = 0; i < maxnch; i++) {
        adxt->outpan[i] = ADXT_PAN_AUTO;
    }
    adxt->outBalance = 0;
    adxt->lpflg = 1;
    adxt->trp = 0;
    adxt->wpos = 0;
    adxt->mofst = 0;
    adxt->ercode = 0;
    adxt->edecpos = 0;
    adxt->edeccnt = 0;
    adxt->eshrtcnt = 0;
    adxt->autorcvr = 1;
    adxt->pause = 0;
    adxt->ofs = 0;
    adxt_SetLnkSw(adxt, 0);
    func_0032AB20(adxt, 1);
    adxt->used = 1;
    Forward33B670_33E690();
    return adxt;
}
