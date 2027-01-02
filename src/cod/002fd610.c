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
void EspSwingNode_move(EspAnim *self)
{
    cVec vel;
    cVec pos;
    cVec a;
    cVec b;
    CVEC_TEMPS;
    cVec *offset;

    cVec_set4(&vel, self->vel[0], self->vel[1], self->vel[2], 1.0f);
    pos = func_002B6310(&self->base);
    CVEC_ZERO(a);
    CVEC_ZERO(b);
    if ((!(self->data->flags & ESP_DATA_PAUSE) && (self->u.byte[1] & ESP_ANIM_CLOCK_B1))
        || (D_007474A0.flags5E4 & SYSFLAG_SLOWMO)) {
        sceVu0ScaleVector(&vel, &vel, D_00741DC0 * D_00747A14);
    }
    CVEC_ADD_TO(pos, &vel);
    if (self->data->flags & ESP_DATA_SWING) {
        if (((!(self->data->flags & ESP_DATA_PAUSE)
              && (self->u.byte[1] & ESP_ANIM_CLOCK_B1))
             || (D_007474A0.flags5E4 & SYSFLAG_SLOWMO))
            && self->key == self->keyPrev) {
            /* k is held in a local: with the product written in both calls, 452 for 448
             * instructions. The two calls use different expansions of step * k: with the first
             * one's macro twice, 6 words differ (of 448), with the second's twice, 12. */
            float k = D_00741DC0 * D_00747A14;

            CVEC_INIT_MUL_S_LATE(ret_, &self->swingStep, k);
            CVEC_ADD_TO(pos, &ret_);
            CVEC_INIT_MUL_S(ret_, &self->swingStep, k);
            CVEC_ADD_TO(self->swingOffset, &ret_);
            cNode_setLocalTranslation(&self->base, &pos);
            return;
        }
        /* retail keeps &self->swingOffset in $s0 (0x2FD7E8) for the subtraction and two of the
         * zeroes (0x2FD878, 0x2FD87C) */
        offset = &self->swingOffset;
        if (!(self->data->flags & ESP_DATA_SWING_KEEP)) {
            VU0_VSUB_XYZ_IP(&pos, 0, offset);
            pos.x -= self->data->swingSize[0] * capVu0Sin(self->swingAngle[0]) * self->swingAmp;
            pos.y -= self->data->swingSize[1] * capVu0Cos(self->swingAngle[1]) * self->swingAmp;
            pos.z -= self->data->swingSize[2] * capVu0Cos(self->swingAngle[2]) * self->swingAmp;
        }
        offset->x = 0.0f;
        offset->y = 0.0f;
        offset->z = 0.0f;
        if (!(self->data->flags & ESP_DATA_PAUSE)) {
            float ampV, speed, angX, angY, angZ;

            self->swingAmp += self->data->swingAmpAdd * 0.001f;
            self->swingAmp *= self->data->swingAmpRate * 0.001f + 1.0f;
            self->swingSpeed *= self->data->swingSpeedRate * 0.001f + 1.0f;
            self->swingAngle[0] += self->data->swingSpin[0] * self->swingSpeed;
            self->swingAngle[1] += self->data->swingSpin[1] * self->swingSpeed;
            self->swingAngle[2] += self->data->swingSpin[2] * self->swingSpeed;
            self->swingAngle[0] = Adjust_theta(self->swingAngle[0]);
            self->swingAngle[1] = Adjust_theta(self->swingAngle[1]);
            self->swingAngle[2] = Adjust_theta(self->swingAngle[2]);
            a.x = self->data->swingSize[0] * capVu0Sin(self->swingAngle[0]) * self->swingAmp;
            a.y = self->data->swingSize[1] * capVu0Cos(self->swingAngle[1]) * self->swingAmp;
            a.z = self->data->swingSize[2] * capVu0Cos(self->swingAngle[2]) * self->swingAmp;

            /* one step ahead, on copies */
            ampV = self->swingAmp;
            speed = self->swingSpeed;
            angX = self->swingAngle[0];
            angY = self->swingAngle[1];
            angZ = self->swingAngle[2];
            ampV += self->data->swingAmpAdd * 0.001f;
            ampV *= self->data->swingAmpRate * 0.001f + 1.0f;
            speed *= self->data->swingSpeedRate * 0.001f + 1.0f;
            angX += self->data->swingSpin[0] * speed;
            angY += self->data->swingSpin[1] * speed;
            angZ += self->data->swingSpin[2] * speed;
            angX = Adjust_theta(angX);
            angY = Adjust_theta(angY);
            angZ = Adjust_theta(angZ);
            b.x = self->data->swingSize[0] * capVu0Sin(angX) * ampV;
            b.y = self->data->swingSize[1] * capVu0Cos(angY) * ampV;
            b.z = self->data->swingSize[2] * capVu0Cos(angZ) * ampV;

            CVEC_SET_SUB_BOUND_COPY(self->swingStep, &b, &a);
            CVEC_ADD_TO(pos, &a);
        } else {
            self->swingAmp += self->data->swingAmpAdd * 0.001f;
            self->swingAmp *= self->data->swingAmpRate * 0.001f + 1.0f;
            self->swingSpeed *= self->data->swingSpeedRate * 0.001f + 1.0f;
            self->swingAngle[0] += self->data->swingSpin[0] * self->swingSpeed;
            self->swingAngle[1] += self->data->swingSpin[1] * self->swingSpeed;
            self->swingAngle[2] += self->data->swingSpin[2] * self->swingSpeed;
            self->swingAngle[0] = Adjust_theta(self->swingAngle[0]);
            self->swingAngle[1] = Adjust_theta(self->swingAngle[1]);
            self->swingAngle[2] = Adjust_theta(self->swingAngle[2]);
            pos.x += self->data->swingSize[0] * capVu0Sin(self->swingAngle[0]) * self->swingAmp;
            pos.y += self->data->swingSize[1] * capVu0Cos(self->swingAngle[1]) * self->swingAmp;
            pos.z += self->data->swingSize[2] * capVu0Cos(self->swingAngle[2]) * self->swingAmp;
        }
    }
    cNode_setLocalTranslation(&self->base, &pos);
}
