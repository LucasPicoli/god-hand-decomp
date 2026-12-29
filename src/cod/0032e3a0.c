#include "godhand/globals.h"
#include "godhand/criAix.h"

extern void Obj33F8_Tramp_0033F130_FCB0(char *);
extern int AIXSJD_GetSfreq(void *, int);
extern int AIXSJD_GetNumChan(void *, int);

__attribute__((section(".text.AIXP_GetByteRate")))
int AIXP_GetByteRate(AixpHn *hn)
{
    AixDmx *d;
    int i;
    int n;
    int total;

    if (hn == 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452E58);
        return -1;
    }
    if (hn->stat >= AIXP_STAT_PREP && hn->stat <= AIXP_STAT_PLAYEND) {
        d = hn->dmx;
        total = 0;
        n = func_0032F4C8(d);
        for (i = 0; i < n; i++) {
            total += AIXSJD_GetSfreq(d, i) * AIXSJD_GetNumChan(d, i) * 18 / 32;
        }
        return total;
    }
    return 0;
}
