/* sn-2.95.3-136 matched TU. */
/* C++: each vector is declared where it is first used, so the copies land in
 * retail's stack slots (0x2F312C to 0x2F32C8). As plain C, 265 for 264. */
extern "C" {

#include "godhand/espSys.h"
#include "godhand/espSprite.h"
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"
#include "godhand/cNode.h"
#include "godhand/cVec.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* Method-table word at 0x44EFCC. func_002F6CF8 copies the data byte at 0x18C
 * to 0x2B0 (lbu 0x2F6D34, sw 0x2F6D3C). This function loops while i is less
 * than that word (0x2F32CC, 0x2F3450). A zero skips the loop (beqz at
 * 0x2F32D8) and still puts the node back at the position from
 * func_002B6310 (0x2F345C). */
__attribute__((section(".text.EspJitterNode_placeGrid")))
void EspJitterNode_placeGrid(EspJitterNode *self)
{
    cVec p;

    func_002B6310(&p, &self->anim.base);
    cVec r;

    /* Per-block tmp_: CVEC_TEMPS is 266 for 264; the frame record is 265 for 264. */
    CVEC_ZERO(r);
    struct cCamera *cam = D_005CAFF0[0];
    float scale = self->range * 0.01f;
    unsigned int seed = self->seed;
    float inv = 1.0f / scale;
    /* 10.0 is loaded once and kept (0x2F3114). Without ten, 8 words differ (of 264). */
    float ten = 10.0f;
    /* The loop scales by a copy of 10.0 (mov.s at 0x2F32E0). Without ten2, 10 words differ. */
    float ten2;
    cVec e;
    {
        cVec tmp_;

        CVEC_INIT_MUL_S_LATE(e, &cam->eye, ten);
    }
    cVec t;
    {
        cVec tmp_;

        CVEC_INIT_MUL_S_LATE(t, &cam->target, ten);
    }
    cVec d;
    {
        cVec tmp_;

        CVEC_INIT_SUB(d, &t, &e);
    }
    {
        cVec t4;
        cVec t3;
        cVec t2;
        cVec t1;
        cVec tmp_;

        /* &t1 stays in a saved register (0x2F319C). Without it, 266 for 264. */
        cVec *p1 = &t1;
        /* rangeY is loaded before the scale (0x2F3208). Without depth, 3 words differ. */
        float depth;

        cVec_unitOf(&tmp_, &d);
        CVEC_COPY(t1, &tmp_);
        depth = self->rangeY;
        CVEC_INIT_MUL_S_LATE(t2, p1, depth);
        CVEC_INIT_MUL_S(t3, &t2, self->range * 0.01f);
        CVEC_INIT_MUL_S(t4, &t3, 100000.0f);
        cVec_copy3(&d, &t4);
    }
    cVec c;
    {
        cVec tmp_;

        CVEC_COPY(tmp_, &e);
        CVEC_ADD_TO(tmp_, &d);
        CVEC_COPY(c, &tmp_);
    }
    /* &r stays in s5 (0x2F3300). Without rp, 262 for 264. */
    cVec *rp;
    /* &seed stays in s1 (0x2F32FC). Without sdp, 2 words differ. */
    unsigned int *sdp;
    unsigned int i;

    for (i = 0; i < self->atTarget; i++) {
        /* Set after the count test (0x2F32E0, 0x2F32FC, 0x2F3300).
         * Set before the loop, 25 words differ. */
        ten2 = ten;
        sdp = &seed;
        rp = &r;
        r.x = func_0031D108(sdp) * 65535.0f;
        r.y = func_0031D108(sdp) * 65535.0f;
        r.z = func_0031D108(sdp) * 65535.0f;
        {
            cVec q;
            {
                cVec tmp_;

                CVEC_INIT_MUL_S_LATE(q, &p, ten2);
            }
            CVEC_ADD_TO(r, &q);
        }
        VU0_VSUB_XYZ_IP(&r, 0, &c);
        CVEC_MUL_SCALAR(r, inv);
        /* Retail keeps the low 16 bits of each axis (0x2F33B4). */
        r.x = (short)r.x * scale; /* low 16 bits of the axis (0x2F33B4) */
        r.y = (short)r.y * scale; /* low 16 bits of the axis (0x2F33B4) */
        r.z = (short)r.z * scale; /* low 16 bits of the axis (0x2F33B4) */
        CVEC_ADD_TO(r, &c);
        CVEC_MUL_SCALAR(r, 0.1f);
        {
            cVec a;

            /* CVEC_COPY: cVec_copy3 is 270 for 264. */
            CVEC_COPY(a, rp);
            cNode_setLocalTranslation(&self->anim.base, &a);
        }
        /* Draw is declared on EspSprtNode; both nodes start with EspAnim. */
        func_002F34B0((EspSprtNode *)self);
    }
    {
        cVec a;

        /* CVEC_COPY: cVec_copy3 is 269 for 264. */
        CVEC_COPY(a, &p);
        cNode_setLocalTranslation(&self->anim.base, &a);
    }
}

}
