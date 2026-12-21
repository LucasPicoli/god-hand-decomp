/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C, 110 of retail's 144 words differ. */
extern "C" {

#include "godhand/DogRace.h"
#include "godhand/cCamera.h"
#include "godhand/cOm71.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"

#define DOGRACE_CAM_FOLLOW_Z    -35.0f  /* the camera target's z where the chase gives way */
#define DOGRACE_CAM_EASE        0.1f
#define DOGRACE_CAM_EYE_EASE    0.001f
#define DOGRACE_CAM_LEAD        1.5f    /* how far ahead of the leader the target aims, past -35 */

/* Copy the x, y and z of dog's object into pos, or the origin's when the dog has no
 * object. func_001EC388 inlines the same copy (0x1EC428-0x1EC480). */
static __inline__ void DogRaceDog_getPos(DogRaceDog *dog, cVec *pos)
{
    cVec origin;

    if (dog->obj != 0) {
        cVec_copy3(pos, dog->obj->base.pos);
    } else {
        cVec_set4(&origin, 0.0f, 0.0f, 0.0f, 1.0f);
        cVec_copy3(pos, &origin);
    }
}

/* Move the race camera after the leading dog (func_001EC388's first, the smallest z). ofs is
 * the camera's start target minus its start eye (D_00568230 - D_00568220, the pair the race
 * passes to func_001EB718 at 0x1EAA08). While the target's z is above -35: when the dog's z is
 * below the target's, the target moves a tenth of the way to it and the eye's z is set to the
 * target's minus ofs.z. From -35 on: the target moves a tenth of the way to 1.5 below the dog's z
 * when that is below it, then the eye moves 0.001 of the way to the target, and is set to the
 * target's z when the target's is below it. func_001EC388 gives 0 only for 5 or more (0x1EC38C),
 * so neither return is taken. */
__attribute__((section(".text.func_001EB7B8")))
void func_001EB7B8(DogRace *self)
{
    cVec ofs;
    DogRaceDog *lead;
    float z;

    /* ofs = D_00568230 - D_00568220: the difference is built in its own temporary (diff, at
     * sp+0x10 like the branches' pos: 0x1EB7E0, 0x1EB82C), then copied. a_ and b_ are bound as
     * EM_VEC_SUB binds them (0014e818.c), and d_ too: retail forms &diff in s0 before the zero
     * store (0x1EB7D8). Without d_, 11 words differ (of 144). */
    {
        cVec diff;
        cVec *a_ = &D_00568230;
        cVec *b_ = &D_00568220;
        cVec *d_ = &diff;

        VU0_SQC2_VF0_MEM(d_, 0);
        VU0_VSUB_XYZ_MEM(&diff, 0, a_, b_);
        VU0_LQC2_SQC2_MEM(4, &ofs, &diff);
    }
    if (DOGRACE_CAM_FOLLOW_Z < self->cam->target.z) {
        lead = func_001EC388(self, 0);
        if (lead == 0) {
            return;
        }
        {
            cVec pos;

            CVEC_ZERO(pos);
            DogRaceDog_getPos(lead, &pos);
            if (pos.z < self->cam->target.z) {
                self->cam->target.z += (pos.z - self->cam->target.z) * DOGRACE_CAM_EASE;
                self->cam->eye.z = self->cam->target.z - ofs.z;
            }
        }
    } else {
        lead = func_001EC388(self, 0);
        if (lead == 0) {
            return;
        }
        {
            cVec pos;

            CVEC_ZERO(pos);
            DogRaceDog_getPos(lead, &pos);
            z = pos.z - DOGRACE_CAM_LEAD;
            if (z < self->cam->target.z) {
                self->cam->target.z += (z - self->cam->target.z) * DOGRACE_CAM_EASE;
            }
        }
        self->cam->eye.z += (self->cam->target.z - self->cam->eye.z) * DOGRACE_CAM_EYE_EASE;
        if (self->cam->target.z < self->cam->eye.z) {
            self->cam->eye.z = self->cam->target.z;
        }
    }
}

}
