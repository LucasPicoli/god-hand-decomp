/* cygnus-2.96 matched TU. */

#include "godhand/sftim.h"

extern int WaitSema(int sid);
extern int SignalSema(int sid);

__attribute__((section(".text.viBufEndPut")))
void viBufEndPut(ViBuf *b, int n)
{
    WaitSema(b->sema);
    b->wr += n;
    b->total = n + b->total;
    SignalSema(b->sema);
}
