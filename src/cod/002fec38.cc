/* sn-2.95.3-136 matched TU. */
/* C++: clampColor takes a reference. */

extern "C" {

#include "godhand/espSprite.h"
#include "godhand/cFxTrail.h"
#include "godhand/cObjGround.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/gsPacket.h"
#include "godhand/espDraw.h"
#include "godhand/GsImageObj.h"
#include "godhand/mdlPkt.h"
#include "godhand/drawQueue.h"
#include "godhand/texBank.h"

/* func_003002B0's switch, inlined: retail has it here with its own jump table (D_0044FA60,
 * 0x2FF36C). Writes ALPHA_1 at p and returns the next qword. The helper is our guess. */
static inline PktQw *espPktAlpha(EspAnim *self, PktQw *p)
{
    /* (unsigned char): the field is a char and retail loads it unsigned (lbu, 0x2FF35C) */
    unsigned int sel = (unsigned char)self->unk247[0];

    switch (sel) {
    case 0:  p->ad.data = GS_SET_ALPHA(0, 1, 0, 1, 0x80); break;
    case 1:  p->ad.data = GS_SET_ALPHA(0, 2, 0, 1, 0x80); break;
    case 2:  p->ad.data = GS_SET_ALPHA(1, 0, 2, 2, 0x80); break;
    case 3:  p->ad.data = GS_SET_ALPHA(1, 0, 0, 1, 0x80); break;
    case 4:  p->ad.data = GS_SET_ALPHA(1, 2, 0, 1, 0x80); break;
    case 5:  p->ad.data = GS_SET_ALPHA(0, 2, 2, 1, 0x80); break;
    case 6:  p->ad.data = GS_SET_ALPHA(1, 2, 0, 0, 0x80); break;
    case 7:  p->ad.data = GS_SET_ALPHA(2, 1, 0, 1, 0x80); break;
    case 8:  p->ad.data = GS_SET_ALPHA(0, 1, 2, 2, 0x80); break;
    case 9:  p->ad.data = GS_SET_ALPHA(2, 0, 0, 1, 0x80); break;
    case 10: p->ad.data = GS_SET_ALPHA(2, 1, 0, 0, 0x80); break;
    default:
        /* (unsigned char): as above (lbu, 0x2FF468) */
        func_002D9F68(self, D_0044FA38, (unsigned char)self->unk102, sel);
        break;
    }
    p->ad.addr = GS_ALPHA_1;
    return p + 1;
}

/* The draw method of a sprite node that inlines its blend switch: fades it by depth, age and link
 * or, with an owner and flags bit 7 clear, by the owner alone (to 0 when it has flag 2), and queues
 * one GS triangle strip of four textured corners. Nothing is drawn when the node is hidden; when
 * its alpha is under 0.001; when the projection returns a negative depth; outside the depth range;
 * or when the packet heap is full. */
__attribute__((section(".text.func_002FEC38")))
void func_002FEC38(EspSprtNode *self)
{
    if (self->anim.u.flags & FXTRAIL_HIDDEN)
        return;
    if (self->anim.color.a < 0.001f)
        return;

    int scaled = 0;
    int depth;
    float fade;

    {
        cVec scale;

        CVEC_ZERO(scale);
        if (linkOn(&self->anim) == 1 && (self->anim.link->flags & LINK_SCALE)) {
            cVec v;

            scaled = 1;
            CopyVec16From20_B62E0(&v, &self->anim.base);
            CVEC_ASSIGN_VEC(scale, v);
            VU0_LQC2_SQC2_MEM(4, &v, &scale);
            CVEC_MUL_SCALAR(v, self->anim.link->scale);
            cNode_setLocalScale(&self->anim.base, &v);
        }
        if (!(self->anim.u.flags & FXTRAIL_USE_CAMERA))
            depth = func_002FE8A0(self, D_0061B760);
        else
            depth = func_002FE0D8(self, D_0061B760);
        if (scaled == 1)
            cNode_setLocalScale(&self->anim.base, &scale);
    }
    if (depth < 0)
        return;

    /* Depth fade: in over depthRange from nearStart, out over the last depthRange before farEnd,
     * all in units of 2. */
    fade = 1.0f;
    int end, start;

    end = (self->anim.nearStart + self->anim.depthRange) * 2;
    if (self->anim.nearStart) {
        start = self->anim.nearStart * 2;
        if (depth < start)
            return;
        if (depth < end)
            /* (float): ints on both sides, and the ratio is a float */
            fade = (float)(depth - start) / (self->anim.depthRange * 2);
    }
    start = (self->farEnd - self->anim.depthRange) * 2;
    if (self->farEnd) {
        end = self->farEnd * 2;
        if (end < depth)
            return;
        if (start < depth) {
            /* Retail takes abs.s in place, before it forms the divisor (0x2FEE5C). */
            fade = fpu_absInPlace(depth - end) / (self->anim.depthRange * 2);
        }
    }
    if (self->anim.frameNum)
        /* (float): both are integers here too */
        fade *= (float)(self->anim.frameNum - self->anim.frameNo) / self->anim.frameNum;
    if (linkOn(&self->anim) == 1 && ((self->anim.link->flags >> LINK_FADE_BIT) & 1))
        fade *= self->anim.link->factor;

    int texW, texH;
    float du, dv, u0, v0;
    int texId = func_00151398(D_004664A0, self->anim.texArg, (self->anim.lod >= 3) ? 2 : 1);

    func_002D5080(&D_004A4128[texId].buf[D_007474A0.frame & 1], &texW, &texH);
    /* (float): the inner division stays one of ints, the outer is one of floats */
    du = (float)(texW / self->anim.cols) / texW;
    dv = (float)(texH / self->anim.rows) / texH;     /* (float): as above */
    u0 = (self->anim.cell % self->anim.cols) * du;
    v0 = (self->anim.cell / self->anim.cols) * dv;
    if (self->anim.u.flags & FXTRAIL_FLIP_A) {
        u0 += du;
        du = -du;
    }
    if (self->anim.u.flags & FXTRAIL_FLIP_B) {
        v0 += dv;
        dv = -dv;
    }

    FxTrailColor col = colorScale(self->anim.color, 128.0f);
    clampColor(col, 0.0f, 255.0f);
    /* Two ifs, each with its own fade: retail loads 255.0f again for the owner's fades (0x2FF17C).
     * With the two tests in one if, it is shared with the clamp: 706 for 708 instructions. */
    if (self->anim.owner) {
        FxTrailOwner *o = self->anim.owner;

        if (!noOwnerAlpha(self->anim.u.flags)) {
            if (o->flags & 2)
                col.a = 0.0f;
            else
                col.a *= o->alpha * (o->fadeA / 255.0f) * (o->fadeB / 255.0f) * (o->fadeC / 255.0f);
        } else {
            col.a *= fade;
        }
    } else {
        col.a *= fade;
    }
    unsigned char cr = col.r;
    unsigned char cg = col.g;
    unsigned char cb = col.b;
    unsigned char ca = col.a;

    /* (PktQw *): the heap returns void *, written as quadwords */
    PktQw *pk = (PktQw *)PostInc_D_00566E10_0015B0F0_15B0F0(0x180);
    if (pk != 0) {
        PktQw *p = pk + 1;

        pk->s.lo = DMATAG_CNT | 0x17;
        pk->s.wC = 0x50000017;
        pk->s.w8 = 0;
        D_0061B7A0 = 0;
        p->s.lo = (0x8152UL << 45) | 6;
        p->s.w8 = GS_AD;
        p->s.wC = 0;
        p++;
        if (self->anim.data->flags & ESP_DATA_WRITE_ALPHA)
            p = pktAd(p, GS_FRAME_1, GS_SET_FRAME(0x70, D_003C1180 / 64, 0, 0));
        else
            p = pktAd(p, GS_FRAME_1, GS_SET_FRAME(0x70, D_003C1180 / 64, 0, 0xFF000000));
        p = pktAd(p, GS_CLAMP_1, 0);
        if ((self->anim.u.flags & FXTRAIL_ZTST_ALWAYS) || self->anim.lod == 4)
            p = pktAd(p, GS_TEST_1, GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS));
        else
            p = pktAd(p, GS_TEST_1, GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL));
        int zmsk = quadFlag(self, FXTRAIL_NO_ZTEST) == 0;
        /* p moves on with the blend write: retail forms p + 1 in another register (0x2FF368). */
        pktAd(p, GS_ZBUF_1, GS_SET_ZBUF(0xF8, GS_PSM_Z16S, zmsk));
        p = espPktAlpha(&self->anim, p + 1);
        p = pktAd(p, GS_TEX0_1, func_00151368(D_004664A0, texId));
        p = pktTag(p, GIFTAG_NREG1 | GIFTAG_EOP | 0xC, GS_AD);
        p = pktST(p, u0 * D_0061B7A8[0].f, v0 * D_0061B7A8[0].f);
        p = pktAd(p, GS_RGBAQ, GS_SET_RGBAQ(cr, cg, cb, ca, D_0061B7A8[0].u));
        p = pktAd(p, GS_XYZ2, GS_SET_XYZ(D_0061B760[0].x, D_0061B760[0].y, D_0061B760[0].z >> 4));
        p = pktST(p, (u0 + du) * D_0061B7A8[1].f, v0 * D_0061B7A8[1].f);
        p = pktAd(p, GS_RGBAQ, GS_SET_RGBAQ(cr, cg, cb, ca, D_0061B7A8[1].u));
        p = pktAd(p, GS_XYZ2, GS_SET_XYZ(D_0061B760[1].x, D_0061B760[1].y, D_0061B760[1].z >> 4));
        p = pktST(p, u0 * D_0061B7A8[2].f, (v0 + dv) * D_0061B7A8[2].f);
        p = pktAd(p, GS_RGBAQ, GS_SET_RGBAQ(cr, cg, cb, ca, D_0061B7A8[2].u));
        p = pktAd(p, GS_XYZ2, GS_SET_XYZ(D_0061B760[2].x, D_0061B760[2].y, D_0061B760[2].z >> 4));
        p = pktST(p, (u0 + du) * D_0061B7A8[3].f, (v0 + dv) * D_0061B7A8[3].f);
        p = pktAd(p, GS_RGBAQ, GS_SET_RGBAQ(cr, cg, cb, ca, D_0061B7A8[3].u));
        p = pktAd(p, GS_XYZ2, GS_SET_XYZ(D_0061B760[3].x, D_0061B760[3].y, D_0061B760[3].z >> 4));
        p = pktTag(p, GIFTAG_NREG1 | GIFTAG_EOP | 2, GS_AD);
        p = pktAd(p, GS_ZBUF_1, GS_SET_ZBUF(0xF8, GS_PSM_Z16S, 0));
        pktAd(p, GS_FRAME_1, GS_SET_FRAME(0x70, D_003C1180 / 64, 0, 0));
        func_002FF748(&self->anim, depth, pk, 0);
    }
}

}
