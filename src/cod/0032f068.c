/* cygnus-2.96 matched TU. */
#include "godhand/criAix.h"
#include "godhand/globals.h"
#include "godhand/sftim.h"

extern int isEffectiveVer();
extern int Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(int *);

__attribute__((section(".text.sftim_AddHnVbIn")))
void sftim_AddHnVbIn(SftimHn *hn, int time, int unit) {
    char local[0x10];
    SftimWork *tim;
    int s1;
    tim = &hn->tim;
    s1 = UTY_MulDiv(D_003EE278, time, unit);
    Thunk_func_0033B658(local);
    tim->vsync = tim->vsync + s1;
    tim->takeOffTime = tim->takeOffTime + s1;
    Thunk_func_0033B670(local);
}

__attribute__((section(".text.aixp_set_track_lnk_sw")))
void aixp_set_track_lnk_sw(AixpHn *hn, int sw) {
    int i;
    int n = func_0032F4C8(hn->dmx);

    for (i = 0; i < n; i++)
        ADXT_SetLnkSw(hn->adxt[i], sw);
}

__attribute__((section(".text.SFBUF_RingSetDlm")))
void SFBUF_RingSetDlm(SftimHn *hn, int ch, Sint8 *pos, Sint8 *end) {
    char local[0x10];
    Sint8 **conti;

    conti = hn->track[ch].buf.conti;
    Thunk_func_0033B658(local);
    conti[0] = pos;
    conti[1] = end;
    Thunk_func_0033B670(local);
}

typedef struct {
    int dummy;
    int *pVer;
} CGObj_t_DC60;

typedef struct {
    int field0;
    unsigned char byte0;
} CVerData_t_DC60;

__attribute__((section(".text.SFH_AnlyPackType")))
int SFH_AnlyPackType(CGObj_t_DC60 *a0, int *a1)
{
    CVerData_t_DC60 *s0;
    int v0;

    *a1 = -1;
    s0 = (CVerData_t_DC60 *)((char *)a0->pVer + 0x80);
    v0 = isEffectiveVer(a0);
    if (!v0) {
        return 0;
    }
    *a1 = s0->byte0;
    return 1;
}

void M2VERR_SetCode(int, int);

__attribute__((section(".text.m2v_GetBitRate")))
void m2v_GetBitRate(int *a0, int *a1) {
    int *s0 = (int *)((char *)a0 + 0x160);
    if (!Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(a0)) {
        *a1 = *(int *)((char *)s0 + 0x2D4);
        return;
    }
    M2VERR_SetCode(0, 0xFF03020D);
}
