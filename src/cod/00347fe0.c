#include "godhand/mwsfd.h"

void RestartSingleLoop(MwsfdHn *mw);
int func_00348098(MwsfdHn *mw);

__attribute__((section(".text.RestartSingleLoop")))
void RestartSingleLoop(MwsfdHn *mw)
{
    int time, tunit;
    unsigned int mode;

    func_00346968(mw, &time, &tunit);
    mode = mw->lpMode;
    mw->lpRestart = 1;
    switch (mode) {
    case 1:
        mwPlyStartFnameLp(mw, mw->fname);
        break;
    case 2:
        mwPlyStartAfsLp(mw, mw->lpPatid, mw->lpFid);
        break;
    case 3:
        mwPlyStartFnameRangeLp(mw, mw->fname, mw->lpOfst, mw->lpNsct);
        break;
    }
    mw->lpRestart = 0;
    mw->lpCount++;
}

