/* sn-2.95.3-136 matched TU. */
#include "godhand/cVec.h"
#include "godhand/cGameObj.h"
#include "godhand/cOmBase.h"
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/vu0.h"

/* A cOm object whose part 1 slides after the player on x and z inside a box. */
typedef struct OmBoxFollow {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0xAF0 - sizeof(cOmBase)];
    short timer;                        /* 0xAF0 frames left in the step */
    unsigned char prevPhase;            /* 0xAF2 phase before the follow ended */
    char unkAF3[5];
    float xMin;                         /* 0xAF8 */
    float xMax;                         /* 0xAFC */
    float zMin;                         /* 0xB00 */
    float zMax;                         /* 0xB04 */
    char unkB08[8];
    cVec home;                          /* 0xB10 where the part heads while the player is outside */
    int se;                             /* 0xB20 the follow sound's handle; started while 0 */
} OmBoxFollow;

/* Ends the follow: back to phase 2, remembering the phase it was in. */
static __inline__ void OmBoxFollow_end(OmBoxFollow *self)
{
    self->prevPhase = self->base.phase;
    self->base.phase = 2;
    self->base.step = 0;
    self->base.stepArg = 0;
}

/* Moves p toward t: by step while they are more than 0.7 apart, by a quarter step while more
 * than 0.5 apart, and not at all within that. A macro: as an inline function on two pointers
 * it gives 309 for 313 instructions (retail reads t again after each store to p). */
#define BOXFOLLOW_STEP(p, t, step)                                  \
    {                                                               \
        float d_ = (p) - (t);                                       \
                                                                    \
        if (0.7f * 0.7f < d_ * d_) {                                \
            if ((t) < (p)) {                                        \
                (p) = (p) - (step);                                 \
            }                                                       \
            if ((p) < (t)) {                                        \
                (p) = (p) + (step);                                 \
            }                                                       \
        } else if (0.25f < d_ * d_) {                               \
            if ((t) < (p)) {                                        \
                (p) = (p) - (step) * 0.25f;                         \
            }                                                       \
            if ((p) < (t)) {                                        \
                (p) = (p) + (step) * 0.25f;                         \
            }                                                       \
        }                                                           \
    }

/* Step 0 starts the follow sound (only while se is 0) and a 30 frame wait (step 1). Step 2 moves
 * part 1 on x and z toward the player's position (cGameObj table offset 0x84), or toward home
 * while the player is more than 1.0 outside the box, for up to 90 frames, and ends early within
 * 0.7 of it. Every step keeps the part inside the box and sets the object's own z to the part's.
 * Does nothing without a part 1. */
__attribute__((section(".text.func_001947C8")))
void func_001947C8(OmBoxFollow *self)
{
    /* cOmBase_childAt's dead store of the child count (sp+0, 0x1947F4). As a plain int,
     * 304 for 313 instructions. */
    int frame[3];
    cOmBase *part;
    cGameObj *pl;
    cVec pos;
    cVec target;
    float step;

    if (cOmBase_childAt(&self->base, frame, 1) == 0) {
        return;
    }
    step = cEmManage_GetSpeedRate(&D_005864F0) * 0.06f;
    part = cOmBase_childAt(&self->base, frame, 1);
    CVEC_COPY(pos, part->pos)
    pl = Getplayer();
    /* cast: lockOnDelta adjusts this to the class that declares lockOn */
    CVEC_COPY(target, cGameObj_vt(pl)->lockOn((char *)pl + cGameObj_vt(pl)->lockOnDelta))
    if (target.x < self->xMin - 1.0f || self->xMax + 1.0f < target.x
        || target.z < self->zMin - 1.0f || self->zMax + 1.0f < target.z) {
        cVec_copy3(&target, &self->home);
    }
    /* (long): retail loads the 1 of the part index test again after this switch (0x194914,
     * 0x194958); without the cast, 312 for 313 instructions. */
    switch ((long)self->base.step) {
    case 0:
        if (self->se == 0) {
            cOmBase *src = cOmBase_childAt(&self->base, frame, 1);

            /* Casts: the object and its part, as the sound call takes them. */
            self->se = cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0xB5, (struct cObj *)self, 0,
                                           (struct cParts *)src, 0, 0);
        }
        self->timer = 30;
        self->base.step = 1;
        self->base.stepArg = 0;
        /* falls through: the wait starts in the same frame */
    case 1:
        if (--self->timer < 0) {
            self->timer = 90;
            self->base.step = 2;
            self->base.stepArg = 0;
        }
        break;
    case 2:
        BOXFOLLOW_STEP(pos.x, target.x, step);
        BOXFOLLOW_STEP(pos.z, target.z, step);
        {
            cVec a;
            cVec b;

            /* copyVecArg, the by-value copy: with CVEC_COPY for a and b, 222 of 313 words
             * differ. */
            copyVecArg(&a, &pos);
            copyVecArg(&b, &target);
            a.y = 0.0f;
            b.y = 0.0f;
            VU0_VSUB_XYZ_IP(&a, 0, &b);
            if (capVu0LengthSq(&a) < 0.7f * 0.7f) {
                OmBoxFollow_end(self);
            }
        }
        if (--self->timer < 0) {
            OmBoxFollow_end(self);
        }
        break;
    }
    pos.x = pos.x < self->xMin ? self->xMin : (self->xMax < pos.x ? self->xMax : pos.x);
    pos.z = pos.z < self->zMin ? self->zMin : (self->zMax < pos.z ? self->zMax : pos.z);
    cVec_copy3(part->pos, &pos);
    self->base.pos->z = pos.z;
}
