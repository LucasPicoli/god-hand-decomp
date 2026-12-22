/* sn-2.95.3-136 matched TU. */
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"
#include "godhand/drawPrim.h"
#include "godhand/gsPacket.h"
#include "godhand/globals.h"

/* ret_ = m * d, xyz (CVEC_SET_APPLY's body without its pointers or its operator=: bound
 * pointers make a copy of &tmp_ per corner, which retail doesn't have). CVEC_SET_APPLY on each
 * corner instead: 260 for 253 instructions. */
#define QUAD_APPLY(d, m)                                        \
    {                                                           \
        VU0_LQC2(4, &(d), 0);                                   \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        sceVu0ApplyMatrix(&tmp_, m, &tmp_);                     \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
    }

/* v[k] *= *s, xyz (operator*= by a vector; retail loads v[k] at its offset from v: loaded from
 * &(v)[k], 14 words differ (of 253)). */
#define QUAD_SCALE(v, k, s)                                     \
    {                                                           \
        VU0_LQC2(4, v, (k) * 16);                               \
        VU0_LQC2(5, s, 0);                                      \
        VU0_VMUL_XYZ(4, 4, 5);                                  \
        VU0_SQC2_MEM(4, &(v)[k], 0);                            \
    }

/* r = a + *b, xyz, built in the temporary t (operator+ with its own return slot r). Not CVEC_ADD:
 * its temporary is tmp_, which holds the offset here. */
#define QUAD_ADD(r, t, a, b)                                    \
    {                                                           \
        VU0_LQC2(4, &(a), 0);                                   \
        VU0_SQC2_MEM(4, &(t), 0);                               \
        VU0_VADD_XYZ_IP(&(t), 0, b);                            \
        VU0_LQC2(4, &(t), 0);                                   \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

/* d = s, xyz, for the corners retail copies without operator='s self-check. CVEC_FROM_RET for
 * q[1] to q[3], or CVEC_ASSIGN_VEC from sum: 256 for 253 instructions either way. */
#define COPY_XYZ(d, s)                                          \
    {                                                           \
        (d).x = (s).x;                                          \
        (d).y = (s).y;                                          \
        (d).z = (s).z;                                          \
    }

/* Queue a quad of half sizes hw and hh at depth z with Gp_draw_poly4 (0x15CCCC): its corners
 * are turned by MtxInitRotVec with the angles (0, 0, angle) (0x15CA00), scaled in x by the
 * screen width (gsPacket.h:56) / 640 / 0.93333334 and in y by D_00586B88 (0x15CB50..0x15CB80),
 * then moved by (x, y). With flags bit 0 set, the left corners' x is 0 before the turn
 * (0x15CA40). The operator= self-checks on q[0] (0x15CA70, 0x15CBF4) never skip; retail has
 * none on q[1] to q[3]. func_00307388 calls it (0x3076A4). */
__attribute__((section(".text.func_0015C928")))
void func_0015C928(int color, void *ctx, int a5, int a6, unsigned int flags,
                   float x, float y, float z, float hw, float hh, float angle)
{
    cVec q[4];
    cVec rv;
    float m[16] __attribute__((aligned(16)));
    CVEC_TEMPS;
    /* operator+'s return slot and temporary: retail puts them after ret_ and tmp_ (0xB0, 0xC0);
     * declared before CVEC_TEMPS, 57 words differ (of 253) */
    cVec sum;
    cVec work;
    cVec *v;
    int i;

    /* retail zeroes the corners in a counted loop (0x15C9C8..0x15C9D8); CVEC_ZERO on each
     * corner: 247 for 253 instructions; for (i = 0; i < 4; i++): 251 for 253 */
    v = q;
    i = 3;
    do {
        VU0_SQC2_VF0(v, 0);
        v++;
    } while (--i != -1);
    rv.x = 0.0f;
    rv.y = 0.0f;
    rv.z = angle;
    {
        /* retail stores w through &rv, the pointer it passes on (0x15CA04); rv.w = 1.0f: 252 for
         * 253 instructions; CVEC_INIT_XYZ(rv, 0.0f, 0.0f, angle) for all four stores: 45 words
         * differ (of 253) */
        cVec *p = &rv;

        p->w = 1.0f;
    }
    MtxInitRotVec(m, &rv, 0);
    q[0].x = -hw;
    q[0].y = -hh;
    q[0].z = z;
    q[1].x = hw;
    q[1].y = -hh;
    q[1].z = z;
    q[2].x = -hw;
    q[2].y = hh;
    q[2].z = z;
    q[3].x = hw;
    q[3].y = hh;
    q[3].z = z;
    if (flags & 1) {
        q[0].x = 0.0f;
        q[2].x = 0.0f;
    }
    QUAD_APPLY(q[0], m);
    CVEC_FROM_RET(q[0]);
    QUAD_APPLY(q[1], m);
    COPY_XYZ(q[1], ret_);
    QUAD_APPLY(q[2], m);
    COPY_XYZ(q[2], ret_);
    QUAD_APPLY(q[3], m);
    COPY_XYZ(q[3], ret_);
    /* the scale is built in ret_'s slot and the offset in tmp_'s, as retail's frame has them
     * (0x15CB78, 0x15CBC4) */
    ret_.x = D_003C1180 / 640.0f / 0.93333334f;
    ret_.y = D_00586B88;
    {
        /* retail stores z and w through &ret_ (0x15CB7C, 0x15CB80); ret_.z and ret_.w directly:
         * 17 words differ (of 253); CVEC_INIT_XYZ(ret_, ..., 1.0f) for all four: 13 words differ
         * (of 253) */
        cVec *p = &ret_;

        p->z = 1.0f;
        p->w = 1.0f;
    }
    QUAD_SCALE(q, 0, &ret_);
    QUAD_SCALE(q, 1, &ret_);
    QUAD_SCALE(q, 2, &ret_);
    QUAD_SCALE(q, 3, &ret_);
    tmp_.x = x;
    tmp_.y = y;
    tmp_.z = 0.0f;
    {
        /* retail stores w through &tmp_ (0x15CBD0); tmp_.w directly: 2 words differ (of 253);
         * CVEC_INIT_XYZ(tmp_, x, y, 0.0f) for all four: 3 words differ (of 253) */
        cVec *p = &tmp_;

        p->w = 1.0f;
    }
    QUAD_ADD(sum, work, q[0], &tmp_);
    CVEC_ASSIGN_VEC(q[0], sum);
    QUAD_ADD(sum, work, q[1], &tmp_);
    COPY_XYZ(q[1], sum);
    QUAD_ADD(sum, work, q[2], &tmp_);
    COPY_XYZ(q[2], sum);
    QUAD_ADD(sum, work, q[3], &tmp_);
    COPY_XYZ(q[3], sum);
    Gp_draw_poly4(q, color, 1, ctx, a5, a6);
}
