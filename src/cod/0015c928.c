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

/* Queue a quad of half sizes hw and hh at depth z with Gp_draw_poly4 (0x15CCCC): its corners
 * are turned by MtxInitRotVec with the angles (0, 0, angle) (0x15CA00), scaled in x by the
 * screen width / 640 / 0.93333334 and in y by the screen height / 480 (0x15CB50..0x15CB80),
 * then moved by (x, y). With flags bit 0 set, the left corners' x is 0 before the turn
 * (0x15CA40). cVec_copy3's self-check stays only on q[0] (0x15CA70, 0x15CBF4), where it never
 * skips; the compiler folds it on q[1] to q[3]. func_00307388 calls it (0x3076A4). */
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
    for (i = 3; i != -1; i--) {
        VU0_SQC2_VF0(v, 0);
        v++;
    }
    cVec_set4(&rv, 0.0f, 0.0f, angle, 1.0f);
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
    cVec_copy3(&q[0], &ret_);
    QUAD_APPLY(q[1], m);
    cVec_copy3(&q[1], &ret_);
    QUAD_APPLY(q[2], m);
    cVec_copy3(&q[2], &ret_);
    QUAD_APPLY(q[3], m);
    cVec_copy3(&q[3], &ret_);
    /* the scale is built in ret_'s slot and the offset in tmp_'s, as retail's frame has them
     * (0x15CB78, 0x15CBC4) */
    cVec_set4(&ret_, D_003C1180 / 640.0f / 0.93333334f, D_00586B88, 1.0f, 1.0f);
    QUAD_SCALE(q, 0, &ret_);
    QUAD_SCALE(q, 1, &ret_);
    QUAD_SCALE(q, 2, &ret_);
    QUAD_SCALE(q, 3, &ret_);
    cVec_set4(&tmp_, x, y, 0.0f, 1.0f);
    QUAD_ADD(sum, work, q[0], &tmp_);
    cVec_copy3(&q[0], &sum);
    QUAD_ADD(sum, work, q[1], &tmp_);
    cVec_copy3(&q[1], &sum);
    QUAD_ADD(sum, work, q[2], &tmp_);
    cVec_copy3(&q[2], &sum);
    QUAD_ADD(sum, work, q[3], &tmp_);
    cVec_copy3(&q[3], &sum);
    Gp_draw_poly4(q, color, 1, ctx, a5, a6);
}
