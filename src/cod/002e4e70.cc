/* sn-2.95.3-136 matched TU. */
/* C++: clampColor takes a reference. */

extern "C" {

#include "godhand/cModel.h"
#include "godhand/cOmBase.h"
#include "godhand/cFxTrail.h"
#include "godhand/espGrid.h"
#include "godhand/espDraw.h"
#include "godhand/fClamp.h"
#include "godhand/espSprite.h"
#include "godhand/gsPacket.h"
#include "godhand/gameWork.h"
#include "godhand/mdlPkt.h"
#include "godhand/texBank.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"

/* The part's position, into v with w 1 and into pos (xyz). A helper is our guess. Each arm of the
 * caller has its own call: the arms are merged after compiling, so the later 1.0f / len loads its
 * own 1.0 as retail does (0x2E5458, 0x2E54EC). With one call after the if, 1316 for 1320
 * instructions. */
static inline void partPoint(cVec *pos, cVec *v, cParts *part)
{
    cVec_set4(v, part->mtx[12], part->mtx[13], part->mtx[14], 1.0f);
    pos->x = v->x;
    pos->y = v->y;
    pos->z = v->z;
}

/* Set bit in clip when the vertex is behind the camera or QUAD_MARGIN past the drawing area. A
 * macro: as an inline function the result is materialised in a register. */
#define SCREEN_CLIP(bit)                                                                    \
    if (xyz[2] < 0) {                                                                       \
        clip |= (bit);                                                                      \
    } else {                                                                                \
        int x = xyz[0] >> 4;                                                                \
        int y = xyz[1] >> 4;                                                                \
                                                                                            \
        if (x < GS_WINDOW_CENTER - D_003C1180 / 2 - QUAD_MARGIN                             \
            || GS_WINDOW_CENTER - D_003C1180 / 2 + D_003C1180 + QUAD_MARGIN < x)            \
            clip |= (bit);                                                                  \
        else if (y < D_00586B80 - QUAD_MARGIN || D_00586B80 + D_003C118C + QUAD_MARGIN < y) \
            clip |= (bit);                                                                  \
    }

/* Draw the node's two grids as one list of textured triangles, two per quad. Nothing is drawn when
 * the node is hidden, has no owner or its owner has flag 2. The colour's alpha is scaled by the
 * owner's alpha and fades, or, without that, by the node's age. The start point is part 8 (partSel
 * 0) or 16 of the owner, moved lift units away from the camera; its projected depth sorts the
 * packet. A quad with a vertex behind the camera or far off screen is written with XYZ3 (no drawing
 * kick). */
__attribute__((section(".text.func_002E4E70")))
void func_002E4E70(EspGridNode *self)
{
    if (self->anim.u.flags & FXTRAIL_HIDDEN)
        return;
    if (!self->anim.owner || (self->anim.owner->flags & 2))
        return;

    float fade = 1.0f;

    if (self->anim.frameNum)
        /* (float): ints on both sides, and the ratio is a float */
        fade = (float)(self->anim.frameNum - self->anim.frameNo) / self->anim.frameNum;

    {
        unsigned int num = self->vtxNum + self->vtxNum2;
        unsigned int sz1 = (num << 5) + 0x30;
        unsigned int sz0 = (num << 5) + 0xC0;
        PktQw *pk;
        PktQw *g;
        int texId;
        float du, dv, u0, v0;

        if (D_007474A0.frame & 1)
            pk = self->pktOdd;
        else
            pk = self->pktEven;

        /* The DMA cnt tag and the VIF DIRECT code of the same qword count. */
        {
            unsigned int qw = (sz0 >> 4) - 1;

            pk->s.lo = qw | DMATAG_CNT;
            pk->s.wC = qw | 0x50000000;
            g = pk + 1;
            pk->s.w8 = 0;
        }
        /* A+D tag: 7 registers, EOP. */
        g->s.lo = (0x8152UL << 45) | GIFTAG_EOP | 7;
        g->s.w8 = GS_AD;
        g->s.wC = 0;
        if (self->anim.u.flags & FXTRAIL_ZTST_ALWAYS)
            g[1].ad.data = GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS);
        else
            g[1].ad.data = GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL);
        g[1].ad.addr = GS_TEST_1;
        func_003002B0(&self->anim, &g[2]);
        PktQw_setAd(&g[3], 0, GS_CLAMP_1);
        texId = func_00151398(D_004664A0, self->anim.texArg, 1);
        PktQw_setAd(&g[4], func_00151368(D_004664A0, texId), GS_TEX0_1);
        PktQw_setAd(&g[7], GS_SET_FRAME(0x70, D_003C1180 / 64, 0, 0), GS_FRAME_1);

        FxTrailColor col = colorScale(self->anim.color, 128.0f);
        clampColor(col, 0.0f, 255.0f);
        if (self->anim.owner && !noOwnerAlpha(self->anim.u.flags)) {
            FxTrailOwner *o = self->anim.owner;

            col.a *= o->alpha * (o->fadeA / 255.0f) * (o->fadeB / 255.0f) * (o->fadeC / 255.0f);
        } else {
            col.a *= fade;
        }
        /* (unsigned char): RGBAQ takes 0..255 per channel. Without these casts, 1314 for 1320
         * instructions. */
        PktQw_setAd(&g[5], GS_SET_RGBAQ((unsigned char)col.r, (unsigned char)col.g,
                                        (unsigned char)col.b, (unsigned char)col.a,
                                        GS_Q_ONE),
                    GS_RGBAQ);
        {
            /* The bit in its own variable is our guess: tested in place, 15 words differ. */
            unsigned int noZ = self->anim.u.flags & FXTRAIL_NO_ZTEST;
            int zmsk = noZ == 0;

            /* 0xA: retail writes only the low four bits of GS_PSM_Z16S here. */
            PktQw_setAd(&g[6], GS_SET_ZBUF(0xF8, 0xA, zmsk), GS_ZBUF_1);
        }

        cVec pos;
        float mtx[4][4] __attribute__((aligned(16)));
        cVec v;                             /* start point, start offset, projected point */
        {
            int texW, texH;

            func_002D5080(&D_004A4128[texId].buf[D_007474A0.frame & 1], &texW, &texH);
            /* (float): the inner division stays one of ints, the outer is one of floats */
            du = (float)(texW / self->anim.cols) / texW;
            dv = (float)(texH / self->anim.rows) / texH;    /* (float): as above */
            u0 = (self->anim.cell % self->anim.cols) * du;
            v0 = (self->anim.cell / self->anim.cols) * dv;
        }
        if (self->anim.u.flags & FXTRAIL_FLIP_A) {
            u0 += du;
            du = -du;
        }
        if (self->anim.u.flags & FXTRAIL_FLIP_B) {
            v0 += dv;
            dv = -dv;
        }

        /* The triangles follow the nine qwords of set-up, so view the packet from there. */
        EspTriBody *body = (EspTriBody *)(pk + 9);
        body->tag.s.lo = (((sz1 >> 4) - 1) | GIFTAG_EOP) | (0x816EUL << 45);
        body->tag.s.w8 = GS_AD;
        body->tag.s.wC = 0;

        int depth;

        MtxCopy(mtx, D_005CAFF0[0]);
        CVEC_ZERO(pos);
        {
            int frame0[4];                  /* cOmBase_childAt's dead count store (0x2E5414) */
            int frame1[4];                  /* sw at 0x2E5434 */

            /* The owner is a cOmBase; FxTrailOwner is the effect's view of it, hence the casts. */
            if (!self->partSel)
                partPoint(&pos, &v, cOmBase_childAt((cOmBase *)self->anim.owner, frame0, 8));
            else
                partPoint(&pos, &v, cOmBase_childAt((cOmBase *)self->anim.owner, frame1, 16));
            if (self->lift != 0.0f) {
                cVec tmp_, unit, t2;

                CVEC_INIT_SUB(v, &pos, &D_005CAFF0[0]->eye);
                cVec *u = &unit;    /* our guess: with &unit below, 27 words differ */

                cVec_unitOf(&t2, &v);
                CVEC_COPY(unit, &t2);
                CVEC_INIT_MUL_S_BOUND(tmp_, t2, u, self->lift);
                CVEC_ADD_TO(pos, &tmp_);
            }
        }
        sceVu0ApplyMatrix(&v, mtx, &pos);
        depth = fMax(v.w, 1.0f);       /* as an if on a local, 12 words differ */
        CVEC_ZERO(pos);

        {
            unsigned int i, j;
            /* seg before row: retail has seg at 0xD8($sp) and row at 0xDC($sp) (0x2E55B0,
             * 0x2E55D4); row first, 13 words differ. */
            unsigned int seg = 0;
            unsigned int row;
            int clip;

            for (i = 0; i < self->rows1; i++) {
                /* Rows start rowStep points apart, but the quad's lower corners are read a fixed
                 * 9 points on, as in retail (0x90 bytes, 0x2E5734). */
                row = i * self->rowStep;

                for (j = 0; j < self->cols1; seg += 3, j++) {
                    int xyz[4] __attribute__((aligned(16)));
                    clip = 0;
                    unsigned int k = row + j;

                    cVec_copy3(&pos, &self->pts[k]);
                    sceVu0ApplyMatrix(&v, mtx, &pos);
                    sceVu0DivVector(&v, &v, v.w);
                    sceVu0FTOI4Vector(xyz, &v);
                    SCREEN_CLIP(2);
                    body->rec[seg].xyz0.ad.data = GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4);
                    body->rec[seg].xyz0.ad.addr = GS_XYZ2;
                    /* Corner 0 through a pointer, in both loops: retail forms the address apart
                     * from the two reads (0x2E55E0, 0x2E5C18). With D_0061B7A8[0].f, 39 words
                     * differ. */
                    EspQ *q = D_0061B7A8;
                    body->rec[seg].st0.st.s = u0 * q->f;
                    body->rec[seg].st0.st.t = v0 * q->f;
                    body->rec[seg].st0.ad.addr = GS_ST;

                    cVec_copy3(&pos, &self->pts[k + 9]);
                    sceVu0ApplyMatrix(&v, mtx, &pos);
                    sceVu0DivVector(&v, &v, v.w);
                    sceVu0FTOI4Vector(xyz, &v);
                    SCREEN_CLIP(4);
                    body->rec[seg].xyz1.ad.data = GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4);
                    body->rec[seg].xyz1.ad.addr = GS_XYZ2;
                    body->rec[seg].st1.st.s = u0 * D_0061B7A8[2].f;
                    body->rec[seg].st1.st.t = (v0 + dv) * D_0061B7A8[2].f;
                    body->rec[seg].st1.ad.addr = GS_ST;
                    /* The register before the data: in the other order 14 words differ. */
                    body->rec[seg + 1].xyz1.ad.addr = GS_XYZ2;
                    body->rec[seg + 1].xyz1.ad.data = GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4);
                    body->rec[seg + 1].st1.st.s = u0 * D_0061B7A8[2].f;
                    body->rec[seg + 1].st1.st.t = (v0 + dv) * D_0061B7A8[2].f;
                    body->rec[seg + 1].st1.ad.addr = GS_ST;

                    cVec_copy3(&pos, &self->pts[k + 1]);
                    sceVu0ApplyMatrix(&v, mtx, &pos);
                    sceVu0DivVector(&v, &v, v.w);
                    sceVu0FTOI4Vector(xyz, &v);
                    SCREEN_CLIP(8);
                    body->rec[seg + 1].xyz0.ad.data = GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4);
                    body->rec[seg + 1].xyz0.ad.addr = GS_XYZ2;
                    body->rec[seg + 1].st0.st.s = (u0 + du) * D_0061B7A8[1].f;
                    body->rec[seg + 1].st0.st.t = v0 * D_0061B7A8[1].f;
                    body->rec[seg + 1].st0.ad.addr = GS_ST;
                    body->rec[seg + 2].xyz0.ad.data = GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4);
                    body->rec[seg + 2].xyz0.ad.addr = GS_XYZ2;
                    body->rec[seg + 2].st0.st.s = (u0 + du) * D_0061B7A8[1].f;
                    body->rec[seg + 2].st0.st.t = v0 * D_0061B7A8[1].f;
                    body->rec[seg + 2].st0.ad.addr = GS_ST;

                    cVec_copy3(&pos, &self->pts[k + 10]);
                    sceVu0ApplyMatrix(&v, mtx, &pos);
                    sceVu0DivVector(&v, &v, v.w);
                    sceVu0FTOI4Vector(xyz, &v);
                    SCREEN_CLIP(0x10);
                    body->rec[seg + 2].xyz1.ad.data = GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4);
                    body->rec[seg + 2].xyz1.ad.addr = GS_XYZ2;
                    body->rec[seg + 2].st1.st.s = (u0 + du) * D_0061B7A8[3].f;
                    body->rec[seg + 2].st1.st.t = (v0 + dv) * D_0061B7A8[3].f;
                    body->rec[seg + 2].st1.ad.addr = GS_ST;
                    if (clip) {
                        body->rec[seg].xyz0.ad.addr = GS_XYZ3;
                        body->rec[seg].xyz1.ad.addr = GS_XYZ3;
                        body->rec[seg + 1].xyz0.ad.addr = GS_XYZ3;
                        body->rec[seg + 1].xyz1.ad.addr = GS_XYZ3;
                        body->rec[seg + 2].xyz0.ad.addr = GS_XYZ3;
                        body->rec[seg + 2].xyz1.ad.addr = GS_XYZ3;
                    }
                }
            }

            for (i = 0; i < self->rows2; i++) {
                /* In this order: as i * 6 * cols2, 19 words differ. */
                row = self->cols2 * 6 * i;

                for (j = 0; j < self->cols2; seg += 3, j++) {
                    int xyz[4] __attribute__((aligned(16)));
                    clip = 0;
                    unsigned int k = row + j * 6;

                    cVec_copy3(&pos, &self->pts2[k]);
                    sceVu0ApplyMatrix(&v, mtx, &pos);
                    sceVu0DivVector(&v, &v, v.w);
                    sceVu0FTOI4Vector(xyz, &v);
                    SCREEN_CLIP(2);
                    body->rec[seg].xyz0.ad.data = GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4);
                    body->rec[seg].xyz0.ad.addr = GS_XYZ2;
                    EspQ *q = D_0061B7A8;
                    body->rec[seg].st0.st.s = u0 * q->f;
                    body->rec[seg].st0.st.t = v0 * q->f;
                    body->rec[seg].st0.ad.addr = GS_ST;

                    cVec_copy3(&pos, &self->pts2[k + 1]);
                    sceVu0ApplyMatrix(&v, mtx, &pos);
                    sceVu0DivVector(&v, &v, v.w);
                    sceVu0FTOI4Vector(xyz, &v);
                    SCREEN_CLIP(4);
                    body->rec[seg].xyz1.ad.data = GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4);
                    body->rec[seg].xyz1.ad.addr = GS_XYZ2;
                    body->rec[seg].st1.st.s = u0 * D_0061B7A8[2].f;
                    body->rec[seg].st1.st.t = (v0 + dv) * D_0061B7A8[2].f;
                    body->rec[seg].st1.ad.addr = GS_ST;
                    /* The register before the data: in the other order 14 words differ. */
                    body->rec[seg + 1].xyz1.ad.addr = GS_XYZ2;
                    body->rec[seg + 1].xyz1.ad.data = GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4);
                    body->rec[seg + 1].st1.st.s = u0 * D_0061B7A8[2].f;
                    body->rec[seg + 1].st1.st.t = (v0 + dv) * D_0061B7A8[2].f;
                    body->rec[seg + 1].st1.ad.addr = GS_ST;

                    cVec_copy3(&pos, &self->pts2[k + 2]);
                    sceVu0ApplyMatrix(&v, mtx, &pos);
                    sceVu0DivVector(&v, &v, v.w);
                    sceVu0FTOI4Vector(xyz, &v);
                    SCREEN_CLIP(8);
                    body->rec[seg + 1].xyz0.ad.data = GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4);
                    body->rec[seg + 1].xyz0.ad.addr = GS_XYZ2;
                    body->rec[seg + 1].st0.st.s = (u0 + du) * D_0061B7A8[1].f;
                    body->rec[seg + 1].st0.st.t = v0 * D_0061B7A8[1].f;
                    body->rec[seg + 1].st0.ad.addr = GS_ST;
                    body->rec[seg + 2].xyz0.ad.data = GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4);
                    body->rec[seg + 2].xyz0.ad.addr = GS_XYZ2;
                    body->rec[seg + 2].st0.st.s = (u0 + du) * D_0061B7A8[1].f;
                    body->rec[seg + 2].st0.st.t = v0 * D_0061B7A8[1].f;
                    body->rec[seg + 2].st0.ad.addr = GS_ST;

                    cVec_copy3(&pos, &self->pts2[k + 5]);
                    sceVu0ApplyMatrix(&v, mtx, &pos);
                    sceVu0DivVector(&v, &v, v.w);
                    sceVu0FTOI4Vector(xyz, &v);
                    SCREEN_CLIP(0x10);
                    /* Retail writes this vertex's XYZ twice in this loop only (0x2E6190,
                     * 0x2E6194 and 0x2E61B4, 0x2E61C4). */
                    body->rec[seg + 2].xyz1.ad.data = GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4);
                    body->rec[seg + 2].xyz1.ad.addr = GS_XYZ2;
                    body->rec[seg + 2].xyz1.ad.data = GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4);
                    body->rec[seg + 2].xyz1.ad.addr = GS_XYZ2;
                    body->rec[seg + 2].st1.st.s = (u0 + du) * D_0061B7A8[3].f;
                    body->rec[seg + 2].st1.st.t = (v0 + dv) * D_0061B7A8[3].f;
                    body->rec[seg + 2].st1.ad.addr = GS_ST;
                    if (clip) {
                        body->rec[seg].xyz0.ad.addr = GS_XYZ3;
                        body->rec[seg].xyz1.ad.addr = GS_XYZ3;
                        body->rec[seg + 1].xyz0.ad.addr = GS_XYZ3;
                        body->rec[seg + 1].xyz1.ad.addr = GS_XYZ3;
                        body->rec[seg + 2].xyz0.ad.addr = GS_XYZ3;
                        body->rec[seg + 2].xyz1.ad.addr = GS_XYZ3;
                    }
                }
            }

            {
                PktQw *e = &pk[seg * 4 + 10];

                PktQw_setAd(e, GS_SET_ZBUF(0xF8, 0xA, 0), GS_ZBUF_1);
                PktQw_setAd(e + 1, GS_SET_FRAME(0x70, D_003C1180 / 64, 0, 0), GS_FRAME_1);
            }
        }
        func_002FF748(&self->anim, depth, pk, 0);
    }
}

}
