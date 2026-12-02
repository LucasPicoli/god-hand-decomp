/* sn-2.95.3-136 matched TU. */
#include "godhand/pl00.h"
#include "godhand/cEm00.h"
#include "godhand/cCamera.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"
#include "godhand/motion.h"
#include "godhand/globals.h"

extern float D_003BD484;
extern void Add_nullspeedDir(cObjBase *self, float yaw);
extern void cEm00_startJumpSetup(cEm00 *self);
extern void Obj0000_Clear_Fields_640_648_124E58(char *a0);
extern void SetMotionStep(void *a0, float f12);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);
extern void cModel_calcNullPart(cModel *self);

/* The player's run step. Every frame hp is kept at 1 or more and unk674 is
 * 0.04 times the XZ distance to the point at unk630. Step 0 starts the run
 * motion (the 0x6B4 pair, with stepArg set to 1, while D_005CB010 or stepArg
 * is set; the 0x4AC pair, with the partner in sub6A0 on its 0x4B4 pair, while
 * there is one) and falls into step 1, which runs at speed 1.6 or 1.3 in
 * those cases. With unk5D8 other than 4 it turns by up to D_003BD478 toward
 * the side unk604 gives while unk61F is set, and moves on the motion's null
 * speed; with unk5D8 at 4 it turns toward unk15FC by up to pi/8 and moves
 * along unk15FC. While unk61F is set, unk1602 becomes 2 once unk60C reaches
 * 10000, and stepArg without D_005CB010 sets bit 0x8000 of unk15F4. Unless
 * the heat switch (func_00123938) takes over, it ends with the jump check. */
__attribute__((section(".text.func_0010C5A8")))
void func_0010C5A8(pl00 *self)
{
    cVec d;
    CVEC_TEMPS;
    float dist;
    unsigned char st;

    CVEC_ZERO(d);
    if (self->base.hp <= 0)
        self->base.hp = 1;

    CVEC_SET_SUB(d, self->base.pos, &self->unk630);

    /* FPU_SQRT_S: __builtin_sqrtf schedules the sqrt.s differently */
    FPU_SQRT_S(dist, d.x * d.x + d.z * d.z);
    self->unk674 = dist * 0.04f;

    st = self->base.step;
    switch (st) {
    case 0: {
        int motA, motB;

        self->comboSlot = 0;
        self->comboSet = 0;
        Obj0000_Clear_Fields_640_648_124E58((char *)self);
        if (D_005CB010 != 0 || self->base.stepArg != 0) {
            motA = EM_RES_REC(EM_RES(&self->base), 0x6B4);
            motB = EM_RES_REC(EM_RES(&self->base), 0x6B8);
            self->base.stepArg = 1;
        } else {
            motA = EM_RES_REC(EM_RES(&self->base), 0x68);
            motB = EM_RES_REC(EM_RES(&self->base), 0x6C);
        }
        if (self->sub6A0 != 0) {
            func_002A8578(self->sub6A0,
                          EM_RES_REC(EM_RES(&self->base), 0x4B4),
                          EM_RES_REC(EM_RES(&self->base), 0x4B8),
                          0xA, 0.0f, 0, 0);
            motA = EM_RES_REC(EM_RES(&self->base), 0x4AC);
            motB = EM_RES_REC(EM_RES(&self->base), 0x4B0);
        }
        func_002A8578(self, motA, motB, 0xA, 0.0f, 0, 0);
        self->base.step++;
    }
        /* fall through */
    case 1:
        if (D_005CB010 != 0 || self->base.stepArg != 0) {
            self->base.speedRate = 1.6f;
            SetMotionStep(self, 1.6f);
        }
        if (self->sub6A0 != 0) {
            self->base.speedRate = 1.3f;
            SetMotionStep(self, 1.3f);
        }
        self->unk15F0 = D_003BD484;
        if (self->unk5D8 != 4) {
            if (self->unk61F != 0) {
                float delta = self->unk608 - 0.52359879f;
                if (delta < 0.0f)
                    delta = 0.0f;
                delta *= 0.4f;
                if (D_003BD478 < delta)
                    delta = D_003BD478;
                if (self->unk604 < 0.0f)
                    delta = -delta;
                self->base.rot.y += delta;
                self->base.rot.y = Adjust_theta(self->base.rot.y);
            }
            moveMotion(self);
            cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
            cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        } else {
            self->base.rot.y += Turn_dest_dir(self->base.rot.y, self->unk15FC, 0.39269909f);
            self->base.rot.y = Adjust_theta(self->base.rot.y);
            moveMotion(self);
            cModel_calcNullPart((cModel *)self);
            Add_nullspeedDir((cObjBase *)self, self->unk15FC);
        }
        break;
    }

    if (self->unk61F != 0) {
        if (10000.0f <= self->unk60C)
            self->unk1602 = 2;
        if (self->base.stepArg != 0 && D_005CB010 == 0)
            self->unk15F4 |= 0x8000;
    }

    if (func_00123938(self, 0) == 0)
        cEm00_startJumpSetup((cEm00 *)self);
}
