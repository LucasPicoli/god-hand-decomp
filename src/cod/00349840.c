#include "godhand/globals.h"
#include "godhand/mwsfsvr.h"
extern void mwPlyExecInfiniteLoopHandle(void *p);

__attribute__((section(".text.mwPlyExecInfiniteLoopServer")))
void mwPlyExecInfiniteLoopServer(void)
{
    MwsfsvrWork *w;
    int r;
    MwsfdHn *p;
    int i;

    if (D_003EC7DC == 1) {
        w = GetD003EC7E0_3452B0();
        r = Forward33BF18_348BC8(&w->svrFlg);
        if (r == 1) {
            if (MWSFD_GetProhibitServer() != r) {
                for (p = w->hn, i = MWSFSVR_HN_NUM - 1; i >= 0; i--) {
                    if (p != 0) {
                        mwPlyExecInfiniteLoopHandle(p);
                    }
                    p++;
                }
            }
            MWSFSVR_SetMwsfdSvrFlg(0);
        }
    }
}
