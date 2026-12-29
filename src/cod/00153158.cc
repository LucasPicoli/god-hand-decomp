/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C, with float arguments for fClamp, 429 instructions for retail's
 * 428. fp_hazard_rules "fdivdep,div1,mtc1,sqrt"; without one rule of the four: fdivdep 425,
 * div1 427, mtc1 427, sqrt 427 instructions for 428. -fno-exceptions: no exception frame. */
extern "C" {

#include "godhand/capVu0.h"
#include "godhand/cModel.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/drawPrim.h"
#include "godhand/gameWork.h"
#include "godhand/libm.h"
#include "godhand/mtx.h"
#include "godhand/quat.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

static __inline__ float fMax(const float &a, const float &b)
{
    return a < b ? b : a;
}

static __inline__ float fMin(const float &a, const float &b)
{
    return a < b ? a : b;
}

/* a held between lo and hi, every value by const reference: retail stores each 1.0 limit to the
 * stack (0x1532C0, 0x1532F4) and never reads it back; by value, 427 for 428 instructions. */
static __inline__ float fClamp(const float &a, const float &lo, const float &hi)
{
    return fMin(fMax(a, lo), hi);
}

/* *d = a * b, the Hamilton product (0x153564..0x153618). */
static __inline__ void quat_mul(cVec *d, cVec *a, cVec *b)
{
    d->x = a->y * b->z - a->z * b->y + a->x * b->w + a->w * b->x;
    d->y = a->z * b->x - a->x * b->z + a->y * b->w + a->w * b->y;
    d->z = a->x * b->y - a->y * b->x + a->z * b->w + a->w * b->z;
    d->w = a->w * b->w - a->x * b->x - a->y * b->y - a->z * b->z;
}

/* Two-bone IK: turns a and its child b so the chain reaches c. While bit 0 of D_00747A2C is set,
 * the distance a-c is scaled by 1 - (byte at GameWork 0xDF - 128) / 128 (0x153200). Both joint
 * angles stay 0 when that distance is not below the two bone lengths' sum (0x15325C); otherwise
 * each cosine is clamped to [-1, 1] before capVu0Acos (0x1532B4..0x153310). With bit 0 set it
 * also calls the circle draw for the three joints (0x153474) and the arrow draw for two axes
 * (0x1534F4). a and b get new matrices; a keeps its position (saved at 0x153628, put back at
 * 0x1536E0) and b's position is then its anchor through a's matrix (0x1537C0). */
__attribute__((section(".text.func_00153158")))
void func_00153158(cParts *a, cParts *b, cParts *c)
{
    cVec d;
    float dist;
    float la, lb;
    float angA, angB;
    cVec *boneQuat;

    {
        cVec t;
        cVec *from = a->pos;
        cVec *to = c->pos;

        /* the zero store and the copy of t as these statements: with VU0_ZERO_VSUB_XYZ_MEM,
         * VU0_LQC2 and VU0_SQC2_MEM, 4 words differ */
        VU0_SQC2_VF0_MEM(&t, 0);
        VU0_VSUB_XYZ_MEM(&t, 0, from, to);
        VU0_LQC2_SQC2_MEM(4, &d, &t);
    }
    cVec q;
    cVec r;
    cVec dir;
    cVec *dirp;
    CVEC_TEMPS;

    dist = __builtin_sqrtf(capVu0LengthSq(&d));
    /* GAMEWORK_AT in all three tests; with D_00747A2C.unk00 13 words differ */
    if (GAMEWORK_AT(unk58C) & 1) {
        /* summed in its own variable: `dist += ...` swaps the add's operands, 1 word differs
         * (0x153240) */
        float stretched =
            -((float)D_007474A0.unk0DF - 128.0f) * 0.0078125f * dist;

        stretched += dist;
        dist = stretched;
    }
    la = a->boneLen;
    lb = b->boneLen;
    angA = 0.0f;
    angB = 0.0f;
    if (dist < la + lb) {
        float cosA = (la * la + dist * dist - lb * lb) / (2.0f * la * dist);
        float cosB = (dist * dist + lb * lb - la * la) / (2.0f * dist * lb);

        angA = capVu0Acos(fClamp(cosA, -1.0f, 1.0f));
        angB = capVu0Acos(fClamp(cosB, -1.0f, 1.0f));
    }
    /* bound before the copy of D_003BD8A0 (0x153320) and used at both calls; with the address
     * written out at both, 4 words differ */
    boneQuat = &a->boneQuat;
    CVEC_COPY(q, &D_003BD8A0);
    Quat_rotatePoint(&d, boneQuat, &q);
    CVEC_ZERO(r);
    capVu0ApplyMatrixXYZ(&r, a->mtx, &d);
    /* &dir is formed once, here (0x15335C), and used again at 0x1534E4, 0x153540 and 0x1536E0;
     * with &dir written out at each use: 427 for 428 instructions */
    dirp = &dir;
    cVec_unitOf(&ret_, &r);
    CVEC_COPY(dir, &ret_);
    cVec_copy3(&r, &dir);
    CVEC_SUB(c->pos, a->pos);
    cVec_unitOf(&tmp_, &ret_);
    CVEC_COPY(dir, &tmp_);
    if (GAMEWORK_AT(unk58C) & 1) {
        /* &pos->x: the position as floats */
        Circle_line2(&a->pos->x, 0.2f, 0x808CE6F0, 1, 1);
        Circle_line2(&b->pos->x, 0.2f, 0x80998877, 1, 1);
        Circle_line2(&c->pos->x, 0.2f, 0x80FACE87, 1, 1);
    }
    func_0015ABA0(&q, &r, dirp);
    if (GAMEWORK_AT(unk58C) & 1) {
        /* CVEC_ADD written out without its bound second operand: with CVEC_ADD for both, 431
         * for 428 instructions */
        {
            cVec *pos = a->pos;

            VU0_LQC2(4, pos, 0);
            VU0_SQC2_MEM(4, &tmp_, 0);
            VU0_VADD_XYZ_IP(&tmp_, 0, &r);
            VU0_LQC2(4, &tmp_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
            drawArrow(pos, &ret_, 0x807FFF00);
        }
        {
            cVec *pos = a->pos;

            VU0_LQC2(4, pos, 0);
            VU0_SQC2_MEM(4, &tmp_, 0);
            VU0_VADD_XYZ_IP(&tmp_, 0, dirp);
            VU0_LQC2(4, &tmp_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
            drawArrow(pos, &ret_, 0x807FFF00);
        }
    }
    quat_mul(&r, &q, boneQuat);
    cVec_set4(&q, r.x, r.y, r.z, r.w);
    Quaternion_SetRotationAxis(&r, &d, -angA);
    CVEC_COPY(dir, a->pos);
    quat_mul(&ret_, &q, &r);
    /* (float (*)[4]): MtxInitRotQuaternion takes float[4][4] and cParts.mtx is float[16] */
    MtxInitRotQuaternion((float (*)[4])a->mtx, &ret_.x);
    cVec_copy3(a->pos, &dir);
    Quaternion_SetRotationAxis(&r, &d, angB);
    quat_mul(&ret_, &q, &r);
    MtxInitRotQuaternion((float (*)[4])b->mtx, &ret_.x);
    sceVu0ApplyMatrix(b->pos, a->mtx, b->anchor);
}
}
