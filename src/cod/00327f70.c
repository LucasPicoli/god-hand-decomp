/* cygnus-2.96 matched TU. */
#include "godhand/criAix.h"
#include "godhand/Obj3290Pool.h"

extern void func_0033F590(void);
extern void Obj33F8_Tramp_0033B658_FC70(void);
extern int Obj33F8_Tramp_0033B670_FC88(void);

/* MATCH via cygnus-2.96. */



__attribute__((section(".text.adxstm_BindFile")))
void adxstm_BindFile(ADXStm *stm, char *fname, void *dir, int ofst, int nsct)
{
    ADXSTM_BindFileNw(stm, fname, dir, ofst, nsct);
    do {
        func_0033F590();
    } while (stm->openReq != 0);
}

/* MATCH via cygnus-2.96. */




__attribute__((section(".text.adxstm_ReleaseFileNw")))
void adxstm_ReleaseFileNw(ADXStm *stm)
{
    char v;
    ADXSTM_StopNw(stm);
    Obj3290_Tramp_0033E678_9028();
    v = stm->opened;
    if (v == 1) {
        stm->closeReq = v;
    }
    stm->openReq = 0;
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
