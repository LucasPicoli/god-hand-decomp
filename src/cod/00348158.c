/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"
#include "godhand/mwsfd.h"

extern void sfmps_SetOption(void *a0);
extern void sfmps_ProcPrep(void *a0);
extern void mwPlyReleaseLp(MwsfdHn *mw);
extern void SFPLY_MeasureFps(SftimHn *hn);
extern int Obj34D8_SetGlobalEE0B8_IfField48(SftimHn *hn);

/* MATCH via cygnus-2.96 +drop-freorder. */




__attribute__((section(".text.sfmps_ExecServerSub")))
int sfmps_ExecServerSub(SftimHn *hn) {
    int r;
    if (sfmps_GetTermDst(hn) == 1)
        return 0;
    sfmps_SetOption(hn);
    r = sfmps_DecodeSomeUnit(hn);
    if (hn->stat == 2)
        sfmps_ProcPrep(hn);
    return r;
}

/* MATCH via cygnus-2.96 +drop-freorder. */


__attribute__((section(".text.CheckReleasLpTiming")))
void CheckReleasLpTiming(MwsfdHn *mw) {
    int time, unit;
    func_00346968(mw, &time, &unit);
    if (time / unit < mw->lpTime / 1000)
        return;
    if (mw->lpStat != 2)
        return;
    mwPlyReleaseLp(mw);
    mw->lpStat = 3;
}

/* MATCH via cygnus-2.96 +drop-freorder. */






__attribute__((section(".text.sfply_ChkFin")))
int sfply_ChkFin(SftimHn *hn)
{
    if (sfply_IsEtime(hn) != 0 ||
        sfply_IsEtrg(hn) != 0 ||
        sfply_IsStagnant(hn) != 0 ||
        sfply_IsPlayTimeAutoStop(hn) != 0 ||
        hn->stop != 0) {
        return sfply_Fin(hn);
    }
    return 0;
}

/* MATCH via cygnus-2.96 +drop-freorder. */



__attribute__((section(".text.sfply_Fin")))
int sfply_Fin(SftimHn *hn)
{
    int v0 = sfply_TrStop(hn);
    if (v0 != 0) return v0;
    hn->phase = 6;
    SFPLY_MeasureFps(hn);
    return 0;
}

/* MATCH via cygnus-2.96 +drop-freorder. */






__attribute__((section(".text.SFD_Start")))
int SFD_Start(SftimHn *hn)
{
    int r;
    if (Obj34D8_SetGlobalEE0B8_IfField48(hn) != 0)
        return SFLIB_SetErr(0, 0xFF000132);
    if (GetArrayElemA0C_35A1C8(hn, 0x2F) == 1)
        r = SFPL2_Standby(hn);
    else
        r = sfply_Start(hn);
    hn->dirty = 1;
    return r;
}
