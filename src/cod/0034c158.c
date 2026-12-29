/* cygnus-2.96 matched TU. */

/* cygnus-2.96 */

#include "godhand/sfbufCnt.h"

extern void Thunk_func_0033B658(void *cs);
extern void Thunk_func_0033B670(void *cs);
extern void func_0034C1F8(void *conti);
extern void func_003592D0(void *que);

__attribute__((section(".text.sfbuf_SetSupSj")))
void sfbuf_SetSupSj(SfdBufCh *d, SupInfo *q, int *e, int flag)
{
    int cs[4];

    Thunk_func_0033B658(cs);
    e[1] = flag;
    d->sup = *q;
    func_0034C1F8(d->conti);
    d->wtot = 0;
    d->rtotSj = 0;
    func_003592D0(&d->ptsQue);
    Thunk_func_0033B670(cs);
}
