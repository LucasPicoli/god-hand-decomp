#include "godhand/criAix.h"


__attribute__((section(".text.aixp_create_track")))
int aixp_create_track(AixpHn *hn, char *work, int size)
{
    char *cur;
    int rest, unit, i;

    /* casts: the address rounded up to 64 */
    cur = (char *)(((int)work + 0x3F) & ~0x3F);
    rest = size - (cur - work);
    if (hn->mode == 1)
        unit = 0x85C0;
    else
        unit = (hn->maxnch * 0x40C0 + 0x7F) & ~0x3F;
    for (i = 0; i < hn->ntrk; i++) {
        char *a = cur;
        rest -= unit;
        cur += unit;
        if (rest < 0)
            return -1;
        if (hn->mode == 1) {
            if ((hn->adxt[i] = func_003297A8(a, unit)) == 0)
                return -1;
        } else {
            if ((hn->adxt[i] = func_00329438(hn->maxnch, a, unit)) == 0)
                return -1;
        }
    }
    return 0;
}
