/* sn-2.95.3-136 matched TU. */

#include "godhand/cScrSpriteDraw.h"
#include "godhand/drawPrim.h"
#include "godhand/gpPoly.h"
#include "godhand/vu0.h"

typedef struct Vtx {
    float x;
    float y;
    float z;
    float w;
} Vtx;





__attribute__((section(".text.func_00160D50")))
void func_00160D50(void *arg) {
    char ctx[0x50];
    Vtx vt[4];
    char *self = (char *)arg;
    char *q;
    Vtx *p0;
    Vtx *p1;
    Vtx *p2;
    Vtx *p3;
    GpPolyG4Pkt *r;               /* Gp_draw_poly4's packet starts the same way */
    int i;

    *(int *)ctx = 1;

    q = (char *)vt;
    i = 3;
    for (; i != -1; i--) {
        VU0_SQC2_VF0(q, 0x0);
        q += 0x10;
    }

    p0 = &vt[0];
    p1 = &vt[1];
    p2 = &vt[2];
    p3 = &vt[3];

    vt[0].x = -1.0f;
    p0->y = -1.0f;
    vt[0].z = 0.0f;
    p0->w = 1.0f;
    vt[1].x = 513.0f;
    p1->y = -1.0f;
    vt[1].z = 0.0f;
    p1->w = 1.0f;
    vt[2].x = -1.0f;
    p2->y = 449.0f;
    vt[2].z = 0.0f;
    p2->w = 1.0f;
    vt[3].x = 513.0f;
    p3->y = 449.0f;
    vt[3].z = 0.0f;
    p3->w = 1.0f;

    r = Gp_draw_poly4(vt, *(int *)(self + 0xED0), 1, ctx, 6, 5);
    if (r != 0) {
        r->test.data = SCR_PKT_TAG;
    }

    cScrSpriteDraw_drawInit(D_003C2FB0);
    /* The cast makes this store go through an int pointer: retail loads D_003C2FB0 again for the
     * next one (0x160E58). With a plain field store, 70 for 71 instructions. */
    *(int *)&D_003C2FB0->colorNo = 7;
    D_003C2FB0->fontNo = 1;
}
