/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C, the function is 501 for 512 instructions. */
extern "C" {

#include "godhand/DogRace.h"
#include "godhand/cOm71.h"
#include "godhand/cModel.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/classFADE.h"
#include "godhand/cSnd.h"
#include "godhand/cCamera.h"
#include "godhand/motion.h"

/* D_007474A0.flags5E0 under its own symbol: retail stores it through %lo(D_00747A80). */
extern unsigned int D_00747A80;
/* The z phases 3 and 5 compare the dogs' z with (0x1EAB70, 0x1EAC7C); the marker shows above this
 * minus 10 (0x1EAFA0). */
extern float D_003BE198;

/* Phase 0's three accesses through one pointer to the dog: retail strength-reduces them to one
 * register ($s0, 0x1EA92C..0x1EA990) and indexes the last two (0x1EA998). Written on
 * self->dog[i] instead, the function is 509 for 512 instructions. */
static __inline__ void DogRaceDog_setPos(DogRaceDog *d, cVec *v)
{
    if (d->obj != 0) {
        cVec_copy3(d->obj->base.pos, v);
    }
}

static __inline__ void DogRaceDog_setRot(DogRaceDog *d, cVec *v)
{
    if (d->obj != 0) {
        cVec_copy3(&d->obj->base.rot, v);
    }
}

static __inline__ void DogRaceDog_clearShown(DogRaceDog *d)
{
    /* 2 is CMODEL_F_SHOWN (cModel.h:49), written unsigned as 001eb030.c:19 does: the signed
     * ~CMODEL_F_SHOWN isn't kept in a register across phase 0's loop, and the function is 510 for
     * 512 instructions. */
    if (d->obj != 0) {
        d->obj->base.objFlags &= ~2U;
    }
}

/* 1 when the start panel's intro has finished. The flags are widened before the test: retail
 * loads them with lwu (0x1EAAA4), hence the unsigned cast; without f, 1 word differs (of 512),
 * at 0x1EAAA4. */
static __inline__ unsigned long DogRaceUi_idle(DogRaceUi *u)
{
    unsigned long f = (unsigned int)u->flags;

    return (f & DOGRACE_UI_F_INTRO) ^ 1;
}

/* The race's run step, by phase (0x1EA86C):
 * 0: clear flags5E0 bits 0x04000000, 0x20000000, 0x10000000 and 0x08000000; for each dog, copy
 *    the position of the scroll object "poly1".."poly5" (DogRace.c:37-41) to its object when
 *    both exist, set its rotation to (0, pi, 0), clear its CMODEL_F_SHOWN and
 *    COM71_F_NO_NULL_SPEED and call SetMotionStep with 1.0; aim the sub-screen camera from
 *    D_00568220 at D_00568230; start sound key 1 in slot 2 and a fade, then go on.
 * 1: once the fade is done, start BGM event 0x23 and set the start panel's bit 0, then go on.
 * 2: once that bit is clear again, call func_001EBE00 on dogs 0..4 and start sound key 2 in
 *    slot 2, then go on.
 * 3: call func_001EBC58, func_001EBA20, DogRace_startDogs, func_001EB7B8 and func_001EC820; at
 *    the first dog whose z is at most D_003BE198, set the panel to step 2 and the timer to 30,
 *    then go on.
 * 4: once the timer has run out, set it to 60 and go on.
 * 5: once the timer has run out and no dog's z is above D_003BE198, fade out and stop the three
 *    sounds, then go on.
 * 6: once the fade is done, set the race to step 2, phase 0, and clear unk0C (0x1EADB0).
 * Then the position of the dog under the cursor (sel 0..4, 0x1EADB8) plus 0.6, 0.5 or 0.4 in y and
 * 0.2 in z, or the origin with nothing added for any other sel (0x1EADC0), goes to
 * ScreenMarker_moveToWorldPos when its z is above D_003BE198 - 10 (0x1EAFB4), and func_001EC540,
 * func_001ED680 and func_001ED6E0 run. */
__attribute__((section(".text.func_001EA830")))
void func_001EA830(DogRace *self)
{
    unsigned int flags;

    switch (self->phase) {
    case 0:
        /* one &= per bit, as in 001eb030.c: with one mask for the four, 502 for 512 instructions */
        flags = D_00747A80;
        flags &= ~0x04000000;
        flags &= ~0x20000000;
        flags &= ~0x10000000;
        flags &= ~0x08000000;
        D_00747A80 = flags;
        for (int i = 0; i < DOGRACE_DOG_NUM; i++) {
            /* scroll[] is typed int; cScrArray_SearchScroll returns the object
             * (002c5420.c:6-17), whose position pointer is read at 0xF0 (0x1EA920). */
            cModel *poly = (cModel *)self->scroll[10 + i];

            if (poly != 0) {
                cVec pos;

                CVEC_COPY(pos, poly->pos);
                DogRaceDog_setPos(&self->dog[i], &pos);
            }
            {
                cVec rot;

                cVec_set4(&rot, 0.0f, 3.1415927f, 0.0f, 1.0f);
                DogRaceDog_setRot(&self->dog[i], &rot);
            }
            DogRaceDog_clearShown(&self->dog[i]);
            self->dog[i].obj->flags &= ~COM71_F_NO_NULL_SPEED;
            SetMotionStep(self->dog[i].obj, 1.0f);
        }
        {
            cVec eye;
            cVec target;

            /* The quadword copies 001eb030.c:59-61 makes: through CVEC_COPY's pointer, the
             * second address is formed in $v0 where retail uses $v1 (0x1EA9F0), and 3 words
             * differ (of 512). */
            VU0_LQC2_SQC2_MEM(4, &eye, &D_00568220);
            VU0_LQC2_SQC2_MEM(4, &target, &D_00568230);
            func_001EB718(self, &eye, &target);
        }
        self->se[0] = cSnd_SeCall(&D_005FEE00, 2, 1, &self->cam->eye.x, 0, 0);
        classFADE_start(&D_00747470, 0, 10, 0, 0xFF000000, 0, 15);
        self->phase++;
        break;
    case 1:
        if ((D_00747470.state >> FADE_STATE_DONE_BIT) & 1) {
            cSnd_BgmEventStart(&D_005FEE00, 0x23, 0, 0);
            Obj0000_Or_Field_0_Bit_1_Clear_Field_348_1ED7C8(&self->ui1);
            self->phase++;
        }
        break;
    case 2:
        if (DogRaceUi_idle(&self->ui1)) {
            func_001EBE00(self, 0, 1);
            func_001EBE00(self, 1, 1);
            func_001EBE00(self, 2, 1);
            func_001EBE00(self, 3, 1);
            func_001EBE00(self, 4, 1);
            self->se[1] = cSnd_SeCall(&D_005FEE00, 2, 2, &self->cam->eye.x, 0, 0);
            self->phase++;
        }
        break;
    case 3:
        func_001EBC58(self);
        func_001EBA20(self);
        DogRace_startDogs(self);
        func_001EB7B8(self);
        func_001EC820(self);
        {
            cVec pos;

            CVEC_ZERO(pos);
            for (int i = 0; i < DOGRACE_DOG_NUM; i++) {
                DogRaceDog_getPos(&self->dog[i], &pos);
                if (pos.z <= D_003BE198) {
                    func_001EDC28(&self->ui1, 2);
                    self->timer = 0x1E;
                    self->phase++;
                    break;
                }
            }
        }
        break;
    case 4:
        if (DogRace_wait(self)) {
            self->timer = 0x3C;
            self->phase++;
        }
        break;
    case 5:
        if (DogRace_wait(self)) {
            cVec pos;
            int all;

            CVEC_ZERO(pos);
            all = 1;
            for (int i = 0; i < DOGRACE_DOG_NUM; i++) {
                DogRaceDog_getPos(&self->dog[i], &pos);
                if (D_003BE198 < pos.z) {
                    all = 0;
                }
            }
            if (all) {
                classFADE_start(&D_00747470, 0, 10, 0, 0, 0xFF000000, 15);
                cSnd_SeStop(&D_005FEE00, self->se[0]);
                cSnd_SeStop(&D_005FEE00, self->se[1]);
                cSnd_SeStop(&D_005FEE00, self->se[2]);
                self->phase++;
            }
        }
        break;
    case 6:
        if ((D_00747470.state >> FADE_STATE_DONE_BIT) & 1) {
            self->phase = 0;
            self->step = 2;
            self->unk0C = 0;
        }
        break;
    }
    {
        cVec pos;

        CVEC_ZERO(pos);
        switch (self->sel) {
        case 0:
            DogRaceDog_getPos(&self->dog[0], &pos);
            pos.y += 0.6f;
            pos.z += 0.2f;
            break;
        case 1:
            DogRaceDog_getPos(&self->dog[1], &pos);
            pos.y += 0.5f;
            pos.z += 0.2f;
            break;
        case 2:
            DogRaceDog_getPos(&self->dog[2], &pos);
            pos.y += 0.4f;
            pos.z += 0.2f;
            break;
        case 3:
            DogRaceDog_getPos(&self->dog[3], &pos);
            pos.y += 0.4f;
            pos.z += 0.2f;
            break;
        case 4:
            DogRaceDog_getPos(&self->dog[4], &pos);
            pos.y += 0.4f;
            pos.z += 0.2f;
            break;
        }
        if (D_003BE198 - 10.0f < pos.z) {
            /* show is this same test (0x1EAFB4): with 1 in its place, 510 for 512 instructions */
            ScreenMarker_moveToWorldPos(&self->ui1, &pos, D_003BE198 - 10.0f < pos.z);
        }
    }
    func_001EC540(self);
    func_001ED680(&self->ui1);
    func_001ED6E0(&self->ui1);
}

}
