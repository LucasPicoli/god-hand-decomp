/* cygnus-2.96 matched TU. */

#include "godhand/sftim.h"

extern int WaitSema(int sid);
extern int SignalSema(int sid);
extern int DeleteSema(int sid);
extern void func_00355880(unsigned int chcr);   /* setD4_CHCR */

#define D4_CHCR (*(volatile unsigned int *) 0x1000B400)
#define D4_MADR (*(volatile unsigned int *) 0x1000B410)
#define D4_QWC  (*(volatile unsigned int *) 0x1000B420)
#define D4_TADR (*(volatile unsigned int *) 0x1000B430)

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
