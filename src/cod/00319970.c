/* sn-2.95.3-136 matched TU. */
/* func_00319970: objScroll's UV scroll. When either speed is set, every mesh of the model adds
 * speed * step to its uv offsets and wraps them past +-1, or, with flag 0x800 (u) or 0x400 (v) in
 * the setup record, sets the offset to half a cosine of the frame counter (v runs 180 frames
 * ahead). With flag 0x10000 the offsets are only accumulated. */
#include "godhand/objScroll.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"
#include "godhand/cModelSetup.h"

static __inline__ int objScroll_isMoving(objScroll *self)
{
    return self->uvSpeed[0] != 0.0f || self->uvSpeed[1] != 0.0f;
}

/* The (cModel *) casts: the model functions take the object's cModel. */
/* Scroll, or swing with a cosine, the uv offsets of every mesh of the model. */
__attribute__((section(".text.func_00319970")))
void func_00319970(objScroll *self)
{
    float step;
    unsigned char moving;
    /* retail masks the helper's result with andi 0xFF on both paths (0x3199D4, 0x3199DC): with
     * moving as an int, or the helper returning unsigned char and tested directly, 33 words differ
     * (of 211) */
    moving = objScroll_isMoving(self);
    if (!moving)
        return;
    step = D_007474A0.timeScale * D_00754C48;
    if (!(self->set->u.flags & 0x10000)) {
        int i;
        int n;
        cModelNode *m;

        /* (cModel *): the object starts with cModel's fields */
        n = cModel_getMeshNum((cModel *)self);
        for (i = 0; i < n; i++) {
            /* (cModel *): the object starts with cModel's fields */
            m = cModel_getMeshPtr((cModel *)self, i);
            /* unsigned frame: retail divides with divu. s and t hold the speed: with
             * self->uvSpeed[] read at each use, 218 for 211 instructions; with t's product written
             * in the cosine, 39 words differ (of 211) */
            if (!(self->set->u.flags & 0x800)) {
                float s = self->uvSpeed[0];
                m->uvScroll[0] += s * step;
                if (s < 0.0f) {
                    if (m->uvScroll[0] < -1.0f)
                        m->uvScroll[0] += 1.0f;
                } else {
                    if (1.0f < m->uvScroll[0])
                        m->uvScroll[0] -= 1.0f;
                }
            } else {
                float t = self->uvSpeed[0] * step;
                /* (unsigned int): retail divides with divu; (float): the angle is a float */
                m->uvScroll[0] = capVu0Cos(Adjust_theta(
                                     (float)(((unsigned int)D_007474A0.frame) % 3600) *
                                     0.017453292f * t)) * 0.5f;
            }
            if (!(self->set->u.flags & 0x400)) {
                float s = self->uvSpeed[1];
                m->uvScroll[1] += s * step;
                if (s < 0.0f) {
                    if (m->uvScroll[1] < -1.0f)
                        m->uvScroll[1] += 1.0f;
                } else {
                    if (1.0f < m->uvScroll[1])
                        m->uvScroll[1] -= 1.0f;
                }
            } else {
                float t = self->uvSpeed[1] * step;
                /* (unsigned int): retail divides with divu; (float): the angle is a float */
                m->uvScroll[1] = capVu0Cos(Adjust_theta(
                                     (float)(((unsigned int)D_007474A0.frame + 180) % 3600) *
                                     0.017453292f * t)) * 0.5f;
            }
        }
    } else {
        int i;
        int n;
        cModelNode *m;

        /* (cModel *): the object starts with cModel's fields */
        n = cModel_getMeshNum((cModel *)self);
        for (i = 0; i < n; i++) {
            /* (cModel *): the object starts with cModel's fields */
            m = cModel_getMeshPtr((cModel *)self, i);
            m->uvScroll[0] += self->uvSpeed[0] * step;
            m->uvScroll[1] += self->uvSpeed[1] * step;
        }
    }
}
