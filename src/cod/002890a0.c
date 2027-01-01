/* sn-2.95.3-136 matched TU. */

#include "godhand/cEma2.h"
#include "godhand/cModel.h"
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/fpu.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"

#define HEAD_PART     29
#define PITCH_MAX     0.5235988f        /* 30 degrees */

/* *a += *b. That this is a small function is our guess: with the macro written out below, 23 words
 * of 161 differ. */
static inline void addTo(cVec *a, cVec *b)
{
    VU0_VADD_XYZ_IP_TO(a, 0, b);
}

/* Turns the head toward aim, in enemies 0x2A7 and 0x2AB only. Aim moves with the body first. The
 * pitch is half the angle up or down to aim, kept within 30 degrees, plus pitchRate, which fades
 * every frame. Aim then goes back to a point just in front of the head. */
__attribute__((section(".text.func_002890A0")))
void func_002890A0(cEma2 *self)
{
    int count[3];       /* only [0] is written (0x2890F0); with one word it gets a register and 156
                         * instructions come out for 161 */
    float inv[16];
    cParts *head;
    cVec dir;
    CVEC_TEMPS;
    float dist;
    float pitch;

    if (self->base.emNo == 0x2A7 || self->base.emNo == 0x2AB) {
        head = cGameObj_childAt(&self->base, count, HEAD_PART);
        if (head != 0) {
            CVEC_ZERO(dir);
            CVEC_SUB(self->base.pos, &self->base.posA);
            dir.x = ret_.x;
            dir.y = 0.0f;
            dir.z = ret_.z;
            addTo(&self->aim, &dir);

            MtxInverse(inv, head->mtx);
            CVEC_APPLY_DIRECT(inv, &self->aim);
            dir.x = ret_.x;
            dir.y = ret_.y;
            dir.z = ret_.z;
            /* The bare sqrt.s (0x2891C4); __builtin_sqrtf adds a check: 167 for 161
             * instructions. */
            FPU_SQRT_S(dist, dir.x * dir.x + dir.z * dir.z);
            pitch = -capVu0Atan2(dir.y, dist);
            if (pitch > PITCH_MAX) {
                pitch = PITCH_MAX;
            }
            if (pitch < -PITCH_MAX) {
                pitch = -PITCH_MAX;
            }
            pitch *= 0.5f;
            head->rot.x += pitch * self->base.speedRate;
            head->rot.x += self->pitchRate * self->base.speedRate;
            if (head->rot.x > PITCH_MAX) {
                head->rot.x = PITCH_MAX;
                self->pitchRate = 0.0f;
            }
            if (head->rot.x < -PITCH_MAX) {
                head->rot.x = -PITCH_MAX;
                self->pitchRate = 0.0f;
            }
            self->pitchRate *= 1.0f - self->base.speedRate * 0.2f;
            self->pitchRate += -head->rot.x * 0.5f * self->base.speedRate;

            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = D_003C0460[0];
            sceVu0ApplyMatrix(&dir, head->mtx, &dir);
            cVec_copy3(&self->aim, &dir);
        }
    }
}
