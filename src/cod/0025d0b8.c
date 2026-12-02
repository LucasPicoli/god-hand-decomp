/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cObjBase.h"
#include "godhand/cSnd.h"
#include "godhand/motion.h"

extern void InitRenderStruct_2A8608(cGameObj *a0, int a1, int a2, int a3, int t0, void *t1);
extern int cEm00_startHitUnitAim(cEm00 *self);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);
extern void func_00262750(void *a0, int a1);
extern unsigned int func_00271EB0(cEm00 *self);
extern int func_002740D8(char *a0);
extern void func_00274FE8(void *a0);
extern int irand(void);

/* The frame: home * speedRate is built in tmp and returned in ret, as the
 * C++ operator* returns it, then assigned to nullSpeed. */
typedef struct ChargeFrame {
    cVec ret;
    cVec tmp;
} ChargeFrame;

/* The enemy's charge: steps 0-1 start the charge motion, sounds and trails
 * and run along home (scaled by the speed rate) until the charge hits or the
 * motion ends; steps 2-3 play the stop motion, slowing down, then pick the
 * next state; steps 4-5 keep charging for up to 60 frames. Step 2 skips to 4
 * while emFlags bit 0x4000000 is clear, and steps 4 and up go back to 2 once
 * it is set. */
__attribute__((section(".text.func_0025D0B8")))
void func_0025D0B8(cEm00 *self)
{
    ChargeFrame f;
    unsigned short sel;
    unsigned int hit;

    self->emFlags |= EMFLAG_ARMOR;
    if (self->step == 2 && !(self->emFlags & 0x4000000))
        self->step = 4;
    if (self->step >= 4 && (self->emFlags & 0x4000000))
        self->step = 2;
    switch (self->step) {
    case 0:
        self->unk1710 = 0;
        self->home.x = 0.0f;
        self->home.y = 0.0f;
        self->home.z = 0.5f;
        self->home.w = 1.0f;
        if (func_002740D8((char *)self) != 0) {
            if (irand() & 1)
                self->unk17C3 = 1;
            else
                self->unk17C3 = 0;
        }
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x14D8), EM_RES_REC(EM_RES(self), 0x14DC),
                      2, 0.0f, sel, 0);
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, (short)(GetSeqSEBase(self) + 0xC), (cObj *)self, 0, 0, 0, 0);
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x2B, (cObj *)self, 0, 0, 0, 0);
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x2E, (cObj *)self, 0, 0, 0, 0);
        InitRenderStruct_2A8608((cGameObj *)self, 0x58, 4, 0, 2, 0);
        InitRenderStruct_2A8608((cGameObj *)self, 0x58, 8, 0, 2, 0);
        self->step++;
        /* fall through */
    case 1:
        self->motionFlags |= 8;
        if (moveMotion(self) != 0) {
            self->step = 2;
            if (cEm00_startHitUnitAim(self) != 0) {
                self->mode = 1;
                self->phase = 4;
                self->step = 4;
                self->stepArg = 1;
                break;
            }
        }
        {
            float s = self->speedRate;
            cVec *t = &f.tmp;   /* reloaded through t; reading &f.tmp by name here is 3 words off */

            VU0_LQC2(4, &self->home, 0);
            VU0_SQC2_MEM(4, &f.tmp, 0);
            VU0_VSCALE_XYZ_MEM(&f.tmp, 0, s);
            VU0_LQC2(4, t, 0);
            VU0_SQC2_MEM(4, &f.ret, 0);
            cVec_copy3(&self->nullSpeed, &f.ret);
        }
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        self->hitFlash = 15.0f;
        func_00262750(self, 0);
        func_00271EB0(self);
        break;
    case 2:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x14E0), EM_RES_REC(EM_RES(self), 0x14E4),
                      5, 0.0f, sel, 0);
        self->step++;
        /* fall through */
    case 3:
        if (moveMotion(self) != 0) {
            if (self->hp <= 0) {
                if (self->emFlags2 & 0x100000)
                    cEm00_setState(self, 2, 2, 0);
                else if (self->flags1644 & 0x800000)
                    cEm00_setState(self, 2, 3, 0);
                else if (func_0025FE30(self, 0x1000000, 0) != 0)
                    cEm00_setState(self, 2, 2, 0);
                else
                    cEm00_setState(self, 2, 1, 0);
            } else if (cEm00_startHitUnitAim(self) == 0) {
                func_00274FE8(self);
            }
            break;
        }
        self->home.z *= 0.92f;
        cVec_copy3(&self->nullSpeed, &self->home);
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if ((self->seqFlags & 0x10) && self->hp <= 0) {
            if (self->flags1644 & 0x800000)
                cEm00_setState(self, 2, 3, 0);
            else if (func_0025FE30(self, 0x1000000, 0) != 0)
                cEm00_setState(self, 2, 2, 0);
            else
                cEm00_setState(self, 2, 1, 0);
        }
        break;
    case 4:
        self->timer = 0.0f;
        self->step++;
        /* fall through */
    case 5:
        self->motionFlags |= 8;
        moveMotion(self);
        {
            float s = self->speedRate;
            cVec *t = &f.tmp;   /* reloaded through t; reading &f.tmp by name here is 3 words off */

            VU0_LQC2(4, &self->home, 0);
            VU0_SQC2_MEM(4, &f.tmp, 0);
            VU0_VSCALE_XYZ_MEM(&f.tmp, 0, s);
            VU0_LQC2(4, t, 0);
            VU0_SQC2_MEM(4, &f.ret, 0);
            cVec_copy3(&self->nullSpeed, &f.ret);
        }
        cObjBase_addNullSpeed_Rotation((struct cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((struct cObjBase *)self, 1.0f);
        if (self->stepArg == 0) {
            self->hitFlash = 15.0f;
            func_00262750(self, 0);
        }
        hit = func_00271EB0(self);
        if (hit != 0) {
            if (hit < 3)
                break;
        }
        self->timer += self->speedRate;
        if (60.0f < self->timer)
            cEm00_setState(self, 2, 2, 1);
        break;
    }
}
