/* cygnus-2.96 matched TU. */

#include "godhand/criAix.h"
#include "godhand/criFs.h"
#include "godhand/globals.h"
#include "godhand/mwsfsvr.h"

extern void func_00357240(void);
extern char *D_00766D38;
extern int mpvlib_ChkFatal(void);
extern void func_0036BF50(void);
extern void mpvlib_InitWork(int a0, int a1);
extern void func_00369E60();
extern void func_0036A378(void);
extern void mpvlib_InitClip(int a0);
extern void mpvlib_InitObjTbl(void);
extern void func_0036C0A8(void);
extern void MPVM2V_Init(void);
extern void func_003276A8(void);
extern void func_0032CFC8(AdxPly *adxt);
extern void Obj3260_Tramp_00338638_D390(void);
extern volatile int D_00451AC0;

/* Drop one nesting level; at zero, write the saved control word (bit 0xC00 toggled) to the register picked by D_003EEA7C unless the low bits say 0x82. Never leaves the count negative. */
__attribute__((section(".text.UTY_FinishTmr")))
void UTY_FinishTmr(void)
{
    D_003EEA78--;
    if (D_003EEA78 == 0 && D_003EEA7C != -1 && (D_003EEA80 & 0xC7) != 0x82)
        *D_0045A260[D_003EEA7C] = D_003EEA80 ^ 0xC00;
    if (D_003EEA78 < 0)
        D_003EEA78 = 0;
}

/* Count the call; with the server active and its work item taken, run the shutdown hook and clear the item's word. */
__attribute__((section(".text.MwsfdSvr_leaveServer")))
void MwsfdSvr_leaveServer(void)
{
    int mode;
    int *work;
    int r;

    D_003EE098++;
    D_003EE09C++;
    mode = D_003EC7DC;
    if (mode == 1) {
        work = &GetD003EC7E0_3452B0()->unk5C;
        r = Forward33BF18_348BC8(work);
        if (r == mode) {
            if (D_003EC7DC == r)
                func_00357240();
            *work = 0;
        }
    }
}

/* Initialise the M2V decoder: check the library magic, run the setup steps and clear the work area; returns 0, or the magic check's code when it is the benign one. */
__attribute__((section(".text.M2vDec_init")))
int M2vDec_init(int a0, int a1)
{
    int r;
    char *work;

    D_00766CE0 = (int)D_0045A3D0;
    r = mpvlib_ChkFatal();
    if (r != 0) {
        if (r != (int)0xFF03FF05) {
            while (1) {
            }
        }
        return r;
    }
    func_0036BF50();
    mpvlib_InitWork(a0, (int)func_0036BF58((void *)a1));
    work = D_00766D38;
    func_00369E60();
    func_0036A378();
    mpvlib_InitClip((int)work + 0x17E0);
    mpvlib_InitObjTbl();
    func_0036C0A8();
    MPVM2V_Init();
    return 0;
}

/* Run one pass of the stream manager's start-up unless one is already running: step its state 1, 2, 3, back to 0, refreshing each active entry. */
__attribute__((section(".text.adxt_ExecServer")))
void adxt_ExecServer(void)
{
    AdxPly *adxt;
    int i;
    int active;

    Forward33B658_33E678();
    if (D_003D140C != 0) {
        Forward33B670_33E690();
        return;
    }
    D_003D140C = 1;
    Forward33B670_33E690();
    Forward33B658_33E678();
    func_003276A8();
    D_003D140C = 2;
    active = 1;
    adxt = D_003C7420;
    for (i = ADXPLY_NUM - 1; i >= 0; i--) {
        if (adxt->used == active)
            func_0032CFC8(adxt);
        adxt++;
    }
    D_003D140C = 3;
    Obj3260_Tramp_00338638_D390();
    if (D_003D1414 < 0x33)
        Obj3260_Tramp_00338638_D390();
    D_003D140C = 0;
    Forward33B670_33E690();
}

/* Start an AIX player on nsct sectors from ofst of a named file; report and leave on a null handle
 * or name or a bad range. */
__attribute__((section(".text.MwPly_openByName")))
void MwPly_openByName(AixpHn *hn, char *file, void *dir, int ofst, int nsct)
{
    (void)D_00451AC0;   /* dead volatile read, retail has the lw */

    if (hn == 0 || file == 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452A20);
        return;
    }
    if (ofst < 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452A48);
        return;
    }
    if (nsct <= 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452A78);
        return;
    }
    AIXP_Stop(hn);
    Obj33F8_Tramp_0033B658_FC70();
    func_003A57C4(hn->fnameBuf, file);
    hn->fname = hn->fnameBuf;
    hn->dir = dir;
    hn->fileOfst = ofst;
    hn->fileNsct = nsct;
    hn->sj = hn->sjDefault;
    func_0032F4B0(hn->dmx, hn->sj);
    hn->source = 0;
    hn->unk1B2 = 1;
    hn->stat = AIXP_STAT_PREP;
    Obj33F8_Tramp_0033B670_FC88();
}
