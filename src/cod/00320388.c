/* cygnus-2.96 matched TU. */

#include "godhand/lsc.h"
#include "godhand/eh.h"
#include "godhand/mwsfsvr.h"
#include "godhand/criStm.h"
#include "godhand/Obj3290Pool.h"
#include "godhand/adxbObj.h"
#include "godhand/globals.h"
#include "godhand/mwsfd.h"
#include "godhand/newlibString.h"
#include "godhand/pl2enc.h"
#include "godhand/MpvHandle.h"
#include "godhand/sftim.h"

extern int D_007588C0[2];
extern void (*D_007588C8[2])();
extern void (*D_003E9D24)(int);
extern void (*D_003E9D2C)(int);
extern void (*D_003DA4C4)(int, int);
extern int D_003DA4C8;
extern int D_003DA4CC;
extern void Forward33E6A8_324880();
extern int Forward33E6B0_324898(void);
extern int Obj0000_Get_D_003EB308_Plus10_By_Index_324808(int);
extern void Obj3290_Tramp_0033E6A8_9070(int);
extern void Obj3290_Tramp_0033E6B0_9088(void);
extern void NoOp_33E6A8(int);
extern void NoOp_33E6B0(void);
extern int ADXT_GetNumSctIbuf(int);
extern void Obj33F8_NoOp_FCA0(void);
extern int Obj33F8_NoOp_FCA8(void);
extern void func_00335CD8(int);
extern void func_00335CE0(void);
extern void Forward33B658_3389F8(int);
extern void Forward33B670_338A10(void);
extern void (*D_003EADB8)(void *, void *);
extern char D_003EADC0[];
extern int SFD_Standby(int a0);
extern char D_00457E88[];
extern int D_00457EA8;
extern void func_0034B8C8(void *a0);
extern void adxstm_start_sub(void *a0);

__attribute__((section(".text.eh_context_initialize")))
struct eh_context *eh_context_initialize(void)
{
    get_eh_context = eh_context_static;
    return (*get_eh_context)();
}

__attribute__((section(".text.func_0033BFB8")))
void func_0033BFB8(void) {
    int (*fn)(int);
    fn = (int (*)(int))D_007588C0[0];
    if (fn != 0) {
        fn(D_007588C0[1]);
    }
}

__attribute__((section(".text.func_00336330")))
void func_00336330(int a0, int a1) {
    void (*fn)(int, int, int);
    fn = (void (*)(int, int, int))D_003DECFC;
    if (fn != 0) {
        fn(D_003DED00, a1, a0);
    }
}

__attribute__((section(".text.func_0033BFE8")))
void func_0033BFE8(void) {
    if (D_007588C8[0]) {
        ((void (*)(int))D_007588C8[0])((int)D_007588C8[1]);
    }
}

__attribute__((section(".text.func_0033C240")))
void func_0033C240(ADX_BASIC *adxb, int sj) {
    int ac3 = adxb->ac3;
    if (ac3) {
        D_003E9D18(ac3, sj);
    }
}

__attribute__((section(".text.func_0033C290")))
void func_0033C290(ADX_BASIC *adxb) {
    int ac3 = adxb->ac3;
    if (ac3) {
        D_003E9D1C(ac3);
    }
}

__attribute__((section(".text.func_0033C428")))
void func_0033C428(ADX_BASIC *adxb) {
    int ahx = adxb->ahx;
    if (ahx) {
        D_003E9D24(ahx);
    }
}

__attribute__((section(".text.func_0033C4E8")))
void func_0033C4E8(ADX_BASIC *adxb) {
    int ahx = adxb->ahx;
    if (ahx) {
        D_003E9D2C(ahx);
    }
}

__attribute__((section(".text.func_00340450")))
void func_00340450(int a0) {
    if (D_003EC454) {
        D_003EC454(D_003EC458, a0);
    }
}

__attribute__((section(".text.MWSPR_RestoreSprByCpu")))
int MWSPR_RestoreSprByCpu(void *source, int byteCount, int scratchpadOffset)
{
    func_003A5148((void *)(0x70000000 + scratchpadOffset), source, byteCount);
    return 0;
}

__attribute__((section(".text.MWSFTAG_DestroyAinfSj")))
void MWSFTAG_DestroyAinfSj(MwsfdHn *mw)
{
    SjObj *sj = mw->tagSj;

    if (sj) {
        sj->vt->destroy(sj);
    }
}

__attribute__((section(".text.MWSFTAG_ResetAinfSj")))
void MWSFTAG_ResetAinfSj(MwsfdHn *mw)
{
    SjObj *sj = mw->tagSj;

    if (sj) {
        sj->vt->reset(sj);
    }
}

__attribute__((section(".text.mwsfsvr_ExecCbFnDecSvrTop")))
void mwsfsvr_ExecCbFnDecSvrTop(void)
{
    MwsfsvrWork *w = GetD003EC7E0_3452B0();
    void (*fp)(int) = w->decTopFn;
    int arg = w->decTopArg;
    if (fp) fp(arg);
}

__attribute__((section(".text.mwsfsvr_ExecCbFnDecSvrEnd")))
void mwsfsvr_ExecCbFnDecSvrEnd(void)
{
    MwsfsvrWork *w = GetD003EC7E0_3452B0();
    void (*fp)(int) = w->decEndFn;
    int arg = w->decEndArg;
    if (fp) fp(arg);
}

__attribute__((section(".text.mwsfsvr_ExecCbFnRestDecSvr")))
void mwsfsvr_ExecCbFnRestDecSvr(void)
{
    MwsfsvrWork *w = GetD003EC7E0_3452B0();
    void (*fp)(int) = w->restFn;
    int arg = w->restArg;
    if (fp) fp(arg);
}

__attribute__((section(".text.LSC_CallStatFunc")))
void LSC_CallStatFunc(void) {
    if (D_003DA4C4) {
        D_003DA4C4(D_003DA4C8, D_003DA4CC);
    }
}

__attribute__((section(".text.mwsfcre_OrgMalloc")))
int mwsfcre_OrgMalloc(MwsfdHn *mw, unsigned int size) {
    MwsfdPool *pool = &mw->pool;
    unsigned int end;
    unsigned int ret = 0;

    end = pool->used + size;
    if (pool->size >= end) {
        ret = pool->cur;
        pool->used = end;
        pool->cur = ret + size;
    }
    return ret;
}

__attribute__((section(".text.MWSPR_SaveSprByCpu")))
int MWSPR_SaveSprByCpu(int scratchpadOffset, int byteCount, void *destination) {
    func_003A5148(destination, (void *)(scratchpadOffset + 0x70000000), byteCount);
    return 0;
}

__attribute__((section(".text.func_0034CC40")))
int func_0034CC40(int **a0) {
    int (*f)(void);
    int r;
    f = (int (*)(void))a0[0][4];
    r = f();
    return (r ^ D_00760DB0) == 0;
}

__attribute__((section(".text.func_0034CC78")))
int func_0034CC78(int **a0) {
    int (*f)(void);
    int r;
    f = (int (*)(void))a0[0][4];
    r = f();
    return (r ^ D_00760DB4) == 0;
}

__attribute__((section(".text.func_00368FE8")))
int func_00368FE8(void) {
    int r;
    r = mpslib_SearchFreeHn();
    if (r != 0) {
        return mpslib_InitHn(r);
    }
    return r;
}

__attribute__((section(".text.func_0036D3D8")))
int func_0036D3D8(void) {
    int r;
    r = m2vlib_SearchFreeHn();
    if (r != 0) {
        return m2vlib_InitHn(r);
    }
    return r;
}

__attribute__((section(".text.func_00324008")))
int func_00324008(int a0) {
    int r;
    Forward33E6A8_324880(a0);
    r = adxf_StopNw(a0);
    Forward33E6B0_324898();
    return r;
}

__attribute__((section(".text.func_003243C8")))
int func_003243C8(int a0) {
    int r;
    Forward33E6A8_324880(a0);
    r = adxf_GetFsizeSct(a0);
    Forward33E6B0_324898();
    return r;
}

__attribute__((section(".text.func_003244C8")))
int func_003244C8(int a0) {
    int r;
    Forward33E6A8_324880(a0);
    r = func_00324500(a0);
    Forward33E6B0_324898();
    return r;
}

__attribute__((section(".text.func_003247D0")))
char *func_003247D0(int ptid) {
    char *r;
    Forward33E6A8_324880(ptid);
    /* cast: it returns the address as an int */
    r = (char *)Obj0000_Get_D_003EB308_Plus10_By_Index_324808(ptid);
    Forward33E6B0_324898();
    return r;
}

__attribute__((section(".text.func_00328140")))
int func_00328140(int a0) {
    int r;
    Obj3290_Tramp_0033E6A8_9070(a0);
    r = func_00328178(a0);
    Obj3290_Tramp_0033E6B0_9088();
    return r;
}

__attribute__((section(".text.func_003281C8")))
int func_003281C8(ADXStm *stm) {
    int r;
    /* (int): the forward's argument, which it does not read */
    Obj3290_Tramp_0033E6A8_9070((int)stm);
    r = adxstm_Start(stm);
    Obj3290_Tramp_0033E6B0_9088();
    return r;
}

__attribute__((section(".text.func_00328D40")))
int func_00328D40(int a0) {
    int r;
    Obj3290_Tramp_0033E6A8_9070(a0);
    r = func_00328D78(a0);
    Obj3290_Tramp_0033E6B0_9088();
    return r;
}

__attribute__((section(".text.func_00328D80")))
int func_00328D80(int a0) {
    int r;
    Obj3290_Tramp_0033E6A8_9070(a0);
    r = func_00328DB8(a0);
    Obj3290_Tramp_0033E6B0_9088();
    return r;
}

__attribute__((section(".text.func_0032A648")))
int func_0032A648(int a0)
{
	int r;
	NoOp_33E6A8(a0);
	r = func_0032A680(a0);
	NoOp_33E6B0();
	return r;
}

__attribute__((section(".text.func_0032A988")))
int func_0032A988(int a0)
{
	int r;
	NoOp_33E6A8(a0);
	r = func_0032A9C0(a0);
	NoOp_33E6B0();
	return r;
}

__attribute__((section(".text.func_0032AAA0")))
int func_0032AAA0(int a0)
{
	int r;
	NoOp_33E6A8(a0);
	r = func_0032AAD8(a0);
	NoOp_33E6B0();
	return r;
}

__attribute__((section(".text.func_0032AD10")))
int func_0032AD10(int a0)
{
	int r;
	NoOp_33E6A8(a0);
	r = ADXT_GetNumSctIbuf(a0);
	NoOp_33E6B0();
	return r;
}

__attribute__((section(".text.func_0032B6E0")))
int func_0032B6E0(int a0)
{
	int r;
	NoOp_33E6A8(a0);
	r = func_0032B718(a0);
	NoOp_33E6B0();
	return r;
}

__attribute__((section(".text.func_0032D0C0")))
int func_0032D0C0(int a0)
{
	int r;
	NoOp_33E6A8(a0);
	r = func_0032D0F8(a0);
	NoOp_33E6B0();
	return r;
}

__attribute__((section(".text.func_0032E118")))
int func_0032E118(int a0) {
    int r;
    Obj33F8_NoOp_FCA0();
    r = func_0032E150(a0);
    Obj33F8_NoOp_FCA8();
    return r;
}

__attribute__((section(".text.func_0032E1F0")))
int func_0032E1F0(int a0) {
    int r;
    Obj33F8_NoOp_FCA0();
    r = func_0032E228(a0);
    Obj33F8_NoOp_FCA8();
    return r;
}

__attribute__((section(".text.func_0032E280")))
int func_0032E280(int a0) {
    int r;
    Obj33F8_NoOp_FCA0();
    r = func_0032E2B8(a0);
    Obj33F8_NoOp_FCA8();
    return r;
}

__attribute__((section(".text.func_0032E310")))
int func_0032E310(int a0) {
    int r;
    Obj33F8_NoOp_FCA0();
    r = func_0032E348(a0);
    Obj33F8_NoOp_FCA8();
    return r;
}

__attribute__((section(".text.func_003353C0")))
int func_003353C0(int a0) {
    int r;
    func_00335CD8(a0);
    r = LSC_Create(a0);
    func_00335CE0();
    return r;
}

__attribute__((section(".text.func_00335AA0")))
int func_00335AA0(LSC_OBJ *lsc) {
    int r;
    func_00335CD8((int)lsc);    /* cast: it takes an int */
    r = func_00335AD8(lsc);
    func_00335CE0();
    return r;
}

__attribute__((section(".text.func_00335B08")))
int func_00335B08(int a0) {
    int r;
    func_00335CD8(a0);
    r = func_00335B40(a0);
    func_00335CE0();
    return r;
}

__attribute__((section(".text.func_00338D58")))
int func_00338D58(int a0) {
    int r;
    Forward33B658_3389F8(a0);
    r = sjmem_GetUuid(a0);
    Forward33B670_338A10();
    return r;
}

__attribute__((section(".text.func_0033A388")))
int func_0033A388(int a0) {
    int r;
    Forward33B658_3389F8(a0);
    r = sjuni_GetUuid(a0);
    Forward33B670_338A10();
    return r;
}

__attribute__((section(".text.func_0033F0B8")))
void func_0033F0B8(void) {
    func_003A52F0(D_003EADC0, 0, 0x100);
    D_003EADB8 = 0;
    D_003EADBC = 0;
}

__attribute__((section(".text.func_00345AF8")))
int func_00345AF8(int *a0)
{
    if (SFD_Standby(a0[0xF]) != 0) {
        MWSFLIB_SetErrCode(-0x137);
        MWSFSVM_Error(D_00457E88);
        return -0x137;
    }
    return 0;
}

__attribute__((section(".text.func_00345B38")))
int func_00345B38(int *a0) {
    if (SFD_Start(a0[0xF])) {
        MWSFLIB_SetErrCode(-0x133);
        MWSFSVM_Error((const char *)&D_00457EA8);
        return -0x133;
    }
    return 0;
}

__attribute__((section(".text.adxf_CloseLdptnwHn")))
void adxf_CloseLdptnwHn(void) {
    adxf_Close(D_003EB838);
    D_003EB838 = 0;
    D_003EB834 = 0;
    D_003C529C = 0;
}

__attribute__((section(".text.SFAOAP_Create")))
int SFAOAP_Create(SftimHn *hn)
{
	int r = GetArrayElemA0C_35A1C8(hn, 6);
	if (r != 0) {
		SfCbTbl *cb = &hn->adxtRec.cbTbl;
		hn->cb = cb;
		func_0034B8C8(cb);
		r = 0;
	}
	return r;
}

__attribute__((section(".text.adxstm_Start")))
int adxstm_Start(ADXStm *stm)
{
	Obj3290_Tramp_0033E678_9028();
	adxstm_start_sub(stm);
	stm->limit = ADXSTM_NO_LIMIT;
	Obj3290_Tramp_0033E690_9040();
	return 1;
}

__attribute__((section(".text.sfmpv_ErrFn")))
int sfmpv_ErrFn(SftimHn *hn, int code)
{
    if (code >= -3) {
        if (code < -1) return;
        if (code == 0) return;
    }
    return SFLIB_SetErr(hn, code);
}

__attribute__((section(".text.adxstm_Start2")))
int adxstm_Start2(int a0, int a1)
{
    Obj3290_Tramp_0033E678_9028();
    adxstm_start_sub(a0);
    *(int *)(a0 + 0x5C) = a1;
    Obj3290_Tramp_0033E690_9040();
    return 1;
}

/* One pass of the server hook. Returns 0 at once when the server is off (D_003EC7DC is not 1) or
 * the flag at 0x58 can't be taken. Else, between the two server callbacks, it gives each of the 8
 * handles to Forward349590_349578 unless the server is prohibited, and clears the flag.
 * The result is 1 when the server is not prohibited and SFD_IsSvrWait is not 1, else 0; when it is
 * 0 the rest callback runs too, unless MWSFD_GetReqSvrBdrLib is 1.
 * mwsfsvr_ExecCbFnRestDecSvr has to be defined above: with only a prototype, 1 word differs
 * (of 62). */
__attribute__((section(".text.func_00349480")))
int func_00349480(void)
{
    MwsfsvrWork *w;
    int i;
    int busy;

    if (D_003EC7DC != 1)
        return 0;
    w = GetD003EC7E0_3452B0();
    if (Forward33BF18_348BC8(&w->svrFlg) != 1)
        return 0;
    mwsfsvr_ExecCbFnDecSvrTop();
    if (MWSFD_GetProhibitServer() != 1) {
        MwsfdHn *p;

        /* p is never 0, but retail tests it (0x3494E8). */
        for (i = 0; i < MWSFSVR_HN_NUM; i++) {
            p = &w->hn[i];
            if (p != 0)
                Forward349590_349578(p);
        }
    }
    MWSFSVR_SetMwsfdSvrFlg(0);
    /* if/else: as one && expression, 61 instructions for 62 */
    if (MWSFD_GetProhibitServer() == 1)
        busy = 0;
    else
        busy = SFD_IsSvrWait() != 1;
    mwsfsvr_ExecCbFnDecSvrEnd();
    if (busy != 1 && MWSFD_GetReqSvrBdrLib() != 1)
        mwsfsvr_ExecCbFnRestDecSvr();
    return busy;
}

/* Fill in a decoded frame, then hold it (to be decoded into again) or hand it on as ready.
 * The name is a guess. */
static __inline__ void sfmpv_CommitFrm(SftimHn *hn, SfdWork *work, MpvPicAtr *pic, SfdErr *err,
                                       MpvHandle *dec, SfdFrm *f, SfdOut *out, int x, int y)
{
    int picStruct;

    f->f48 = work->f88;
    picStruct = pic->picStruct;
    f->x = out->f28 + x + work->xOfs;
    f->y = out->f2C + y;
    if (picStruct != 3 && work->hold == 0)
        work->hold = f;
    else
        work->hold = 0;
    work->f16C = 0;
    work->f170 = 0;
    if (work->hold == 0) {
        if (hn->prm.fmt == 3 && (pic->picType == 1 || pic->picType == 2))
            SFMPVF_RefStbyFrm(f);
        else
            SFMPVF_StbyFrm(f);
        MPV_GetDctCnt(dec, &err->f08, &err->f0C);
        work->f84 = 0;
    }
    SFPLY_AddDecPic(hn, 1, pic->picType);
}

/* Decode one picture from sj into a frame. Returns the error sfmpv_ChkMpvErr reports, or 0
 * (also when no frame is free). The match depends on what stands ahead of it: this file and the
 * declarations in the headers, used here or not. Retail loads y (0x353ACC) as if the store to f48
 * (0x353AC8) could not touch it, and the compiler sees that only when memory left over from
 * earlier code is not zero. With the unkNNN char arrays of SftimWork (sftim.h) split into int and
 * float fields, 7 words differ (of 171); in a file of its own, 2. */
__attribute__((section(".text.sfmpv_DecodeFrm")))
int sfmpv_DecodeFrm(SftimHn *hn, SjObj *sj)
{
    SfdErrSlot *cnt = &hn->errSlot;
    SfdWork *work = hn->mpv.work;
    SfdErr *err = &hn->errInf;
    MpvHandle *dec = work->dec;
    MpvPicAtr *pic = &work->pic;
    SfdOut out;
    SfdFrm *frm;
    int x;
    int y;
    long t0;
    int before;
    int decRet;
    int used;
    int ret;

    if (sfmpv_SetFrmPara(hn, pic, &out, &frm) != 0)
        return 0;
    sfmpv_ReadRefErrCnt(hn, work, &x, &y);
    sfmpv_CopyPicUsrInf(frm->usr, &work->usrRec.buf[0]);
    sfmpv_SetStartTtu(hn);
    t0 = func_0035BA58();
    before = SJRBF_GetFlowCnt(sj, 0, 1);
    decRet = SFMPVP_DecodeFrmSj(dec, sj, &out, hn);
    used = SJRBF_GetFlowCnt(sj, 0, 1) - before;
    SFTMR_AddTsum(&hn->prf[pic->picType], func_0035BA58() - t0);
    cnt->f0C += out.f28;
    cnt->f10 += out.f2C;
    ret = sfmpv_ChkMpvErr(hn, decRet, used, 0xFF000F06);
    sfmpv_AddRtotSj(hn, used);
    if (ret != 0) {
        func_00355630(frm);
        return ret;
    }
    if (used > 0) {
        func_003554F8(hn, 0);
        sfmpv_SetFrmTime(hn, frm);
        sfmpv_ChangePicUd(hn, frm, sj);
        sfmpv_CommitFrm(hn, work, pic, err, dec, frm, &out, x, y);
    } else if (work->hold == 0) {
        func_00355630(frm);
    }
    return 0;
}

/* Makes a Pro Logic II encoder at the first word boundary in buf, with its two tables after it.
 * Each failure is reported to the error callback and returns 0: no buffer, fewer than 0x400
 * bytes, or tables that end past the buffer.
 * In this file because on its own 3 words differ (of 64). */
__attribute__((section(".text.pl2enc_Create")))
Pl2Enc *pl2enc_Create(char *buf, int size)
{
    Pl2Enc *enc;
    char *p;
    unsigned int rem;

    /* The library's version text, read and thrown away as in func_003404B0 (0x3405B0). */
    D_003EC420;
    if (buf == 0) {
        func_00340450((int)D_00456F18); /* cast: it takes the message's address as an int */
        return 0;
    }
    if (size < 0x400) {
        func_00340450((int)D_00456F40); /* cast: as above */
        return 0;
    }
    /* Casts of the two addresses to unsigned int: to round them up to a word. */
    rem = (unsigned int)buf & 3;
    p = buf;
    if (rem != 0)
        p = buf - rem + 4;
    enc = (Pl2Enc *)p; /* the encoder lies in the caller's bytes */
    func_003A52F0(enc, 0, sizeof(Pl2Enc));
    p = (char *)(enc + 1); /* the bytes after it */
    enc->buf = buf;
    enc->size = size;
    rem = (unsigned int)p & 3; /* cast: as above */
    if (rem != 0)
        p = p - rem + 4;
    enc->tab0 = (int *)p; /* the tables are words */
    enc->tab1 = enc->tab0 + 96;
    pl2enc_Reset(enc);
    if (p + 2 * 96 * sizeof(int) > buf + size) { /* the end of the second table */
        func_00340450((int)D_00456F68); /* cast: as above */
        return 0;
    }
    return enc;
}
