#include "godhand/scrollLayer.h"

typedef struct { int v[5]; } LayerOrder;

typedef struct {
    char pad0[0x3A0];
    int layers[14];
    unsigned char sel;
    char pad3D9[0x3E8 - 0x3D9];
    unsigned short flags;
} LayerScreen;

extern LayerOrder D_0042BAF0;

__attribute__((section(".text.func_001E6ED8")))
void func_001E6ED8(LayerScreen *s, int a1, int a2)
{
    LayerOrder order = D_0042BAF0;
    int i;
    int j;

    s->flags = s->sel << 11;
    if (a2) s->flags |= 0x8000;
    if (a1) {
        s->flags |= 0x4000;
        for (j = 0; j < 5; j++)
            displayScrollLayer(s->layers[order.v[j]], j == s->sel);
        return;
    }
    for (i = 0; i < 5; i++)
        displayScrollLayer(s->layers[order.v[i]], 0);
}
