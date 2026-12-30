#include "godhand/scrollLayer.h"
#include "godhand/Slot2.h"

extern MarkTbl D_0042BAF0;

__attribute__((section(".text.func_001E6ED8")))
void func_001E6ED8(Slot2 *s, int a1, int a2)
{
    MarkTbl order = D_0042BAF0;
    int i;
    int j;

    s->markFlag[4] = s->pattern << 11;
    if (a2) s->markFlag[4] |= 0x8000;
    if (a1) {
        s->markFlag[4] |= 0x4000;
        for (j = 0; j < 5; j++)
            displayScrollLayer(s->layerId[order.w[j]], j == s->pattern);
        return;
    }
    for (i = 0; i < 5; i++)
        displayScrollLayer(s->layerId[order.w[i]], 0);
}
