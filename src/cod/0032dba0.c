/* cygnus-2.96: AIXP_Stop, stops an AIX player: halts the tracks and the file stream, and under the
 * lock releases a joint it plays from. */
#include "godhand/criAix.h"
#include "godhand/globals.h"

__attribute__((section(".text.AIXP_Stop")))
void AIXP_Stop(AixpHn *hn)
{
    SjObj *sj;

    if (hn == 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452B20);
        return;
    }
    aixp_stop_track(hn);
    if (hn->stm != 0)
        ADXSTM_StopNw(hn->stm);
    Obj33F8_Tramp_0033B658_FC70();
    if (hn->dmx != 0)
        func_0032F4A8(hn->dmx);
    if (hn->source == 2) {
        sj = hn->sj;
        hn->sj = 0;
        if (sj != 0)
            sj->vt->destroy(sj);
    }
    hn->sj = 0;
    hn->stat = 0;
    hn->unk1AC = 0;
    Obj33F8_Tramp_0033B670_FC88();
}
