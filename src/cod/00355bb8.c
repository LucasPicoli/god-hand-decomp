/* cygnus-2.96 matched TU. */

#include "godhand/sftim.h"
#include "godhand/eeKernel.h"

__attribute__((section(".text.viBufEndPut")))
void viBufEndPut(ViBuf *b, int n)
{
    WaitSema(b->sema);
    b->wr += n;
    b->total = n + b->total;
    SignalSema(b->sema);
}
