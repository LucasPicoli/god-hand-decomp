/* cygnus-2.96 matched TU. */
#include "godhand/criAix.h"
#include "godhand/Obj3290Pool.h"

extern void ADXSTM_BindFileNw(void *a0);
extern void func_0033F590(void);
extern void ADXSTM_StopNw(void *a0);
extern void Obj33F8_Tramp_0033B658_FC70(void);
extern int Obj33F8_Tramp_0033B670_FC88(void);

/* MATCH via cygnus-2.96. */



__attribute__((section(".text.adxstm_BindFile")))
void adxstm_BindFile(void *a0)
{
    ADXSTM_BindFileNw(a0);
    do {
        func_0033F590();
    } while (*((signed char *)a0 + 0x45) != 0);
}

/* MATCH via cygnus-2.96. */




__attribute__((section(".text.adxstm_ReleaseFileNw")))
void adxstm_ReleaseFileNw(char *a0)
{
    char v;
    ADXSTM_StopNw(a0);
    Obj3290_Tramp_0033E678_9028();
    v = a0[0x49];
    if (v == 1) {
        a0[0x46] = v;
    }
    a0[0x45] = 0;
    Obj3290_Tramp_0033E690_9040();
}

/* MATCH via cygnus-2.96. */



__attribute__((section(".text.AIXSJD_Start")))
int AIXSJD_Start(AixDmx *dmx)
{
    Obj33F8_Tramp_0033B658_FC70();
    dmx->unk10 = 0;
    dmx->total = 0;
    dmx->unk0C = 0;
    dmx->stat = 1;
    return Obj33F8_Tramp_0033B670_FC88();
}
