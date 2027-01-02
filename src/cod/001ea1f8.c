/* sn-2.95.3-136 matched TU. */
#include "godhand/DogRace.h"
#include "godhand/cCoreSave.h"
#include "godhand/cSnd.h"
#include "godhand/classFADE.h"
#include "godhand/gameWork.h"
#include "godhand/menuKey.h"

#define DOGRACE_BET_STEP    500     /* gold per bet step (0x1EA5BC to 0x1EA648) */

/* The helpers are our guess. Each tests the dog's object itself (0x1EA27C, 0x1EA2B0, 0x1EA2D8,
 * 0x1EA2F4 and 0x1EA320). */

static __inline__ void DogRaceDog_setPos(DogRaceDog *dog, const cVec *pos)
{
    if (dog->obj != 0) {
        cVec_copy3(dog->obj->base.pos, pos);
    }
}

static __inline__ void DogRaceDog_setRot(DogRaceDog *dog, const cVec *rot)
{
    if (dog->obj != 0) {
        cVec_copy3(&dog->obj->base.rot, rot);
    }
}

static __inline__ void DogRaceDog_setFlag4(DogRaceDog *dog)
{
    if (dog->obj != 0) {
        dog->obj->flags |= COM71_F_BIT2;
    }
}

static __inline__ void cOm71_clearShown(cOm71 *obj)
{
    if (obj != 0) {
        /* unsigned: retail builds the mask with lui and ori (0x1EA254, 0x1EA26C). */
        /* (unsigned int), here and below: without it 14 words differ (of 398) */
        obj->base.objFlags &= ~(unsigned int)CMODEL_F_SHOWN;
    }
}

static __inline__ void cOm71_setShown(cOm71 *obj)
{
    if (obj != 0) {
        obj->base.objFlags |= CMODEL_F_SHOWN;
    }
}

static __inline__ void cOm71_waitMotion(cOm71 *obj)
{
    if (obj != 0) {
        cOm71_SetMotionWait(obj);
    }
}

/* The bet step, by phase: 0 puts the five dogs in their place and starts the fade in, 1 waits for
 * it. 2 moves the cursor over the dogs; OK goes on to the stake, back fades out. 3 waits for that
 * and leaves for step 3. 4 raises and lowers the stake in DOGRACE_BET_STEP, up to odds and while
 * there is gold; OK with a stake fades out, back returns the stake and goes to 2. 5 waits for the
 * fade and starts the race, step 1. Every call runs and draws the result screen. */
__attribute__((section(".text.func_001EA1F8")))
void func_001EA1F8(DogRace *self)
{
    int i;
    int n;
    cVec v;
    const cVec *org;
    const cVec *rot0;
    DogRaceDog *dog;
    DogRaceDog *q;
    GameSys *sys;
    GameWork *gw;

    switch (self->phase) {
    case 0:
        self->sel = 0;
        /* retail forms both addresses before the dogs' (0x1EA248 to 0x1EA250); written in the
         * copies, 3 words differ */
        org = &D_005681E0;
        rot0 = &D_005681F0;
        /* Odd: a second pointer over the dogs, for the last line. Retail sets it from the first one
         * before the mask (0x1EA268, 0x1EA26C) and steps both (0x1EA33C, 0x1EA340). With
         * self->dog[i] in the last line and dog set before i, 2 words differ. */
        for (i = 0, q = dog = self->dog; i < DOGRACE_DOG_NUM; i++, q++, dog++) {
            CVEC_COPY(v, org);
            DogRaceDog_setPos(dog, &v);
            CVEC_COPY(v, rot0);
            DogRaceDog_setRot(dog, &v);
            cOm71_waitMotion(dog->obj);
            if (i == self->sel) {
                cOm71_clearShown(dog->obj);
            } else {
                cOm71_setShown(dog->obj);
            }
            DogRaceDog_setFlag4(dog);
            q->obj->flags |= COM71_F_NO_NULL_SPEED;
        }
        classFADE_start(&D_00747470, 0, 10, 0, 0xFF000000, 0, 15);
        self->phase++;
        break;
    case 1:
        if ((D_00747470.state >> 2) & 1) {
            self->phase++;
        }
        break;
    case 2:
        cCoreSave_payGoldOnPress(self);
        /* sys: retail takes the 0x58C off after it has formed the address (0x1EA3B4, 0x1EA3B8).
         * With &D_00747A2C in the macro, 42 words differ. */
        sys = &D_00747A2C;
        gw = GAMESYS_WORK(sys);
        if (gw->rep & (MENU_KEY_UP_ALL | MENU_KEY_DOWN_ALL)) {
            if (gw->rep & MENU_KEY_UP_ALL) {
                if (--self->sel < 0) {
                    self->sel = DOGRACE_DOG_NUM - 1;
                }
            } else if (gw->rep & MENU_KEY_DOWN_ALL) {
                if (++self->sel >= DOGRACE_DOG_NUM) {
                    self->sel = 0;
                }
            }
            for (n = 0; n < DOGRACE_DOG_NUM; n++) {
                cOm71 *obj = self->dog[n].obj;
                /* set before the object is tested (0x1EA450 to 0x1EA458) */
                int picked = n == self->sel;

                if (obj != 0) {
                    if (picked) {
                        obj->base.objFlags &= ~(unsigned int)CMODEL_F_SHOWN;   /* as above */
                    } else {
                        obj->base.objFlags |= CMODEL_F_SHOWN;
                    }
                }
            }
            CustomID_placeByIndexB(&self->result, self->sel);
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_MOVE, -1, -1, 0, 0);
        } else {
            if (gw->trg & MENU_KEY_OK) {
                /* (char *), here and below: as DogRace.h declares the methods. */
                func_001ED178((char *)&self->result, 1);
                cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_OK, -1, -1, 0, 0);
                self->phase += 2;
            } else if (gw->trg & MENU_KEY_BACK) {
                classFADE_start(&D_00747470, 0, 10, 0, 0, 0xFF000000, 15);
                cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_BACK, -1, -1, 0, 0);
                self->phase++;
            }
        }
        break;
    case 3:
        if ((D_00747470.state >> 2) & 1) {
            self->phase = 0;
            self->step = 3;
            self->unk0C = 0;
        }
        break;
    case 4:
        if (D_007474A0.rep & MENU_KEY_UP_ALL) {
            if (self->bet < self->odds && cCoreSave_getGold(&D_00569B70) >= DOGRACE_BET_STEP) {
                cCoreSave_subGold(&D_00569B70, DOGRACE_BET_STEP);
                self->bet += DOGRACE_BET_STEP;
                CustomID_setArrowDisp(&self->result, self->bet);
                func_001ED490(&self->result, cCoreSave_getGold(&D_00569B70));
                cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_MOVE, -1, -1, 0, 0);
            }
        } else if (D_007474A0.rep & MENU_KEY_DOWN_ALL) {
            if (self->bet > 0) {
                cCoreSave_addGold(&D_00569B70, DOGRACE_BET_STEP, 0);
                self->bet -= DOGRACE_BET_STEP;
                CustomID_setArrowDisp(&self->result, self->bet);
                func_001ED490(&self->result, cCoreSave_getGold(&D_00569B70));
                cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_MOVE, -1, -1, 0, 0);
            }
        } else if (D_007474A0.trg & MENU_KEY_OK) {
            if (self->bet > 0) {
                cSnd_BattleBgmAllPause(&D_005FEE00, 20.0f);
                cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_OK, -1, -1, 0, 0);
                classFADE_start(&D_00747470, 0, 10, 0, 0, 0xFF000000, 15);
                self->phase++;
            } else {
                cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_BACK, -1, -1, 0, 0);
            }
        } else if (D_007474A0.trg & MENU_KEY_BACK) {
            cCoreSave_addGold(&D_00569B70, self->bet, 0);
            self->bet = 0;
            CustomID_setArrowDisp(&self->result, 0);
            func_001ED490(&self->result, cCoreSave_getGold(&D_00569B70));
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, MENU_SE_BACK, -1, -1, 0, 0);
            func_001ED178((char *)&self->result, 0);    /* it takes bytes */
            self->phase -= 2;
        }
        break;
    case 5:
        if ((D_00747470.state >> 2) & 1) {
            self->phase = 0;
            self->step = 1;
            self->unk0C = 0;
        }
        break;
    }
    func_001ECBF0(&self->result);
    func_001ECC48((char *)&self->result);   /* it takes bytes */
}
