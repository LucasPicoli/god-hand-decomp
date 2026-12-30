/* sn-2.95.3-136 matched TU. */
#include "godhand/scrTex.h"
#include "godhand/gsPacket.h"

#define SCRTEX_PSM(psm)  ((long)(psm) << 20)    /* TEX0 pixel format */

/* Reset a slot to an empty picture of the given size; returns TEX0's TW for that width. The
 * size is passed by address, our guess: retail stores unk20 before it loads the width and height
 * for the next slot (0x30CF84, 0x30CF98, 0x30CFA0). */
static __inline__ int ScrTex_init(ScrTex *t, const int *w, const int *h)
{
    int tw;

    t->used = 1;
    t->kind = SCRTEX_KIND_NONE;
    t->flag = 0;
    t->w = *w;
    t->h = *h;
    t->unk08 = 0;
    tw = func_00309D40(*w);
    t->unk20 = 0;
    return tw;
}

/* Fill the five screen-sized texture slots. */
__attribute__((section(".text.func_0030CF10")))
void func_0030CF10(void)
{
    ScrTex *t = D_00752780;
    int tw;

    tw = ScrTex_init(t, &D_003C1180, &D_003C118C);
    t->tex0 = GS_TEX0_TBW(D_003C1180) | GS_TEX0_TW(tw) | SCRTEX_TEX0_A;
    t++;
    tw = ScrTex_init(t, &D_003C1180, &D_003C118C);
    t->tex0 = 0xE00 | GS_TEX0_TBW(D_003C1180) | GS_TEX0_TW(tw) | SCRTEX_TEX0_A;
    t++;
    tw = ScrTex_init(t, &D_003C1180, &D_003C118C);
    t->tex0 = 0x1F00 | GS_TEX0_TBW(D_003C1180) | SCRTEX_PSM(0xA) | GS_TEX0_TW(tw) | SCRTEX_TEX0_B;
    t++;
    tw = ScrTex_init(t, &D_003C1180, &D_003C118C);
    t->tex0 = D_003C11AC | GS_TEX0_TBW(D_003C1180) | GS_TEX0_TW(tw) | SCRTEX_TEX0_A;
    t++;
    tw = ScrTex_init(t, &D_003C1180, &D_003C118C);
    t->tex0 = 0x1B00 | GS_TEX0_TBW(D_003C1180) | GS_TEX0_TW(tw) | SCRTEX_TEX0_A;
}
