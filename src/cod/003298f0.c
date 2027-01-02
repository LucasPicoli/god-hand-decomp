/* cygnus-2.96 matched TU. */

#include "godhand/sftim.h"
#include "godhand/adxPly.h"
#include "godhand/globals.h"
#include "godhand/newlibString.h"

extern int sfply_IsAnyoneTerm(SftimHn *);
extern int Obj35C0_IsIndexedSet_1F3C_C380(SftimHn *, int);
extern void func_00329848(void);
extern void func_00329870(AdxPly *ply);
extern void func_00329898(AdxPly *ply);
extern void ADXRNA_Destroy(void *p);
extern void ADXSJD_Destroy(void *p);
extern void func_00335500(struct LSC_OBJ *lsc);
extern void sfmpv_InitPicAtr(void *que);
extern void sfmpv_InitComplementPts(void *win);

/* Say whether the player may start: every gate must pass, then the elapsed time must still be positive. */
__attribute__((section(".text.sfply_IsBpaOn")))
int sfply_IsBpaOn(SftimHn *hn)
{
    int t[2];
    SfdErr *err = &hn->errInf;
    SftimWork *tim;
    int rate;
    int now;

    if (GetArrayElemA0C_35A1C8(hn, 0x43) == 0) {
        return 0;
    }
    if (GetArrayElemA0C_35A1C8(hn, 0xF) == 0) {
        return 0;
    }
    if (hn->pauseSw != 0) {
        return 0;
    }
    if (hn->stat != 4) {
        return 0;
    }
    if (sfply_IsAnyoneTerm(hn) != 0) {
        return 0;
    }
    if (GetArrayElemA0C_35A1C8(hn, 5) == 1 && err->f28 == 0) {
        return 0;
    }
    if (GetArrayElemA0C_35A1C8(hn, 6) == 1 && SFBUF_RingGetDataSiz(hn, 2) > 0) {
        return 0;
    }
    if (Obj35C0_IsIndexedSet_1F3C_C380(hn, 1) != 0 && SFBUF_RingGetDataSiz(hn, 0) > 0) {
        return 0;
    }
    if (GetArrayElemA0C_35A1C8(hn, 5) == 1 && sfply_EnoughViData(hn) != 0) {
        return 0;
    }
    SFTIM_GetTime(hn, &t[0], &t[1]);
    tim = &hn->tim;
    rate = tim->f288;
    now = tim->f284;
    now -= UTY_MulDiv(GetArrayElemA0C_35A1C8(hn, 0x44), rate, 1000000);
    if (t[0] <= 0 || now <= 0) {
        return 0;
    }
    return func_0035AEC8(t[0], t[1], now, rate) == 0;
}

/* Release everything the player handle owns, in order, and clear the handle. */
__attribute__((section(".text.adxt_Destroy")))
void adxt_Destroy(AdxPly *ply)
{
    int i;
    ADXStm *stm;
    void *p;
    SjObj *sj;

    if (ply == 0) {
        func_0033F130(D_00452010);
        return;
    }
    func_00329848();
    func_00329870(ply);
    func_00329898(ply);
    if (ply->used == ADXPLY_USED) {
        adxt_Stop(ply);
    }
    p = ply->rna;
    if (p != 0) {
        ply->rna = 0;
        ADXRNA_Destroy(p);
    }
    p = ply->sjd;
    if (p != 0) {
        ply->sjd = 0;
        ADXSJD_Destroy(p);
    }
    stm = ply->stm;
    if (stm != 0) {
        ply->stm = 0;
        ADXSTM_EntryEosFunc(stm, 0, 0);
        ADXSTM_Destroy(stm);
    }
    p = ply->lsc;
    if (p != 0) {
        ply->lsc = 0;
        func_00335500(p);
    }
    Forward33B658_33E678();
    sj = ply->sjf;
    if (sj != 0) {
        ply->sjf = 0;
        sj->vt->destroy(sj);
    }
    for (i = 0; i < ply->maxnch; i++) {
        if (ply->sjo[i] != 0) {
            SjObj *t = ply->sjo[i];

            ply->sjo[i] = 0;
            t->vt->destroy(t);
        }
        if (ply->sjiB[i] != 0) {
            SjObj *t = ply->sjiB[i];

            ply->sjiB[i] = 0;
            t->vt->destroy(t);
        }
        if (ply->sjiC[i] != 0) {
            SjObj *t = ply->sjiC[i];

            ply->sjiC[i] = 0;
            t->vt->destroy(t);
        }
    }
    p = ply->amp;
    if (p != 0) {
        ply->amp = 0;
        ADXAMP_Destroy(p);
    }
    func_003A52F0(ply, 0, ADXPLY_SIZE);
    ply->used = 0;
    Forward33B670_33E690();
}

/* Set up the work area: check the parameters, copy them in, clear the counters and the time stamp
 * window, and give each of the 16 pictures its buffer and user data. */
__attribute__((section(".text.sfmpv_InitInf")))
int sfmpv_InitInf(SftimHn *hn, SfdWork *w)
{
    int i;

    if (sfmpv_CheckMpvPara() != 0) {
        return SFLIB_SetErr(0, 0xFF000F15);
    }
    w->cfg = D_00766BA8;
    w->mpegBuf = D_00766BD0;
    w->frmBuf = D_00766BD8;
    w->f74 = 5;
    w->f78 = 0xC0;
    w->refIdx = 1;
    w->dec = 0;
    w->drawn = 0;
    w->curIdx = 0;
    w->f7C = 0;
    w->f80 = 0;
    w->cur = 0;
    w->ref = 0;
    w->hold = 0;
    w->f16C = 0;
    w->f170 = 0;
    w->xOfs = 0;
    sfmpv_InitFrmObj(w->frm, w->frmBuf.p, SFD_FRM_NUM);
    w->f84 = 0;
    w->f88 = 0;
    sfmpv_InitPicAtr(&w->pic);
    w->f10C = -1;
    w->f110 = 0;
    w->f114 = 0x7FFFFFFF;
    sfmpv_InitComplementPts(&w->cmplPts);
    sfmpv_InitPicUsr(&w->usrRec);
    for (i = SFD_FRM_NUM - 1; i >= 0; i--) {
        w->frm[i].usr = &w->usrRec.buf[i + 2];
    }
    return 0;
}
