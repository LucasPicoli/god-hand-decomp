/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/criSj.h"

extern SjMem D_003E3AD0[0x20];
extern void sjmem_Reset(SjMem *e);

__attribute__((section(".text.sjmem_Create")))
SjMem *sjmem_Create(int a, int b)
{
    int i;
    SjMem *e;
    for (i = 0; i < 0x20; i++) if (D_003E3AD0[i].used == 0) break;
    if (i == 0x20) return 0;
    e = &D_003E3AD0[i];
    e->used = 1;
    e->vtbl = D_003E3A98;
    e->base = (Sint8 *)a;    /* cast: the buffer address comes in as an int */
    e->size = b;
    e->uuid = D_004558F0;
    e->cb = (void *)Forward340AE8_338A28;
    e->cbobj = e;
    sjmem_Reset(e);
    return e;
}
