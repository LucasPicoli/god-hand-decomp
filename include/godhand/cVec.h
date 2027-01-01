/* include/godhand/cVec.h - the game's vector class, as statement macros.
 *
 * The SN C++ code uses an inline VU0 vector class whose operators go through
 * stack temporaries: each result is built in a temporary, copied to the
 * operator's return slot, then copied to its destination. SN gives a
 * function one return slot and one temporary and reuses them for every
 * operator in it, so a function that uses these macros declares them once,
 * with CVEC_TEMPS, where retail's stack order puts them among its cVec
 * locals. The macros rebuild the operators from vu0.h, one bare block each.
 * They are macros, not inline functions, for the reason EM_PHASE_RUN is: an
 * inline function moves registers.
 *
 * Shapes the bytes depend on: most operators bind their arguments first,
 * then their return-slot pointer, then copy through that pointer by name.
 * CVEC_PUT and CVEC_ASSIGN_VEC bind this first; each macro's comment says
 * which pointer it binds first. The return-slot pointer (r_) exists only
 * for the self-check, and the order of a_, b_, r_ decides which registers
 * they get. The copy can't be a helper call (vec3_copy, cVec_copy3): those
 * compare and read through their own parameters and don't match.
 */
#ifndef GODHAND_CVEC_H
#define GODHAND_CVEC_H

#include "godhand/cVecType.h"
#include "godhand/vu0.h"

/* The return slot and the temporary every operator in the function shares. */
#define CVEC_TEMPS              cVec ret_; cVec tmp_

/* Vec v; (the default constructor: all four components zero) */
#define CVEC_ZERO(v)            VU0_SQC2_VF0_MEM(&(v), 0)

/* d = ret_; (operator= from the return slot, xyz only, skipped when d is the slot) */
#define CVEC_FROM_RET(d)                                        \
    {                                                           \
        cVec *r_ = &ret_;                                       \
                                                                \
        if (&(d) != r_) {                                       \
            (d).x = ret_.x;                                     \
            (d).y = ret_.y;                                     \
            (d).z = ret_.z;                                     \
        }                                                       \
    }

/* d = *s; (operator= with the argument pointer bound first, compared against
 * &d, then read through it; xyz only, skipped when d is *s) */
#define CVEC_ASSIGN(d, s)                                       \
    {                                                           \
        cVec *s_ = (s);                                         \
                                                                \
        if (&(d) != s_) {                                       \
            (d).x = s_->x;                                      \
            (d).y = s_->y;                                      \
            (d).z = s_->z;                                      \
        }                                                       \
    }

/* *dp = v; (operator= with this bound, compared against &v, v copied by name, xyz only) */
#define CVEC_PUT(dp, v)                                         \
    {                                                           \
        cVec *d_ = (dp);                                        \
                                                                \
        if (d_ != &(v)) {                                       \
            d_->x = (v).x;                                      \
            d_->y = (v).y;                                      \
            d_->z = (v).z;                                      \
        }                                                       \
    }

/* d = v; (operator= with the argument bound before this: &v is only used for the
 * self-check, the copy reads v by name, xyz only) */
#define CVEC_ASSIGN_ARG(d, v)                                   \
    {                                                           \
        cVec *s_ = &(v);                                        \
        cVec *d_ = &(d);                                        \
                                                                \
        if (d_ != s_) {                                         \
            d_->x = (v).x;                                      \
            d_->y = (v).y;                                      \
            d_->z = (v).z;                                      \
        }                                                       \
    }

/* d = s; (operator= on d with a named vector s: this is &d, compared against &s before
 * the copy, xyz only) */
#define CVEC_ASSIGN_VEC(d, s)                                   \
    {                                                           \
        cVec *d_ = &(d);                                        \
                                                                \
        if (d_ != &(s)) {                                       \
            d_->x = (s).x;                                      \
            d_->y = (s).y;                                      \
            d_->z = (s).z;                                      \
        }                                                       \
    }

/* a - b; (operator- into the return slot, for a caller that passes &ret_ on) */
#define CVEC_SUB(a, b)                                          \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
    }

/* a - b; as CVEC_SUB, with tmp_ zeroed in a statement of its own: in func_00218C48 retail puts a's
 * address in $a0 (0x2194C4) and then loads b's into $v1 (0x2194F0, 0x21950C), before the zero store
 * (0x219510). With CVEC_SUB, 5 words differ (of 1395). */
#define CVEC_SUB_SPLIT(a, b)                                    \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
                                                                \
        VU0_SQC2_VF0_MEM(&tmp_, 0);                             \
        VU0_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                     \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
    }

/* a - b; as CVEC_SUB, with b's address formed first: in func_00218C48 retail loads b (pos) at
 * 0x219660 and forms a (&posB) at 0x219664. With CVEC_SUB, 4 words differ (of 1395). */
#define CVEC_SUB_BOUND(a, b)                                    \
    {                                                           \
        cVec *b_ = (b);                                         \
        cVec *a_ = (a);                                         \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
    }

/* a - b; as CVEC_SUB_SPLIT, with b's address formed first: in func_0022E9E8 retail loads b (pos)
 * at 0x22EAB4 and forms a at 0x22EAB8, ahead of the zero store (0x22EABC). With CVEC_SUB_SPLIT,
 * 4 words differ (of 812). */
#define CVEC_SUB_SPLIT_BOUND(a, b)                              \
    {                                                           \
        cVec *b_ = (b);                                         \
        cVec *a_ = (a);                                         \
                                                                \
        VU0_SQC2_VF0_MEM(&tmp_, 0);                             \
        VU0_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                     \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
    }

/* a + b; (operator+ into the return slot, for a caller that reads ret_) */
#define CVEC_ADD(a, b)                                          \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        VU0_VADD_XYZ_IP(&tmp_, 0, b_);                          \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
    }

/* d = a - b; (operator- into the return slot, then operator=, xyz only) */
#define CVEC_SET_SUB(d, a, b)                                   \
    {                                                           \
        const cVec *a_ = (a);                                   \
        const cVec *b_ = (b);                                   \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
        if (&(d) != r_) {                                       \
            (d).x = ret_.x;                                     \
            (d).y = ret_.y;                                     \
            (d).z = ret_.z;                                     \
        }                                                       \
    }

/* CVEC_SET_SUB with tmp_ zeroed in its own statement: a_ and b_ live one instruction longer,
 * which changes the registers (cObjBase_turnToward, func_00262AA8). */
#define CVEC_SET_SUB_Z(d, a, b)                                 \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_SQC2_VF0_MEM(&tmp_, 0);                             \
        VU0_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                     \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
        if (&(d) != r_) {                                       \
            (d).x = ret_.x;                                     \
            (d).y = ret_.y;                                     \
            (d).z = ret_.z;                                     \
        }                                                       \
    }

/* d = *a + *b; (operator+: a copy of *a with *b added in place, returned
 * through its return slot, then operator=, xyz only). t_ is the pointer the
 * returned copy is read through; retail forms it before the first load. */
#define CVEC_SET_ADD(d, a, b)                                   \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
        cVec *t_ = &tmp_;                                       \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        VU0_VADD_XYZ_IP(&tmp_, 0, b_);                          \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
        CVEC_PUT(&(d), ret_);                                   \
    }

/* v *= s; (operator*= by a scalar, xyz) */
#define CVEC_MUL_SCALAR(v, s)   VU0_VSCALE_XYZ_MEM(&(v), 0, s)

/* v += *b; (operator+=, xyz) */
#define CVEC_ADD_TO(v, b)       VU0_VADD_XYZ_IP(&(v), 0, b)

/* *dst = v; (the whole quadword, as the copy constructor makes it) */
#define CVEC_STORE(dst, v)                                      \
    {                                                           \
        VU0_LQC2(4, &(v), 0);                                   \
        VU0_SQC2(4, dst, 0);                                    \
    }


/* d = the unit vector of *a, through tmp_ and ret_; needs sceVu0.h (cVec_unitOf;
 * cEm00_lowerOnSlope) */
#define CVEC_SET_UNIT(d, a)                                     \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *r_ = &ret_;                                       \
                                                                \
        cVec_unitOf(&tmp_, a_);                                 \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
        if (&(d) != r_) {                                       \
            (d).x = ret_.x;                                     \
            (d).y = ret_.y;                                     \
            (d).z = ret_.z;                                     \
        }                                                       \
    }

/* Vec v(fx, fy, fz); (the three-float constructor in place, w = 1). */
#define CVEC_INIT_XYZ(v, fx, fy, fz)                            \
    {                                                           \
        cVec *v_ = &(v);                                        \
                                                                \
        v_->x = (fx);                                           \
        v_->y = (fy);                                           \
        v_->z = (fz);                                           \
        v_->w = 1.0f;                                           \
    }

/* m * *a; (a matrix times a vector into the return slot, for a caller that
 * passes &ret_ on). The caller declares sceVu0ApplyMatrix (sceVu0.h). */
#define CVEC_APPLY(m, a)                                        \
    {                                                           \
        cVec *a_ = (a);                                         \
        void *m_ = (m);                                         \
        cVec *t_ = &tmp_;                                       \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        sceVu0ApplyMatrix(t_, m_, t_);                          \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
    }

/* m * *a; as CVEC_APPLY, with no pointer to tmp_ bound: in func_001CE068 one register (s0) holds
 * &tmp_ for the subtraction, this and the scale (0x1CE304, 0x1CE408, 0x1CE484). With CVEC_APPLY,
 * 410 instructions for 407. */
#define CVEC_APPLY_DIRECT(m, a)                                 \
    {                                                           \
        VU0_LQC2(4, (a), 0);                                    \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        sceVu0ApplyMatrix(&tmp_, (m), &tmp_);                   \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
    }

/* d = m * *a; (a matrix times a vector: a copy of *a transformed in place by
 * sceVu0ApplyMatrix, returned through its return slot, then operator=, xyz
 * only). The caller declares sceVu0ApplyMatrix (sceVu0.h). */
#define CVEC_SET_APPLY(d, m, a)                                 \
    {                                                           \
        cVec *a_ = (a);                                         \
        void *m_ = (m);                                         \
        cVec *t_ = &tmp_;                                       \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        sceVu0ApplyMatrix(t_, m_, t_);                          \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
        if (&(d) != r_) {                                       \
            (d).x = ret_.x;                                     \
            (d).y = ret_.y;                                     \
            (d).z = ret_.z;                                     \
        }                                                       \
    }

/* cVec r = *a + *b; (operator+ constructing r: a copy of *a in tmp_ with *b added in place,
 * read back through a pointer to tmp_ formed before the load, 0x1F86B4). */
#define CVEC_INIT_ADD(r, a, b)                                  \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
        cVec *t_ = &tmp_;                                       \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        VU0_VADD_XYZ_IP(&tmp_, 0, b_);                          \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

/* cVec r = *a - *b; (operator- constructing r through the return slot, xyz) */
#define CVEC_INIT_SUB(r, a, b)                                  \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
        cVec *t_ = &tmp_;                                       \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

/* cVec r = *a - *b; as CVEC_INIT_SUB, with r's address formed before a's and b's and r stored
 * through it (a0 = &r at 0x28F148 and 0x28F5EC, ahead of the two source addresses). */
#define CVEC_INIT_SUB_AT(r, a, b)                               \
    {                                                           \
        cVec *r_ = &(r);                                        \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, r_, 0);                                 \
    }

/* cVec d(*s); (the copy constructor into a local: the whole quadword) */
#define CVEC_COPY(d, s)                                         \
    {                                                           \
        const cVec *s_ = (s);                                   \
                                                                \
        VU0_LQC2(4, s_, 0);                                     \
        VU0_SQC2_MEM(4, &(d), 0);                               \
    }

/* cVec r = *a * s; (the operator form that builds the product in tmp_) */
#define CVEC_INIT_MUL_S(r, a, s)                                \
    {                                                           \
        float s_ = (s);                                         \
        cVec *a_ = (a);                                         \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        VU0_VSCALE_XYZ_MEM(&tmp_, 0, s_);                       \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

/* cVec r = *a * s; as CVEC_INIT_MUL_S, with neither a nor s bound to a local: func_001CE068 moves
 * s straight from the register that holds it (mfc1 $t0, $f21 at 0x1CE474). With CVEC_INIT_MUL_S,
 * 408 instructions for 407. */
#define CVEC_INIT_MUL_S_DIRECT(r, a, s)                         \
    {                                                           \
        VU0_LQC2(4, (a), 0);                                    \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        VU0_VSCALE_XYZ_MEM(&tmp_, 0, (s));                      \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

/* cVec r = *a * s; as CVEC_INIT_MUL_S, read back through a pointer to tmp_, with s read after
 * the copy of *a (0.25 is loaded at 0x1F8718, after the sqc2 at 0x1F8714). */
#define CVEC_INIT_MUL_S_LATE(r, a, s)                           \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *t_ = &tmp_;                                       \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        VU0_VSCALE_XYZ_MEM(&tmp_, 0, s);                        \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

/* cVec r = *a * s; as CVEC_INIT_MUL_S, with the product built in t and read back through a pointer
 * formed before the load (0x23568C, 0x23FE14, 0x240DF4, 0x250108, 0x272EC8). */
#define CVEC_INIT_MUL_S_BOUND(r, t, a, s)                       \
    {                                                           \
        float s_ = (s);                                         \
        cVec *t_ = &(t);                                        \
        cVec *a_ = (a);                                         \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &(t), 0);                               \
        VU0_VSCALE_XYZ_MEM(&(t), 0, s_);                        \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

/* cVec r = *a * s; as CVEC_INIT_MUL_S_BOUND, with each copy one load-and-store statement: in
 * func_00218C48 retail forms t's address (0x219814) ahead of a's (0x219818), and copies at 0x21981C
 * and 0x219838. With CVEC_INIT_MUL_S_BOUND, 2 words differ (of 1395). */
#define CVEC_INIT_MUL_S_COPY(r, t, a, s)                        \
    {                                                           \
        float s_ = (s);                                         \
        cVec *t_ = &(t);                                        \
                                                                \
        VU0_LQC2_SQC2_MEM(4, &(t), a);                          \
        VU0_VSCALE_XYZ_MEM(&(t), 0, s_);                        \
        VU0_LQC2_SQC2_MEM(4, &(r), t_);                         \
    }

/* cVec r = *a - *b; with t zeroed and subtracted in two statements and only a's address loaded
 * ahead of the zero store (0x28A258 in func_00289E38). b is the address of a named vector. */
#define CVEC_INIT_SUB_SPLIT(r, t, a, b)                         \
    {                                                           \
        cVec *a_ = (a);                                         \
                                                                \
        VU0_SQC2_VF0_MEM(&(t), 0);                              \
        VU0_VSUB_XYZ_MEM(&(t), 0, a_, b);                       \
        VU0_LQC2(4, &(t), 0);                                   \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

/* cVec r = *a - *b; as CVEC_INIT_SUB_SPLIT, with only b's address bound and r copied from t by one
 * load-and-store statement: in EspSweepNode_move b's address is formed before the zero store
 * (0x2F2A58) and takes $a1 in the second ring (0x2F2C20). With CVEC_INIT_SUB_AT, 12 words differ
 * (of 360). */
#define CVEC_INIT_SUB_SPLIT_COPY(r, t, a, b)                    \
    {                                                           \
        cVec *b_ = (b);                                         \
                                                                \
        VU0_SQC2_VF0_MEM(&(t), 0);                              \
        VU0_VSUB_XYZ_MEM(&(t), 0, a, b_);                       \
        VU0_LQC2_SQC2_MEM(4, &(r), &(t));                       \
    }

/* cVec r(v += *b); (operator+= returns *this, which is copied through its address: the line loop
 * of EspSweepNode_move forms &v ahead of b, 0x2F2F0C and 0x2F2F10. With CVEC_ADD_TO and
 * CVEC_COPY in that loop, 4 words differ (of 360).) */
#define CVEC_INIT_ADD_ASSIGN(r, v, b)                           \
    {                                                           \
        cVec *v_ = &(v);                                        \
                                                                \
        VU0_VADD_XYZ_IP(&(v), 0, b);                            \
        VU0_LQC2_SQC2_MEM(4, &(r), v_);                         \
    }

/* cVec r = *a / s; (xyz; the product is built in t and read back through a pointer formed before
 * s is loaded (0x2F2E74, 0x2F2E78), and 1 / s is taken after the copy of *a (0x2F2EC4). With
 * CVEC_INIT_MUL_S_COPY and 1.0f / s, 20 words differ (of 360) in EspSweepNode_move.) */
#define CVEC_INIT_DIV_S(r, t, a, s)                             \
    {                                                           \
        cVec *t_ = &(t);                                        \
        float s_ = (s);                                         \
        cVec *a_ = (a);                                         \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &(t), 0);                               \
        VU0_VSCALE_XYZ_MEM(&(t), 0, 1.0f / s_);                 \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

/* *d = *s; (all four components). A function is our guess: with it the two rings of
 * EspSweepNode_move share their last copy (0x2F2DDC). With CVEC_COPY, 362 instructions for
 * 360. */
static __inline__ void cVec_copy4(cVec *d, const cVec *s)
{
    VU0_LQC2(4, s, 0);
    VU0_SQC2_MEM(4, d, 0);
}

/* CVEC_INIT_SUB_SPLIT with r's address bound after a's: retail forms both before the zero store
 * (0x136490, 0x136494 in func_00136458). */
#define CVEC_INIT_SUB_SPLIT_BOUND(r, t, a, b)                   \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *r_ = &(r);                                        \
                                                                \
        VU0_SQC2_VF0_MEM(&(t), 0);                              \
        VU0_VSUB_XYZ_MEM(&(t), 0, a_, b);                       \
        VU0_LQC2(4, &(t), 0);                                   \
        VU0_SQC2_MEM(4, r_, 0);                                 \
    }

/* d = *a - *b; as CVEC_SET_SUB, with b's address formed first and the difference stored through a
 * pointer to ret_ (in a register before the subtraction at 0x23FD5C and 0x240CD8). */
#define CVEC_SET_SUB_BOUND(d, a, b)                             \
    {                                                           \
        cVec *b_ = (b);                                         \
        cVec *a_ = (a);                                         \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, r_, 0);                                 \
        cVec_copy3(&(d), &ret_);                                \
    }

/* d = *a - *b; as CVEC_SET_SUB_BOUND, with tmp_ read back through a pointer formed first and a
 * not bound to a local: retail forms &tmp_, b's address and &ret_ before the subtraction (0x2D29D8
 * to 0x2D29E0 in func_002D22F0). With CVEC_SET_SUB and cVec_copy3, 8 words differ (of 585). */
#define CVEC_SET_SUB_BOUND_VIA_T(d, a, b)                       \
    {                                                           \
        cVec *t_ = &tmp_;                                       \
        const cVec *b_ = (b);                                   \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, (a), b_);               \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, r_, 0);                                 \
        cVec_copy3(&(d), &ret_);                                \
    }

/* d = *a - *b; as CVEC_SET_SUB_BOUND_VIA_T, with tmp_ zeroed in a statement of its own and b's
 * address formed first: in func_001CE068 retail loads b (pos) at 0x1CE300 and forms &tmp_ at
 * 0x1CE304, ahead of the zero store. With CVEC_SET_SUB_BOUND_VIA_T, 2 words differ (of 407). */
#define CVEC_SET_SUB_SPLIT_VIA_T(d, a, b)                       \
    {                                                           \
        cVec *b_ = (b);                                         \
        cVec *t_ = &tmp_;                                       \
                                                                \
        VU0_SQC2_VF0_MEM(&tmp_, 0);                             \
        VU0_VSUB_XYZ_MEM(&tmp_, 0, (a), b_);                    \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
        cVec_copy3(&(d), &ret_);                                \
    }

/* d = *a - *b; as CVEC_SET_SUB_BOUND_VIA_T, with tmp_ zeroed in a statement of its own, a bound
 * to a local too, and the copy to ret_ one load-and-store statement through r_ (0x2FDAF4 to
 * 0x2FDB2C in EspSwingNode_move). With CVEC_SET_SUB_BOUND_VIA_T, 6 words differ (of 448). */
#define CVEC_SET_SUB_BOUND_COPY(d, a, b)                        \
    {                                                           \
        cVec *t_ = &tmp_;                                       \
        cVec *b_ = (b);                                         \
        cVec *a_ = (a);                                         \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_SQC2_VF0_MEM(&tmp_, 0);                             \
        VU0_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                     \
        VU0_LQC2_SQC2_MEM(4, r_, t_);                           \
        cVec_copy3(&(d), &ret_);                                \
    }

/* d = *a - *b; as CVEC_SET_SUB, with tmp_ zeroed in a statement of its own (0x1CFF48, 0x1CFF68 in
 * func_001CFE88: a's address is loaded before tmp_'s is formed). */
#define CVEC_SET_SUB_SPLIT(d, a, b)                             \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_SQC2_VF0_MEM(&tmp_, 0);                             \
        VU0_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                     \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
        if (&(d) != r_) {                                       \
            (d).x = ret_.x;                                     \
            (d).y = ret_.y;                                     \
            (d).z = ret_.z;                                     \
        }                                                       \
    }

/* d = *a - *b; as CVEC_SET_SUB_SPLIT, with only b's address bound: in func_00253048 retail loads b
 * (pos) at 0x253B74, ahead of &ret_ and the zero store. With CVEC_SET_SUB, 2 words differ (of
 * 872); with CVEC_SET_SUB_SPLIT, 871 instructions for 872. */
#define CVEC_SET_SUB_SPLIT_B(d, a, b)                           \
    {                                                           \
        cVec *b_ = (b);                                         \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_SQC2_VF0_MEM(&tmp_, 0);                             \
        VU0_VSUB_XYZ_MEM(&tmp_, 0, a, b_);                      \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, &ret_, 0);                              \
        if (&(d) != r_) {                                       \
            (d).x = ret_.x;                                     \
            (d).y = ret_.y;                                     \
            (d).z = ret_.z;                                     \
        }                                                       \
    }

/* *d = a x b, with w = 1. */
static __inline__ void cVec_cross(cVec *d, cVec *a, cVec *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
    d->w = 1.0f;
}

/* cVec r = *a - *b; as CVEC_INIT_SUB_SPLIT, with only t's address formed before the zero store and
 * the difference read back through it (0x2F147C, 0x2F1498 in func_002F12B8). */
#define CVEC_INIT_SUB_SPLIT_VIA_T(r, t, a, b)                   \
    {                                                           \
        cVec *t_ = &(t);                                        \
                                                                \
        VU0_SQC2_VF0_MEM(&(t), 0);                              \
        VU0_VSUB_XYZ_MEM(&(t), 0, a, b);                        \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

#endif /* GODHAND_CVEC_H */
