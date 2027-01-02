/* cygnus-2.96 matched TU. */
#include "godhand/lsc.h"
#include "godhand/criSj.h"
#include "godhand/adxbObj.h"
#include "godhand/criCbTbl.h"
#include "godhand/adxPly.h"
#include "godhand/adxm.h"
#include "godhand/pl2enc.h"

extern int NoOp_33E6A8();
extern int NoOp_33E6B0();
extern void AIXSJD_ExecHndl();
extern void Forward33B658_3389F8(void);
extern void Forward33B670_338A10(void);
extern int isEffectiveVer();
extern void SFXZ_GetZfrmRange();
extern void sfxzmv_MakeCnvZTbl();
extern void mpvlib_InitClip0255();
extern void UTY_MemcpyDword();
extern int D_003F1AC8;
extern int *D_003F1ABC;

int Forward33E6A8_324880();
int func_00323660();
int Forward33E6B0_324898();

__attribute__((section(".text.func_00323618")))
int func_00323618(int a0, int a1) {
    int s0, s1, r;
    s0 = a0;
    s1 = a1;
    Forward33E6A8_324880();
    r = func_00323660(s0, s1);
    Forward33E6B0_324898();
    return r;
}

int Forward33E6A8_324880();
int func_00323960();
int Forward33E6B0_324898();

__attribute__((section(".text.func_00323918")))
int func_00323918(int a0, int a1) {
    int s0, s1, r;
    s0 = a0;
    s1 = a1;
    Forward33E6A8_324880();
    r = func_00323960(s0, s1);
    Forward33E6B0_324898();
    return r;
}

int Obj3290_Tramp_0033E6A8_9070();
int adxstm_Create();
int Obj3290_Tramp_0033E6B0_9088();

__attribute__((section(".text.func_00327D00")))
int func_00327D00(int a0, int a1) {
    int s0, s1, r;
    s0 = a0;
    s1 = a1;
    Obj3290_Tramp_0033E6A8_9070();
    r = adxstm_Create(s0, s1);
    Obj3290_Tramp_0033E6B0_9088();
    return r;
}

int Obj3290_Tramp_0033E6A8_9070();
int adxstm_Start2();
int Obj3290_Tramp_0033E6B0_9088();

__attribute__((section(".text.func_00328240")))
int func_00328240(int a0, int a1) {
    int s0, s1, r;
    s0 = a0;
    s1 = a1;
    Obj3290_Tramp_0033E6A8_9070();
    r = adxstm_Start2(s0, s1);
    Obj3290_Tramp_0033E6B0_9088();
    return r;
}

int Obj3290_Tramp_0033E6A8_9070();
int func_00328D30();
int Obj3290_Tramp_0033E6B0_9088();

__attribute__((section(".text.func_00328CE8")))
int func_00328CE8(int a0, int a1) {
    int s0, s1, r;
    s0 = a0;
    s1 = a1;
    Obj3290_Tramp_0033E6A8_9070();
    r = func_00328D30(s0, s1);
    Obj3290_Tramp_0033E6B0_9088();
    return r;
}

__attribute__((section(".text.func_0032A838")))
int func_0032A838(int a0, int a1) {
    int s0, s1, r;
    s0 = a0;
    s1 = a1;
    NoOp_33E6A8();
    r = adxt_GetOutPan((AdxPly *)s0, s1);
    NoOp_33E6B0();
    return r;
}

__attribute__((section(".text.func_0032B4E8")))
int func_0032B4E8(int a0, int a1) {
    int s0, s1, r;
    s0 = a0;
    s1 = a1;
    NoOp_33E6A8();
    r = adxt_DiscardSmpl(s0, s1);
    NoOp_33E6B0();
    return r;
}

__attribute__((section(".text.AIXSJD_ExecServer")))
void AIXSJD_ExecServer(void) {
    int s0, s1;
    s0 = (int)D_003D1E70;
    s1 = s0 + 0x6590;
    do {
        AIXSJD_ExecHndl((void *)s0);
        s0 = s0 + 0x1964;
    } while (s0 < s1);
}

__attribute__((section(".text.func_003355C8")))
int func_003355C8(int a0, int a1) {
    int s0, s1, r;
    s0 = a0;
    s1 = a1;
    func_00335CD8();
    /* casts: s0 is the LSC object and s1 the file name, held as ints here */
    r = Tramp_003356B0_00335610((LSC_OBJ *)s0, (char *)s1);
    func_00335CE0();
    return r;
}

__attribute__((section(".text.func_00338B90")))
int func_00338B90(int a0, int a1) {
    int s0, s1, r;
    s0 = a0;
    s1 = a1;
    Forward33B658_3389F8();
    r = sjmem_Create(s0, s1);
    Forward33B670_338A10();
    return r;
}

__attribute__((section(".text.func_0033A5D0")))
int func_0033A5D0(SjUni *sj, int id) {
    int r;

    Forward33B658_3389F8();
    r = sjuni_GetNumData(sj, id);
    Forward33B670_338A10();
    return r;
}

__attribute__((section(".text.func_00340538")))
void *func_00340538(int buf, int size) {
    int s0, s1;
    void *r;
    s0 = buf;
    s1 = size;
    Forward33B658_3403C8();
    r = pl2enc_Create((char *)s0, s1); /* buf arrives as an int */
    Forward33B670_3403E0();
    return r;
}

typedef struct { int w0; int w1; int w2; int w3; } Vec128_0034C208;

__attribute__((section(".text.SFBUF_SetUoch")))
void SFBUF_SetUoch(int a0, int a1, int a2, Vec128_0034C208 *a3) {
    int v0;
    Vec128_0034C208 *dst;
    a2 = a2 << 4;
    v0 = a1 << 3;
    v0 = v0 - a1;
    v0 = v0 << 2;
    v0 = v0 + a1;
    v0 = v0 << 2;
    a0 = a0 + v0;
    a0 = a0 + 0x1320;
    a0 = a0 + a2;
    dst = (Vec128_0034C208 *)a0;
    *dst = *a3;
}

typedef struct { int w0; int w1; int w2; int w3; } Vec128_0034C250;

__attribute__((section(".text.SFBUF_GetUoch")))
void SFBUF_GetUoch(int a0, int a1, int a2, Vec128_0034C250 *a3) {
    int v0;
    Vec128_0034C250 *src;
    a2 = a2 << 4;
    v0 = a1 << 3;
    v0 = v0 - a1;
    v0 = v0 << 2;
    v0 = v0 + a1;
    v0 = v0 << 2;
    a0 = a0 + v0;
    a0 = a0 + 0x1320;
    a0 = a0 + a2;
    src = (Vec128_0034C250 *)a0;
    *a3 = *src;
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035DE38;

typedef struct {
    unsigned char byte0;
    unsigned char byte1;
    unsigned char byte2;
    unsigned char byte3;
    int dummy2;
    int dummy3;
    int field8;
    int fieldC;
} CVerData_t_0035DE38;

__attribute__((section(".text.SFH_AnlyNumElemTot")))
int SFH_AnlyNumElemTot(CGObj_t_0035DE38 *a0, int *a1)
{
    CVerData_t_0035DE38 *s0;
    int v0;

    *a1 = 0;
    s0 = (CVerData_t_0035DE38 *)((char *)a0->pVer + 0xB0);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->byte0;
    return 1;
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035DE88;

typedef struct {
    unsigned char byte0;
    unsigned char byte1;
    unsigned char byte2;
    unsigned char byte3;
    int dummy2;
    int dummy3;
    int field8;
    int fieldC;
} CVerData_t_0035DE88;

__attribute__((section(".text.SFH_AnlyNumElemAud")))
int SFH_AnlyNumElemAud(CGObj_t_0035DE88 *a0, int *a1)
{
    CVerData_t_0035DE88 *s0;
    int v0;

    *a1 = 0;
    s0 = (CVerData_t_0035DE88 *)((char *)a0->pVer + 0xB0);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->byte1;
    return 1;
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035DED8;

typedef struct {
    unsigned char byte0;
    unsigned char byte1;
    unsigned char byte2;
    unsigned char byte3;
    int dummy2;
    int dummy3;
    int field8;
    int fieldC;
} CVerData_t_0035DED8;

__attribute__((section(".text.SFH_AnlyNumElemVid")))
int SFH_AnlyNumElemVid(CGObj_t_0035DED8 *a0, int *a1)
{
    CVerData_t_0035DED8 *s0;
    int v0;

    *a1 = 0;
    s0 = (CVerData_t_0035DED8 *)((char *)a0->pVer + 0xB0);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->byte2;
    return 1;
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035DF28;

typedef struct {
    unsigned char byte0;
    unsigned char byte1;
    unsigned char byte2;
    unsigned char byte3;
    int dummy2;
    int dummy3;
    int field8;
    int fieldC;
} CVerData_t_0035DF28;

__attribute__((section(".text.SFH_AnlyNumElemPrv")))
int SFH_AnlyNumElemPrv(CGObj_t_0035DF28 *a0, int *a1)
{
    CVerData_t_0035DF28 *s0;
    int v0;

    *a1 = 0;
    s0 = (CVerData_t_0035DF28 *)((char *)a0->pVer + 0xB0);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->byte3;
    return 1;
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035DFE0;

typedef struct {
    unsigned char byte0;
    unsigned char byte1;
    unsigned char byte2;
    unsigned char byte3;
    int field4;
    int field8;
    int fieldC;
} CVerData_t_0035DFE0;

__attribute__((section(".text.SFH_AnlyMaxPlyLenAud")))
int SFH_AnlyMaxPlyLenAud(CGObj_t_0035DFE0 *a0, int *a1)
{
    CVerData_t_0035DFE0 *s0;
    int v0;

    *a1 = 0;
    s0 = (CVerData_t_0035DFE0 *)((char *)a0->pVer + 0xB0);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->field8;
    return 1;
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_0035E030;

typedef struct {
    unsigned char byte0;
    unsigned char byte1;
    unsigned char byte2;
    unsigned char byte3;
    int field4;
    int field8;
    int fieldC;
} CVerData_t_0035E030;

__attribute__((section(".text.SFH_AnlyMaxPlyLenVid")))
int SFH_AnlyMaxPlyLenVid(CGObj_t_0035E030 *a0, int *a1)
{
    CVerData_t_0035E030 *s0;
    int v0;

    *a1 = 0;
    s0 = (CVerData_t_0035E030 *)((char *)a0->pVer + 0xB0);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->fieldC;
    return 1;
}

__attribute__((section(".text.SFXZ_MakeCnvZTbl")))
void SFXZ_MakeCnvZTbl(int a0, int a1, int a2) {
    int sp0;
    int sp4;
    int s0;
    int s1;

    s1 = a2;
    SFXZ_GetZfrmRange(a0, a1, &sp0, &sp4);
    s0 = a0;
    sfxzmv_MakeCnvZTbl(s0, sp0, sp4, s1);
}

__attribute__((section(".text.mpvlib_InitClip")))
void mpvlib_InitClip(int a0) {
    int s0;

    mpvlib_InitClip0255(a0);
    s0 = a0;
    if (s0) {
        UTY_MemcpyDword(s0, &D_003F1AC8, 0x100);
        D_003F1ABC = (int *)(s0 + 0x180);
    }
}
