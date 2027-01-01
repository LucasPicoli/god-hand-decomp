/* sn-2.95.3-136 matched TU. */
#include "godhand/cCamera.h"
#include "godhand/capVu0.h"
#include "godhand/cNode.h"
#include "godhand/cVec.h"
#include "godhand/espSys.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/sceVu0.h"

/* Moves a swinging effect node on by one tick: its velocity is added to its position, scaled by
 * the two clock globals if the node is on the clock (and its record lacks ESP_DATA_PAUSE) or
 * SYSFLAG_SLOWMO is set; such a tick is "clock-scaled" below. With
 * ESP_DATA_SWING in its data the node also swings by swingSize * (sin, cos, cos) of its angles,
 * times amp:
 * - on a clock-scaled tick with the same animation key as before, the last step (scaled) is added
 *   to the position and to offset, and that is all;
 * - otherwise, unless ESP_DATA_SWING_KEEP is set, offset and the swing for the current angles are
 *   first taken back out of the position. offset is cleared, and amp, the angle speed and the three
 *   angles advance. The new swing is added to the position. Unless ESP_DATA_PAUSE is set, step is
 *   also set to how far the swing will move on the following advance, worked out on copies.
 * The new position is written to the node in every case. */
__attribute__((section(".text.EspSwingNode_move")))
void EspSwingNode_move(EspSwingNode *self)
{
    cVec vel;
    cVec pos;
    cVec a;
    cVec b;
    CVEC_TEMPS;
    cVec *offset;

    cVec_set4(&vel, self->anim.vel[0], self->anim.vel[1], self->anim.vel[2], 1.0f);
    func_002B6310(&pos, &self->anim.base);
    CVEC_ZERO(a);
    CVEC_ZERO(b);
    if ((!(self->anim.data->flags & ESP_DATA_PAUSE) && (self->anim.u.byte[1] & ESP_ANIM_CLOCK_B1))
        || (D_007474A0.flags5E4 & SYSFLAG_SLOWMO)) {
        sceVu0ScaleVector(&vel, &vel, D_00741DC0 * D_00747A14);
    }
    CVEC_ADD_TO(pos, &vel);
    if (self->anim.data->flags & ESP_DATA_SWING) {
        if (((!(self->anim.data->flags & ESP_DATA_PAUSE)
              && (self->anim.u.byte[1] & ESP_ANIM_CLOCK_B1))
             || (D_007474A0.flags5E4 & SYSFLAG_SLOWMO))
            && self->anim.key == self->anim.keyPrev) {
            /* k is held in a local: with the product written in both calls, 452 for 448
             * instructions. The two calls use different expansions of step * k: with the first
             * one's macro twice, 6 words differ (of 448), with the second's twice, 12. */
            float k = D_00741DC0 * D_00747A14;

            CVEC_INIT_MUL_S_LATE(ret_, &self->step, k);
            CVEC_ADD_TO(pos, &ret_);
            CVEC_INIT_MUL_S(ret_, &self->step, k);
            CVEC_ADD_TO(self->offset, &ret_);
            cNode_setLocalTranslation(&self->anim.base, &pos);
            return;
        }
        /* retail keeps &self->offset in $s0 (0x2FD7E8) for the subtraction and two of the zeroes
         * (0x2FD878, 0x2FD87C) */
        offset = &self->offset;
        if (!(self->anim.data->flags & ESP_DATA_SWING_KEEP)) {
            VU0_VSUB_XYZ_IP(&pos, 0, offset);
            pos.x -= self->anim.data->swingSize[0] * capVu0Sin(self->angle[0]) * self->amp;
            pos.y -= self->anim.data->swingSize[1] * capVu0Cos(self->angle[1]) * self->amp;
            pos.z -= self->anim.data->swingSize[2] * capVu0Cos(self->angle[2]) * self->amp;
        }
        offset->x = 0.0f;
        offset->y = 0.0f;
        offset->z = 0.0f;
        if (!(self->anim.data->flags & ESP_DATA_PAUSE)) {
            float ampV, speed, angX, angY, angZ;

            self->amp += self->anim.data->swingAmpAdd * 0.001f;
            self->amp *= self->anim.data->swingAmpRate * 0.001f + 1.0f;
            self->angleSpeed *= self->anim.data->swingSpeedRate * 0.001f + 1.0f;
            self->angle[0] += self->anim.data->swingSpin[0] * self->angleSpeed;
            self->angle[1] += self->anim.data->swingSpin[1] * self->angleSpeed;
            self->angle[2] += self->anim.data->swingSpin[2] * self->angleSpeed;
            self->angle[0] = Adjust_theta(self->angle[0]);
            self->angle[1] = Adjust_theta(self->angle[1]);
            self->angle[2] = Adjust_theta(self->angle[2]);
            a.x = self->anim.data->swingSize[0] * capVu0Sin(self->angle[0]) * self->amp;
            a.y = self->anim.data->swingSize[1] * capVu0Cos(self->angle[1]) * self->amp;
            a.z = self->anim.data->swingSize[2] * capVu0Cos(self->angle[2]) * self->amp;

            /* one step ahead, on copies */
            ampV = self->amp;
            speed = self->angleSpeed;
            angX = self->angle[0];
            angY = self->angle[1];
            angZ = self->angle[2];
            ampV += self->anim.data->swingAmpAdd * 0.001f;
            ampV *= self->anim.data->swingAmpRate * 0.001f + 1.0f;
            speed *= self->anim.data->swingSpeedRate * 0.001f + 1.0f;
            angX += self->anim.data->swingSpin[0] * speed;
            angY += self->anim.data->swingSpin[1] * speed;
            angZ += self->anim.data->swingSpin[2] * speed;
            angX = Adjust_theta(angX);
            angY = Adjust_theta(angY);
            angZ = Adjust_theta(angZ);
            b.x = self->anim.data->swingSize[0] * capVu0Sin(angX) * ampV;
            b.y = self->anim.data->swingSize[1] * capVu0Cos(angY) * ampV;
            b.z = self->anim.data->swingSize[2] * capVu0Cos(angZ) * ampV;

            CVEC_SET_SUB_BOUND_COPY(self->step, &b, &a);
            CVEC_ADD_TO(pos, &a);
        } else {
            self->amp += self->anim.data->swingAmpAdd * 0.001f;
            self->amp *= self->anim.data->swingAmpRate * 0.001f + 1.0f;
            self->angleSpeed *= self->anim.data->swingSpeedRate * 0.001f + 1.0f;
            self->angle[0] += self->anim.data->swingSpin[0] * self->angleSpeed;
            self->angle[1] += self->anim.data->swingSpin[1] * self->angleSpeed;
            self->angle[2] += self->anim.data->swingSpin[2] * self->angleSpeed;
            self->angle[0] = Adjust_theta(self->angle[0]);
            self->angle[1] = Adjust_theta(self->angle[1]);
            self->angle[2] = Adjust_theta(self->angle[2]);
            pos.x += self->anim.data->swingSize[0] * capVu0Sin(self->angle[0]) * self->amp;
            pos.y += self->anim.data->swingSize[1] * capVu0Cos(self->angle[1]) * self->amp;
            pos.z += self->anim.data->swingSize[2] * capVu0Cos(self->angle[2]) * self->amp;
        }
    }
    cNode_setLocalTranslation(&self->anim.base, &pos);
}
