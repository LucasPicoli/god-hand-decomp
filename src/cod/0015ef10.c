/* sn-2.95.3-136 matched TU. */
#include "godhand/cCamManager.h"
#include "godhand/cCamera.h"
#include "godhand/drawPrim.h"
#include "godhand/gameWork.h"
#include "godhand/gsPacket.h"
#include "godhand/sceVu0.h"

/* Project pos with the current camera: LINE_PT_OUT when w is below 0.1 or the point falls
 * outside the GS window, else 0. A helper: written out in the loop, Draw_Line2 is 106 for 103
 * instructions. */
static __inline__ int projectPoint(const cVec *pos)
{
    cVec v;
    int out;

    /* v's constructor: retail stores the zero (0x15EF9C) that sceVu0ApplyMatrix overwrites.
     * out is set first: after it, 5 words differ. */
    out = 0;
    cVec_zero(&v);
    /* (void *) drops const: sceVu0ApplyMatrix takes void * (sceVu0.h). */
    sceVu0ApplyMatrix(&v, D_005CAFF0[0]->mtx[0], (void *)pos);
    if (v.w < 0.1f)
        out = LINE_PT_OUT;
    sceVu0DivVector(&v, &v, v.w);
    if (v.x < 0.0f || GS_WINDOW_MAX < v.x || v.y < 0.0f || GS_WINDOW_MAX < v.y)
        out = LINE_PT_OUT;
    return out;
}

/* Draw a world-space line strip: project each point with the current camera and draw a
 * segment only when both its ends pass projectPoint. Nothing while SYS_NO_LINES is set. */
__attribute__((section(".text.Draw_Line2")))
void Draw_Line2(const cVec *pts, unsigned int count, unsigned int color, int depthTest)
{
    LineAttr attr;
    unsigned int i;
    int out;
    int prev;

    if (D_00747A2C.unk00 & SYS_NO_LINES)
        return;
    attr.flags = 0;
    if (!depthTest) {
        attr.flags = LINE_ATTR_TEST;
        attr.test = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS);
    }
    prev = 0;
    for (i = 0; i < count; i++) {
        out = projectPoint(&pts[i]);
        if (i != 0 && out == 0 && prev == 0)
            /* (float (*)[4]): Gp_draw_line takes the two points as float rows. */
            Gp_draw_line((float (*)[4])&pts[i - 1], color, LINE_WORLD, LINE_LIST, LINE_LIST_POS,
                         &attr);
        prev = out;
    }
}
