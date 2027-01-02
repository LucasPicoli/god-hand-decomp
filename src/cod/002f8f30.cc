/* sn-2.95.3-136 matched TU. */
/* C++: clampColor takes a reference, and pos is built in place from a returned cVec (0x2F94D4). As
 * C, with a pointer for the reference, 876 for 874 instructions. */

extern "C" {

#include "godhand/espRing.h"
#include "godhand/espGrid.h"
#include "godhand/espDraw.h"
#include "godhand/cFxTrail.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/fClamp.h"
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

/* Draw the node's bands of points as one list of textured triangles, two per cell. Nothing is drawn
 * when the node is hidden, or when its owner has flag 2 and the node uses its alpha. The colour's
 * alpha is scaled by the owner's alpha and fades, or, without that, by the node's age. The node's
 * own position, moved lift units away from the camera, gives the depth that sorts the packet. A
 * cell with a vertex behind the camera or far off screen is written with XYZ3 (no drawing kick). */
__attribute__((section(".text.func_002F8F30")))
void func_002F8F30(EspRingNode *self)
{
    if (self->anim.u.flags & FXTRAIL_HIDDEN)
        return;
    if (self->anim.owner && (self->anim.owner->flags & 2) && !noOwnerAlpha(self->anim.u.flags))
        return;

    float fade = 1.0f;

    if (self->anim.frameNum)
        /* (float): ints on both sides, and the ratio is a float */
        fade = (float)(self->anim.frameNum - self->anim.frameNo) / self->anim.frameNum;

    {
        int num = self->vtxNum;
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
        if (self->anim.data->flags & ESP_DATA_WRITE_ALPHA)
            g[7].ad.data = GS_SET_FRAME(0x70, D_003C1180 / 64, 0, 0);
        else
            g[7].ad.data = GS_SET_FRAME(0x70, D_003C1180 / 64, 0, 0xFF000000UL);
        g[7].ad.addr = GS_FRAME_1;

        FxTrailColor col = colorScale(self->anim.color, 128.0f);
        clampColor(col, 0.0f, 255.0f);
        if (self->anim.owner && !noOwnerAlpha(self->anim.u.flags)) {
            FxTrailOwner *o = self->anim.owner;

            col.a *= o->alpha * (o->fadeA / 255.0f) * (o->fadeB / 255.0f) * (o->fadeC / 255.0f);
        } else {
            col.a *= fade;
        }
        /* (unsigned char): RGBAQ takes 0..255 per channel. */
        PktQw_setAd(&g[5], GS_SET_RGBAQ((unsigned char)col.r, (unsigned char)col.g,
                                        (unsigned char)col.b, (unsigned char)col.a,
                                        GS_Q_ONE),
                    GS_RGBAQ);
        /* 0xA: retail writes only the low four bits of GS_PSM_Z16S here (0x2F9334). */
        PktQw_setAd(&g[6], GS_SET_ZBUF(0xF8, 0xA, 1), GS_ZBUF_1);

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
        float mtx[4][4];

        MtxCopy(mtx, D_005CAFF0[0]);
        cVec pos = StoreVecFromFieldB0_2B6160(&self->anim.base);
        cVec v;
        if (self->anim.lift != 0.0f) {
            cVec tmp_, unit, t2;
            /* Retail forms v's address before the branch and keeps it (0x2F94E0, 0x2F94F0); with v
             * itself in the next statement, 79 words differ. */
            cVec *d = &v;

            CVEC_INIT_SUB(*d, &pos, &D_005CAFF0[0]->eye);
            /* Retail forms unit's address before the call in cVec_unitOf, keeps it over the call
             * and reads unit through it (0x2F951C, 0x2F9588). With &unit below, 27 words differ
             * (of 874). */
            cVec *u = &unit;
            cVec_unitOf(&t2, &v);
            CVEC_COPY(unit, &t2);
            CVEC_INIT_MUL_S_BOUND(tmp_, t2, u, self->anim.lift);
            CVEC_ADD_TO(pos, &tmp_);
        }
        sceVu0ApplyMatrix(&v, mtx, &pos);
        depth = fMax(v.w, 1.0f);
        CVEC_ZERO(pos);

        {
            unsigned int i, j;
            unsigned int seg = 0;
            int clip;

            for (i = 0; i < self->rows; i++) {
                /* Rows start rowStep points apart, but the quad's lower corners are read a fixed
                 * 9 points on, as in retail (0x90 bytes, 0x2F977C). */
                unsigned int row = i * self->rowStep;

                for (j = 0; j < self->cols; seg += 3, j++) {
                    int xyz[4];
                    clip = 0;
                    unsigned int k = row + j;

                    cVec_copy3(&pos, &self->pts[k]);
                    sceVu0ApplyMatrix(&v, mtx, &pos);
                    sceVu0DivVector(&v, &v, v.w);
                    sceVu0FTOI4Vector(xyz, &v);
                    SCREEN_CLIP(2);
                    body->rec[seg].xyz0.ad.data = GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4);
                    body->rec[seg].xyz0.ad.addr = GS_XYZ2;
                    /* Corner 0 through a pointer: retail reads it by its own address and the other
                     * corners from $s5 (0x2F9758, 0x2F988C). With D_0061B7A8[0].f, 24 words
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
                    /* The register before the data: in the other order 7 words differ
                     * (0x2F98A4). */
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
