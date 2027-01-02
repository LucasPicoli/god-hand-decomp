/* sn-2.95.3-136 matched TU. */
/* C++: clampColor takes a reference. */

extern "C" {

#include "godhand/espSprite.h"
#include "godhand/espDraw.h"
#include "godhand/cModel.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"
#include "godhand/cCamManager.h"
#include "godhand/cCamera.h"
#include "godhand/cNode.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/fpu.h"
#include "godhand/gameWork.h"
#include "godhand/gsPacket.h"
#include "godhand/mdlPkt.h"
#include "godhand/drawQueue.h"
#include "godhand/texBank.h"
#include "godhand/GsImageObj.h"

/* Draws the node's textured grid as one GS triangle strip per row pair. With FXTRAIL_USE_CAMERA
 * set, the grid is placed in the world and the QUAD_FACE_ flags turn it to the camera; nothing is
 * drawn when its matrix is clipped. Nothing is drawn either when the node is hidden, when its owner
 * has flag 2 and flags bit 7 is clear, when flags bit 9 is set, outside the depth range, or when
 * the packet heap is full. */
__attribute__((section(".text.func_002EAF70")))
void func_002EAF70(EspTexGridNode *self)
{
    int depth;
    float fade;

    if (self->sprt.anim.u.flags & FXTRAIL_HIDDEN)
        return;
    if (self->sprt.anim.owner && (self->sprt.anim.owner->flags & 2)
        && !noOwnerAlpha(self->sprt.anim.u.flags))
        return;
    if (self->sprt.anim.u.flags & 0x200)    /* meaning unknown */
        return;
    depth = 0;
    if (self->sprt.anim.u.flags & FXTRAIL_USE_CAMERA) {
        float mtx[16] __attribute__((aligned(16)));
        float zofs;

        MtxCopy(mtx, D_005CAFF0[0]->mtx[4]);
        if (quadFlag(&self->sprt, QUAD_FACE_CAMERA)
            && quadFlag(&self->sprt, QUAD_FACE_YAW)
            && quadFlag(&self->sprt, QUAD_FACE_PITCH)) {
            float local[16] __attribute__((aligned(16)));
            float view[16] __attribute__((aligned(16)));
            cVec pos __attribute__((aligned(16)));

            MtxCopy(view, D_005CAFF0[0]->mtx[5]);
            StoreVecFromFieldB0_2B6160(&pos, self);
            sceVu0ApplyMatrix(&pos, view, &pos);
            MtxCopy(local, func_002B6328(self));
            CopyVec3ToField30_147C40(local, &pos);
            MtxMultiply(mtx, mtx, local);
        } else if (self->sprt.anim.u.flags & QUAD_FACE_YAW) {
            float local[16] __attribute__((aligned(16)));
            float base[16] __attribute__((aligned(16)));
            cVec pos __attribute__((aligned(16)));
            float view[16] __attribute__((aligned(16)));
            cVec rot __attribute__((aligned(16)));

            MtxCopy(view, D_005CAFF0[0]->mtx[5]);
            StoreVecFromFieldB0_2B6160(&pos, self);
            sceVu0ApplyMatrix(&pos, view, &pos);
            MtxCopy(base, func_002B6328(self));
            CVEC_COPY(rot, &D_005CAFF0[0]->rot);
            rot.y = 0.0f;
            MtxMulRotVec(local, base, &rot, 4);
            CopyVec3ToField30_147C40(local, &pos);
            MtxMultiply(mtx, mtx, local);
        } else {
            float local[16] __attribute__((aligned(16)));
            float view[16] __attribute__((aligned(16)));

            MtxCopy(local, CallThenReturnPlusB0_002B6420_2B61B0(self));
            MtxCopy(view, D_005CAFF0[0]->mtx[0]);
            MtxMultiply(mtx, view, local);
        }
        {
            int clipped;

            zofs = 0.0f;
            if (self->sprt.unk254 != 0.0f) {
                cVec pos __attribute__((aligned(16)));

                StoreVecFromFieldB0_2B6160(&pos, self);
                clipped = func_002FDE60(mtx, &pos, self->sprt.unk254, &depth, &zofs);
            } else {
                clipped = func_002FDDA8(mtx, &depth);
            }
            if (clipped)
                return;
        }
    }

    fade = 1.0f;
    {
        int end, start;

        end = (self->sprt.anim.nearStart + self->sprt.anim.depthRange) * 2;
        if (self->sprt.anim.nearStart) {
            start = self->sprt.anim.nearStart * 2;
            if (depth < start)
                return;
            if (depth < end)
                /* (float): ints on both sides, and the ratio is a float */
                fade = (float)(depth - start) / (self->sprt.anim.depthRange * 2);
        }
        start = (self->sprt.farEnd - self->sprt.anim.depthRange) * 2;
        if (self->sprt.farEnd) {
            end = self->sprt.farEnd * 2;
            if (end < depth)
                return;
            if (start < depth)
                fade = fpu_absInPlace(depth - end) / (self->sprt.anim.depthRange * 2);
        }
    }
    if (self->sprt.anim.frameNum)
        /* (float): as above */
        fade *= (float)(self->sprt.anim.frameNum - self->sprt.anim.frameNo)
                / self->sprt.anim.frameNum;
    if (linkOn(&self->sprt.anim) == 1 && ((self->sprt.anim.link->flags >> LINK_FADE_BIT) & 1))
        fade *= self->sprt.anim.link->factor;

    {
        int texW, texH;
        int texId;
        float du, dv, u0, v0;

        texId = func_00151398(D_004664A0, self->sprt.anim.texArg,
                              (self->sprt.anim.lod >= 3) ? 2 : 1);
        func_002D5080(&D_004A4128[texId].buf[D_007474A0.frame & 1], &texW, &texH);
        /* (float): the inner division stays one of ints, the outer is one of floats */
        du = (float)(texW / self->sprt.anim.cols) / texW;
        dv = (float)(texH / self->sprt.anim.rows) / texH;     /* (float): as above */
        u0 = (self->sprt.anim.cell % self->sprt.anim.cols) * du;
        v0 = (self->sprt.anim.cell / self->sprt.anim.cols) * dv;
        if (self->sprt.anim.u.flags & FXTRAIL_FLIP_A) {
            u0 += du;
            du = -du;
        }
        if (self->sprt.anim.u.flags & FXTRAIL_FLIP_B) {
            v0 += dv;
            dv = -dv;
        }

        FxTrailColor col = colorScale(self->sprt.anim.color, 128.0f);
        clampColor(col, 0.0f, 255.0f);
        /* byte[0]: retail loads only the low byte of the flags here (0x2EB580). */
        if (self->sprt.anim.owner && !noOwnerAlpha(self->sprt.anim.u.byte[0])) {
            FxTrailOwner *o = self->sprt.anim.owner;

            col.a *= o->alpha * (o->fadeA / 255.0f) * (o->fadeB / 255.0f) * (o->fadeC / 255.0f);
        } else {
            col.a *= fade;
        }

        {
            unsigned char r = col.r;
            unsigned char g = col.g;
            unsigned char b = col.b;
            unsigned char a = col.a;
            int n = self->side;
            int verts = n * (n - 1) * 2;     /* x 3 by shifts after the multiply (0x2EB630) */
            int num = verts * 3;
            unsigned int edge;
            PktQw *pk = (PktQw *)PostInc_D_00566E10_0015B0F0_15B0F0((num + 10) * 16);

            if (pk != 0) {
                PktQw *p = pk;
                unsigned int i, j, k, alpha;
                int iip;
                int zmsk;

                /* (unsigned int): widened to the 64-bit lo without its sign */
                p->s.lo = (unsigned int)((num + 9) | DMATAG_CNT);
                p->s.wC = (num + 9) | 0x50000000;
                p->s.w8 = 0;
                PktQw *gif = p + 1;          /* its own register, a1 (0x2EB6B0, 0x2EB750) */

                edge = 0;
                if (self->edgeFade) {
                    iip = 1;
                    if (self->edgeFade == 1)
                        edge = a;
                    else if (self->edgeFade == 2)
                        edge = a >> 1;
                    else if (self->edgeFade == 3)
                        edge = a >> 2;
                } else {
                    iip = 0;
                }
                D_0061B7A0 = 0;
                /* (unsigned long): the tag is 64 bits wide */
                gif[0].s.lo = ((((unsigned long)iip << 3) | 0x54) << 47) | (0x8002UL << 45) | 5;
                gif[0].s.w8 = GS_AD;
                gif[0].s.wC = 0;
                gif[1].ad.data = 0;
                gif[1].ad.addr = GS_CLAMP_1;
                p = gif + 2;
                if (self->sprt.anim.u.flags & FXTRAIL_ZTST_ALWAYS)
                    p = pktAd(p, GS_TEST_1, GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS));
                else
                    p = pktAd(p, GS_TEST_1, GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL));
                zmsk = quadFlag(&self->sprt, FXTRAIL_NO_ZTEST) == 0;
                p = pktAd(p, GS_ZBUF_1, GS_SET_ZBUF(0xF8, GS_PSM_Z16S, zmsk));
                func_003002B0(&self->sprt.anim, p);
                p++;
                p = pktAd(p, GS_TEX0_1, func_00151368(D_004664A0, texId));
                /* (unsigned int): num is widened without its sign */
                p = pktTag(p, (unsigned int)num | (0x8000UL << 45) | GIFTAG_EOP, GS_AD);

                alpha = a;
                for (i = 0; i < self->side - 1; i++) {
                    int skip = 2;

                    for (j = 0; j < self->side; j++) {
                        for (k = i; k < i + 2; k++) {
                            float x, y, s, t;
                            int xyz[4] __attribute__((aligned(16)));
                            EspQ q;

                            if (self->edgeFade) {
                                if (j == 0 || j == self->side - 1 || k == 0 || k == self->side - 1)
                                    alpha = 0;
                                else if (j == 1 || j == self->side - 2 || k == 1
                                         || k == self->side - 2)
                                    alpha = edge;
                                else
                                    alpha = a;
                            }
                            /* (float): a fraction of the grid, from ints */
                            x = (float)j / (self->side - 1);
                            y = (float)k / (self->side - 1);    /* (float): as above */
                            s = u0 + du * x * self->uScale + self->uOfs;
                            t = v0 + dv * y * self->vScale + self->vOfs;
                            if (!func_002EAAA8(&self->sprt, x, y, (EspQuadVtx *)xyz, &q.f))
                                skip |= 1;
                            p = pktST(p, s * q.f, t * q.f);
                            p = pktAd(p, GS_RGBAQ, GS_SET_RGBAQ(r, g, b, alpha & 0xFF, q.u));
                            if (skip & 7)
                                p = pktAd(p, GS_XYZ3, GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4));
                            else
                                p = pktAd(p, GS_XYZ2, GS_SET_XYZ(xyz[0], xyz[1], xyz[2] >> 4));
                            skip <<= 1;
                        }
                    }
                }
                p = pktTag(p, (0x8000UL << 45) | GIFTAG_EOP | 1, GS_AD);
                p = pktAd(p, GS_ZBUF_1, GS_SET_ZBUF(0xF8, GS_PSM_Z16S, 0));
                func_002FF748(&self->sprt.anim, depth, pk, 0);
            }
        }
    }
}

}
