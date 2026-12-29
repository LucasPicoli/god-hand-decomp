#include "godhand/adxsjd.h"

__attribute__((section(".text.func_003276A8")))
void func_003276A8(void)
{
    int i;
    for (i = 0; i < ADXSJD_SLOTS; i++)
        if (D_003CF9F0[i].used == 1) ADXSJD_ExecHndl(&D_003CF9F0[i]);
}
