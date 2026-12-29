/* sn-2.95.3-136 matched TU. */
/* TU: cOl29 [object] - recovered C++ class. */
#include "godhand/vu0.h"
#include "godhand/cOmBase.h"
#include "godhand/cOmSub.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"

/* The cOl29 record. The base is cOmBase, as for the other cOl* objects (cOl0e.h). The factory
 * allocates 0x770 bytes for it (0x317914). */
typedef struct cOl29 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    cOmSub move;                        /* 0x600 the slide (0x17F794, 0x17F8FC) */
    char unk740[0x764 - 0x740];
    unsigned char open;                 /* 0x764 what cOl29::isOpen returns: 1 after setOpenFix or
                                         * the opening slide (0x17F7FC), 0 after setCloseFix or the
                                         * closing slide (0x17F964). Mode 0 clears it each time it
                                         * runs (0x17F6B0, D_003BDAB0's first entry) */
    unsigned char sliding;              /* 0x765 1 from the start of a slide (0x17F7D8, 0x17F948)
                                         * to its end (0x17F800, 0x17F968); mode 0 clears it too */
    char unk766[0x770 - 0x766];
} cOl29;

typedef char cOl29_move_check[(int)&((cOl29 *)0)->move == 0x600 ? 1 : -1];
typedef char cOl29_open_check[(int)&((cOl29 *)0)->open == 0x764 ? 1 : -1];
typedef char cOl29_sliding_check[(int)&((cOl29 *)0)->sliding == 0x765 ? 1 : -1];
typedef char cOl29_size_check[sizeof(cOl29) == 0x770 ? 1 : -1];

#define SLIDE_DIST   0.7f               /* along the object's x axis */
#define SLIDE_FRAMES 10
#define SLIDE_EASE   0.1f               /* share of the frames at each end of the slide */

/* CVEC_SET_SUB of cVec.h with tmp_ zeroed in its own statement and its address bound first (t_).
 * Retail loads a before it forms that address (0x17F740, 0x17F744) and copies the difference
 * through it (0x17F760). In each function CVEC_SET_SUB itself, or this without t_, differs in
 * 9 words (of 89); with t_ but the zeroing in the same statement, 5 words differ. cVec_copy3 for
 * the copy, 5 words differ. */
#define OL29_VEC_SUB(d, a, b)                                   \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
        cVec *t_ = &tmp_;                                       \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_SQC2_VF0_MEM(&tmp_, 0);                             \
        VU0_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                     \
        VU0_LQC2_SQC2_MEM(4, &ret_, t_);                        \
        if (&(d) != r_) {                                       \
            (d).x = ret_.x;                                     \
            (d).y = ret_.y;                                     \
            (d).z = ret_.z;                                     \
        }                                                       \
    }

/* Mode 1 of the table D_003BDAB0 (0x3BDABC), which cOl29_setOpen selects: slides the object 0.7
 * along its own x axis in 10 frames, with a sound, then sets open and goes back to mode 0. Does
 * nothing, and stays in mode 1, if it is open already (0x17F6FC). The state bytes are stored one
 * by one: with cGameObj_setState, 2 words differ (of 89). mtx holds the position too, so
 * pos minus the transformed point is the point's offset reversed: -0.7 gives a slide of +0.7. */
__attribute__((section(".text.func_0017F6C0")))
void func_0017F6C0(cOl29 *self)
{
    cVec travel;
    cVec ofs;
    CVEC_TEMPS;

    switch (self->base.phase) {
    case 0:
        if (self->open == 1)
            return;
        CVEC_ZERO(travel);
        cVec_set4(&ofs, -SLIDE_DIST, 0.0f, 0.0f, 1.0f);
        cVec_applyMatrix(&ofs, self->base.mtx);
        OL29_VEC_SUB(travel, self->base.pos, &ofs);
        /* cast, here and below: cOmBase starts with cObj's fields */
        cOmSub_initMove1_pos(&self->move, (struct cObj *)self, -1, SLIDE_FRAMES, &travel,
                             SLIDE_EASE, SLIDE_EASE);
        /* cast: cOmBase starts with cObj */
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x6B, (struct cObj *)self, 0, 0, 0, 0);
        self->sliding = 1;
        self->base.phase = 1;
        self->base.step = 0;
        self->base.stepArg = 0;
        /* fall through */
    case 1:
        if (cOmSub_move(&self->move) == 0) {
            self->open = 1;
            self->sliding = 0;
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    }
}

/* Mode 2 of the table D_003BDAB0 (0x3BDAC4), which cOl29_setClose selects: the same slide the
 * other way, after which the object is closed and goes back to mode 0. If it is closed already it
 * goes back to mode 0 at once (0x17F864). With cGameObj_setState for the state bytes, 3 words
 * differ (of 89). */
__attribute__((section(".text.func_0017F828")))
void func_0017F828(cOl29 *self)
{
    cVec travel;
    cVec ofs;
    CVEC_TEMPS;

    switch (self->base.phase) {
    case 0:
        if (self->open == 0) {
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
            return;
        }
        CVEC_ZERO(travel);
        cVec_set4(&ofs, SLIDE_DIST, 0.0f, 0.0f, 1.0f);
        cVec_applyMatrix(&ofs, self->base.mtx);
        OL29_VEC_SUB(travel, self->base.pos, &ofs);
        /* cast, here and below: cOmBase starts with cObj's fields */
        cOmSub_initMove1_pos(&self->move, (struct cObj *)self, -1, SLIDE_FRAMES, &travel,
                             SLIDE_EASE, SLIDE_EASE);
        /* cast: cOmBase starts with cObj */
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x6B, (struct cObj *)self, 0, 0, 0, 0);
        self->sliding = 1;
        self->base.phase = 1;
        self->base.step = 0;
        self->base.stepArg = 0;
        /* fall through */
    case 1:
        if (cOmSub_move(&self->move) == 0) {
            self->open = 0;
            self->sliding = 0;
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    }
}

__attribute__((section(".text.cOl29_setOpen")))
void cOl29_setOpen(cOl29 *a0)
{
    if (a0->open == 0) {
        a0->base.stepArg = 0;
        a0->base.phase = 0;
        a0->base.step = 0;
        a0->base.mode = 1;
    }
}

__attribute__((section(".text.cOl29_setClose")))
void cOl29_setClose(cOl29 *a0)
{
    if (a0->open == 1) {
        a0->base.stepArg = 0;
        a0->base.phase = 0;
        a0->base.step = 0;
        a0->base.mode = 2;
    }
}

__attribute__((section(".text.cOl29_isOpen")))
unsigned char cOl29_isOpen(cOl29 *a0) {
    return a0->open;
}

__attribute__((section(".text.cOl29_setOpenFix")))
void cOl29_setOpenFix(cOl29 *a0) {
    float buf[4] __attribute__((aligned(16)));
    if (a0->open == 0) {
        cVtEnt *vt = a0->base.vtable;
        short off = vt[16].delta;
        void *(*fp)(void *) = (void *(*)(void *))vt[16].pfn;
        void *src = fp((char *)a0 + off);
        VU0_LQC2(4, src, 0);
        VU0_SQC2(4, buf, 0);
        {
            cVtEnt *vt2 = a0->base.vtable;
            short off2 = vt2[14].delta;
            void (*fp2)(void *, float *) = (void (*)(void *, float *))vt2[14].pfn;
            fp2((char *)a0 + off2, buf);
        }
        a0->open = 1;
        a0->base.mode = 0;
        a0->base.phase = 0;
        a0->base.step = 0;
        a0->base.stepArg = 0;
    }
}
__attribute__((section(".text.cOl29_setCloseFix")))
void cOl29_setCloseFix(cOl29 *a0) {
    float buf[4] __attribute__((aligned(16)));
    if (a0->open == 1) {
        cVtEnt *vt = a0->base.vtable;
        short off = vt[16].delta;
        void *(*fp)(void *) = (void *(*)(void *))vt[16].pfn;
        void *src = fp((char *)a0 + off);
        VU0_LQC2(4, src, 0);
        VU0_SQC2(4, buf, 0);
        {
            cVtEnt *vt2 = a0->base.vtable;
            short off2 = vt2[14].delta;
            void (*fp2)(void *, float *) = (void (*)(void *, float *))vt2[14].pfn;
            fp2((char *)a0 + off2, buf);
        }
        a0->open = 0;
        a0->base.mode = 0;
        a0->base.phase = 0;
        a0->base.step = 0;
        a0->base.stepArg = 0;
    }
}
