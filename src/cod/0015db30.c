/* sn-2.95.3-136 matched TU. */
#include "godhand/cScrSpriteDraw.h"
#include "godhand/drawPrim.h"
#include "godhand/drawQueue.h"
#include "godhand/gpPoly.h"
#include "godhand/gsPacket.h"
#include "godhand/sceVu0.h"

/* Queue a flat sprite over the corners v[0] and v[1] in the packed colour
 * color. cfg, when not 0, sets the texel window and TEST. tex is not read.
 * kind and prio say where the packet is queued. Returns the packet, or 0
 * when the heap is full. */
__attribute__((section(".text.Gp_draw_flatSprite")))
void *Gp_draw_flatSprite(cScrVtx *v, unsigned int color, void *tex, cScrTexCfg *cfg, int kind,
                         int prio)
{
    sceVu0IVECTOR xy[2];
    FloatBits q;
    GpFlatSpritePkt *pkt;
    int i;
    /* col holds color: retail keeps it in $s0 (0x15DB44). Without it, 4 words differ (of 173). */
    unsigned int col = color;

    pkt = PostInc_D_00566E10_0015B0F0_15B0F0(sizeof(GpFlatSpritePkt));
    if (pkt == 0) {
        return 0;
    }
    pkt->dmaTag = 0x10000008;
    pkt->vifFlush = VIF_FLUSH;
    pkt->vifDirect = 0x50000008;
    pkt->envTag[0] = 0x1000000000000001;
    pkt->envTag[1] = 0xE;
    pkt->test.data = GS_SET_TEST(1, 5, 0x80, 0, 0, 0, 1, GS_ZTST_GEQUAL);
    pkt->test.addr = GS_TEST_1;
    for (i = 2; i != 0; i--) {
        sceVu0FTOI4Vector(xy[i - 1], &v[i - 1]);
        xy[i - 1][0] += (GS_WINDOW_CENTER - D_003C1180 / 2) << 4;
        xy[i - 1][1] += D_00586B80 << 4;
    }
    q.f = 1.0f;
    /* cast: PRIM bits shifted as 64-bit (0x15DC9C). Hex constant: 1 word differs (of 173). */
    pkt->primTag[0] = ((unsigned long)0x805A << 45) | 0x8005;
    pkt->primTag[1] = 0xE;
    pkt->rgbaq.data = GS_SET_RGBAQ(col & 0xFF, col >> 8 & 0xFF, col >> 16 & 0xFF,
                                   col >> 24 & 0xFF, q.u);
    pkt->rgbaq.addr = GS_RGBAQ;
    pkt->xyz0.data = GS_SET_XYZ(xy[0][0], xy[0][1], xy[0][2] >> 4);
    pkt->xyz0.addr = GS_XYZ3;
    pkt->xyz1.data = GS_SET_XYZ(xy[1][0], xy[1][1], xy[1][2] >> 4);
    pkt->xyz1.addr = GS_XYZ2;
    pkt->st0.s = 0.0f;
    pkt->st0.t = 0.0f;
    pkt->st0.addr = GS_ST;
    pkt->st1.s = 1.0f;
    pkt->st1.t = 1.0f;
    pkt->st1.addr = GS_ST;
    pkt->endTag = DMATAG_END;
    pkt->endVifFlush = VIF_FLUSH;
    pkt->endVifNop = 0;
    if (cfg != 0) {
        if (cfg->mode & SCR_TEX_TEST) {
            pkt->test.data = cfg->test;
        }
        if (cfg->mode & SCR_TEX_RECT) {
            pkt->st0.s = cfg->u0;
            pkt->st0.t = cfg->v0;
            pkt->st1.s = cfg->u1;
            pkt->st1.t = cfg->v1;
        }
    }
    func_0031A650(D_00754C80, kind, prio, pkt, &pkt->endTag);
    return pkt;
}
