/* cygnus-2.96 */
#include "godhand/globals.h"
#include "godhand/ADXStm.h"

extern void *func_003A52F0(void *, int, int);

__attribute__((section(".text.ADXSTM_Init")))
int ADXSTM_Init(void)
{
    int count;
    count = D_003D04B0 + 1;
    D_003D04B0 = count;
    if (count == 1)
        func_003A52F0(D_003D04D0, 0, sizeof D_003D04D0);
    return 1;
}
