/* sn-2.95.3-136 matched TU. */
#include "godhand/pl00.h"
#include "godhand/cOmThrow.h"
#include "godhand/cEm00.h"
#include "godhand/cObjBase.h"
#include "godhand/cEmManage.h"
#include "godhand/cCollisionScroll.h"
#include "godhand/cVec.h"
#include "godhand/cCamera.h"
#include "godhand/angle.h"
#include "godhand/motion.h"
#include "godhand/sceVu0.h"

struct ThrowerObj;

extern cCollisionScroll D_005CAE50;
extern void func_001268F0(void *a0);
extern void cOm_attachThrown(struct ThrowerObj *self);
/* long: an int parameter costs 2 words in func_00115310 */
extern void cCollisionScroll_SetCollEnableByName(cCollisionScroll *self, long name, int on);
extern void func_00124EC0(void *a0);
extern void pl00_clearMotionCam(void *a0, int a1, int a2);
extern void Obj0000_Clear_Fields_640_648_124E58(char *a0);
extern void SetMotionStep(void *a0, float f12);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);

/* The player's catch. Every frame it holds the enemies (hit flash 5, slot
 * wait, catch) and runs at speed 1.25. Step 0 aims unk580 straight ahead,
 * looks for an enemy within 40 and pi of the facing, and if one is found aims
 * at it; the catch motion and its partner's motion (sub6A0, whose collision
 * goes off) are the back pair, facing stepScale the other way, when the enemy
 * is more than 3/4 pi off the facing, the front pair otherwise. It falls into
 * step 1, which turns toward unk580 while motion flag 0x10 is set, and ends
 * the state with the motion. */
__attribute__((section(".text.func_00115310")))
void func_00115310(pl00 *self)
{
    cVec pos;
    cGameObj *target;
    cVec *from;
    cVec *at;
    float turn;
    float off;
    int back;

    self->base.hitFlash = 5.0f;
    cEmManage_SetSlotWait(&D_005864F0, 2);
    cEmManage_SetPlCatched(&D_005864F0);
    self->unk5DC = 1.25f;
    self->base.speedRate = 1.25f;
    SetMotionStep(self, 1.25f);
    switch (self->base.step) {
    case 0:
        self->comboSlot = 0;
        self->comboSet = 0;
        back = 0;
        func_001268F0(self);
        Obj0000_Clear_Fields_640_648_124E58((char *)self);
        self->base.unk580.x = 0.0f;
        self->base.unk580.y = 0.0f;
        self->base.unk580.z = 1.0f;
        sceVu0ApplyMatrix(&self->base.unk580, self->base.mtx, &self->base.unk580);
        CVEC_COPY(pos, self->base.pos);
        target = func_00291010(&D_005864F0, &pos, self->base.rot.y, 40.0f, 3.1415927f, 0, 0, 0);
        self->held = target;
        if (target != 0) {
            at = cGameObj_vt(target)->getPos((char *)target + cGameObj_vt(target)->getPosDelta);
            CVEC_PUT(&self->base.unk580, *at);
            from = self->base.pos;
            at = cGameObj_vt(self->held)->getPos((char *)self->held + cGameObj_vt(self->held)->getPosDelta);
            off = Turn_dest(&from->x, self->base.rot.y, &at->x, 3.1415927f);
            off = absf(off);
            if (off > 2.3561945f)
                back = 1;
        }
        self->stepScale = self->base.rot.y;
        if (back != 0) {
            cOm_attachThrown((struct ThrowerObj *)self);
            if (self->sub6A0 != 0) {
                func_002A8578(self->sub6A0, EM_RES_REC(EM_RES(&self->base), 0x378),
                              EM_RES_REC(EM_RES(&self->base), 0x394), 0, 0.0f, 0, 0);
                cCollisionScroll_SetCollEnableByName(&D_005CAE50, self->sub6A0->base.modelHandle,
                                                     0);
            }
            func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x35C),
                          EM_RES_REC(EM_RES(&self->base), 0x360), 0, 0.0f, 0, 0);
            self->stepScale = self->base.rot.y + 3.1415927f;
            self->stepScale = Adjust_theta(self->stepScale);
        } else {
            cOm_attachThrown((struct ThrowerObj *)self);
            if (self->sub6A0 != 0) {
                func_002A8578(self->sub6A0, EM_RES_REC(EM_RES(&self->base), 0x6E8),
                              EM_RES_REC(EM_RES(&self->base), 0x6EC), 0, 0.0f, 0, 0);
                cCollisionScroll_SetCollEnableByName(&D_005CAE50, self->sub6A0->base.modelHandle,
                                                     0);
            }
            func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x6E0),
                          EM_RES_REC(EM_RES(&self->base), 0x6E4), 0, 0.0f, 0, 0);
        }
        Obj0000_Clear_Fields_640_648_124E58((char *)self);
        self->base.step++;
        /* fall through */
    case 1:
        func_00124EC0(self);
        if (self->base.seqFlags & 0x10) {
            turn = Turn_dest(&self->base.pos->x, self->stepScale, &self->base.unk580.x, 0.22439948f);
            self->stepScale = self->stepScale + turn;
            self->stepScale = Adjust_theta(self->stepScale);
            self->base.rot.y = self->base.rot.y + turn;
            self->base.rot.y = Adjust_theta(self->base.rot.y);
        }
        if (moveMotion(self) != 0) {
            pl00_clearMotionCam(self, 1, 0);
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
}
