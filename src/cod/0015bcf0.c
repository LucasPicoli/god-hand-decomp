/* sn-2.95.3-136 matched TU. */
#include "godhand/cCamManager.h"
#include "godhand/cScrSpriteDraw.h"
#include "godhand/drawPrim.h"
#include "godhand/drawQueue.h"
#include "godhand/gpVertex.h"
#include "godhand/gsPacket.h"
#include "godhand/pack.h"
#include "godhand/sceVu0.h"
#include "godhand/shadowPacket.h"
#include "godhand/tim2.h"

/* An A+D entry for the ST register, its data written as two floats. */
typedef struct GsAdSt {
    float s;
    float t;
    unsigned long addr;
} GsAdSt;

/* The textured quad packet: the texture upload, the drawing environment and
 * one GIF list of four textured vertices. */
typedef struct GpPolyFT4Pkt {
    char upload[0x160];                 /* 0x000 texture upload, from the TIM2 loaders */
    unsigned long dmaTag;               /* 0x160 */
    unsigned int vifFlush;              /* 0x168 */
    unsigned int vifDirect;             /* 0x16C */
    unsigned long envTag[2];            /* 0x170 */
    GsAd texflush;                      /* 0x180 */
    GsAd alpha;                         /* 0x190 */
    GsAd test;                          /* 0x1A0 */
    GsAd clamp;                         /* 0x1B0 */
    GsAd tex0;                          /* 0x1C0 */
    GsAd tex1;                          /* 0x1D0 */
    unsigned long primTag[2];           /* 0x1E0 */
    GsAd rgbaq;                         /* 0x1F0 */
    struct {
        GsAdSt st;
        GsAd xyz;
    } vtx[4];                           /* 0x200 */
    unsigned long endTag;               /* 0x280 */
    unsigned int endVif[2];             /* 0x288 */
} GpPolyFT4Pkt;                         /* 0x290 */

#define PRIM_LIST_ZSORT  2              /* the list kind a world quad enters by depth */

/* Build a textured quad (a strip of four vertices) and queue it. With screen 0 the vertices are
 * world positions put through the matrix at D_005CAFF0; otherwise they are screen positions, moved
 * into the GS window. color is the packed colour, tex the texture file, uploaded at tbp and cbp,
 * and cfg, when not 0, the texel positions, edge cuts, TEST and CLAMP values. A screen quad goes
 * into list kind at prio, a world quad at its depth in kind 2 and at prio in any other kind (the
 * code tests that the depth is positive, which never fails: it is 0x32 or more).
 * Returns the packet, or 0 when the packet heap is full or func_00151630 gives 3 for the file. */
__attribute__((section(".text.Gp_draw_polyFT4")))
void *Gp_draw_polyFT4(void *verts, unsigned int color, int screen, void *tex, int tbp, int cbp,
                      void *cfg_, int kind, int prio)
{
    sceVu0FMATRIX m;
    sceVu0IVECTOR xyz[4];
    GsTex0 tex0;
    float (*v)[4] = verts;
    cScrTexCfg *cfg = cfg_;
    FloatBits q;
    GpPolyFT4Pkt *pkt;
    int z;

    pkt = PostInc_D_00566E10_0015B0F0_15B0F0(sizeof(GpPolyFT4Pkt));
    if (pkt == 0) {
        return 0;
    }
    switch (func_00151630(tex)) {
    case 0:
        func_0015E0A0(pkt, tex, tbp, cbp, &tex0);
        break;
    case 1:
        func_0015E2E0(pkt, tex, tbp, cbp, &tex0);
        break;
    case 2:
        /* the upload part of the packet, and the file as its third kind */
        func_0015DDF8((struct TexUpPacket *)pkt, tex, tbp, cbp, &tex0);
        {
            /* tbp is zero-extended here (0x15BDFC); as tex0.TBP0 += (unsigned int)tbp,
             * 32 words differ (of 455) */
            unsigned long base = tex0.TBP0;

            tex0.TBP0 = base + (unsigned int)tbp; /* (unsigned): zero-extend */
        }
        tex0.CBP = cbp;
        tex0.TCC = 1;
        break;
    case 3:
        return 0;
    }
    pkt->dmaTag = 0x10000011;
    pkt->vifFlush = 0x11000000;
    pkt->vifDirect = 0x50000011;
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
    pkt->tex0.data = *(unsigned long *)&tex0; /* the register's 64 bits */
    pkt->tex0.addr = GS_TEX0_1;
    pkt->tex1.data = 0x60;              /* linear filtering, MMAG and MMIN */
    pkt->tex1.addr = GS_TEX1_1;
    if (!screen) {
        int i; /* a counter per loop; one shared by both, 15 words differ (of 455) */

        func_0030A548(m, D_005CAFF0);
        for (i = 4; i != 0; i--) {
            gpProject(xyz[i - 1], m, v[i - 1]);
        }
    } else {
        int i;

        for (i = 4; i != 0; i--) {
            gpToFixed(xyz[i - 1], v[i - 1]);
            xyz[i - 1][0] += (GS_WINDOW_CENTER - D_003C1180 / 2) << 4;
            xyz[i - 1][1] += D_00586B80 << 4;
        }
    }
    q.f = 1.0f;
    /* 9 A+D entries; PRIM is a textured, alpha-blended triangle strip */
    pkt->primTag[0] = 0x102A400000008009;
    pkt->primTag[1] = 0xE;
    pkt->rgbaq.data = GS_SET_RGBAQ(color & 0xFF, color >> 8 & 0xFF, color >> 16 & 0xFF,
                                   color >> 24 & 0xFF, q.u);
    pkt->rgbaq.addr = GS_RGBAQ;
    z = ((0x400 - (xyz[0][2] >> 8)) & 0xFFF) + 0x32;
    pkt->vtx[0].xyz.data = GS_SET_XYZ(xyz[0][0], xyz[0][1], xyz[0][2] >> 4);
    pkt->vtx[0].xyz.addr = GS_XYZ3;
    if (z >= 0x400) {
        z = 0x3FF;
    }
    pkt->vtx[1].xyz.data = GS_SET_XYZ(xyz[1][0], xyz[1][1], xyz[1][2] >> 4);
    pkt->vtx[1].xyz.addr = GS_XYZ2;
    pkt->vtx[2].xyz.data = GS_SET_XYZ(xyz[2][0], xyz[2][1], xyz[2][2] >> 4);
    pkt->vtx[2].xyz.addr = GS_XYZ2;
    pkt->vtx[3].xyz.data = GS_SET_XYZ(xyz[3][0], xyz[3][1], xyz[3][2] >> 4);
    pkt->vtx[3].xyz.addr = GS_XYZ2;
    pkt->vtx[0].st.s = 0.0f;
    pkt->vtx[0].st.t = 0.0f;
    pkt->vtx[0].st.addr = GS_ST;
    pkt->vtx[1].st.s = 1.0f;
    pkt->vtx[1].st.t = 0.0f;
    pkt->vtx[1].st.addr = GS_ST;
    pkt->vtx[2].st.s = 0.0f;
    pkt->vtx[2].st.t = 1.0f;
    pkt->vtx[2].st.addr = GS_ST;
    pkt->vtx[3].st.s = 1.0f;
    pkt->vtx[3].st.t = 1.0f;
    pkt->vtx[3].st.addr = GS_ST;
    pkt->endTag = 0x70000000;
    pkt->endVif[0] = 0x11000000;
    pkt->endVif[1] = 0;
    if (cfg != 0) {
        if (cfg->mode & SCR_TEX_RECT) {
            pkt->vtx[0].st.s = cfg->u0;
            pkt->vtx[0].st.t = cfg->v0;
            pkt->vtx[1].st.s = cfg->u1;
            pkt->vtx[1].st.t = cfg->v0;
            pkt->vtx[2].st.s = cfg->u0;
            pkt->vtx[2].st.t = cfg->v1;
            pkt->vtx[3].st.s = cfg->u1;
            pkt->vtx[3].st.t = cfg->v1;
        }
        if (cfg->mode & SCR_TEX_CORNERS) {
            pkt->vtx[0].st.s = cfg->u0;
            pkt->vtx[0].st.t = cfg->v0;
            pkt->vtx[1].st.s = cfg->u1;
            pkt->vtx[1].st.t = cfg->v1;
            pkt->vtx[2].st.s = cfg->u2;
            pkt->vtx[2].st.t = cfg->v2;
            pkt->vtx[3].st.s = cfg->u3;
            pkt->vtx[3].st.t = cfg->v3;
        }
        if (cfg->mode & SCR_TEX_CUT1) {
            /* casts: the edge is scaled in float, then added back as an int */
            pkt->vtx[1].xyz.data = GS_SET_XYZ(
                xyz[0][0] + (int)((float)(xyz[1][0] - xyz[0][0]) * cfg->cutX),
                xyz[0][1] + (int)((float)(xyz[1][1] - xyz[0][1]) * cfg->cutY), xyz[1][2] >> 4);
            {
                /* retail works out both before it stores either (0x15C2AC-0x15C2B8); stored one
                 * at a time, 21 words differ (of 455) */
                float s1 = pkt->vtx[0].st.s + (pkt->vtx[1].st.s - pkt->vtx[0].st.s) * cfg->cutX;
                float t1 = pkt->vtx[0].st.t + (pkt->vtx[1].st.t - pkt->vtx[0].st.t) * cfg->cutY;

                pkt->vtx[1].st.s = s1;
                pkt->vtx[1].st.t = t1;
            }
        }
        if (cfg->mode & SCR_TEX_CUT0) {
            /* casts: the edge is scaled in float, then added back as an int */
            pkt->vtx[0].xyz.data = GS_SET_XYZ(
                xyz[1][0] + (int)((float)(xyz[0][0] - xyz[1][0]) * cfg->cutX),
                xyz[1][1] + (int)((float)(xyz[0][1] - xyz[1][1]) * cfg->cutY), xyz[0][2] >> 4);
        }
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
                func_0031A650(D_00754C80, PRIM_LIST_ZSORT, z, pkt, &pkt->endTag);
            } else {
                func_0031A650(D_00754C80, kind, prio, pkt, &pkt->endTag);
            }
        }
    } else {
        func_0031A650(D_00754C80, kind, prio, pkt, &pkt->endTag);
    }
    return pkt;
}
