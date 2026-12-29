#include "godhand/criAix.h"
#include "godhand/adxf.h"
#include "godhand/globals.h"

__attribute__((section(".text.AIXP_StartAfs")))
void AIXP_StartAfs(AixpHn *hn, int ptid, int flid)
{
    void *dir;
    int ofst;
    int nsct;

    if (hn == 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452AA8);
        return;
    }
    AIXP_Stop(hn);
    Obj33F8_Tramp_0033B658_FC70();
    if (ADXF_GetFnameRangeEx(ptid, flid, D_00755C40, &dir, &ofst, &nsct) == 0) {
        hn->fname = func_003247D0(ptid);
        hn->sj = hn->sjDefault;
        hn->dir = dir;
        hn->fileOfst = ofst;
        hn->fileNsct = nsct;
        func_0032F4B0(hn->dmx, hn->sj);
        hn->source = 1;
        hn->unk1B2 = 1;
        hn->stat = AIXP_STAT_PREP;
    }
    Obj33F8_Tramp_0033B670_FC88();
}
