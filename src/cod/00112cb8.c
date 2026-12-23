/* sn-2.95.3-136 matched TU. */
#include "godhand/cObjBase.h"
#include "godhand/gameWork.h"
#include "godhand/cEmManage.h"
#include "godhand/cCoreSave.h"
#include "godhand/pl00.h"
#include "godhand/cEm00.h"
#include "godhand/motion.h"
#include "godhand/capVu0.h"

extern void pl00_clearMotionCam(void *a0, int a1, int a2);
extern void func_0010A438(void *a0);
extern void func_00124EC0(void *a0);
extern void func_00129578(void *this);
extern void func_00129630(void *this);
extern void Obj0000_Clear_Fields_640_648_124E58(char *a0);
extern void InvokeVirtualAtField214AndForward_124E68(char *a0, float f12);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);

/* The player's god-hand roulette finisher. Every frame it holds the enemies
 * (hit flash 30, slot wait, catch) and sets bit 0x200 of unk15F4. Once a
 * slot is busy after step 0 (func_0010B2E8) it uses the god item, twice for
 * stepArg 0 or a value outside 1 to 5, and only that once (unk649). Step 0
 * picks the technique's motion and blend records by stepArg (stepArg 3 by
 * language; stepArg 5 clears the catch target), slows the enemies to 0.1
 * and falls into step 1, which plays it, stops within 1.1 of the held
 * target, turns toward it within 3.0, and goes back to mode 0 at the
 * motion's end. Motion flag 0x100 slows the enemies to 0.02 (stepArg 4) or
 * 0.05. The heat switch (func_00123938) ends the state at once; otherwise
 * motion flag 0x800 is set and clothPush becomes 0.05. */
__attribute__((section(".text.func_00112CB8")))
void func_00112CB8(pl00 *self)
{
    self->base.hitFlash = 30.0f;
    cEmManage_SetSlotWait(&D_005864F0, 2);
    cEmManage_SetPlCatched(&D_005864F0);
    cEmManage_SetBigHitEffWait(&D_005864F0, 2);
    self->unk15F4 |= 0x200;
    if (self->base.step != 0 && self->unk649 == 0 && func_0010B2E8(self, 1) != 0) {
        self->unk649 = 1;
        switch (self->base.stepArg) { /* five identical one-call arms: cross-jumping merges 1 to 4 and keeps 5 apart, which is retail's table */
        case 0: default:
            cCoreSave_useGodItem(&D_00569B70);
            cCoreSave_useGodItem(&D_00569B70);
            break;
        case 1:
            cCoreSave_useGodItem(&D_00569B70);
            break;
        case 2:
            cCoreSave_useGodItem(&D_00569B70);
            break;
        case 3:
            cCoreSave_useGodItem(&D_00569B70);
            break;
        case 4:
            cCoreSave_useGodItem(&D_00569B70);
            break;
        case 5:
            cCoreSave_useGodItem(&D_00569B70);
            break;
        }
    }
    switch (self->base.step) {
    case 0:
        self->comboSlot = 0;
        self->comboSet = 0;
        switch (self->base.stepArg) {
        case 0: default:
            func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x314), EM_RES_REC(EM_RES(&self->base), 0x31C), 3, 0.0f, 0, 0);
            Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408(self, 0xE1, 0xA, 0x23, 0, 0x123);
            Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(self, 0xE1, 0xD, 0x1D, 0, 0x123);
            break;
        case 1:
            func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x7F0), EM_RES_REC(EM_RES(&self->base), 0x7F4), 3, 0.0f, 0, 0);
            Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408(self, 0x2D, 0xA, 0x23, 0, 0x123);
            Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(self, 0x2D, 0xD, 0x1D, 0, 0x123);
            break;
        case 2:
            func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x7F8), EM_RES_REC(EM_RES(&self->base), 0x7FC), 3, 0.0f, 0, 0);
            Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408(self, 0x3C, 0xA, 0x23, 0, 0x123);
            Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(self, 0x64, 0xD, 0x1D, 0, 0x123);
            break;
        case 3:
            func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x818), EM_RES_REC(EM_RES(&self->base), 0x81C), 3, 0.0f, 0, 0);
            if (D_007474A0.language != 0) {
                Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408(self, 0x2D, 0xA, 0x24, 0, 0x123);
                Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(self, 0x32, 0xD, 0x1D, 0, 0x123);
            } else {
                Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408(self, 0x32, 0xA, 0x24, 0, 0x123);
                Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(self, 0x46, 0xD, 0x1D, 0, 0x123);
            }
            break;
        case 4:
            func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x820), EM_RES_REC(EM_RES(&self->base), 0x824), 3, 0.0f, 0, 0);
            Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408(self, 0x28, 0xA, 0x23, 0, 0x123);
            Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(self, 0x50, 0xD, 0x1D, 0, 0x123);
            break;
        case 5:
            Obj0000_Clear_Fields_640_648_124E58((char *)self);
            func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x828), EM_RES_REC(EM_RES(&self->base), 0x82C), 3, 0.0f, 0, 0);
            Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408(self, 0xA0, 0xE, 0x27, 0, 0x123);
            Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(self, 0xA0, 0xE, 0x27, 0, 0x123);
            break;
        }
        self->unk1684 = 1;
        func_00129578(self);
        cEmManage_SetSpeedRate(&D_005864F0, 0.1f);
        self->base.step++;
        /* fall through */
    case 1:
        func_00124EC0(self);
        if (moveMotion(self) != 0) {
            func_00129630(self);
            pl00_clearMotionCam(self, 1, 0);
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        if (self->held != 0) {
            cGameObj *target = self->held;
            cVec *pos = self->base.pos;
            float dist = capVu0MagnitudeSqXZ(&pos->x, &cGameObj_vt(target)->getPos(
                    /* getPos takes the object, offset by getPosDelta */
                    (char *)target + cGameObj_vt(target)->getPosDelta)->x);

            if (dist < 1.21f) {
                self->base.nullSpeed.x = 0.0f;
                self->base.nullSpeed.z = 0.0f;
            }
            if (dist < 9.0f)
                InvokeVirtualAtField214AndForward_124E68((char *)self, 0.19634955f);
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
    func_0010A438(self);
    if (self->base.seqFlags & 0x100) {
        if (self->base.stepArg == 4)
            cEmManage_SetSpeedRate(&D_005864F0, 0.02f);
        else
            cEmManage_SetSpeedRate(&D_005864F0, 0.05f);
    }
    if (func_00123938(self, 1) != 0) {
        func_00129630(self);
        pl00_clearMotionCam(self, 1, 0);
        return;
    }
    self->base.seqFlags |= 0x800;
    self->clothPush = 0.05f;
}
