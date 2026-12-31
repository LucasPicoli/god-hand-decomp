/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cGameObj.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/player.h"
#include "godhand/motion.h"
#include "godhand/mtx.h"
#include "godhand/rand.h"

#define EM_TURN_RATE_FAST       0.19634955f /* pi / 16 per frame at full speed */

/* cVec_copy3 whose self test is given its own pointer to the source: retail forms &dir at
 * 0x229B68, before the scale, only compares with it (0x229B90), and reads dir through $sp
 * (0x229B94 to 0x229BA4). With cVec_copy3(&self->home, &dir), or with &dir passed for test in
 * place of the local set before the scale, 10 words differ (of 210). */
static __inline__ void cVec_copy3From(cVec *d, const cVec *test, const cVec *s)
{
    if (d != test) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

/* Jump away from the player. Step 0 starts the motion pair at 0x3740/0x3744 and picks a direction
 * in the player's frame: ten units back with a random sideways part up to 2 when ChkLine reports a
 * hit on the line from just above the player to 10 units ahead, ten forward with up to 5
 * otherwise. It keeps a seventeenth of that in home, sets a timer of 31 and runs on into step 1.
 * Step 1 sets EMFLAG_RUSH while the timer runs and calls func_002705D8 when the motion ends;
 * while seqFlags bit 0x20 is set it also turns toward the player and moves by home times the speed
 * rate. Steps 0 and 1 end by adding the null speed and starting the hit volume; other steps do
 * nothing. unk186A is set to 2 on every call. The casts to cGameObj and cObjBase are there because
 * cEm00 starts with those classes' fields. */
__attribute__((section(".text.func_002299C0")))
void func_002299C0(cEm00 *self)
{
    float mtx[16];
    cVec dir;
    cVec from;
    cVec to;
    CVEC_TEMPS;
    int blocked;
    unsigned short sel;

    CVEC_ZERO(dir);
    CVEC_ZERO(from);
    CVEC_ZERO(to);
    self->unk186A = 2;
    switch (self->step) {
    case 0:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x3740),
                      EM_RES_REC(EM_RES(self), 0x3744), 3, 0.0f, sel, 0);
        if (self->unk744 != 0) {
            ForwardAnimParamPairByIndex_27EA50(self->unk744, 6);
        }
        self->hitFlash = 5.0f;
        from.x = 0.0f;
        from.y = 0.5f;
        from.z = 0.0f;
        to.x = 0.0f;
        to.y = 0.5f;
        to.z = 10.0f;
        cVec_applyMatrix(&from, Getplayer()->mtx);
        cVec_applyMatrix(&to, Getplayer()->mtx);
        if (ChkLine(&from, &to, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1) == 1) {
            blocked = 1;
        } else {
            blocked = 0;
        }
        MtxInitRotY(mtx, Getplayer()->rot.y);
        if (blocked) {
            dir.x = fRand1_1() * 2.0f;
            dir.y = 0.0f;
            dir.z = -10.0f;
        } else {
            dir.x = fRand1_1() * 5.0f;
            dir.y = 0.0f;
            dir.z = 10.0f;
        }
        cVec_applyMatrix(&dir, mtx);
        {
            cVec *test = &dir;

            CVEC_MUL_SCALAR(dir, 1.0f / 17.0f);
            cVec_copy3From(&self->home, test, &dir);
        }
        StoreMotionParamsBoth_2609A8(self, 0x32, 0x3A, 0x45, 1, 0x28);
        self->timer = 31.0f;
        self->step++;
        /* fallthrough */
    case 1:
        if (self->timer > 0.0f) {
            self->emFlags |= EMFLAG_RUSH;
            self->timer -= self->speedRate;
        }
        if (moveMotion(self) != 0) {
            func_002705D8(self);
        }
        if (self->seqFlags & 0x20) {
            cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
            cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos,
                                self->speedRate * EM_TURN_RATE_FAST);
            {
                CVEC_INIT_MUL_S_COPY(ret_, tmp_, &self->home, self->speedRate);
            }
            CVEC_ADD_TO(*self->pos, &ret_);
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        func_00260B30(self);
        break;
    }
}
