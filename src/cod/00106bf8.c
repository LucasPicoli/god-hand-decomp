/* sn-2.95.3-136 matched TU. */
#include "godhand/cloth.h"
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/fpu.h"
#include "godhand/newlibMath.h"
#include "godhand/sceVu0.h"

/* No header declares D_003BD880; other units declare it locally too (001067b8.c). */
extern float D_003BD880[];

/* Pushes pos out of every sphere in at that it or the line from up to it goes through, keeping
 * pos at its distance len from up where it can. Cylinders are skipped (0x106D24). Returns 1 if pos
 * moved, 0 if not, when there is no list, or when pos is on up. When up is on a centre, the vector
 * between them is taken as (0, 1, 0) (0x106DA4).
 *
 * A sphere is also skipped when up is inside it, and, when pos is outside it, when up is further
 * than len + r from its centre, when the point of the line nearest the centre is before up or
 * past pos, or when that point is outside the sphere. Otherwise:
 * - the tangent from up is longer than len: pos turns about up, from the direction of the
 *   centre, by the angle that puts it r + 0.0001 from the centre (law of cosines). When that
 *   angle isn't between 0.01 and pi - 0.01 (0x107128), pos goes r + 0.0001 past the centre
 *   instead, on the line from up;
 * - else pos goes on the tangent: turned from the centre's direction by asin(r / distance) plus
 *   0.0001. */
__attribute__((section(".text.penClothAtCkBorder")))
int penClothAtCkBorder(cVec *pos, cVec *up, CLOTH_AT_INFO *at)
{
    float mtx[4][4];
    cVec d __attribute__((aligned(16)));    /* sqc2 writes these locals */
    cVec pu __attribute__((aligned(16)));
    cVec v __attribute__((aligned(16)));
    cVec axis __attribute__((aligned(16)));
    cVec e __attribute__((aligned(16)));
    CVEC_TEMPS;
    CLOTH_AT_DATA *a;
    float lenSq;
    float invLenSq;
    float len;
    float rad;
    float dist;
    float ang;
    float t;
    float wSq;
    float puSq;
    float rr;
    unsigned int n;
    int ret;

    CVEC_ZERO(d);
    CVEC_ZERO(pu);
    CVEC_ZERO(v);
    CVEC_ZERO(axis);
    if (at == 0) {
        return 0;
    }
    VU0_ZERO_VSUB_XYZ_MEM(&ret_, 0, pos, up);
    VU0_LQC2_SQC2_MEM(4, &e, &ret_);
    d.x = e.x;
    d.y = e.y;
    d.z = e.z;
    lenSq = d.x * d.x + d.y * d.y + d.z * d.z;
    if (lenSq == 0.0f) {
        return 0;
    }
    /* a plain / here and for t below: 474 for 473 instructions; a bare div.s: 474;
     * FPU_NOP_DIV_S without its nop: 470 */
    FPU_NOP_DIV_S(invLenSq, 1.0f, lenSq);
    /* __builtin_sqrtf here: 481 for 473 instructions */
    FPU_SQRT_S(len, lenSq);
    ret = 0;
    /* a starts one record early and steps at the top; stepped in the for clause,
     * 471 for 473 instructions */
    a = at->data - 1;
    for (n = at->num; n--;) {
        a++;
        if (a->type != 0) {
            continue;
        }
        v.x = pos->x - a->pos.x;
        v.y = pos->y - a->pos.y;
        v.z = pos->z - a->pos.z;
        d.x = pos->x - up->x;
        d.y = pos->y - up->y;
        d.z = pos->z - up->z;
        wSq = v.x * v.x + v.y * v.y + v.z * v.z;
        pu.x = a->pos.x - up->x;
        pu.y = a->pos.y - up->y;
        pu.z = a->pos.z - up->z;
        if (pu.x == 0.0f && pu.y == 0.0f && pu.z == 0.0f) {
            pu.y = 1.0f;
        }
        puSq = pu.x * pu.x + pu.y * pu.y + pu.z * pu.z;
        rr = a->r * a->r;
        if (puSq < rr) {
            continue;
        }
        if (wSq > rr) {
            if (puSq > (len + a->r) * (len + a->r)) {
                continue;
            }
            v.x = a->pos.x - up->x;
            v.y = a->pos.y - up->y;
            v.z = a->pos.z - up->z;
            /* two statements; as one, 2 words differ (of 473) */
            t = v.x * d.x + v.y * d.y + v.z * d.z;
            t *= invLenSq;
            if (t < 0.0f) {
                continue;
            }
            if (t > 1.0f) {
                continue;
            }
            v.x = d.x * t + up->x - a->pos.x;
            v.y = d.y * t + up->y - a->pos.y;
            v.z = d.z * t + up->z - a->pos.z;
            if (v.x * v.x + v.y * v.y + v.z * v.z > a->r * a->r) {
                continue;
            }
        }
        if (puSq - a->r * a->r > lenSq) {
            CVEC_ZERO(e);
            v.x = a->pos.x - up->x;
            v.y = a->pos.y - up->y;
            v.z = a->pos.z - up->z;
            rad = a->r + 0.0001f;
            /* __builtin_sqrtf here: 479 for 473 instructions */
            FPU_SQRT_S(dist, v.x * v.x + v.y * v.y + v.z * v.z);
            ang = capVu0Acos((rad * rad - len * len - dist * dist) / (len * -2.0f * dist));
            if (ang > 0.01f && ang < 3.1315928f) {
                e.x = pos->x - up->x;
                e.y = pos->y - up->y;
                e.z = pos->z - up->z;
                sceVu0OuterProduct(&axis, &v, &e);
                func_0015AF30(mtx, &axis.x, D_003BD880, ang);
                cVec_unitOf(&tmp_, &v);
                VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
                v.x = ret_.x * len;
                v.y = ret_.y * len;
                v.z = ret_.z * len;
                sceVu0ApplyMatrix(&v, mtx, &v);
                pos->x = up->x + v.x;
                pos->y = up->y + v.y;
                pos->z = up->z + v.z;
            } else {
                cVec_unitOf(&tmp_, &v);
                VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
                v.x = ret_.x * rad;
                v.y = ret_.y * rad;
                v.z = ret_.z * rad;
                pos->x = a->pos.x + v.x;
                pos->y = a->pos.y + v.y;
                pos->z = a->pos.z + v.z;
            }
        } else {
            CVEC_ZERO(e);
            /* __builtin_sqrtf here: 479 for 473 instructions */
            FPU_SQRT_S(puSq, puSq);
            FPU_NOP_DIV_S(t, a->r, puSq);
            ang = func_003A1B78(t) + 0.0001f;
            sceVu0OuterProduct(&axis, &pu, &d);
            func_0015AF30(mtx, &axis.x, D_003BD880, ang);
            cVec_unitOf(&tmp_, &pu);
            VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
            v.x = ret_.x * len;
            v.y = ret_.y * len;
            v.z = ret_.z * len;
            capVu0ApplyMatrixXYZ(&v, &mtx[0][0], &v);
            e.x = up->x + v.x;
            e.y = up->y + v.y;
            e.z = up->z + v.z;
            CVEC_PUT(pos, e);
        }
        ret = 1;
    }
    return ret;
}
