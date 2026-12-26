/* cygnus-2.96 matched TU. */
#include "godhand/adxPd.h"

extern void ADX_GetCoefficient(int a, int b, short *c, short *d);

__attribute__((section(".text.ADXPD_Create")))
AdxDec *ADXPD_Create(void)
{
    int i;
    AdxDec *e;
    for (i = 0; i < ADXPD_NUM; i++) if (D_003EB858[i].used == 0) break;
    if (i == ADXPD_NUM) return 0;
    e = &D_003EB858[i];
    func_003A52F0(e, 0, sizeof(*e));
    e->used = 1;
    e->id = i;
    e->unk08 = 0;
    e->stat = ADXPD_STAT_FREE;
    ADX_GetCoefficient(500, 0xAC44, &e->coef0, &e->coef1);
    func_003A52F0(e->dlyL, 0, sizeof(e->dlyL) + sizeof(e->dlyR));
    return e;
}
