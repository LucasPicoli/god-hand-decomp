/* sn-2.95.3-136 matched TU. */

#include "godhand/cMotCamera.h"
#include "godhand/vu0.h"

/* The game's inline vector class, as far as setMotion uses it: operator=
 * copies x, y and z and skips the copy when both sides are one vector. The
 * member operator is the spelling that matches; cVec.h's C macros schedule
 * the copy differently. */
struct cVecXyz {
    float x, y, z, w;

    cVecXyz &operator=(const cVecXyz &r) {
        if (this != &r) {
            x = r.x;
            y = r.y;
            z = r.z;
        }
        return *this;
    }
};

extern "C" void cCamera_setMode(void *self, int mode);

/* Start camera motion `motion` following `parts`, offset by *pos (or by
 * nothing when pos is 0), and switch the camera to motion mode. */
extern "C" __attribute__((section(".text.cMotCamera_setMotion")))
void cMotCamera_setMotion(cMotCamera *self, unsigned int motion, void *parts, cVec *pos,
                          float roll, int arg5, int loop)
{
    cVecXyz v __attribute__((aligned(16)));
    float *roll3;

    self->motion = motion;
    self->parts = parts;
    self->frame = 0.0f;
    self->unk2B4 = 1.0f;
    if (pos != 0) {
        VU0_LQC2(4, pos, 0);
        VU0_SQC2(4, &v, 0);
    } else {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        v.w = 1.0f;
    }
    *(cVecXyz *)&self->offset = v;
    self->unk27A = arg5;
    self->flags = 0;
    roll3 = self->unk3C0;
    roll3[0] = 0.0f;
    roll3[1] = roll;
    roll3[2] = 0.0f;
    cCamera_setMode(self, MOTCAM_MODE);
    if (loop != 0)
        self->flags |= MOTCAM_FLAG_LOOP;
}
