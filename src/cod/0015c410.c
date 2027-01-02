/* sn-2.95.3-136 matched TU. */
#include "godhand/cCamManager.h"
#include "godhand/cScrSpriteDraw.h"
#include "godhand/drawQueue.h"
#include "godhand/gpPoly.h"
#include "godhand/gsPacket.h"
#include "godhand/pack.h"
#include "godhand/sceVu0.h"
#include "godhand/tim2.h"

#define PRIM_LIST_ZSORT  2              /* the list kind a world strip enters by depth */

/* Builds a textured triangle strip of the n vertices v (0 when there are fewer than 3) and queues
 * it. s[i] and t[i] are vertex i's texel position, color the packed colour, tex the texture file,
 * uploaded at tbp and cbp, and cfg, when not 0, can give TEST and CLAMP values. With screen 0 the
 * vertices are world positions put through the matrix at D_005CAFF0; otherwise they are screen
 * positions, moved into the GS window. A screen strip goes into list kind at prio, a world strip
 * at its depth in kind 2 and at prio in any other kind (the code tests that the depth is positive,
 * which never fails: it is 0x32 or more). The depth comes from xy before any vertex is put into it
 * (0x15C6C4), so it is not set by the strip.
 * Returns the packet, or 0 when the packet heap is full or func_00151630 gives 3 for the file. */
__attribute__((section(".text.func_0015C410")))
GpPolyFT4Pkt *func_0015C410(cVec *v, float *s, float *t, unsigned int n, unsigned int color,
                            int screen, void *tex, unsigned int tbp, int cbp,
                            struct cScrTexCfg *cfg, int kind, int prio)
{
    sceVu0FMATRIX m;
    sceVu0IVECTOR xy;
    GsTex0 tex0;
    GpPolyFT4Pkt *pkt;
    GpPolyVtx *vtx;
    GpEndTag *end;
    unsigned int size;
    unsigned int i;
    int z;
    FloatBits q;

    if (n < 3) {
        return 0;
    }
    size = n * sizeof(GpPolyVtx);
    pkt = PostInc_D_00566E10_0015B0F0_15B0F0(size + sizeof(GpPolyFT4Pkt) - sizeof(pkt->vtx));
    if (pkt == 0) {
        return 0;
    }
    vtx = pkt->vtx;
    end = (GpEndTag *)&vtx[n];          /* the cast: the end tag follows the last vertex */
    switch (func_00151630(tex)) {
    case 0:
        func_0015E0A0(pkt, tex, tbp, cbp, &tex0);
        break;
    case 1:
        func_0015E2E0(pkt, tex, tbp, cbp, &tex0);
        break;
    case 2:
        func_0015DDF8(pkt->upload, tex, tbp, cbp, &tex0);
        {
            /* tbp is unsigned: zero-extended at 0x15C530. Added straight to the bit field, "24
             * words differ (of 322)". */
            unsigned long base = tex0.TBP0;

            tex0.TBP0 = base + tbp;
        }
        tex0.CBP = cbp;
        tex0.TCC = 1;
        break;
    case 3:
        return 0;
    }
    pkt->dmaTag = (size / 16 + 9) | DMATAG_CNT;
    pkt->vifFlush = 0x11000000;
    pkt->vifDirect = (size / 16 + 9) | 0x50000000;
    pkt->envTag[0] = GIFTAG_NREG1 | 6;
    pkt->envTag[1] = GS_AD;
    pkt->texflush.data = GS_TEXFLUSH_DATA;
    pkt->texflush.addr = GS_TEXFLUSH;
    pkt->alpha.data = GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    pkt->alpha.addr = GS_ALPHA_1;
    pkt->test.data = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL);
    pkt->test.addr = GS_TEST_1;
    pkt->clamp.data = 0;
    pkt->clamp.addr = GS_CLAMP_1;
    pkt->tex0.data = *(unsigned long *)&tex0; /* the register's 64 bits */
    pkt->tex0.addr = GS_TEX0_1;
    pkt->tex1.data = 0x60;              /* linear filtering, MMAG and MMIN */
    pkt->tex1.addr = GS_TEX1_1;
    /* the colour and two A+D entries a vertex; PRIM is a textured, alpha-blended triangle strip */
    pkt->primTag[0] = (size / 16 | 0x8001) | 0x102AC00000000000;
    pkt->primTag[1] = GS_AD;
    q.f = 1.0f;
    pkt->rgbaq.data = GS_SET_RGBAQ(color & 0xFF, color >> 8 & 0xFF, color >> 16 & 0xFF,
                                   color >> 24 & 0xFF, q.u);
    pkt->rgbaq.addr = GS_RGBAQ;
    z = ((0x400 - (xy[2] >> 8)) & 0xFFF) + 0x32;
    if (z >= 0x400) {
        z = 0x3FF;
    }
    for (i = 0; i < n; i++) {
        if (!screen) {
            func_0030A548(m, D_005CAFF0[0]);
            sceVu0RotTransPers(xy, m, (float *)&v[i], 0);   /* the cast: a cVec is a float[4] */
        } else {
            sceVu0FTOI4Vector(xy, (float *)&v[i]);          /* the same */
            /* windowLeft: with the width read in place, 65 words differ (of 322) */
            xy[0] += windowLeft(&D_003C1180) << 4;
            xy[1] += D_00586B80 << 4;
        }
        /* retail writes the position in each arm (0x15C7B4, 0x15C7DC) */
        if (i != 0) {
            vtx[i].xyz.data = GS_SET_XYZ(xy[0], xy[1], xy[2] >> 4);
            vtx[i].xyz.addr = GS_XYZ2;
        } else {
            vtx[i].xyz.data = GS_SET_XYZ(xy[0], xy[1], xy[2] >> 4);
            vtx[i].xyz.addr = GS_XYZ3;
        }
        vtx[i].st.s = s[i];
        vtx[i].st.t = t[i];
        vtx[i].st.addr = GS_ST;
    }
    end->tag = 0x70000000;
    end->vif[0] = 0x11000000;
    end->vif[1] = 0;
    if (cfg != 0) {
        if (cfg->mode & SCR_TEX_TEST) {
            pkt->test.data = cfg->test;
        }
        if (cfg->mode & SCR_TEX_CLAMP) {
            pkt->clamp.data = cfg->clamp;
            pkt->clamp.addr = GS_CLAMP_1;
        }
    }
    if (!screen) {
        if (z > 0) {
            if (kind == PRIM_LIST_ZSORT) {
                func_0031A650(D_00754C80, PRIM_LIST_ZSORT, z, pkt, end);
            } else {
                func_0031A650(D_00754C80, kind, prio, pkt, end);
            }
        }
    } else {
        func_0031A650(D_00754C80, kind, prio, pkt, end);
    }
    return pkt;
}
