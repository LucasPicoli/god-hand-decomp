#include "godhand/criSj.h"
#include "godhand/sftim.h"

extern int ReturnK_003EE2BC_00358A38_358A38(void);
extern int func_0034B270(void *adxt);
extern int SFADXT_Stop(SftimHn *hn);
extern int Obj0000_Set_D_003EE2C0_34B290(void *adxt);
extern void UTY_FinishTmr(void);

__attribute__((section(".text.SFADXT_Destroy")))
int SFADXT_Destroy(SftimHn *hn)
{
    SfdAdxt *ax = (SfdAdxt *)hn->aud.adxt;
    void *adxt = ax->adxt;
    SjObj *sj = ax->sj;
    int ret;

    if (adxt == 0) {
        return 0;
    }
    D_00760D90 = ax->para;
    if (ReturnK_003EE2BC_00358A38_358A38() != 1) {
        ret = func_0034B270(adxt);
    } else {
        SFADXT_Stop(hn);
        ret = Obj0000_Set_D_003EE2C0_34B290(adxt);
    }
    sj->vt->destroy(sj);
    UTY_FinishTmr();
    return ret;
}
