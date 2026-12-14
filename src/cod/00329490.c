/* cygnus-2.96 matched TU. */

/* The ADXT handle as adxt_Create fills it. Names follow CRI's ADX_TALK. */
typedef struct AdxtHn {
    signed char used;                   /* 0x00 */
    signed char stat;                   /* 0x01 */
    char unk02;
    signed char maxnch;                 /* 0x03 */
    void *sjd;                          /* 0x04 */
    void *stm;                          /* 0x08 */
    void *rna;                          /* 0x0C */
    void *sjf;                          /* 0x10 input joint */
    void *sji;                          /* 0x14 */
    void *sjo[2];                       /* 0x18 output joints */
    char *ibuf;                         /* 0x20 */
    int ibuflen;                        /* 0x24 */
    int ibufxlen;                       /* 0x28 */
    short *obuf;                        /* 0x2C */
    int obufsize;                       /* 0x30 */
    int obufdist;                       /* 0x34 */
    int svrfreq;                        /* 0x38 */
    short maxsct;                       /* 0x3C */
    short minsct;                       /* 0x3E */
    short outvol;                       /* 0x40 */
    short outpan[2];                    /* 0x42 */
    short unk46;                        /* 0x46 */
    char unk48[0x54 - 0x48];
    int trp;                            /* 0x54 */
    int wpos;                           /* 0x58 */
    int mofst;                          /* 0x5C */
    short ercode;                       /* 0x60 */
    char unk62[2];
    int edecpos;                        /* 0x64 */
    short edeccnt;                      /* 0x68 */
    short eshrtcnt;                     /* 0x6A */
    signed char lpflg;                  /* 0x6C */
    signed char autorcvr;               /* 0x6D */
    char unk6E[0x72 - 0x6E];
    signed char pause;                  /* 0x72 */
    char unk73[0x88 - 0x73];
    int timeOfst;                       /* 0x88 */
    char unk8C[0x94 - 0x8C];
    void *lsc;                          /* 0x94 */
    char unk98[0xB0 - 0x98];
    char *ibufend;                      /* 0xB0 */
    char unkB4[0xC8 - 0xB4];
} AdxtHn;

#define ADXT_MAX_OBJ        16
#define ADXT_IBUF_XLEN      0x24
#define ADXT_IBUF_MARGIN    0x124   /* kept free past the input buffer when sizing it */
#define ADXT_OBUF_SIZE      0x2000
#define ADXT_OBUF_DIST      0x2060
#define ADXT_PAN_AUTO       (-128)

extern AdxtHn D_003C7420[ADXT_MAX_OBJ];
extern char D_00451FB8[];               /* "parameter error" message */
extern char D_00451FE0[];               /* "no free handle" message */
extern int D_003D1410;                  /* server frequency */
extern void func_0033F130(char *msg);



extern void *AdxSjd_create(void *sjf, int maxnch, void **sjo);
extern void *Obj3260_Tramp_00337DE0_D2C0(void **sjo, int maxnch);

extern void func_00335580(void *lsc, void *stm);
extern void adxPly_destroy(AdxtHn *adxt);
extern void Forward33B658_33E678(void);
extern void Forward33B670_33E690(void);
extern void func_0032B6A0(AdxtHn *adxt, int a);
extern void func_0032AB20(AdxtHn *adxt, int a);

/* Take a free ADXT handle, carve the 64-byte-aligned work area into the
 * output and input buffers, and build its joints, decoder, output and
 * stream. Returns 0 on a bad argument, no free handle or a failed part. */
__attribute__((section(".text.adxt_Create")))
AdxtHn *adxt_Create(int maxnch, char *work, int worksize)
{
    AdxtHn *adxt;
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
    for (no = 0; no < ADXT_MAX_OBJ; no++) {
        if (D_003C7420[no].used == 0) {
            break;
        }
    }
    if (no == ADXT_MAX_OBJ) {
        func_0033F130(D_00451FE0);
        return 0;
    }
    adxt = &D_003C7420[no];
    func_003A52F0(adxt, 0, sizeof(AdxtHn));
    adxt->maxnch = maxnch;
    adxt->ibuflen = ((wk64size - maxnch * ADXT_OBUF_DIST * 2) - ADXT_IBUF_MARGIN) / 2048 * 2048;
    adxt->ibuf = wk64 + maxnch * ADXT_OBUF_DIST * 2;
    adxt->obuf = (short *)wk64;
    adxt->obufsize = ADXT_OBUF_SIZE;
    adxt->ibufxlen = ADXT_IBUF_XLEN;
    adxt->obufdist = ADXT_OBUF_DIST;
    adxt->ibufend = adxt->ibuf + (adxt->ibuflen + adxt->ibufxlen);
    adxt->sji = 0;
    adxt->sjf = (void *)func_003395A0((int)adxt->ibuf, adxt->ibuflen, ADXT_IBUF_XLEN);
    if (adxt->sjf == 0) {
        adxPly_destroy(adxt);
        return 0;
    }
    adxt->stm = (void *)func_00327D00((int)adxt->sjf, 0);
    if (adxt->stm == 0) {
        adxPly_destroy(adxt);
        return 0;
    }
    for (i = 0; i < maxnch; i++) {
        adxt->sjo[i] =
            (void *)func_003395A0((int)&adxt->obuf[adxt->obufdist * i], adxt->obufsize * 2,
                                  (adxt->obufdist - adxt->obufsize) * 2);
        if (adxt->sjo[i] == 0) {
            adxPly_destroy(adxt);
            return 0;
        }
    }
    adxt->sjd = AdxSjd_create(adxt->sjf, maxnch, adxt->sjo);
    if (adxt->sjd == 0) {
        adxPly_destroy(adxt);
        return 0;
    }
    adxt->rna = Obj3260_Tramp_00337DE0_D2C0(adxt->sjo, maxnch);
    if (adxt->rna == 0) {
        adxPly_destroy(adxt);
        return 0;
    }
    adxt->lsc = (void *)func_003353C0((int)adxt->sjf);
    if (adxt->lsc == 0) {
        adxPly_destroy(adxt);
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
    adxt->unk46 = 0;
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
    adxt->timeOfst = 0;
    func_0032B6A0(adxt, 0);
    func_0032AB20(adxt, 1);
    adxt->used = 1;
    Forward33B670_33E690();
    return adxt;
}
