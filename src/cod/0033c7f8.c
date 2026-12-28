#include "godhand/criStm.h"
#include "godhand/adxbObj.h"

extern void func_0033C768(int a0, int a1, int a2, int a3);
extern void *func_003A52F0(void *dst, int val, int len);

/* Take a free decoder from the pool of 16 and give it an ADPCM decoder and the PCM output buffer. */
__attribute__((section(".text.ADXB_Create")))
ADX_BASIC *ADXB_Create(int maxnch, Sint16 *pcmbuf, int pcmbsize, int pcmbdist)
{
    ADX_BASIC *p = D_003E9D60;
    ADX_BASIC *e;
    int i = 0;

    if (p->used != 0) {
        do {
            i++;
            p++;
            if (i >= ADXB_NUM)
                break;
        } while (p->used != 0);
    }
    if (i == ADXB_NUM)
        return 0;
    e = &D_003E9D60[i];
    func_003A52F0(e, 0, sizeof(*e));
    e->used = 1;
    e->xpd = ADXPD_Create();
    if (e->xpd == 0) {
        ADXB_Destroy(e);
        return 0;
    }
    /* the entry is 8 bytes into func_0033C768, and an address sum has no function type */
    e->getwrfunc = (AdxbGetWrFn)((char *)func_0033C768 + 8);
    e->maxnch = maxnch;
    e->pcmbuf = pcmbuf;
    e->pcmbsize = pcmbsize;
    e->pcmbdist = pcmbdist;
    e->addwrfunc = adxb_DefAddWr;
    e->getwrobj = e;
    e->addwrobj = e;
    adxb_ResetAinf(e);
    return e;
}
