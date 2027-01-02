/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/adxmThread.h"

extern void ADXM_ExecSvrAll(void);
extern void Forward33BC48_33BD90(void);
extern void Forward33BC48_33BDC0(void);

__attribute__((section(".text.ADXMNG_CallMainServerFunctions")))
int ADXMNG_CallMainServerFunctions(void) {
    int r = adxmng_DecideFramework(D_003EB848);
    int lo = r < 2;
    if (r == 1) goto a1;
    if (lo) goto out;
    if (r == 2) goto a2;
    if (r == 3) goto a3;
    do { } while (0);
    goto out;
a1:
    ADXM_ExecSvrAll();
    do { } while (0);
    goto out;
a2:
    Forward33BC48_33BD90();
    do { } while (0);
    goto out;
a3:
    Forward33BC48_33BDA8();
    Forward33BC48_33BDC0();
out:
    return 0;
}
