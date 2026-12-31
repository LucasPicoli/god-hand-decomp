/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"
#include "godhand/capVu0.h"
#include "godhand/vu0.h"
#include "godhand/angle.h"

#define VIEW_NEAR_SQ     100.0f
#define VIEW_HALF_ANGLE  1.5707964f
#define VIEW_TURN_LIMIT  3.1415927f
#define VIEW_MOVED_SQ    0.0009f

/* The frame: the camera eye, the view direction, the target - eye difference,
 * and the work vector it is built in. */
typedef struct ViewFrame {
    cVec eye;
    cVec dir;                   /* a copy of diff that nothing reads; retail
                                 * writes it (the dead copy is kept) */
    cVec diff;
    cVec work;
} ViewFrame;

/* retail addresses the diff store from the frame's base (sqc2 0x20($sp));
 * VU0_SQC2 on &f.diff is 1 instruction long (96 for 95) */
#define VIEWFRAME_OFFSET(field) ((int)&((ViewFrame *)0)->field)

/* 1 when mode is 1 or 2, when the object is within 10 units of the camera
 * eye in the ground plane, in front of the camera, or moving; else 0 (at
 * 0x20987C func_00208BE0 then sets bit 31 of unk258). */
__attribute__((section(".text.cEm00_ckInView")))
int cEm00_ckInView(cGameObj *self)
{
    ViewFrame f;
    float angle;

    VU0_SQC2_VF0_MEM(&f.eye, 0);
    VU0_SQC2_VF0_MEM(&f.dir, 0);
    cVec_copy3(&f.eye, &D_005CAFF0[0]->eye);
    VU0_ZERO_VSUB_XYZ_MEM(&f.work, 0, &D_005CAFF0[0]->target, &f.eye);
    VU0_LQC2(4, &f.work, 0);
    VU0_SQC2(4, &f, VIEWFRAME_OFFSET(diff));
    f.dir.x = f.diff.x;
    f.dir.y = f.diff.y;
    f.dir.z = f.diff.z;
    angle = capVu0Atan2(f.diff.x, f.diff.z);
    if (self->mode == 2) {      /* two tests, as retail; mode == 2 || mode == 1
                                 * is 2 instructions short (93 for 95) */
        return 1;
    }
    if (self->mode == 1) {
        return 1;
    }
    if (capVu0MagnitudeSqXZ(&self->pos->x, &f.eye.x) < VIEW_NEAR_SQ) {
        return 1;
    }
    angle = Turn_dest(&f.eye.x, angle, &self->pos->x, VIEW_TURN_LIMIT);
    angle = absf(angle);
    if (angle < VIEW_HALF_ANGLE) {
        return 1;
    }
    if (VIEW_MOVED_SQ < capVu0MagnitudeSqXZ(&self->pos->x, &self->posA.x)) {
        return 1;
    }
    return 0;
}
