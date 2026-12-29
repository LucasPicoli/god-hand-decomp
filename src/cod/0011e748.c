/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/mtx.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEmManage.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/gameWork.h"
#include "godhand/motion.h"
#include "godhand/pl00.h"
#include "godhand/pl00Fn.h"
#include "godhand/sceVu0.h"

#define ROOM_CATCH_A    0x303   /* catch point (87, 3, -39) (0x11E814, 0x11E874) */
#define ROOM_CATCH_B    0x4F    /* catch point (0, 0, 0) (0x11E828) */
#define ROOM_CATCH_C    0x804   /* catch point (0, 1.01, 0) (0x11E83C, 0x11E8A0) */

/* The player (self) held by the enemy em, self->unk694 (0x11E76C), over two holds. Each call sets
 * objFlags bit 16, hitFlash 5 and unk15F4 bit 13 (0x11E77C-0x11E7A4), turns its collision off,
 * marks the player caught and switches on step (0x11E7C4).
 * Step 0 (0x11E800): puts self 2.8 behind the catch point along its facing (0x11E8C4) and em at
 * (-0.1445, 0, 0.9874) from there (0x11E944), with rot.y self's plus pi (0x11E9C0); the catch point
 * is self's position, or a fixed one in rooms 0x303, 0x4F and 0x804 (0x11E814-0x11E850). Starts on
 * the player motion 0x19 of em's data (0x11E9EC) and falls into step 1. Step 0 also drops the
 * weapon and the held object (CallWithAndClearField698_12AC28, func_0012B928).
 * Step 1 (0x11EA18): when the motion ends, clears the motion camera and goes back to mode 0
 * (0x11EA28). On the first frame with seqFlags bit 0 (0x11EA74, 0x11EA80) takes 160 game-level
 * points (0x11EA9C), calls func_0012C0F8 with 5 times em's unk76C (0x11EAA8; skipped without em,
 * 0x11EAA0) and func_0012C348 (0x11EACC).
 * Steps 1 and 3 also apply cObjBase_addNullSpeed and _Rotation.
 * Step 2 (0x11EADC): starts motion 0x1A the same way, adds 100 points (0x11EB0C), falls into step
 * 3.
 * Step 3 (0x11EB1C): when the motion ends, goes to mode 1 phase 4 with hp left (0x11EB38), or sets
 * D_00747A24 bit 3 (0x11EB68). The seqFlags block is step 1's with 320 points and 50 times
 * (0x11EBCC, 0x11EBD8); then with no hp left (0x11EC08) it zeroes hp, plays sound 0xD6, starts the
 * death demo, takes 1000 points and sets motionFlags bit 3 (0x11EC20-0x11EC60), else plays 0xD7
 * (0x11EC70). */
__attribute__((section(".text.func_0011E748")))
void func_0011E748(pl00 *self)
{
    float mtx[16];
    cVec pos;
    cVec ofs;
    CVEC_TEMPS;
    struct cEm00 *em;
    /* Kept pointers: retail keeps &ofs in s2 and &tmp_ in s4 for both adds (0x11E8F8, 0x11E8FC,
     * 0x11E988, 0x11E994). Without o, 26 words differ (of 345); without t, 7. */
    cVec *o;
    cVec *t;

    em = self->unk694;
    CVEC_ZERO(pos);
    CVEC_ZERO(ofs);
    self->base.objFlags |= 0x10000;
    self->base.hitFlash = 5.0f;
    self->unk15F4 |= 0x2000;
    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 0);
    cEmManage_SetPlCatched(&D_005864F0);
    switch (self->base.step) {
    case 0:
        /* (char *), twice: the definitions take char *. */
        CallWithAndClearField698_12AC28((char *)self);
        func_0012B928((char *)self);
        switch (D_007474A0.room) {
        default:
            CVEC_ASSIGN(pos, self->base.pos);
            break;
        case ROOM_CATCH_A:
            pos.x = 87.0f;
            pos.y = 3.0f;
            pos.z = -39.0f;
            break;
        case ROOM_CATCH_C:
            pos.x = 0.0f;
            pos.y = 1.01f;
            pos.z = 0.0f;
            break;
        case ROOM_CATCH_B:
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            break;
        }
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = -2.8f;
        MtxInitRotY(mtx, self->base.rot.y);
        cVec_applyMatrix(&ofs, mtx);
        o = &ofs;
        t = &tmp_;
        /* pos + ofs through the return slot, as CVEC_ADD does, with o and t for its pointers:
         * CVEC_ADD binds new ones for each add (with it, 346 for 345 instructions). */
        VU0_LQC2(4, &pos, 0);
        VU0_SQC2_MEM(4, &tmp_, 0);
        VU0_VADD_XYZ_IP(&tmp_, 0, o);
        VU0_LQC2(4, t, 0);
        VU0_SQC2_MEM(4, &ret_, 0);
        CVEC_PUT(self->base.pos, ret_);
        ofs.x = -0.1445f;
        ofs.y = 0.0f;
        ofs.z = 0.9874f;
        cVec_applyMatrix(&ofs, mtx);
        VU0_LQC2(4, self->base.pos, 0);
        VU0_SQC2_MEM(4, &tmp_, 0);
        VU0_VADD_XYZ_IP(&tmp_, 0, o);
        VU0_LQC2(4, t, 0);
        VU0_SQC2_MEM(4, &ret_, 0);
        CVEC_PUT(em->pos, ret_);
        /* in one statement, 342 for 345 instructions */
        em->rot.y = self->base.rot.y + 3.1415927f;
        em->rot.y = Adjust_theta(em->rot.y);
        cEm00_GetPlMotion(em, 0x19, 0.0f, 0.0f);
        self->unk15B0 = 1;
        self->base.unk56E = 60;
        self->base.step++;
        self->stepCount = 0;
    case 1:
        func_00124EC0(self);
        if (moveMotion(self) != 0) {
            pl00_clearMotionCam(self, 1, 0);
            cGameObj_setPhase(&self->base, 0, 0, 0);
        }
        /* (struct cObjBase *): pl00 starts with the cObjBase fields. */
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if ((self->base.seqFlags & 1) && self->stepCount == 0) {
            self->stepCount = 1;
            cCoreSave_addGameLevelPoint(&D_00569B70, -160);
            if (em != 0) {
                /* (int): the damage is an int. */
                func_0012C0F8(self, (int)(em->unk76C * 5.0f));
            }
            /* (int): the definition takes an int. */
            func_0012C348((int)self, 2);
        }
        break;
    case 2:
        cEm00_GetPlMotion(em, 0x1A, 0.0f, 0.0f);
        self->unk15B0 = 1;
        self->stepCount = 0;
        self->base.unk56E = 60;
        cCoreSave_addGameLevelPoint(&D_00569B70, 100);
        self->base.step++;
    case 3:
        func_00124EC0(self);
        if (moveMotion(self) != 0) {
            if (self->base.hp > 0) {
                pl00_clearMotionCam(self, 0, 0);
                cGameObj_setPhase(&self->base, 1, 4, 0);
            } else {
                D_00747A24 |= 8;
            }
        }
        /* (struct cObjBase *): pl00 starts with the cObjBase fields. */
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if ((self->base.seqFlags & 1) && self->stepCount == 0) {
            self->stepCount = 1;
            cCoreSave_addGameLevelPoint(&D_00569B70, -320);
            if (em != 0) {
                /* (int): the damage is an int. */
                func_0012C0F8(self, (int)(em->unk76C * 50.0f));
            }
            /* (int): the definition takes an int. */
            func_0012C348((int)self, 2);
            if (self->base.hp <= 0) {
                self->base.hp = 0;
                /* (cObj *), here and below: pl00 starts with the cObj fields. */
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xD6, (cObj *)self, 0, 0, 0, 0);
                cSnd_DieDemoStart(&D_005FEE00);
                cCoreSave_addGameLevelPoint(&D_00569B70, -1000);
                self->base.motionFlags |= 8;
            } else {
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xD7, (cObj *)self, 0, 0, 0, 0);
            }
        }
        break;
    }
}
