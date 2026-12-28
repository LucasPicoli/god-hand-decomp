/* cygnus-2.96 matched TU. */
#include "godhand/Sfd.h"

#include "godhand/CriServer.h"
#include "godhand/adxbObj.h"

extern void sfadxt_ExecServerSub(void);
extern void sfbuf_InitSjUuid(void);
extern void sfmps_ExecServerSub(void);
extern void SFLIB_SetErr(void);
extern void MPS_Destroy(void);
extern void sfmpv_ExecServerSub(void);
extern void MPV_Destroy(void);
extern void SFTIM_VbIn(void);
extern void SFTIM_GetTime(void);
extern void SUD_Init(void);
extern void SUD_Finish(void);
extern void sfxzmv_InitLibWork(void);
extern void sfxzmv_MakeOrgZ32TblByDirect(void);
extern void func_00368E80(void);
extern void func_0036CCF0(void);
extern int func_0036CD18(int);
extern void sfxalp_InitLibWork(void);
extern void Forward33B568_33B658(void);
extern void Forward33B5C8_33B670(void);
extern int func_0034C2D0(void *a0, int a1, void *a2, int a3);
extern int sfbuf_RingAddSub(int a0, int a1, int a2, int a3);
extern void func_0036CD48(void *a0);
extern void SFD_SetOutVol(int a0, int a1);
extern void func_0033F130(void *a0);

__attribute__((section(".text.func_00349E30")))
void func_00349E30(void) { sfadxt_ExecServerSub(); }

__attribute__((section(".text.func_0034BA68")))
void func_0034BA68(void) { sfbuf_InitSjUuid(); }

__attribute__((section(".text.func_0034E1D8")))
void func_0034E1D8(void) { sfmps_ExecServerSub(); }

__attribute__((section(".text.func_0034FE78")))
void func_0034FE78(void) { SFLIB_SetErr(); }

__attribute__((section(".text.Tramp_MPS_Destroy_34FEE0")))
void Tramp_MPS_Destroy_34FEE0(void) { MPS_Destroy(); }

__attribute__((section(".text.func_00350700")))
void func_00350700(void) { sfmpv_ExecServerSub(); }

__attribute__((section(".text.func_00354D68")))
void func_00354D68(void) { MPV_Destroy(); }

__attribute__((section(".text.func_00357240")))
void func_00357240(void) { SFTIM_VbIn(); }

__attribute__((section(".text.func_0035AB80")))
void func_0035AB80(void) { SFTIM_GetTime(); }

__attribute__((section(".text.func_0035FE60")))
void func_0035FE60(void) { SUD_Init(); }

__attribute__((section(".text.func_0035FE78")))
void func_0035FE78(void) { SUD_Finish(); }

__attribute__((section(".text.SFXZ_Init")))
void SFXZ_Init(void) { sfxzmv_InitLibWork(); }

__attribute__((section(".text.func_00360280")))
void func_00360280(void) { sfxzmv_MakeOrgZ32TblByDirect(); }

__attribute__((section(".text.func_00368E68")))
void func_00368E68(void) { func_00368E80(); }

__attribute__((section(".text.func_0036C658")))
void func_0036C658(void) { func_0036CCF0(); }

__attribute__((section(".text.func_0036C670")))
int func_0036C670(int a0) {
    return func_0036CD18(a0);
}

__attribute__((section(".text.SFXA_Init")))
void SFXA_Init(void) { sfxalp_InitLibWork(); }

__attribute__((section(".text.func_003B9D30")))
void func_003B9D30(int ac3) {
    AC3CNV_TermSupply((char *)ac3); /* ADX_BASIC keeps the decoder as an int */
}

__attribute__((section(".text.func_003B9DB0")))
void func_003B9DB0(void) { Forward33B568_33B658(); }

__attribute__((section(".text.func_003B9DC8")))
void func_003B9DC8(void) { Forward33B5C8_33B670(); }

__attribute__((section(".text.sfadxt_GetTermSrc")))
int sfadxt_GetTermSrc(int *a0) { return SFBUF_GetTermFlg(a0, *(int *)((char *)a0 + 0x200C)); }

__attribute__((section(".text.sfadxt_GetTermDst")))
int sfadxt_GetTermDst(int *a0) { return SFBUF_GetTermFlg(a0, *(int *)((char *)a0 + 0x2010)); }

__attribute__((section(".text.func_0034C2A0")))
int func_0034C2A0(struct SftimHn *hn, int ch, SfdRbSpan *span)
{
    return func_0034C2D0(hn, ch, span, 0);
}

__attribute__((section(".text.func_0034C378")))
int func_0034C378(struct SftimHn *hn, int ch, int len, int tag)
{
    /* tag isn't read: 0x34C37C puts 0 in its register. (int): sfbuf_RingAddSub is
     * declared with an int */
    return sfbuf_RingAddSub((int)hn, ch, len, 0);
}

__attribute__((section(".text.SFBUF_RingAddRead")))
void SFBUF_RingAddRead(int a0, int a1, int a2) { sfbuf_RingAddSub(a0, a1, a2, 1); }

__attribute__((section(".text.sfmpv_GetTermDst")))
int sfmpv_GetTermDst(int *a0) { return SFBUF_GetTermFlg(a0, *(int *)((char *)a0 + 0x1FCC)); }

__attribute__((section(".text.sfmpv_GetTermSrc")))
int sfmpv_GetTermSrc(int *a0) { return SFBUF_GetTermFlg(a0, *(int *)((char *)a0 + 0x1FC8)); }

__attribute__((section(".text.func_00357490")))
int func_00357490(int a0) { return SFTRN_CallTrSetup(a0, 2); }

__attribute__((section(".text.func_003587D0")))
int func_003587D0(int a0) { return SFTRN_CallTrSetup(a0, 3); }

__attribute__((section(".text.func_0036C688")))
void func_0036C688(char *a0) { func_0036CD48(*(void **)(a0 + 0x3B4)); }

__attribute__((section(".text.func_0036CA38")))
void func_0036CA38(int *a0, int a1) { SFD_SetOutVol(*(int *)((char *)a0 + 0x3C), a1); }

__attribute__((section(".text.func_003B9D48")))
void func_003B9D48(void *a0, void *a1) { func_0033F130(a1); }
