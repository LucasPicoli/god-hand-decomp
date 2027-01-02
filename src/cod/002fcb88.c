/* sn-2.95.3-136 matched TU. */

#include "godhand/cNode.h"
#include "godhand/espSys.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"

/* When the node's key has reached unk103, turns its velocity and, in move mode 1, its acceleration
 * by the parent's world matrix, then detaches the node from the parent with its world rotation, or
 * its own with ESP_ANIM_KEEP_ROT. Nothing when unk103 is below 0 or there is no parent. When the
 * velocity is in world space already, only unk103 is cleared. */
__attribute__((section(".text.cFxBurst_releaseFromParent")))
void cFxBurst_releaseFromParent(EspAnim *self)
{
    cVec p;
    cVec v;
    float m[4][4];
    cVec t;
    /* Address locals bound at the first use: retail keeps the three stack
     * addresses in saved registers, and a binding at the top changes which. */
    cVec *pv;
    float (*pm)[4];
    cVec *pt;

    if (func_002B5E50(self) == 0)
        return;
    if (self->unk103 < 0)
        return;
    if (self->unk103 - self->key > 0)
        return;
    self->unk103 = 0;
    func_002B62F8(&p, (char *)self);
    if (!(self->u.sflags & ESP_ANIM_KEEP_VEL)) {
        if (self->u.sflags & ESP_ANIM_WORLD)
            return;
        pv = &v;
        pm = m;
        v.x = self->vel[0];
        v.y = self->vel[1];
        v.z = self->vel[2];
        self->u.sflags |= ESP_ANIM_WORLD;
        pv->w = 1.0f;
        MtxCopy(pm, CallThenReturnPlusB0_002B6420_2B61B0((void *)func_002B5E50(self)));
        VU0_SQC2_VF0_MEM(&t, 0);
        pt = &t;
        CopyVec3ToField30_147C40(pm[0], pt);
        sceVu0ApplyMatrix(pv, pm, pv);
        self->vel[0] = v.x;
        self->vel[1] = v.y;
        self->vel[2] = v.z;
        if (self->moveMode == ESP_MOVE_ACCEL) {
            t.x = self->accel[0];
            t.y = self->accel[1];
            t.z = self->accel[2];
            pt->w = 1.0f;
            sceVu0ApplyMatrix(pt, pm, pt);
            self->accel[0] = t.x;
            self->accel[1] = t.y;
            self->accel[2] = t.z;
        }
    }
    if (func_002B5E50(self) != 0) {
        if (!(self->u.sflags & ESP_ANIM_KEEP_ROT)) {
            func_002B60D0(&v, self);
            if (&p != &v) {
                p.x = v.x;
                p.y = v.y;
                p.z = v.z;
            }
        }
    }
    func_002B5D58(self, 0);
    func_002B6230((char *)self, (float *)&p);
}
