/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C, 441 for 456 instructions. C++ gives the range test its
 * const int & parameters (slt at 0x103984, then andi 0xFF at 0x10398C). */
extern "C" {

#include "godhand/cloth.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/vecInline.h"

/* Child number idx of b, or 0 when idx is out of range; *frame gets the child count.
 * cOmBase_childAtIdx, whose range test is by value, gives 442 for 456 instructions. */
static __inline__ cOmBase *childAtRange(cObj *b, int *frame, int idx)
{
    int n = b->partNum;

    *frame = n;
    if (cOmBase_inRange(idx, 0, n) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* *d = *s; operator= with this bound first. Argument first (cVec.h's CVEC_ASSIGN_ARG order):
 * 2 words differ (of 456). */
#define ASSIGN(d, s)                                            \
    {                                                           \
        cVec *d_ = (d);                                         \
        cVec *s_ = (s);                                         \
                                                                \
        if (d_ != s_) {                                         \
            d_->x = s_->x;                                      \
            d_->y = s_->y;                                      \
            d_->z = s_->z;                                      \
        }                                                       \
    }

/* f.ret = *a - *b; CVEC_SUB with the return slot in f, which also holds the child count. */
#define SUB_TO_RET(a, b)                                        \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, a_, b_);                 \
        VU0_LQC2_SQC2_MEM(4, &f.ret, &tmp);                     \
    }

/* w->len = half the distance from w to the joint tbl gives it, when it gives one. The lookup's
 * result is unread; without the lookup, 425 for 456 instructions; as a bare call, 433. */
#define SIDE_LENGTH(tbl, len)                                   \
    if (cloth->tbl != 0) {                                      \
        no = cloth->tbl[i];                                     \
        if (no < 0xFF) {                                        \
            PEN_INFO *q;                                        \
                                                                \
            child = childAtRange(self, &f.count, no);           \
            q = &pen[no];                                       \
            SUB_TO_RET(&w->pos, &q->pos);                       \
            w->len = __builtin_sqrtf(capVu0LengthSq(&f.ret)) * 0.5f; \
        }                                                       \
    }

/* Sets up pen, the pendulum records of cloth's joints, from self's parts as they stand; does
 * nothing for a cloth without joints (0x103934).
 *
 * The first loop skips joint 0xFF and clears each record's lengths, atCk and flag and stores
 * floorOfs. Then:
 * - a joint with a child (0x103B44): pos is the child's position, length the distance to it,
 *   offset the vector to it and normal that vector's direction;
 * - no child but a parent (0x103A84): length, offset and normal are the parent record's, and
 *   pos is the joint's position plus offset turned by self's matrix;
 * - neither (0x103A18): length is minLen, offset minLen straight down, normal straight down
 *   and pos the offset through the joint's matrix.
 * Every record's speed ends as zero.
 *
 * The second loop skips joint 0xFF and stores half the distance to the left, right, upper left
 * and upper right joints, for each table the cloth has and each entry in it below 0xFF. */
__attribute__((section(".text.PenClothSet")))
void PenClothSet(cObj *self, CLOTH_INFO *cloth, PEN_INFO *pen, float minLen, float floorOfs)
{
    cVec v __attribute__((aligned(16)));    /* sqc2 writes v, f, tmp and tmp2 */
    union {
        int count;
        cVec ret;
    } f __attribute__((aligned(16)));    /* retail keeps both at one stack slot; as two
                                         * locals, 448 for 456 instructions */
    cVec tmp __attribute__((aligned(16)));
    cVec tmp2 __attribute__((aligned(16)));
    unsigned int i;
    cOmBase *parts;
    cOmBase *child;
    PEN_INFO *w;
    unsigned char no;

    CVEC_ZERO(v);
    if (cloth->numJoints == 0) {
        return;
    }
    for (i = 0; i < cloth->numJoints; i++) {
        no = cloth->joint[i];
        if (no == 0xFF) {
            continue;
        }
        parts = childAtRange(self, &f.count, no);
        w = &pen[no];
        w->lengthL = 0.0f;
        w->lengthR = 0.0f;
        w->lengthLu = 0.0f;
        w->lengthRu = 0.0f;
        w->length = 0.0f;
        w->unk64[0] = 0.0f;
        w->unk64[1] = 0.0f;
        w->unk64[2] = 0.0f;
        w->unk64[3] = 0.0f;
        w->unk64[4] = 0.0f;
        w->floorOfs = floorOfs;
        w->atCk = 0;
        w->flag = 0;
        no = cloth->child[i];
        if (no == 0xFF) {
            no = cloth->parent[i];
            if (no == 0xFF) {
                w->length = minLen;
                /* a member-by-member macro for the three vec3_set here and below:
                 * 453 for 456 instructions */
                vec3_set(&w->offset.x, 0.0f, -minLen, 0.0f);
                vec3_set(&w->normal.x, 0.0f, -1.0f, 0.0f);
                /* pos = the joint's matrix times offset. CVEC_SET_APPLY copies through ret_;
                 * retail copies tmp2 to tmp and tmp to pos. &tmp in place of r_: 245 words
                 * differ (of 456). */
                {
                    cVec *a_ = &w->offset;
                    void *m_ = parts->mtx;
                    cVec *t_ = &tmp2;
                    cVec *r_ = &tmp;
                    cVec *d_;

                    VU0_LQC2_SQC2_MEM(4, &tmp2, a_);
                    sceVu0ApplyMatrix(t_, m_, t_);
                    VU0_LQC2_SQC2_MEM(4, &tmp, t_);
                    d_ = &w->pos;
                    if (d_ != r_) {
                        d_->x = tmp.x;
                        d_->y = tmp.y;
                        d_->z = tmp.z;
                    }
                }
            } else {
                PEN_INFO *q;

                /* the lookup's result is unread; without this, 448 for 456 instructions */
                child = childAtRange(self, &f.count, no);
                q = &pen[no];
                w->length = q->length;
                ASSIGN(&w->offset, &q->offset);
                ASSIGN(&w->normal, &q->normal);
                ASSIGN(&w->pos, parts->pos);
                capVu0ApplyMatrixXYZ(&v, self->mtx, &w->offset);
                VU0_VADD_XYZ_IP(&w->pos, 0, &v);
            }
        } else {
            /* through c: assigned to child directly, 108 words differ (of 456) */
            {
                cOmBase *c = childAtRange(self, &f.count, no);

                child = c;
            }
            ASSIGN(&w->pos, child->pos);
            /* the clear and the subtraction as two asm statements, with the slot's address
             * bound before them; SUB_TO_RET here: 11 words differ (of 456) */
            {
                cVec *a_ = parts->pos;
                cVec *b_ = child->pos;
                cVec *r_ = &f.ret;

                VU0_SQC2_VF0_MEM(&tmp, 0);
                VU0_VSUB_XYZ_MEM(&tmp, 0, a_, b_);
                VU0_LQC2_SQC2_MEM(4, r_, &tmp);
                w->length = __builtin_sqrtf(capVu0LengthSq(r_));
            }
            SUB_TO_RET(child->pos, parts->pos);
            CVEC_PUT(&w->offset, f.ret);
            cVec_unitOf(&tmp, &w->offset);
            VU0_LQC2_SQC2_MEM(4, &f.ret, &tmp);
            CVEC_PUT(&w->normal, f.ret);
        }
        vec3_set(&w->speed.x, 0.0f, 0.0f, 0.0f);
    }
    for (i = 0; i < cloth->numJoints; i++) {
        no = cloth->joint[i];
        if (no == 0xFF) {
            continue;
        }
        /* the lookup's result is unread; without this, 454 for 456 instructions; as a bare call,
         * 26 words differ (of 456); assigned to parts, 462 for 456 instructions */
        {
            cOmBase *p = childAtRange(self, &f.count, no);

            (void)p;    /* unread; the cast only stops -Wall's unused warning */
        }
        w = &pen[no];
        SIDE_LENGTH(pLeft, lengthL)
        SIDE_LENGTH(pRight, lengthR)
        SIDE_LENGTH(pUpLeft, lengthLu)
        SIDE_LENGTH(pUpRight, lengthRu)
    }
}

}
