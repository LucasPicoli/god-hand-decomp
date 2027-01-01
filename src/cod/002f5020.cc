/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 */
extern "C" {

#include "godhand/cNode.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"
#include "godhand/capVu0.h"
#include "godhand/espNodeFn.h"

/* A node that eases toward a target point over a frame count. */
typedef struct EaseNode {
    cNode node;                         /* 0x000 */
    char unk0F4[0x110 - sizeof(cNode)];
    unsigned char *motion;              /* 0x110 its byte 0x18C is the frame count */
    char unk114[0x22E - 0x114];
    short frame;                        /* 0x22E current frame */
    char unk230[0x238 - 0x230];
    short endFrame;                     /* 0x238 */
    char unk23A[0x2B0 - 0x23A];
    float dist;                         /* 0x2B0 distance to the target at the start */
    float holdScale;                    /* 0x2B4 */
    float holdBase;                     /* 0x2B8 */
    short startFrame;                   /* 0x2BC */
    unsigned char holdFrames;           /* 0x2BE */
} EaseNode;

/* Six empty loop levels around a statement: each level adds a loop depth to
 * the references inside it, which lifts the &ret_ pointer above self in the
 * register allocator's ranking (retail: &ret_ in s1, self in s2). Each arm's
 * next label sits at 0 mod 8, so the loop notes add no pad. */
#define WEIGHT6(stmt) \
    do { do { do { do { do { do { stmt } while (0); } while (0); } while (0); \
    } while (0); } while (0); } while (0)

extern void func_002F4DC8(EaseNode *self, cVec *target);

/* Eases the node toward its target: on the start frame it records the
 * distance to the target; while frames remain it places the node on the
 * line from the target, dist * (1 - f*f) back along the unit direction,
 * f = 1 - remaining / total, or at holdScale * frames past holdFrames plus
 * holdBase in front of its position once those frames have passed. */
__attribute__((section(".text.func_002F5020")))
void func_002F5020(EaseNode *self)
{
    if (self->startFrame == self->frame) {
        cVec t;

        CVEC_ZERO(t);
        func_002F4DC8(self, &t);
        cVec p = func_002B6310(&self->node);
        CVEC_TEMPS;

        {
            cVec *t_ = &tmp_;
            cVec *r_ = &ret_;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, &t, &p);
            VU0_LQC2(4, t_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
            self->dist = capVu0Length(&r_->x);
        }
    }
    func_002FBED0(self);
    if (self->startFrame < self->frame) {
        cVec t;
        cVec v;
        float f;
        float len;
        float scale;
        cVec *t_;
        cVec *r_;
        cVec *up;

        CVEC_ZERO(t);
        func_002F4DC8(self, &t);
        self->startFrame = self->motion[0x18C];
        CVEC_ZERO(v);
        cVec p = func_002B6310(&self->node);
        CVEC_TEMPS;
        cVec u;
        cVec w;

        t_ = &tmp_;
        r_ = &ret_;
        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, &t, &p);
        VU0_LQC2(4, t_, 0);
        VU0_SQC2_MEM(4, &ret_, 0);
        v.x = ret_.x;
        v.y = ret_.y;
        v.z = ret_.z;
        len = (float)(self->endFrame - self->startFrame);
        f = 1.0f - (float)(self->endFrame - self->frame) / len;
        scale = self->dist * (1.0f - f * f);
        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, &p, &t);
        VU0_LQC2(4, t_, 0);
        VU0_SQC2_MEM(4, &ret_, 0);
        cVec_unitOf(&u, &ret_);
        VU0_LQC2(4, &u, 0);
        VU0_SQC2_MEM(4, &tmp_, 0);
        up = &u;
        ret_.x = tmp_.x;
        ret_.y = tmp_.y;
        ret_.z = tmp_.z;
        if (self->holdFrames != 0 && self->holdFrames < self->frame) {
            float k = (float)(self->frame - self->holdFrames) * self->holdScale + self->holdBase;

            WEIGHT6(VU0_LQC2(4, r_, 0); VU0_SQC2_MEM(4, &u, 0););
            CVEC_MUL_SCALAR(u, k);
            VU0_LQC2(4, up, 0);
            VU0_SQC2_MEM(4, &tmp_, 0);
            CVEC_ADD_TO(p, t_);
        } else {
            cVec *wp = &w;

            WEIGHT6(VU0_LQC2(4, r_, 0); VU0_SQC2_MEM(4, &w, 0););
            CVEC_MUL_SCALAR(w, scale);
            VU0_LQC2(4, wp, 0);
            VU0_SQC2_MEM(4, &u, 0);
            VU0_LQC2(4, &t, 0);
            VU0_SQC2_MEM(4, &w, 0);
            CVEC_ADD_TO(w, up);
            VU0_LQC2(4, wp, 0);
            VU0_SQC2_MEM(4, &tmp_, 0);
            p.x = tmp_.x;
            p.y = tmp_.y;
            p.z = tmp_.z;
        }
        cNode_setLocalTranslation(&self->node, &p);
    }
}

}
