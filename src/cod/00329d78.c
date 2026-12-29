/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/newlibString.h"
#include "godhand/criAix.h"

extern void func_00338A48(void *a0, void *a1);
extern int D_00455920, D_00455950;
extern void func_00339458(void *a0, void *a1);
extern int D_00455A80, D_00455AB0;
extern void func_0033A048(void *a0, void *a1);
extern int D_00455BD8, D_00455C08;

/* MATCH via cygnus-2.96 +drop-freorder. */





__attribute__((section(".text.func_0032DFC0")))
void func_0032DFC0(AixpHn *hn, int start, int n)
{
    if (hn == 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452C98);
        return;
    }
    Obj33F8_Tramp_0033B658_FC70();
    hn->loopStart = start;
    hn->loopEnd = start + n;
    Obj33F8_Tramp_0033B670_FC88();
}

/* MATCH via cygnus-2.96 +drop-freorder. */




__attribute__((section(".text.func_00338CD0")))
void func_00338CD0(int *a0)
{
    if (a0 == 0) {
        func_00338A48(&D_00455910, &D_00455920);
        return;
    }
    if (a0[1] == 0) {
        func_00338A48(&D_00455940, &D_00455950);
        return;
    }
    func_003A52F0(a0, 0, 0x24);
    a0[1] = 0;
}

/* MATCH via cygnus-2.96 +drop-freorder. */




__attribute__((section(".text.func_003396F8")))
void func_003396F8(int *a0)
{
    if (a0 == 0) {
        func_00339458(&D_00455A70, &D_00455A80);
        return;
    }
    if (a0[1] == 0) {
        func_00339458(&D_00455AA0, &D_00455AB0);
        return;
    }
    func_003A52F0(a0, 0, 0x40);
    a0[1] = 0;
}

/* MATCH via cygnus-2.96 +drop-freorder. */




__attribute__((section(".text.sjuni_Destroy")))
void sjuni_Destroy(char *a0)
{
    if (a0 == 0) {
        func_0033A048(&D_00455BC8, &D_00455BD8);
        return;
    }
    if (a0[4] == 0) {
        func_0033A048(&D_00455BF8, &D_00455C08);
        return;
    }
    func_003A52F0(a0, 0, 0x30);
    a0[4] = 0;
}

/* MATCH via cygnus-2.96 +drop-freorder. */








__attribute__((section(".text.adxt_StartSj")))
void adxt_StartSj(AdxPly *adxt, SjObj *sj)
{
    if (adxt == 0 || sj == 0) {
        func_0033F130(D_00452038);
        return;
    }
    adxt_Stop(adxt);
    Forward33B658_33E678();
    adxt->pmode = ADXT_PMODE_SJ;
    adxt_start_sj(adxt, sj);
    adxt_SetLnkSw(adxt, 1);
    Forward33B670_33E690();
}
