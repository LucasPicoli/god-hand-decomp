/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 */
#include "godhand/cOmBase.h"
#include "godhand/vu0.h"

extern void KillEffect(int a0, int a1, int a2);
extern float cEmManage_GetSpeedRate(void *a0);
extern void Adjust_theta_vec(float *p);
extern char D_005864F0[];

#define FALL_SPIN       0.87266463f     /* 50 degrees, the spin step of parts 0..2 */
#define FALL_DRIFT_Z    0.05f
#define FALL_DRIFT_X    0.02f
#define FALL_DROP_DECAY 0.013f          /* taken off dropSpeed and off each spin record's y move */
#define FALL_FADE_STEP  0.02f

/* One part's fling: its spin and its move per frame, both times speed. */
typedef struct SpinRec {
    float rotStep[4];                   /* 0x00 added to the part's rotation */
    float move[4];                      /* 0x10 added to the part's position */
} SpinRec;

/* A part as the fall step moves it. */
typedef struct FallPart {
    char unk000[0xD0];
    float *pos;                         /* 0x0D0 */
    char unk0D4[0x100 - 0xD4];
    float rot[4];                       /* 0x100 */
} FallPart;

/* The breakable object this step drops. */
typedef struct cOmFall {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x630 - 0x5E0];
    float dropSpeed;                    /* 0x630 added to the body's y each frame, then decays */
    char unk634[0x6B0 - 0x634];
    SpinRec spin[7];                    /* 0x6B0 parts 1..7 */
} cOmFall;

/* 1 when lo <= v < hi, as a 64-bit flag tested through its low byte. */
static __inline__ long inRange(int v, int lo, int hi)
{
    long in = 0;

    if (v >= lo) {
        int below = v < hi;

        in = below;
    }
    return in;
}

/* Part idx, or 0 when out of range (variable index: the flag form). */
static __inline__ FallPart *partAt(cOmFall *self, int *frame, int idx)
{
    int n;

    *frame = n = self->base.partNum;
    if (inRange(idx, 0, n) & 0xFF)
        return (FallPart *)self->base.children[idx];
    return 0;
}

/* Part idx, or 0 when out of range (constant index). */
static __inline__ FallPart *partAtK(cOmFall *self, int *frame, int idx)
{
    unsigned char ok;
    int n;

    *frame = n = self->base.partNum;
    ok = idx >= 0 && idx < n;
    if (ok)
        return (FallPart *)self->base.children[idx];
    return 0;
}

/* The breaking object's fall step: once, kill effect 8; then by actor id
 * spin parts 1 and 2 apart, fling parts 1..7 by their spin records, or spin
 * part 0, and drop the body; fade tint.w and end in mode 1 at zero. */
__attribute__((section(".text.cOmFall_stepFall")))
void cOmFall_stepFall(cOmFall *self)
{
    char buf[0x30]
        __attribute__((aligned(16))); /* the frame word at 0x00, then two vector temporaries */
    float speed;
    unsigned int i;
    int idx;
    SpinRec *rec;
    float *rot;
    float drag;
    float f;

    speed = cEmManage_GetSpeedRate(D_005864F0);
    switch (self->base.step) {
    case 0:
        KillEffect((int)self, 8, 2);
        self->base.step += 1;
    case 1:
        switch (self->base.actorId) {
        case 0x361: case 0x362: case 0x363: case 0x368: case 0x36D: case 0x375:
        case 0x377: case 0x378: case 0x379: case 0x37B: case 0x380: case 0x390:
        case 0x3A8: case 0x3A9: case 0x3AA: case 0x3AB: case 0x3AD: case 0x3AE:
        case 0x3AF: case 0x3B4: case 0x3B7:
            {
                FallPart *part = partAtK(self, (int *)buf, 1);

                if (part != 0) {
                    part->rot[0] += speed * FALL_SPIN;
                    part->pos[2] += speed * FALL_DRIFT_Z;
                    part->pos[0] += speed * FALL_DRIFT_X;
                }
            }
            {
                FallPart *part = partAtK(self, (int *)buf, 2);

                if (part != 0) {
                    part->rot[0] += speed * -FALL_SPIN;
                    part->pos[2] -= speed * FALL_DRIFT_Z;
                    part->pos[0] += speed * FALL_DRIFT_X;
                }
            }
            self->base.pos->y += self->dropSpeed;
            self->dropSpeed -= FALL_DROP_DECAY;
            break;
        default:
            {
                FallPart *part = partAtK(self, (int *)buf, 0);

                if (part != 0)
                    part->rot[0] += speed * FALL_SPIN;
            }
            self->base.pos->y += self->dropSpeed;
            self->dropSpeed -= FALL_DROP_DECAY;
            break;
        case 0x3B8: case 0x3B9: case 0x3BA:
            drag = FALL_DROP_DECAY;
            i = 0;
            do {
                FallPart *part;

                part = partAt(self, (int *)buf, i + 1);
                idx = i + 1;
                if (part == 0)
                    break;
                rec = &self->spin[i];
                VU0_LQC2(4, rec->rotStep, 0);
                VU0_SQC2(4, buf, 0x20);
                VU0_VSCALE_XYZ_MEM(buf, 0x20, speed);
                VU0_LQC2_SQC2_MEM(4, buf + 0x10, buf + 0x20);
                rot = part->rot;
                VU0_VADD_XYZ_IP(part->rot, 0, buf + 0x10);
                Adjust_theta_vec(rot);
                VU0_LQC2(4, rec->move, 0);
                VU0_SQC2(4, buf, 0x10);
                VU0_VSCALE_XYZ_MEM(buf, 0x10, speed);
                VU0_LQC2_SQC2_MEM(4, buf, buf + 0x10);
                VU0_VADD_XYZ_IP(part->pos, 0, buf);
                rec->move[1] -= speed * drag;
                i = idx;
            } while (i < 7);
            break;
        }
        f = self->base.tint.w - FALL_FADE_STEP;
        self->base.objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        self->base.tint.w = f;
        if (f <= 0.0f) {
            self->base.tint.w = 0.0f;
            self->base.stepArg = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.mode = 1;
        }
        break;
    }
}
