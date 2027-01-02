/* sn-2.95.3-136 matched TU. */
/* C++: clampColor takes a reference. */

extern "C" {

#include "godhand/espSprite.h"
#include "godhand/espDraw.h"
#include "godhand/cFxTrail.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/gameWork.h"
#include "godhand/gsPacket.h"
#include "godhand/GsImageObj.h"
#include "godhand/mdlPkt.h"
#include "godhand/drawQueue.h"
#include "godhand/texBank.h"

/* The draw method of a sprite node with a colour factor per corner: fades it by depth, age and link
 * or, with an owner and flags bit 7 clear, by the owner alone, and queues one GS triangle strip of
 * four textured corners. Nothing is drawn when the node is hidden; when its owner has flag 2 and
 * flags bit 7 is clear; outside the depth range; when the projection returns a negative depth; or
 * when the packet heap is full. */
__attribute__((section(".text.func_002E1A08")))
void func_002E1A08(EspShadeNode *self)
{
    if (self->sprt.anim.u.flags & FXTRAIL_HIDDEN)
        return;
    if (self->sprt.anim.owner && (self->sprt.anim.owner->flags & 2)
        && !noOwnerAlpha(self->sprt.anim.u.flags))
        return;
    int scaled = 0;
    int depth;
    float fade;

    {
        cVec scale;

        CVEC_ZERO(scale);
        if (linkOn(&self->sprt.anim) == 1 && (self->sprt.anim.link->flags & LINK_SCALE)) {
            cVec v;

            scaled = 1;
            CopyVec16From20_B62E0(&v, &self->sprt.anim.base);
            CVEC_ASSIGN_VEC(scale, v);
            VU0_LQC2_SQC2_MEM(4, &v, &scale);
            CVEC_MUL_SCALAR(v, self->sprt.anim.link->scale);
            cNode_setLocalScale(&self->sprt.anim.base, &v);
        }
        if (!(self->sprt.anim.u.flags & FXTRAIL_USE_CAMERA))
            depth = func_002FE8A0(&self->sprt, D_0061B500);
        else
            depth = func_002FE0D8(&self->sprt, D_0061B500);
        if (scaled == 1)
            cNode_setLocalScale(&self->sprt.anim.base, &scale);
    }
    if (depth < 0)
        return;

    /* Depth fade: in over depthRange from nearStart, out over the last depthRange before farEnd,
     * all in units of 2. */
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
            if (start < depth) {
                /* Retail takes abs.s in place, before it forms the divisor (0x2E1C38). */
                fade = fpu_absInPlace(depth - end) / (self->sprt.anim.depthRange * 2);
            }
        }
    }
    if (self->sprt.anim.frameNum)
        /* (float): both sides are integers, and the ratio is a float */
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
        /* (float): ints on both sides again; the inner division stays one of ints */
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
        if (self->sprt.anim.owner && !noOwnerAlpha(self->sprt.anim.u.flags)) {
            FxTrailOwner *o = self->sprt.anim.owner;

            col.a *= o->alpha * (o->fadeA / 255.0f) * (o->fadeB / 255.0f) * (o->fadeC / 255.0f);
        } else {
            col.a *= fade;
        }
        unsigned char r[4], g[4], b[4], a[4];

        {
            unsigned char cr = col.r;
            unsigned char cg = col.g;
            unsigned char cb = col.b;
            unsigned char ca = col.a;
            int i;

            for (i = 0; i < 4; i++) {
                r[i] = (cr * self->shade[i]);
                g[i] = (cg * self->shade[i]);
                b[i] = (cb * self->shade[i]);
                if (self->shadeAlpha)
                    a[i] = (ca * self->shade[i]);
                else
                    a[i] = ca;
            }
        }
        {
            /* (PktQw *): the heap hands out untyped memory */
            PktQw *pk = (PktQw *)PostInc_D_00566E10_0015B0F0_15B0F0(0x180);

            if (pk != 0) {
                PktQw *p = pk;
                int zmsk;

                /* A DMA tag and the VIF DIRECT code, both of 0x17 qwords. */
                p->s.lo = DMATAG_CNT | 0x17;
                p->s.wC = 0x50000017;
                p->s.w8 = 0;
                p++;
                D_0061B7A0 = 0;
                p->s.lo = (0x8172UL << 45) | 6;
                p->s.w8 = GS_AD;
                p->s.wC = 0;
                p++;
                if (self->sprt.anim.data->flags & ESP_DATA_WRITE_ALPHA) {
                    p = pktAd(p, GS_FRAME_1, GS_SET_FRAME(0x70, D_003C1180 / 64, 0, 0));
                } else {
                    p = pktAd(p, GS_FRAME_1, GS_SET_FRAME(0x70, D_003C1180 / 64, 0, 0xFF000000));
                }
                p = pktAd(p, GS_CLAMP_1, 0);
                if ((self->sprt.anim.u.flags & FXTRAIL_ZTST_ALWAYS) || self->sprt.anim.lod == 4) {
                    p = pktAd(p, GS_TEST_1, GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS));
                } else {
                    p = pktAd(p, GS_TEST_1, GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL));
                }
                if (self->sprt.anim.u.flags & FXTRAIL_NO_ZTEST)
                    zmsk = 0;
                else
                    zmsk = 1;
                p = pktAd(p, GS_ZBUF_1, GS_SET_ZBUF(0xF8, GS_PSM_Z16S, zmsk));
                func_003002B0(&self->sprt.anim, p);
                p++;
                p = pktAd(p, GS_TEX0_1, func_00151368(D_004664A0, texId));
                p = pktTag(p, (0x8000UL << 45) | GIFTAG_EOP | 0xC, GS_AD);
                p = pktST(p, u0 * D_0061B7A8[0].f, v0 * D_0061B7A8[0].f);
                p = pktAd(p, GS_RGBAQ, GS_SET_RGBAQ(r[0], g[0], b[0], a[0], D_0061B7A8[0].u));
                p = pktAd(p, GS_XYZ2,
                          GS_SET_XYZ(D_0061B500[0].x, D_0061B500[0].y, D_0061B500[0].z >> 4));
                p = pktST(p, (u0 + du) * D_0061B7A8[1].f, v0 * D_0061B7A8[1].f);
                p = pktAd(p, GS_RGBAQ, GS_SET_RGBAQ(r[1], g[1], b[1], a[1], D_0061B7A8[1].u));
                p = pktAd(p, GS_XYZ2,
                          GS_SET_XYZ(D_0061B500[1].x, D_0061B500[1].y, D_0061B500[1].z >> 4));
                p = pktST(p, u0 * D_0061B7A8[2].f, (v0 + dv) * D_0061B7A8[2].f);
                p = pktAd(p, GS_RGBAQ, GS_SET_RGBAQ(r[2], g[2], b[2], a[2], D_0061B7A8[2].u));
                p = pktAd(p, GS_XYZ2,
                          GS_SET_XYZ(D_0061B500[2].x, D_0061B500[2].y, D_0061B500[2].z >> 4));
                p = pktST(p, (u0 + du) * D_0061B7A8[3].f, (v0 + dv) * D_0061B7A8[3].f);
                p = pktAd(p, GS_RGBAQ, GS_SET_RGBAQ(r[3], g[3], b[3], a[3], D_0061B7A8[3].u));
                p = pktAd(p, GS_XYZ2,
                          GS_SET_XYZ(D_0061B500[3].x, D_0061B500[3].y, D_0061B500[3].z >> 4));
                p = pktTag(p, (0x8000UL << 45) | GIFTAG_EOP | 2, GS_AD);
                p = pktAd(p, GS_ZBUF_1, GS_SET_ZBUF(0xF8, GS_PSM_Z16S, 0));
                pktAd(p, GS_FRAME_1, GS_SET_FRAME(0x70, D_003C1180 / 64, 0, 0));
                func_002FF748(&self->sprt.anim, depth, pk, 0);
            }
        }
    }
}

}
