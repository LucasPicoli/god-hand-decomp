/* cygnus-2.96 matched TU. */
#include "godhand/eeRegs.h"

#include "godhand/sftim.h"

extern int WaitSema(int sid);
extern int SignalSema(int sid);
extern int DeleteSema(int sid);
extern void func_00355880(unsigned int chcr);   /* setD4_CHCR */

__attribute__((section(".text.viBufDelete")))
int viBufDelete(ViBuf *b)
{
    func_00355880(5);
    D4_QWC = 0;
    D4_MADR = 0;
    D4_TADR = 0;
    DeleteSema(b->sema);
    return 1;
}
