/* sn-2.95.3-136 matched TU. */
#include "godhand/cCamManager.h"
#include "godhand/drawQueue.h"
#include "godhand/gpVertex.h"
#include "godhand/gsPacket.h"
#include "godhand/sceVu0.h"
#include "godhand/shadowPacket.h"

/* The quad packet: the drawing environment and one GIF list of four coloured vertices. */
typedef struct GpPolyG4Pkt {
    unsigned long dmaTag;               /* 0x00 */
    unsigned int vifFlush;              /* 0x08 */
    unsigned int vifDirect;             /* 0x0C */
    unsigned long envTag[2];            /* 0x10 */
    GsAd texflush;                      /* 0x20 */
    GsAd alpha;                         /* 0x30 */
    GsAd test;                          /* 0x40 */
    unsigned long primTag[2];           /* 0x50 */
    struct {
        GsAd rgbaq;
        GsAd xyz;
    } vtx[4];                           /* 0x60 */
} GpPolyG4Pkt;                          /* 0xE0 */

/* Build a Gouraud-shaded quad (a strip of four vertices) and queue it. With screen 0 the vertices
 * are world positions put through the matrix at D_005CAFF0; otherwise they are screen positions,
 * moved into the GS window. In list kinds 4 and 8 the quad goes in at prio. In any other kind a
 * screen quad goes in at prio, and a world quad at the depth of vertex 0 (the code tests that the
 * depth is positive, which never fails: it is 0x32 or more). Returns the packet, or 0 when the
 * packet heap is full. */
__attribute__((section(".text.Gp_draw_polyG4")))
void *Gp_draw_polyG4(void *verts, unsigned int *colors, int screen, int kind, int prio)
{
    sceVu0FMATRIX m;
    sceVu0IVECTOR xy[4];
    float (*v)[4] = verts;
    GpPolyG4Pkt *pkt;
    FloatBits q;
    int z;

    pkt = PostInc_D_00566E10_0015B0F0_15B0F0(sizeof(GpPolyG4Pkt));
    if (pkt == 0) {
        return 0;
    }
    pkt->dmaTag = 0x1000000D;
    pkt->vifFlush = 0x11000000;
    pkt->vifDirect = 0x5000000D;
    pkt->envTag[0] = 0x3000000000000001;
    pkt->envTag[1] = 0xEEE;
    pkt->texflush.data = GS_TEXFLUSH_DATA;
    pkt->texflush.addr = GS_TEXFLUSH;
    pkt->alpha.data = GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    pkt->alpha.addr = GS_ALPHA_1;
    pkt->test.data = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL);
    pkt->test.addr = GS_TEST_1;
    if (screen == 0) {
        int i; /* a counter per loop; one shared by both, 15 words differ (of 274) */

        func_0030A548(m, D_005CAFF0);
        for (i = 4; i != 0; i--) {
            gpProject(xy[i - 1], m, v[i - 1]);
        }
    } else {
        int i;

        for (i = 4; i != 0; i--) {
            gpToFixed(xy[i - 1], v[i - 1]);
            xy[i - 1][0] += (GS_WINDOW_CENTER - D_003C1180 / 2) << 4;
            xy[i - 1][1] += D_00586B80 << 4;
        }
    }
    q.f = 1.0f;
    /* 8 A+D entries; PRIM is a Gouraud-shaded, alpha-blended triangle strip */
    pkt->primTag[0] = 0x1026400000008008;
    pkt->primTag[1] = 0xE;
    /* colors stepped between the entries, as retail; with colors[0] to colors[3], 268 for 274
     * instructions */
    pkt->vtx[0].rgbaq.data = GS_SET_RGBAQ(*colors & 0xFF, *colors >> 8 & 0xFF,
                                          *colors >> 16 & 0xFF, *colors >> 24 & 0xFF, q.u);
    pkt->vtx[0].rgbaq.addr = GS_RGBAQ;
    colors++;
    pkt->vtx[1].rgbaq.data = GS_SET_RGBAQ(*colors & 0xFF, *colors >> 8 & 0xFF,
                                          *colors >> 16 & 0xFF, *colors >> 24 & 0xFF, q.u);
    pkt->vtx[1].rgbaq.addr = GS_RGBAQ;
    colors++;
    pkt->vtx[2].rgbaq.data = GS_SET_RGBAQ(*colors & 0xFF, *colors >> 8 & 0xFF,
                                          *colors >> 16 & 0xFF, *colors >> 24 & 0xFF, q.u);
    pkt->vtx[2].rgbaq.addr = GS_RGBAQ;
    colors++;
    pkt->vtx[3].rgbaq.data = GS_SET_RGBAQ(*colors & 0xFF, *colors >> 8 & 0xFF,
                                          *colors >> 16 & 0xFF, *colors >> 24 & 0xFF, q.u);
    pkt->vtx[3].rgbaq.addr = GS_RGBAQ;
    z = ((0x400 - (xy[0][2] >> 8)) & 0xFFF) + 0x32;
    pkt->vtx[0].xyz.data = GS_SET_XYZ(xy[0][0], xy[0][1], xy[0][2] >> 4);
    pkt->vtx[0].xyz.addr = GS_XYZ3;
    pkt->vtx[1].xyz.data = GS_SET_XYZ(xy[1][0], xy[1][1], xy[1][2] >> 4);
    pkt->vtx[1].xyz.addr = GS_XYZ2;
    pkt->vtx[2].xyz.data = GS_SET_XYZ(xy[2][0], xy[2][1], xy[2][2] >> 4);
    pkt->vtx[2].xyz.addr = GS_XYZ2;
    pkt->vtx[3].xyz.data = GS_SET_XYZ(xy[3][0], xy[3][1], xy[3][2] >> 4);
    pkt->vtx[3].xyz.addr = GS_XYZ2;
    if (z >= 0x400) {
        z = 0x3FF;
    }
    if (kind == 4 || kind == 8) {
        func_0031A600(D_00754C80, kind, prio, pkt);
    } else if (screen == 0) {
        if (z > 0) {
            func_0031A600(D_00754C80, kind, z, pkt);
        }
    } else {
        func_0031A600(D_00754C80, kind, prio, pkt);
    }
    return pkt;
}
