/* sn-2.95.3-136 matched TU. */

#include "godhand/vu0.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cObjBase.h"
#include "godhand/cNode.h"
#include "godhand/capVu0.h"
#include "godhand/espNodeFn.h"
#include "godhand/cObjGround.h"

__attribute__((section(".text.func_002E6B88")))
void func_002E6B88(cObjGround *self, float thr) {
    cVec a;
    cVec b;
    cVec c;
    cEffectParam s;
    cVec d;
    cEffectParam *e;
    float h;
    float t;
    int st;

    VU0_SQC2_VF0_MEM(&a, 0);
    VU0_SQC2_VF0_MEM(&b, 0);
    c = StoreVecFromFieldB0_2B6160(self);
    if (&a != &c) {
        a.x = c.x;
        a.y = c.y;
        a.z = c.z;
    }
    CopyVec16From20_B62E0(&c, &self->base);
    h = c.y * 0.5f;
    b.x = c.x;
    b.z = c.z;
    b.y = c.y;
    if (a.y - h < thr) {
        st = self->wallMode;
        a.y = thr + h;
        if (st == 1 || st == 2) {
            e = &s;
            e->color.x = 1.0f;
            e->color.y = 1.0f;
            e->color.z = 1.0f;
            e->color.w = 1.0f;
            VU0_SQC2_VF0_MEM(&s.unk10, 0);
            VU0_SQC2_VF0_MEM(&s.unk20, 0);
            {
                float *q = &e->scale.x;
                q[0] = 1.0f;
                q[1] = 1.0f;
                q[2] = 1.0f;
                q[3] = 1.0f;
            }
            e->size = 1.0f;
            s.unk44 = 0;
            s.flags = 0;
            e->unk4C = -1;
            s.unk4D = 0;
            s.unk4E = 0;
            e->unk4F = 0xFF;
            s.unk50 = 0;
            VU0_SQC2_VF0_MEM(&s.unk60, 0);
            s.unk70 = 0;
            s.unk72 = 0;
            s.unk74 = 0;
            s.unk78 = 0;
            VU0_SQC2_VF0_MEM(&c, 0);
            VU0_SQC2_VF0_MEM(&d, 0);
            if (self->vel[0] == 0.0f &&
                self->vel[2] == 0.0f) {
                c.x = c.y = c.z = 0.0f;
            } else {
                c.x = c.z = 0.0f;
                c.y = capVu0Atan2(self->vel[0],
                                     self->vel[2]);
            }
            if (&d != &a) {
                d.x = a.x;
                d.y = a.y;
                d.z = a.z;
            }
            d.y = thr + 0.65f;
            s.unk20.x = d.x;
            s.unk20.y = d.y;
            s.unk20.z = d.z;
            s.unk10.x = c.x;
            s.unk10.y = c.y;
            s.unk10.z = c.z;
            if (self->gndKind != -1) {
                SetEffect(self->gndKind,
                          self->gndNo + 1, 0, &s, -1,
                          EFFECT_FOLLOW_OWNER);
            } else {
                s.unk74 = self->c5;
                SetEffect(self->effKind,
                          self->effNo, 0, &s, -1,
                          EFFECT_FOLLOW_OWNER);
            }
            if (self->wallMode != 2) {
                UpdateObjByIndexedOp_2FBE50(self);
                return;
            }
        }
        if (self->wallMode == 3) {
            UpdateObjByIndexedOp_2FBE50(self);
            return;
        }
        {
            cVec *pw = &c;
            float x = self->vel[0] * self->ofs.x;
            float y = self->vel[1] * -self->ofs.y;
            float z = self->vel[2] * self->ofs.x;

            self->vel[1] = y;
            self->vel[0] = x;
            self->vel[2] = z;
            c.x = x;
            c.y = y;
            c.z = z;
            pw->w = 1.0f;
            t = __builtin_sqrtf(capVu0LengthSq(pw));
        }
        if (t < 0.1f) {
            self->ground |= 1;
            self->rotSpeed[0] = self->rotSpeed[1] =
                self->rotSpeed[2] = self->accel[0] =
                    self->accel[1] = self->accel[2] =
                        self->vel[0] = self->vel[1] =
                            self->vel[2] = 0.0f;
        }
    }
    cNode_setTranslationFromWorld(self, &a.x);
}
