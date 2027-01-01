#include "godhand/cGameObj.h"
#include "godhand/cEm00.h"
#include "godhand/motion.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cEm00Fn.h"
#include "godhand/player.h"
#include "godhand/cEmManage.h"

/* sn-2.95.3-136 matched TU. */

/* Phase machine on the step byte, 2 case labels. Calls Obj0000_Get_Byte_17C3_NZ_2_276468,
 * func_002A8578, Getplayer, cGameObj_SetTgtTurn, moveMotion, func_002705D8 and 4 more. */
__attribute__((section(".text.func_0022A258"))) void func_0022A258(cEm00 *self)
{
    char *v;
    float one;
    char *r;
    int t;

    self->unk186A = 2;
    switch (self->step) {
        case 0:
            t = Obj0000_Get_Byte_17C3_NZ_2_276468(self) & 0xFFFF;
            v = (char *)EM_RES(self);
            func_002A8578(self, EM_RES_REC((int)v, 0x3914), EM_RES_REC((int)v, 0x3918), 3, 0.0f, t,
                          0);
            self->timerA = 1;
            self->timerB = 1;
            self->step++;
        case 1:
            v = (char *)Getplayer();
            cGameObj_SetTgtTurn((cGameObj *)self, *(cVec **)(v + 0xF0), self->speedRate * 0.09817477f);
            self->emFlags |= 0x800000;
            if (moveMotion(self) != 0) {
                func_002705D8(self);
            }
            one = 1.0f;
            cObjBase_addNullSpeed_Rotation((cObjBase *)self, one);
            cObjBase_addNullSpeed((cObjBase *)self, one);
            if (self->seqFlags & 1) {
                if (self->timerA != 0) {
                    self->timerA = 0;
                    r = func_0026AA30(self, 0x37E);
                    if (r != 0) {
                        cEm00_throwWeaponAtPlayer(self, r, 0x37E, 0xE);
                    }
                }
            } else {
                self->timerA = 1;
            }
            if (self->seqFlags & 1) {
                if (self->timerB != 0) {
                    self->timerB = 0;
                    r = func_0026AA30(self, 0x37E);
                    if (r != 0) {
                        cEm00_throwWeaponAtPlayer(self, r, 0x37E, 0x12);
                    }
                }
            } else {
                self->timerB = 1;
            }
            break;
    }
}

/* Phase machine on the step byte, 4 case labels. Calls func_002A8578, moveMotion,
 * cObjBase_addNullSpeed_Rotation, cObjBase_addNullSpeed, func_0028FB08, cEmManage_ReleaseEm. */
__attribute__((section(".text.func_00277D38"))) void func_00277D38(cEm00 *self)
{
    char *v;
    float one;

    self->unk1560 |= 1;
    switch (self->step) {
        case 0:
            self->rot.y = 2.5918138f;
            *(float *)((char *)self->pos + 0) = -80.327904f;
            *(float *)((char *)self->pos + 4) = -26.400499f;
            *(float *)((char *)self->pos + 8) = -22.3136f;
            v = (char *)EM_RES(self);
            func_002A8578(self, EM_RES_REC((int)v, 0xC), EM_RES_REC((int)v, 0x10), 0, 0.0f, 0, 0);
            self->unk568 = 0x3C;
            self->step++;
        case 1:
            one = 1.0f;
            moveMotion(self);
            cObjBase_addNullSpeed_Rotation((cObjBase *)self, one);
            cObjBase_addNullSpeed((cObjBase *)self, one);
            if (--self->unk568 <= 0) {
                self->step++;
            }
            break;
        case 2:
            func_002A8578(self, *(int *)((char *)EM_RES(self) + 0x6C) + EM_RES(self),
                          *(int *)((char *)EM_RES(self) + 0x70) + EM_RES(self), 3, 0.0f, 0, 0);
            self->step++;
        case 3:
            if (moveMotion(self) != 0) {
                func_0028FB08(self);
                /* (cEmActor *): self is a cEm00 * here; cEmManage_ReleaseEm takes a cEmActor * */
                cEmManage_ReleaseEm(&D_005864F0, (cEmActor *)self);
                break;
            }
            one = 1.0f;
            cObjBase_addNullSpeed_Rotation((cObjBase *)self, one);
            cObjBase_addNullSpeed((cObjBase *)self, one);
            break;
    }
}
