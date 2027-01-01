/* sn-2.95.3-136 matched TU. */
#include "godhand/cCamManager.h"
#include "godhand/drawPrim.h"
#include "godhand/drawQueue.h"
#include "godhand/gpPoly.h"
#include "godhand/gsPacket.h"
#include "godhand/sceVu0.h"

/* Build a flat triangle of three vertices and queue it. With screen 0 the
 * vertices are world positions put through the matrix at D_005CAFF0; otherwise
 * they are screen positions, moved into the GS window. A vertex off the
 * 4096 by 4096 GS window, or behind the camera, leaves the packet unqueued.
 * A screen triangle goes into kind at prio; a world triangle at its depth.
 * Returns the packet, or 0 when the packet heap is full. */
__attribute__((section(".text.Gp_draw_poly3")))
void *Gp_draw_poly3(void *verts, unsigned int color, int screen, int kind, int prio)
{
    sceVu0FMATRIX m;
    sceVu0IVECTOR xy[3];
    float (*v)[4] = verts;
    GpPoly3Pkt *pkt;
    FloatBits q;
    int z;

    pkt = Tramp_func_0015B0F0_0015B080_15B080(sizeof(GpPoly3Pkt));
    if (pkt == 0) {
        return 0;
    }
    pkt->dmaTag = DMATAG_CNT | 9;
    pkt->vifFlush = VIF_FLUSH;
    pkt->vifDirect = 0x50000009;
    pkt->envTag[0] = 0x3000000000000001;
    pkt->envTag[1] = 0xEEE;
    pkt->texflush.data = GS_TEXFLUSH_DATA;
    pkt->texflush.addr = GS_TEXFLUSH;
    pkt->alpha.data = GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    pkt->alpha.addr = GS_ALPHA_1;
    pkt->test.data = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL);
    pkt->test.addr = GS_TEST_1;
    if (screen == 0) {
        int i;

        func_0030A548(m, D_005CAFF0[0]);
        for (i = 3; i != 0; i--) {
            gpProject(xy[i - 1], m, v[i - 1]);
        }
    } else {
        int i;

        for (i = 3; i != 0; i--) {
            gpToFixed(xy[i - 1], v[i - 1]);
            xy[i - 1][0] += (GS_WINDOW_CENTER - D_003C1180 / 2) << 4;
            xy[i - 1][1] += D_00586B80 << 4;
        }
    }
    if (xy[0][0] <= 0 || xy[1][0] <= 0 || xy[2][0] <= 0) {
        return pkt;
    }
    if (xy[0][0] > 0xFFFF || xy[1][0] > 0xFFFF || xy[2][0] > 0xFFFF) {
        return pkt;
    }
    if (xy[0][1] <= 0 || xy[1][1] <= 0 || xy[2][1] <= 0) {
        return pkt;
    }
    if (xy[0][1] > 0xFFFF || xy[1][1] > 0xFFFF || xy[2][1] > 0xFFFF) {
        return pkt;
    }
    if (xy[0][2] <= 0 || xy[1][2] <= 0 || xy[2][2] <= 0) {
        return pkt;
    }
    q.f = 1.0f;
    pkt->primTag[0] = 0x1021C00000008004;
    pkt->primTag[1] = 0xE;
    pkt->rgbaq.data = GS_SET_RGBAQ(color & 0xFF, color >> 8 & 0xFF,
                                   color >> 16 & 0xFF, color >> 24 & 0xFF, q.u);
    pkt->rgbaq.addr = GS_RGBAQ;
    z = ((0x400 - (xy[0][2] >> 8)) & 0xFFF) + 0x32;
    pkt->xyz0.data = GS_SET_XYZ(xy[0][0], xy[0][1], xy[0][2] >> 4);
    pkt->xyz0.addr = GS_XYZ3;
    pkt->xyz1.data = GS_SET_XYZ(xy[1][0], xy[1][1], xy[1][2] >> 4);
    pkt->xyz1.addr = GS_XYZ2;
    pkt->xyz2.data = GS_SET_XYZ(xy[2][0], xy[2][1], xy[2][2] >> 4);
    pkt->xyz2.addr = GS_XYZ2;
    if (z >= 0x400) {
        z = 0x3FF;
    }
    if (screen == 0) {
        if (z > 0) {
            func_0031A600(D_00754C80, kind, z, pkt);
        }
    } else {
        func_0031A600(D_00754C80, kind, prio, pkt);
    }
    return pkt;
}
