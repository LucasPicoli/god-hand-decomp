/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C, 216 words differ (of 578).
 * C++ lets the two branches' locals share stack slots. */
extern "C" {

#include "godhand/cloth.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/sceVu0.h"

/* ret_ = m * *a; CVEC_SET_APPLY without its operator=. */
#define APPLY(m, a)                                             \
    {                                                           \
        cVec *a_ = (a);                                         \
        void *m_ = (m);                                         \
        cVec *t_ = &tmp_;                                       \
                                                                \
        VU0_LQC2_SQC2_MEM(4, &tmp_, a_);                        \
        sceVu0ApplyMatrix(t_, m_, t_);                          \
        VU0_LQC2_SQC2_MEM(4, &ret_, t_);                        \
    }

/* Pushes the segment from up to pos out of every volume in at, both ends by the same vector, and
 * stores both ends back. Does nothing when there is no list. Ends at one point count as a segment
 * 1 long along y (0x107450).
 *
 * The point tested is up + unit * t, where t is the centre's projection as a fraction of the
 * segment (0x107600) and unit is the segment's direction (0x107604), so it is the line's nearest
 * point to the centre only when the segment is 1 long.
 *
 * Spheres (type 0): skipped when that point is at least r from the centre, or when both ends are
 * more than r away and the centre projects before up, or at or past pos. Otherwise the ends move
 * along the line from the centre to the point (straight up in y, when it is the centre) until the
 * point is r away.
 *
 * Cylinders (any other type), in the cylinder's frame, y along its axis: the same tests on x and
 * z (0x10794C, 0x1079E0), and also skipped when the point's y is below 0 or above len, or when it
 * is on the axis. The ends move in x and z only and go back through m. */
__attribute__((section(".text.penClothAtCkParallel")))
void penClothAtCkParallel(cVec *pos, cVec *up, CLOTH_AT_INFO *at)
{
    cVec p1 __attribute__((aligned(16)));    /* sqc2 writes these and the branch locals */
    cVec p0 __attribute__((aligned(16)));
    cVec d __attribute__((aligned(16)));
    cVec nd __attribute__((aligned(16)));
    CLOTH_AT_DATA *a;
    unsigned int n;
    float lenSq;
    float len;
    float invLenSq;
    float push;

    CVEC_ZERO(p1);
    CVEC_ZERO(p0);
    CVEC_ZERO(d);
    CVEC_ZERO(nd);
    if (at == 0) {
        return;
    }
    CVEC_ASSIGN(p1, up);
    CVEC_ASSIGN(p0, pos);
    {
        CVEC_TEMPS;

        /* p0 - p1 in the return slot, which nothing reads (the unit vector replaces it);
         * without this, 572 for 578 instructions; as CVEC_SUB,
         * which has no t_, 580 for 578 instructions */
        {
            cVec *a_ = &p0;
            cVec *b_ = &p1;
            cVec *t_ = &tmp_;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);
            VU0_LQC2(4, t_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
        }
        d.x = p0.x - p1.x;
        d.y = p0.y - p1.y;
        d.z = p0.z - p1.z;
        if (d.x == 0.0f && d.y == 0.0f && d.z == 0.0f) {
            d.y = 1.0f;
        }
        cVec_unitOf(&tmp_, &d);
        VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
        cVec_copy3(&nd, &ret_);
    }
    lenSq = d.x * d.x + d.y * d.y + d.z * d.z;
    /* __builtin_sqrtf here: 582 for 578 instructions */
    FPU_SQRT_S(len, lenSq);
    if (len == 0.0f) {
        return;
    }
    invLenSq = 1.0f / lenSq;
    /* one record early, stepped at the top of the loop; stepped in the loop's own clause:
     * 576 for 578 instructions */
    a = at->data - 1;
    n = at->num;
    while (n--) {
        a++;
        if (a->type == 0) {
            cVec v __attribute__((aligned(16)));
            CVEC_TEMPS;
            float dot;
            float t;
            float rr;
            float d1;
            float d0;

            CVEC_ZERO(v);
            rr = a->r * a->r;
            /* the first term alone; with y's in the same statement, 20 words differ (of 578) */
            dot = (a->pos.x - p1.x) * d.x;
            dot += (a->pos.y - p1.y) * d.y;
            dot += (a->pos.z - p1.z) * d.z;
            t = dot * invLenSq;
            v.x = nd.x * t + p1.x - a->pos.x;
            v.y = nd.y * t + p1.y - a->pos.y;
            v.z = nd.z * t + p1.z - a->pos.z;
            push = v.x * v.x + v.y * v.y + v.z * v.z;
            if (push >= rr) {
                continue;
            }
            d1 = (a->pos.x - p1.x) * (a->pos.x - p1.x) + (a->pos.y - p1.y) * (a->pos.y - p1.y);
            d1 += (a->pos.z - p1.z) * (a->pos.z - p1.z);
            /* d1 adds two terms at once and d0 one; d0 written like d1: 10 words differ (of 578) */
            d0 = (a->pos.x - p0.x) * (a->pos.x - p0.x);
            d0 += (a->pos.y - p0.y) * (a->pos.y - p0.y);
            d0 += (a->pos.z - p0.z) * (a->pos.z - p0.z);
            if (d1 > rr && d0 > rr) {
                if (dot < 0.0f) {
                    continue;
                }
                if (dot >= lenSq) {
                    continue;
                }
            }
            /* the root in its own block-local (here and in the cylinder branch);
             * rooted into push itself, 10 words differ (of 578);
             * __builtin_sqrtf here: 585 for 578 instructions */
            {
                float s;

                FPU_SQRT_S(s, push);
                push = a->r - s;
            }
            if (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f) {
                v.y = 1.0f;
            }
            cVec_unitOf(&tmp_, &v);
            VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
            v.x = ret_.x * push;
            v.y = ret_.y * push;
            v.z = ret_.z * push;
            p1.x += v.x;
            p1.y += v.y;
            p1.z += v.z;
            p0.x += v.x;
            p0.y += v.y;
            p0.z += v.z;
        } else {
            cVec lp1 __attribute__((aligned(16)));
            cVec lp0 __attribute__((aligned(16)));
            cVec ld __attribute__((aligned(16)));
            cVec nld __attribute__((aligned(16)));
            cVec q __attribute__((aligned(16)));
            CVEC_TEMPS;
            float dot;
            float t;
            float rr;
            float ldSq;
            float l1;
            float l0;

            CVEC_ZERO(lp1);
            CVEC_ZERO(lp0);
            CVEC_ZERO(ld);
            CVEC_ZERO(nld);
            CVEC_ZERO(q);
            APPLY(a->im, &p1);
            cVec_copy3(&lp1, &ret_);
            APPLY(a->im, &p0);
            cVec_copy3(&lp0, &ret_);
            l1 = lp1.x * lp1.x + lp1.z * lp1.z;
            l0 = lp0.x * lp0.x + lp0.z * lp0.z;
            ld.x = lp0.x - lp1.x;
            ld.y = 0.0f;
            ld.z = lp0.z - lp1.z;
            nld.x = lp0.x - lp1.x;
            nld.y = lp0.y - lp1.y;
            nld.z = lp0.z - lp1.z;
            /* two statements; as one, 23 words differ (of 578) */
            dot = (-lp1.x) * ld.x;
            dot += (-lp1.z) * ld.z;
            ldSq = ld.x * ld.x + ld.z * ld.z;
            rr = a->r * a->r;
            if (l1 > rr && l0 > rr) {
                if (dot < 0.0f) {
                    continue;
                }
                if (dot >= ldSq) {
                    continue;
                }
            }
            t = dot / ldSq;
            if (ld.x == 0.0f && ld.z == 0.0f) {
                ld.x = 1.0f;
            }
            cVec_unitOf(&tmp_, &nld);
            VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
            cVec_copy3(&nld, &ret_);
            q.x = nld.x * t + lp1.x;
            q.y = nld.y * t + lp1.y;
            q.z = nld.z * t + lp1.z;
            if (q.y < 0.0f) {
                continue;
            }
            if (q.y > a->len) {
                continue;
            }
            q.y = 0.0f;
            push = q.x * q.x + q.z * q.z;
            if (push >= a->r * a->r) {
                continue;
            }
            /* __builtin_sqrtf here: 588 for 578 instructions */
            {
                float s;

                FPU_SQRT_S(s, push);
                push = a->r - s;
            }
            if (q.x == 0.0f && q.z == 0.0f) {
                continue;
            }
            cVec *pr = &ret_;       /* operator='s argument, compared below;
                                     * &ret_ there instead: 577 for 578 instructions */
            cVec_unitOf(&tmp_, &q);
            VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
            /* bound here, ahead of the products; bound at its use, 576 for 578 instructions */
            cVec *pa = &lp1;
            q.x = ret_.x * push;
            q.y = ret_.y * push;
            q.z = ret_.z * push;
            lp1.x += q.x;
            lp1.y += q.y;
            lp1.z += q.z;
            lp0.x += q.x;
            lp0.y += q.y;
            lp0.z += q.z;
            /* p1 = m * lp1 and p0 = m * lp0, passing &tmp_ itself to the call;
             * with APPLY, 583 for 578 instructions. Load and store are two asm
             * statements; as VU0_LQC2_SQC2_MEM, 583 for 578 instructions */
            {
                void *m_ = a->m;

                VU0_LQC2(4, pa, 0);
                VU0_SQC2_MEM(4, &tmp_, 0);
                sceVu0ApplyMatrix(&tmp_, m_, &tmp_);
                VU0_LQC2(4, &tmp_, 0);
                VU0_SQC2_MEM(4, &ret_, 0);
                /* only this copy has operator='s self-check (0x107B7C) */
                if (&p1 != pr) {
                    p1.x = ret_.x;
                    p1.y = ret_.y;
                    p1.z = ret_.z;
                }
            }
            {
                cVec *a_ = &lp0;
                void *m_ = a->m;

                VU0_LQC2(4, a_, 0);
                VU0_SQC2_MEM(4, &tmp_, 0);
                sceVu0ApplyMatrix(&tmp_, m_, &tmp_);
                VU0_LQC2(4, &tmp_, 0);
                VU0_SQC2_MEM(4, &ret_, 0);
                cVec_copy3(&p0, &ret_);
            }
        }
    }
    CVEC_PUT(up, p1);
    CVEC_PUT(pos, p0);
}
}
