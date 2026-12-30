/* sn-2.95.3-136 matched TU. */
#include "godhand/cEmManage.h"
#include "godhand/cEm00.h"
#include "godhand/cEma2.h"
#include "godhand/motion.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cModelFn.h"

#include "godhand/vu0.h"
#include "godhand/cGameObjFn.h"

/* Phase machine on the step byte, 7 case labels. Calls aligned, VU0_LQC2, VU0_SQC2, func_00291010,
 * func_002A8578, moveMotion and 5 more. */
__attribute__((section(".text.func_00286AA8"))) void func_00286AA8(cEma2 *self)
{
    cVec buf __attribute__((aligned(16)));
    int s1 = 1;
    int a;
    int bb;
    float *v1;

    {
        float *q = (float *)self->base.pos;
        VU0_LQC2(4, q, 0);
        VU0_SQC2(4, &buf, 0);
    }
    if (func_00291010(&D_005864F0, &buf, self->base.rot.y, 10.0f, 3.14159274f, 0, 1, 0) == 0) {
        s1 = 0;
    }
    switch (self->base.step) {
        case 0:
            self->flags = self->flags | 1;
            switch (self->base.stepArg) {
                case 0:
                default: {
                    int b = EM_RES(&self->base);
                    a = EM_RES_REC(b, 0xC0);
                    bb = EM_RES_REC(b, 0xC4);
                } break;
                case 1: {
                    int b = EM_RES(&self->base);
                    a = EM_RES_REC(b, 0xC8);
                    bb = EM_RES_REC(b, 0xCC);
                } break;
                case 2: {
                    int b = EM_RES(&self->base);
                    a = EM_RES_REC(b, 0xD0);
                    bb = EM_RES_REC(b, 0xD4);
                } break;
                case 3: {
                    int b = EM_RES(&self->base);
                    a = EM_RES_REC(b, 0xD8);
                    bb = EM_RES_REC(b, 0xDC);
                } break;
                case 4: {
                    int b = EM_RES(&self->base);
                    a = EM_RES_REC(b, 0x148);
                    bb = EM_RES_REC(b, 0x14C);
                } break;
            }
            func_002A8578(self, a, bb, 0xA, 0.0f, 0, 0);
            {
                float *dst = (float *)(&self->home);
                float *src = (float *)self->base.pos;

                if (dst != src) {
                    self->home.x = src[0];
                    dst[1] = src[1];
                    dst[2] = src[2];
                }
            }
            self->base.step++;
            /* fallthrough */
        case 1:
            v1 = (float *)self->base.pos;
            v1[0] = v1[0] * 0.99f + self->home.x * 0.01f;
            {
                float *p2 = (float *)self->base.pos;

                p2[2] = p2[2] * 0.99f + self->home.z * 0.01f;
            }
            if (0.0f < self->base.tint.w) {
                moveMotion(self);
                /* (cModel *): cEma2 starts with cModel's fields */
                cModel_calcNullPart((cModel *)self);
                Add_nullspeed((cObjBase *)self);
            }
            if (self->setData.appPattern != 5) {
                if (self->playerDist < 16.0f) {
                    if (cEma2_ckLineToPlayer(self) != 0)
                        goto doit;
                }
                if (s1 == 0)
                    goto doit;
            }
            if ((self->flags & 8) == 0)
                break;
        doit:
            func_002A74E0(&self->base, &self->escPos, 1);
            func_002A7CA0(&self->base, &self->unk1570);
            self->base.stepArg = 0;
            self->base.mode = 0;
            self->base.step = 0;
            self->base.phase = 4;
            break;
        default:
            break;
    }
}
