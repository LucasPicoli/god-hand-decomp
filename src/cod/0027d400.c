/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 */
#include "godhand/cEm00.h"
#include "godhand/cOmBase.h"
#include "godhand/capVu0.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/fpu.h"

typedef struct SwingFrame {
    int count;                  /* cOmBase_childAt's dead store */
    char unk04[0xC];
    float inv[16];
    cVec push;
    cVec ret;
    cVec tmp;
} SwingFrame;

#define SWING_PART  0x13
#define SWING_MAX   0.5235988f

/* This enemy keeps the swing's tip vector in the quadword cEm00.h names
 * stepScale (0x15C0) and its angular speed in hitWait (0x15D0). */
#define SWING_TIP(self)   ((cVec *)&(self)->stepScale)
#define SWING_SPEED(self) ((self)->hitWait)

static __inline__ void cVec_load4(const cVec *a)
{
    VU0_LQC2(4, a, 0);
}

/* Swing child part 0x13 toward the enemy's own motion: the tip vector gains
 * the XZ step since last frame, is taken into the part's space, and its pitch
 * drives the part's rot.x with a damped angular speed. */
__attribute__((section(".text.cEm00_swingTipPart")))
void cEm00_swingTipPart(cEm00 *self)
{
    SwingFrame f;
    cOmBase *part;
    cVec *tip;
    float len;
    float a;

    part = cOmBase_childAt((cOmBase *)self, &f.count, SWING_PART);
    if (part == 0) {
        return;
    }
    VU0_SQC2_VF0_MEM(&f.push, 0);
    VU0_ZERO_VSUB_XYZ_MEM(&f.tmp, 0, self->pos, &self->posA);
    {
        cVec *t = &f.tmp;

        VU0_LQC2(4, t, 0);
        VU0_SQC2_MEM(4, &f.ret, 0);
        tip = SWING_TIP(self);
        f.push.x = f.ret.x;
        f.push.z = f.ret.z;
        f.push.y = 0.0f;
        VU0_VADD_XYZ_IP(&self->stepScale, 0, &f.push); /* by name: through tip is 11 words off */
        MtxInverse(f.inv, part->mtx);
        cVec_load4(tip);
        VU0_SQC2_MEM(4, &f.tmp, 0);
        sceVu0ApplyMatrix(t, f.inv, t);
        VU0_LQC2(4, t, 0);
    }
    VU0_SQC2_MEM(4, &f.ret, 0);
    f.push.x = f.ret.x;
    f.push.y = f.ret.y;
    f.push.z = f.ret.z;
    FPU_SQRT_S(len, f.push.x * f.push.x + f.push.z * f.push.z);
    a = -capVu0Atan2(f.push.y, len);
    if (a > SWING_MAX) {
        a = SWING_MAX;
    }
    if (a < -SWING_MAX) {
        a = -SWING_MAX;
    }
    a *= 0.5f;
    part->rot.x += a * self->speedRate;
    part->rot.x += SWING_SPEED(self) * self->speedRate;
    if (part->rot.x > SWING_MAX) {
        part->rot.x = SWING_MAX;
        SWING_SPEED(self) = 0.0f;
    }
    if (part->rot.x < -SWING_MAX) {
        part->rot.x = -SWING_MAX;
        SWING_SPEED(self) = 0.0f;
    }
    SWING_SPEED(self) *= 1.0f - self->speedRate * 0.2f;
    SWING_SPEED(self) += -part->rot.x * 0.5f * self->speedRate;
    f.push.x = 0.0f;
    f.push.y = 0.0f;
    f.push.z = 0.03f;
    cVec_applyMatrix(&f.push, part->mtx);
    if (tip != &f.push) {
        self->stepScale = f.push.x; /* x by name: tip->x is 2 words off */
        tip->y = f.push.y;
        do { } while (0); /* keeps the z load after the y store */
        tip->z = f.push.z;
    }
}
