/* sn-2.95.3-136 matched TU. */
/* C++ for cVecOps.h's vector class and cOmBase.h's range test; as plain C, 42 words differ (of
 * 138). */
extern "C" {
#include "godhand/cModel.h"
#include "godhand/cNode.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/espSys.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
}
#include "godhand/cVecOps.h"

/* out = the inverse of the part's world matrix. Retail forms out's address here and again for the
 * next call (0x2FCF4C, 0x2FCF54). The helper is our guess: called in place, 139 instructions for
 * 138. */
static __inline__ void cParts_inverse(float *out, cParts *part)
{
    sceVu0InversMatrix(out, part->mtx);
}

extern "C" {
/* Turns a new particle's values from its parent's space into world space; nothing when it has no
 * parent. First the velocity and, in move mode 1, the acceleration: not with ESP_ANIM_KEEP_VEL, and
 * when they are in world space already (ESP_ANIM_WORLD) the function ends there. Then the rotation,
 * not with ESP_ANIM_KEEP_ROT. Last, when the spawn record's lock is below the owner's part count,
 * the world position, put into the space of that part, or of the owner itself for -2. */
__attribute__((section(".text.func_002FCD60")))
void func_002FCD60(EspAnim *self)
{
    if (func_002B5E50(self) == 0) {
        return;
    }
    self->unk103 = 0;
    if (!(self->u.flags & ESP_ANIM_KEEP_VEL)) {
        if (self->u.flags & ESP_ANIM_WORLD) {
            return;
        }

        cVecOp v(self->vel[0], self->vel[1], self->vel[2]);
        self->u.flags |= ESP_ANIM_WORLD;

        float m[4][4];

        /* (void *): func_002B5E50 returns the parent as an int. */
        MtxCopy(m, CallThenReturnPlusB0_002B6420_2B61B0((void *)func_002B5E50(self)));

        cVecOp t;

        CopyVec3ToField30_147C40(m[0], &t);
        sceVu0ApplyMatrix(&v, m, &v);
        self->vel[0] = v.x;
        self->vel[1] = v.y;
        self->vel[2] = v.z;
        if (self->moveMode == ESP_MOVE_ACCEL) {
            /* retail stores the 1 through t's address (0x2FCE60) */
            cVec_set4(&t, self->accel[0], self->accel[1], self->accel[2], 1.0f);
            sceVu0ApplyMatrix(&t, m, &t);
            self->accel[0] = t.x;
            self->accel[1] = t.y;
            self->accel[2] = t.z;
        }
    }

    cVec rot;

    /* (char *): as cNode.h declares the node. */
    func_002B62F8(&rot, (char *)self);
    if (func_002B5E50(self) != 0 && !(self->u.flags & ESP_ANIM_KEEP_ROT)) {
        cVec world;

        func_002B60D0(&world, self);
        cVec_copy3(&rot, &world);
    }
    func_002B6230((char *)self, (float *)&rot);     /* as cNode.h declares both */

    cVec pos = StoreVecFromFieldB0_2B6160(self);

    /* (cOmBase *), here and below: owner has partNum and children where cOmBase has them. */
    if (self->data->lock < getPartNum((cOmBase *)self->owner)) {
        int lock = self->data->lock;
        cParts *part;

        if (lock == -2) {
            /* (cParts *): the object starts with the same node. */
            part = (cParts *)self->owner;
        } else {
            int frame[3]; /* the count's dead store, at sp+0x20 (0x2FCF0C) */

            part = cOmBase_childAtRangeFrame((cOmBase *)self->owner, frame, lock, 0);
        }

        float inv[4][4];

        cParts_inverse(inv[0], part);
        sceVu0ApplyMatrix(&pos, inv, &pos);
        cNode_setLocalTranslation(&self->base, &pos);
    }
}
}
