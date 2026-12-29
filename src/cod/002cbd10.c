#include "godhand/cSnd.h"
__attribute__((section(".text.func_002CBD10")))
int func_002CBD10(cSnd *self, short id, short code, int key, short lo, short hi, int n)
{
    int idx = self->recentPos;
    int i = 0;
    short v;

    do {
        if (idx <= -1)
            idx += 16;
        if (key == 0 || key == self->recent[idx].key) {
            if (id == self->recent[idx].a) {
                v = self->recent[idx].b;
                if (code == v)
                    return 1;
                if (v >= lo && hi >= v && --n == -1)
                    break;
            }
        }
        i++;
    } while (idx--, i < 16);
    return 0;
}
