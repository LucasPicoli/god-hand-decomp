/* sn-2.95.3-136 matched TU. */

extern "C" {

#include "godhand/espSprite.h"
#include "godhand/espDraw.h"
#include "godhand/cFxTrail.h"
#include "godhand/cObjGround.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/gameWork.h"
#include "godhand/gsPacket.h"
#include "godhand/GsImageObj.h"
#include "godhand/mdlPkt.h"
#include "godhand/drawQueue.h"
#include "godhand/texBank.h"

/* The draw method of the effect sprite node: fades it by depth, age, link and owner, and queues
 * one GS triangle strip of four textured corners. */
__attribute__((section(".text.func_002F34B0")))
void func_002F34B0(EspAnim *self)
{
    if (self->u.flags & FXTRAIL_HIDDEN)
        return;
    if (self->owner && (self->owner->flags & 2) && !noOwnerAlpha(self->u.flags))
        return;

    int scaled = 0;
    int depth;
    float fade;

    {
        cVec scale;

        CVEC_ZERO(scale);
        if (cObjLink_isOn(&self->link) == 1 && (self->link->flags & LINK_SCALE)) {
            cVec v;

            scaled = 1;
            CopyVec16From20_B62E0(&v, &self->base);
            CVEC_ASSIGN_VEC(scale, v);
            VU0_LQC2_SQC2_MEM(4, &v, &scale);
            CVEC_MUL_SCALAR(v, self->link->scale);
            cNode_setLocalScale(&self->base, &v);
        }
        if (!(self->u.flags & FXTRAIL_USE_CAMERA))
            depth = func_002FE8A0(self, D_0061B6A0);
        else
            depth = func_002FE0D8(self, D_0061B6A0);
        if (scaled == 1)
            cNode_setLocalScale(&self->base, &scale);
    }
    if (depth < 0)
        return;

    /* Depth fade: in over depthRange from nearStart, out over the last depthRange before farEnd,
     * all in units of 2. */
    fade = 1.0f;
    int end, start;

    end = (self->nearStart + self->depthRange) * 2;
    if (self->nearStart) {
        start = self->nearStart * 2;
        if (depth < start)
            return;
        if (depth < end)
            /* (float): ints on both sides, and the ratio is a float */
            fade = (float)(depth - start) / (self->depthRange * 2);
    }
    start = (self->farEnd - self->depthRange) * 2;
    if (self->farEnd) {
        end = self->farEnd * 2;
        if (end < depth)
            return;
        if (start < depth) {
            /* Retail takes abs.s in place, before it forms the divisor (0x2F36C8). */
            fade = fpu_absInPlace(depth - end) / (self->depthRange * 2);
        }
    }
    if (self->frameNum)
        /* (float): both are integers here too */
        fade *= (float)(self->frameNum - self->frameNo) / self->frameNum;
    if (cObjLink_isOn(&self->link) == 1 && ((self->link->flags >> LINK_FADE_BIT) & 1))
        fade *= self->link->factor;

    PktQw *p = (PktQw *)PostInc_D_00566E10_0015B0F0_15B0F0(0x140);
    if (p != 0) {
        PktQw *head = p;
        int texId;
        int texW, texH;
        float du, dv, u0, v0;
        unsigned long rgba;
        int zmsk;

        p->s.wC = 0x50000013;
        p->s.lo = 0x10000013;
        p->s.w8 = 0;
        p++;
        p->s.lo = (0x8152UL << 45) | 0x8012;
        p->s.w8 = GS_AD;
        p->s.wC = 0;
        p++;
        if (self->u.flags & FXTRAIL_ZTST_ALWAYS)
            p->ad.data = GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS);
        else
            p->ad.data = GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, GS_ZTST_GEQUAL);
        p->ad.addr = GS_TEST_1;
        p++;
        if (self->u.flags & FXTRAIL_NO_ZTEST)
            zmsk = 0;
        else
            zmsk = 1;
        p->ad.data = GS_SET_ZBUF(0xF8, GS_PSM_Z16S, zmsk);
        p->ad.addr = GS_ZBUF_1;
        p++;
        func_003002B0(self, p);
        p++;
        p->ad.data = 0;
        p->ad.addr = GS_CLAMP_1;
        p++;
        texId = func_00151398(D_004664A0, self->texArg, (self->lod >= 3) ? 2 : 1);
        p->ad.data = func_00151368(D_004664A0, texId);
        p->ad.addr = GS_TEX0_1;
        p++;

        func_002D5080(&D_004A4128[texId].buf[D_007474A0.frame & 1], &texW, &texH);
        /* (float): ints on both sides again; the inner division stays one of ints */
        du = (float)(texW / self->cols) / texW;
        dv = (float)(texH / self->rows) / texH;
        u0 = (self->cell % self->cols) * du;
        v0 = (self->cell / self->cols) * dv;
        if (self->u.flags & FXTRAIL_FLIP_A) {
            u0 += du;
            du = -du;
        }
        if (self->u.flags & FXTRAIL_FLIP_B) {
            v0 += dv;
            dv = -dv;
        }

        p->st.s = u0 * D_0061B7A8[0].f;
        p->st.t = v0 * D_0061B7A8[0].f;
        p->ad.addr = GS_ST;
        p++;

        FxTrailColor col = colorScale(self->color, 128.0f);
        clampColor(col, 0.0f, 255.0f);
        if (self->owner && !noOwnerAlpha(self->u.flags)) {
            FxTrailOwner *o = self->owner;

            col.a *= o->alpha * (o->fadeA / 255.0f) * (o->fadeB / 255.0f) * (o->fadeC / 255.0f);
        } else {
            col.a *= fade;
        }
        /* (unsigned char): the fields are bytes and the macro does not mask them; retail does
         * (andi 0xFF, 0x2F3B98 to 0x2F3BB0) */
        rgba = GS_SET_RGBAQ((unsigned char)col.r, (unsigned char)col.g, (unsigned char)col.b,
                            (unsigned char)col.a, 0);

        /* (unsigned long): Q is the upper half of the 64-bit value, and u has only 32 bits */
        p->ad.data = rgba | ((unsigned long)D_0061B7A8[0].u << 32);
        p->rgbaq.q = D_0061B7A8[0].f;
        p->ad.addr = GS_RGBAQ;
        p++;
        p->ad.data = GS_SET_XYZ(D_0061B6A0[0].x, D_0061B6A0[0].y, D_0061B6A0[0].z >> 4);
        p->ad.addr = GS_XYZ2;
        p++;
        p->st.s = (u0 + du) * D_0061B7A8[1].f;
        p->st.t = v0 * D_0061B7A8[1].f;
        p->ad.addr = GS_ST;
        p++;
        /* (unsigned long): as for the first corner */
        p->ad.data = rgba | ((unsigned long)D_0061B7A8[1].u << 32);
        p->rgbaq.q = D_0061B7A8[1].f;
        p->ad.addr = GS_RGBAQ;
        p++;
        p->ad.data = GS_SET_XYZ(D_0061B6A0[1].x, D_0061B6A0[1].y, D_0061B6A0[1].z >> 4);
        p->ad.addr = GS_XYZ2;
        p++;
        p->st.s = u0 * D_0061B7A8[2].f;
        p->st.t = (v0 + dv) * D_0061B7A8[2].f;
        p->ad.addr = GS_ST;
        p++;
        /* (unsigned long): as for the first corner */
        p->ad.data = rgba | ((unsigned long)D_0061B7A8[2].u << 32);
        p->rgbaq.q = D_0061B7A8[2].f;
        p->ad.addr = GS_RGBAQ;
        p++;
        p->ad.data = GS_SET_XYZ(D_0061B6A0[2].x, D_0061B6A0[2].y, D_0061B6A0[2].z >> 4);
        p->ad.addr = GS_XYZ2;
        p++;
        p->st.s = (u0 + du) * D_0061B7A8[3].f;
        p->st.t = (v0 + dv) * D_0061B7A8[3].f;
        p->ad.addr = GS_ST;
        p++;
        /* (unsigned long): as for the first corner */
        p->ad.data = rgba | ((unsigned long)D_0061B7A8[3].u << 32);
        p->rgbaq.q = D_0061B7A8[3].f;
        p->ad.addr = GS_RGBAQ;
        p++;
        p->ad.data = GS_SET_XYZ(D_0061B6A0[3].x, D_0061B6A0[3].y, D_0061B6A0[3].z >> 4);
        p->ad.addr = GS_XYZ2;
        p++;
        p->ad.data = GS_SET_ZBUF(0xF8, GS_PSM_Z16S, 0);
        p->ad.addr = GS_ZBUF_1;
        func_002FF748(self, depth, head, 0);
    }
}

}
