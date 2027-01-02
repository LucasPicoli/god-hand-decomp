/* sn-2.95.3-136 matched TU. */


/* sn-2.95.3-136 matched TU. */

#include "godhand/vu0.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cObjBase.h"
#include "godhand/cNode.h"
#include "godhand/capVu0.h"
#include "godhand/espNodeFn.h"










__attribute__((section(".text.func_002E28F0")))
void func_002E28F0(void *arg, float thr) {
    cVec a;
    cVec b;
    cVec c;
    cEffectParam s;
    cVec d;
    char *self = (char *)arg;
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
    CopyVec16From20_B62E0(&c, arg);
    h = c.y * 0.5f;
    b.x = c.x;
    b.z = c.z;
    b.y = c.y;
    if (a.y - h < thr) {
        st = *(int *)(self + 0x2C8);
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
            if (*(float *)(self + 0x124) == 0.0f &&
                *(float *)(self + 0x12C) == 0.0f) {
                c.x = c.y = c.z = 0.0f;
            } else {
                c.x = c.z = 0.0f;
                c.y = capVu0Atan2(*(float *)(self + 0x124),
                                     *(float *)(self + 0x12C));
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
            if (*(signed char *)(self + 0x2C0) != -1) {
                SetEffect(*(signed char *)(self + 0x2C0),
                          *(unsigned char *)(self + 0x2C1) + 1, 0, &s, -1,
                          EFFECT_FOLLOW_OWNER);
            } else {
                s.unk74 = *(unsigned char *)(self + 0x2D6);
                SetEffect(*(short *)(self + 0x23A),
                          *(unsigned short *)(self + 0x23C), 0, &s, -1,
                          EFFECT_FOLLOW_OWNER);
            }
            if (*(int *)(self + 0x2C8) != 2) {
                UpdateObjByIndexedOp_2FBE50(self);
                return;
            }
        }
        if (*(int *)(self + 0x2C8) == 3) {
            UpdateObjByIndexedOp_2FBE50(self);
            return;
        }
        {
            cVec *pw = &c;
            float x = *(float *)(self + 0x124) * *(float *)(self + 0x2B0);
            float y = *(float *)(self + 0x128) * -*(float *)(self + 0x2B4);
            float z = *(float *)(self + 0x12C) * *(float *)(self + 0x2B0);

            *(float *)(self + 0x128) = y;
            *(float *)(self + 0x124) = x;
            *(float *)(self + 0x12C) = z;
            c.x = x;
            c.y = y;
            c.z = z;
            pw->w = 1.0f;
            t = __builtin_sqrtf(capVu0LengthSq(pw));
        }
        if (t < 0.1f) {
            *(int *)(self + 0x2CC) |= 1;
            *(float *)(self + 0x178) = *(float *)(self + 0x17C) =
                *(float *)(self + 0x180) = *(float *)(self + 0x134) =
                    *(float *)(self + 0x138) = *(float *)(self + 0x13C) =
                        *(float *)(self + 0x124) = *(float *)(self + 0x128) =
                            *(float *)(self + 0x12C) = 0.0f;
        }
    }
    cNode_setTranslationFromWorld(self, &a.x);
}
