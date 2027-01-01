/* sn-2.95.3-136 matched TU. */
#include "godhand/cScrSpriteDraw.h"
#include "godhand/drawPrim.h"
#include "godhand/drawQueue.h"
#include "godhand/gpPoly.h"
#include "godhand/gsPacket.h"
#include "godhand/sceVu0.h"
#include "godhand/tim2.h"

static __inline__ void stSet(GsAdSt *st, float s, float t)
{
    st->s = s;
    st->t = t;
}

/* Queue a textured sprite over the two corners v[0] and v[1]. tex is a kind-0
 * TIM2 file, uploaded at tbp and cbp. cfg, when not 0, sets the texel window
 * and the edge cuts. Returns the packet, or 0 when the heap is full.
 * cScrSpriteDraw_drawTex calls it when the file starts with TIM2 magic
 * (jal at 0x2C5E2C). arg2 is not read; the caller passes 0, and retail does
 * not save $a2. */
__attribute__((section(".text.Gp_draw_tim2Sprite")))
void *Gp_draw_tim2Sprite(cScrVtx *v, unsigned int color, int arg2, void *tex, unsigned int tbp,
                    int cbp, cScrTexCfg *cfg, int kind, int prio)
{
    sceVu0IVECTOR xy[2];
    GsTex0 tex0;
    FloatBits q;
    GpTexSpritePkt *pkt;
    int i;
    int z0;

    pkt = PostInc_D_00566E10_0015B0F0_15B0F0(sizeof(GpTexSpritePkt));
    if (pkt == 0) {
        return 0;
    }
    func_0015E0A0(pkt, tex, tbp, cbp, &tex0);
    pkt->dmaTag = DMATAG_CNT | 0xD;
    pkt->vifFlush = VIF_FLUSH;
    pkt->vifDirect = 0x5000000D;
    pkt->envTag[0] = 0x1000000000000006;
    pkt->envTag[1] = 0xE;
    pkt->texflush.data = GS_TEXFLUSH_DATA;
    pkt->texflush.addr = GS_TEXFLUSH;
    pkt->alpha.data = GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    pkt->alpha.addr = GS_ALPHA_1;
    pkt->test.data = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL);
    pkt->test.addr = GS_TEST_1;
    pkt->clamp.data = 0;
    pkt->clamp.addr = GS_CLAMP_1;
    /* GsTex0 is a bitfield record: the packet stores its 64 bits. Without the cast
     * the assignment does not compile. */
    pkt->tex0.data = *(unsigned long *)&tex0;
    pkt->tex0.addr = GS_TEX0_1;
    pkt->tex1.data = 0x60;
    pkt->tex1.addr = GS_TEX1_1;
    for (i = 2; i != 0; i--) {
        sceVu0FTOI4Vector(xy[i - 1], &v[i - 1]);
        xy[i - 1][0] += (GS_WINDOW_CENTER - D_003C1180 / 2) << 4;
        xy[i - 1][1] += D_00586B80 << 4;
    }
    q.f = 1.0f;
    pkt->primTag[0] = 0x102B400000008005;
    pkt->primTag[1] = 0xE;
    pkt->rgbaq.data = GS_SET_RGBAQ(color & 0xFF, color >> 8 & 0xFF, color >> 16 & 0xFF,
                                   color >> 24 & 0xFF, q.u);
    pkt->rgbaq.addr = GS_RGBAQ;
    /* z0 holds xy[0][2] >> 4: retail shifts z before packing x and y (0x15D908).
     * With xy[0][2] >> 4 written in GS_SET_XYZ, 10 words differ (of 273). */
    z0 = xy[0][2] >> 4;
    pkt->xyz0.data = GS_SET_XYZ(xy[0][0], xy[0][1], z0);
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
        if (cfg->mode & SCR_TEX_RECT) {
            pkt->st0.s = cfg->u0;
            pkt->st0.t = cfg->v0;
            pkt->st1.s = cfg->u1;
            pkt->st1.t = cfg->v1;
        }
        if (cfg->mode & SCR_TEX_CUT1) {
            /* casts: the edge is scaled in float, then added back as an int */
            pkt->xyz1.data = GS_SET_XYZ(
                xy[0][0] + (int)((float)(xy[1][0] - xy[0][0]) * cfg->cutX),
                xy[0][1] + (int)((float)(xy[1][1] - xy[0][1]) * cfg->cutY), xy[1][2] >> 4);
            /* both texel ends are worked out before either is stored (0x15DA14).
             * Assigned straight to the packet, 21 words differ (of 273). */
            stSet(&pkt->st1,
                  pkt->st0.s + (pkt->st1.s - pkt->st0.s) * cfg->cutX,
                  pkt->st0.t + (pkt->st1.t - pkt->st0.t) * cfg->cutY);
        }
        if (cfg->mode & SCR_TEX_CUT0) {
            /* casts: the edge is scaled in float, then added back as an int */
            pkt->xyz0.data = GS_SET_XYZ(
                xy[1][0] + (int)((float)(xy[0][0] - xy[1][0]) * cfg->cutX),
                xy[1][1] + (int)((float)(xy[0][1] - xy[1][1]) * cfg->cutY), xy[0][2] >> 4);
        }
    }
    func_0031A650(D_00754C80, kind, prio, pkt, &pkt->endTag);
    return pkt;
}
