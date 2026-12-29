#include "godhand/criAix.h"
#include "godhand/globals.h"
#include "godhand/newlibString.h"

__attribute__((section(".text.AIXP_Destroy")))
void AIXP_Destroy(AixpHn *hn)
{
    ADXStm *stm;
    int i;
    SjObj *sj;
    AixDmx *dmx;

    if (hn == 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_004529F8);
        return;
    }
    AIXP_Stop(hn);
    stm = hn->stm;
    if (stm != 0) {
        hn->stm = 0;
        ADXSTM_EntryEosFunc(stm, 0, 0);
        ADXSTM_Destroy(stm);
    }
    if (hn->adxt[0] != 0)
        aixp_destroy_track(hn);
    Obj33F8_Tramp_0033B658_FC70();
    for (i = 0; i < hn->ntrk; i++) {
        if (hn->trkSj[i] != 0) {
            SjObj *t = hn->trkSj[i];
            hn->trkSj[i] = 0;
            t->vt->destroy(t);
        }
    }
    sj = hn->sjDefault;
    if (sj != 0) {
        hn->sjDefault = 0;
        sj->vt->destroy(sj);
    }
    dmx = hn->dmx;
    if (dmx != 0) {
        hn->dmx = 0;
        func_0032F428(dmx);
    }
    func_003A52F0(hn, 0, sizeof(AixpHn));
    hn->used = 0;
    Obj33F8_Tramp_0033B670_FC88();
}
