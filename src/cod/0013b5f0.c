/* sn-2.95.3-136 matched TU. */

#include "godhand/cPlCamera.h"
#include "godhand/mtx.h"
#include "godhand/gameWork.h"
#include "godhand/player.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/capVu0.h"

#define PLCAM_PI            3.1415927f
#define PLCAM_BOB_STEP      0.31415927f     /* 18 degrees a frame */
#define PLCAM_BOB_STEP_P2   0.20943952f     /* 12 degrees, in mode 0 phase 2 of the player */
#define PLCAM_BOB_HEIGHT    0.05f
#define PLCAM_TURN_STEP     0.04363323f     /* 2.5 degrees a frame at a stick ratio of 1 */
#define PLCAM_YAW_LIMIT     0.87266463f     /* 50 degrees */
#define PLCAM_PITCH_LIMIT   0.69813168f     /* 40 degrees */

#define STICK_DEAD          60              /* stick travel ignored around the centre */
#define STICK_RANGE         68.0f           /* the travel past STICK_DEAD: 128 - 60 */

/* The right stick's axes (the player's movement reads axis[0] and [1], 0x108B10). */
#define STICK_RX            (D_007474A0.axis[2])
#define STICK_RY            (D_007474A0.axis[3])

/* Advance the bob angle by step, taking PI off once it passes PI, and raise pos by the angle's
 * sine times PLCAM_BOB_HEIGHT. A helper called with each step, so that each arm loads its own
 * constant and the rest is shared, as at 0x13B654-0x13B6B8. Written once after the test, with a
 * step local or a ternary argument it is 239 instructions for 242, and with a ternary addend
 * 240. */
static __inline__ void plcam_bob(struct cPlCamera *self, cVec *pos, float step)
{
    self->swing += step;
    if (PLCAM_PI < self->swing) {
        self->swing -= PLCAM_PI;
    }
    pos->y += capVu0Sin(self->swing) * PLCAM_BOB_HEIGHT;
}

/* Follow routine with the view turned by the right stick. Does nothing without a player. While the
 * player's mode or phase is not 0, takes the followed object's position, bobs it and keeps it in
 * goal; otherwise reuses goal. Places the eye at the camera offset from that point, turns the view
 * offsets (clamped) with the stick past its dead zone, then sets the target one unit ahead of the
 * eye and the up vector to (0, 1, 0). */
__attribute__((section(".text.func_0013B5F0")))
void func_0013B5F0(struct cPlCamera *self)
{
    float mtx[4][4];
    cVec v;
    cVec up;
    cGameObj *pl;
    float ax;
    float ay;
    float dx;
    float dy;
    float fy;       /* without it (ay made absolute in place), 241 for 242 instructions */

    pl = Getplayer();
    if (pl == 0) {
        return;
    }
    if (pl->mode != 0 || pl->phase != 0) {
        CVEC_COPY(v, self->target->pos);
        if (pl->mode != 0 || pl->phase != 2) {
            plcam_bob(self, &v, PLCAM_BOB_STEP);
        } else {
            plcam_bob(self, &v, PLCAM_BOB_STEP_P2);
        }
        cVec_copy3(&self->goal, &v);
        MtxInitRotVec(&mtx[0][0], &self->target->rot, 0);
        mtx[3][0] = v.x;
        mtx[3][1] = v.y;
        mtx[3][2] = v.z;
        sceVu0ApplyMatrix(&self->base.eye, mtx, &self->offset);
    } else {
        MtxInitRotVec(&mtx[0][0], &self->target->rot, 0);
        mtx[3][0] = self->goal.x;
        mtx[3][1] = self->goal.y;
        mtx[3][2] = self->goal.z;
        sceVu0ApplyMatrix(&self->base.eye, mtx, &self->offset);
    }
    ax = STICK_RX;
    fy = STICK_RY;
    dx = 0.0f;
    dy = 0.0f;
    /* With absf (angle.h): for ax 9 words of 242 differ, for ay 4, for both 12. */
    ax = ax < 0.0f ? -ax : ax;
    ay = fy < 0.0f ? -fy : fy;
    if (STICK_DEAD < ax) {
        dx = (ax - STICK_DEAD) / STICK_RANGE;
    }
    if (STICK_DEAD < ay) {
        dy = (ay - STICK_DEAD) / STICK_RANGE;
    }
    if (STICK_RX > STICK_DEAD) {
        self->rotOfs.y += dx * -PLCAM_TURN_STEP;
        if (self->rotOfs.y < -PLCAM_YAW_LIMIT) {
            self->rotOfs.y = -PLCAM_YAW_LIMIT;
        }
    } else if (STICK_RX < -STICK_DEAD) {
        self->rotOfs.y += dx * PLCAM_TURN_STEP;
        if (PLCAM_YAW_LIMIT < self->rotOfs.y) {
            self->rotOfs.y = PLCAM_YAW_LIMIT;
        }
    }
    if (STICK_RY > STICK_DEAD) {
        self->rotOfs.x += dy * -PLCAM_TURN_STEP;
        if (self->rotOfs.x < -PLCAM_PITCH_LIMIT) {
            self->rotOfs.x = -PLCAM_PITCH_LIMIT;
        }
    } else if (STICK_RY < -STICK_DEAD) {
        self->rotOfs.x += dy * PLCAM_TURN_STEP;
        if (PLCAM_PITCH_LIMIT < self->rotOfs.x) {
            self->rotOfs.x = PLCAM_PITCH_LIMIT;
        }
    }
    /* CVEC_COPY(v, &self->rotOfs) here: 2 words differ (of 242). */
    VU0_LQC2_SQC2_MEM(4, &v, &self->rotOfs);
    v.y = Adjust_theta(v.y + self->target->rot.y);
    MtxInitRotVec(&mtx[0][0], &v, 0);
    self->base.target.x = mtx[2][0] + self->base.eye.x;
    self->base.target.y = mtx[2][1] + self->base.eye.y;
    self->base.target.z = mtx[2][2] + self->base.eye.z;
    /* set4 on self->up itself: 234 for 242 instructions */
    cVec_set4(&up, 0.0f, 1.0f, 0.0f, 1.0f);
    cVec_copy3(&self->up, &up);
}
