/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C, 353 for 359 instructions. C++ gives the range test its
 * const int & parameters (slt at 0x1062F0, then andi 0xFF at 0x1062F8). */
extern "C" {

#include "godhand/cloth.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/fpu.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/vecInline.h"

/* Child number idx of b, or 0 when idx is out of range; *frame gets the child count.
 * cOmBase_childAtIdx, whose range test is by value, gives 355 for 359 instructions. */
static __inline__ cOmBase *childAtRange(cObj *b, int *frame, int idx)
{
    int n = b->partNum;

    *frame = n;
    if (cOmBase_inRange(idx, 0, n) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* f.ret = *a - *b; CVEC_SUB with the return slot in f, which also holds the child count. */
#define SUB_TO_RET(a, b)                                        \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, a_, b_);                 \
        VU0_LQC2_SQC2_MEM(4, &f.ret, pTmp);                     \
    }

/* v = v scaled to length 1. */
#define NORMALIZE(v)                                            \
    {                                                           \
        cVec_unitOf(&tmp, &(v));                                \
        VU0_LQC2_SQC2_MEM(4, &f.ret, pTmp);                     \
        cVec_copy3(&(v), &f.ret);                               \
    }

/* Builds the collision volumes of the n spheres at sph in world space, from owner's parts, in
 * D_00461600 and returns it; returns 0 for no spheres, a count of 0 or no owner.
 *
 * p0 is ofsA through boneA's matrix and p1 ofsB through boneB's. Type 1 is a cylinder: its radius
 * as given, its ends p0 and p1, its length, a frame at p0 with y along p1 - p0, and that frame's
 * inverse. The frame's x is y cross a helper axis: the x axis when y's |x| is below its |z|, else
 * the z axis. Any other type is a sphere at p0 + (p1 - p0) * blend, its radius times owner's
 * scale.y. */
__attribute__((section(".text.penClothAtMake")))
CLOTH_AT_INFO *penClothAtMake(cObj *owner, ClothSphere *sph, unsigned int n)
{
    cVec p0 __attribute__((aligned(16)));    /* sqc2 writes these locals */
    cVec p1 __attribute__((aligned(16)));
    cVec mid __attribute__((aligned(16)));
    cVec ax __attribute__((aligned(16)));
    cVec ay __attribute__((aligned(16)));
    cVec az __attribute__((aligned(16)));
    union {
        int count;
        cVec ret;
    } f __attribute__((aligned(16)));    /* retail keeps both at one stack slot; as two
                                         * locals, 356 for 359 instructions */
    cVec tmp __attribute__((aligned(16)));
    cVec tmp2 __attribute__((aligned(16)));
    unsigned int i;
    CLOTH_AT_DATA *a;
    CLOTH_AT_INFO *at;
    cVec *pTmp;                 /* &tmp, set at the first copy and used by the later
                                 * ones; &tmp at each instead, 363 for 359 instructions */

    CVEC_ZERO(p0);
    CVEC_ZERO(p1);
    CVEC_ZERO(mid);
    CVEC_ZERO(ax);
    CVEC_ZERO(ay);
    CVEC_ZERO(az);
    if (sph == 0) {
        return 0;
    }
    if (n == 0) {
        return 0;
    }
    if (owner == 0) {
        return 0;
    }
    /* returned through at; returning &D_00461600 itself, 14 words differ (of 359) */
    at = &D_00461600;
    at->num = n;
    /* the records start right after the header (0x461608) */
    a = (CLOTH_AT_DATA *)(at + 1);
    at->data = a;
    for (i = 0; i < n; i++, sph++, a++) {
        int noA = sph->boneA;
        int noB = sph->boneB;
        float blend = sph->blend;
        cOmBase *pa = childAtRange(owner, &f.count, noA);
        cOmBase *pb = childAtRange(owner, &f.count, noB);

        /* p0 = boneA's matrix times ofsA */
        {
            cVec *a_ = &sph->ofsA;
            void *m_ = pa->mtx;
            cVec *t_ = &tmp2;

            VU0_LQC2_SQC2_MEM(4, &tmp2, a_);
            sceVu0ApplyMatrix(t_, m_, t_);
            VU0_LQC2_SQC2_MEM(4, &tmp, t_);
            pTmp = &tmp;
            if (&p0 != pTmp) {
                p0.x = tmp.x;
                p0.y = tmp.y;
                p0.z = tmp.z;
            }
        }
        /* p1 = boneB's matrix times ofsB */
        {
            cVec *a_ = &sph->ofsB;
            void *m_ = pb->mtx;
            cVec *t_ = &tmp;

            VU0_LQC2_SQC2_MEM(4, &tmp, a_);
            sceVu0ApplyMatrix(t_, m_, t_);
            VU0_LQC2_SQC2_MEM(4, &f.ret, t_);
            cVec_copy3(&p1, &f.ret);
        }
        /* retail compares x and drops the result (0x1063CC); without this,
         * 354 for 359 instructions */
        if (p0.x == p1.x && p0.y == p1.y && p0.z == p1.z) {
        }
        switch (sph->type) {
        case 0:         /* without this label, 358 for 359 instructions */
        default:
            a->type = 0;
            mid.x = p1.x * blend + p0.x * (1.0f - blend);
            mid.y = p1.y * blend + p0.y * (1.0f - blend);
            mid.z = p1.z * blend + p0.z * (1.0f - blend);
            CVEC_PUT(&a->pos, mid);
            a->r = sph->radius * owner->scale.y;
            break;
        case 1:
            a->type = 1;
            a->r = sph->radius;
            CVEC_PUT(&a->pos, p0);
            CVEC_PUT(&a->pos2, p1);
            SUB_TO_RET(&p0, &p1);
            a->len = __builtin_sqrtf(capVu0LengthSq(&f.ret));
            SUB_TO_RET(&p1, &p0);
            cVec_copy3(&ay, &f.ret);
            /* __builtin_fabsf for both: 358 for 359 instructions */
            ax.x = fpu_absInPlace(ay.x);
            ax.z = fpu_absInPlace(ay.z);
            /* a member-by-member macro for both vec3_set: 355 for 359 instructions */
            if (ax.x < ax.z) {
                vec3_set(&az.x, 1.0f, 0.0f, 0.0f);
            } else {
                vec3_set(&az.x, 0.0f, 0.0f, 1.0f);
            }
            sceVu0OuterProduct(&ax, &ay, &az);
            sceVu0OuterProduct(&az, &ax, &ay);
            NORMALIZE(ax)
            NORMALIZE(ay)
            NORMALIZE(az)
            a->m[0][0] = ax.x;
            a->m[0][1] = ax.y;
            a->m[0][2] = ax.z;
            a->m[1][0] = ay.x;
            a->m[1][1] = ay.y;
            a->m[1][2] = ay.z;
            a->m[2][0] = az.x;
            a->m[2][1] = az.y;
            a->m[2][2] = az.z;
            a->m[3][0] = p0.x;
            a->m[3][1] = p0.y;
            a->m[3][2] = p0.z;
            MtxInverse(a->im[0], a->m[0]);
            break;
        }
    }
    return at;
}
}
