/* sn-2.95.3-136 matched TU. */
#include "godhand/pl00.h"
#include "godhand/cEm00.h"
#include "godhand/cObjBase.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cVec.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/vecInline.h"

extern int GetField_68C_1D0C10(char *a0);
extern void Obj0000_Set_Field_68C_Zero_1D0C18(int *a0);
extern void pl00_throwWeapon(pl00 *self, cOmWeapon *weapon);
extern void func_0012AC98(pl00 *self);
extern void Obj0000_Clear_Fields_640_648_124E58(char *a0);
extern void InvokeVirtualAtField214AndForward_124E68(char *a0, float f12);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);

/* The player's take-weapon step. Every frame it sets bit 0x100000 of
 * unk15F4. Step 0 picks the take motion that fits the partner in sub698 (a
 * 0x3AF partner also clears the catch target first; a 0x37B or 0x390 whose
 * weapon is out sets stepArg) and falls into step 1, which turns toward the
 * held target, and clears it and goes back to mode 0 when the motion ends.
 * On the take frame (seqFlags bit 1, once) it takes the partner's weapon (a
 * 0x390 partner keeps its own, and a new 0x37C is made and handed over), or
 * calls func_0012AC98 when there is none. stepArg sets bit 0x1000000 of
 * unk15F4, and the heat switch (func_00123938) clears the catch target. */
__attribute__((section(".text.func_00110B20")))
void func_00110B20(pl00 *self)
{
    self->unk15F4 |= 0x100000;
    switch (self->base.step) {
    case 0: {
        int start;
        int end;

        self->comboSlot = 0;
        self->comboSet = 0;
        pl00_catchTarget(self, 4);
        if (self->sub698 != 0 && self->sub698->actorId == 0x3AF)
            Obj0000_Clear_Fields_640_648_124E58((char *)self);
        /* retail sets the default pair before the switch and again in its default arm */
        start = EM_RES_REC(EM_RES(&self->base), 0x3CC);
        end = EM_RES_REC(EM_RES(&self->base), 0x3D0);
        if (self->sub698 != 0) {
            switch (self->sub698->actorId) {
            default:
                start = EM_RES_REC(EM_RES(&self->base), 0x3CC);
                end = EM_RES_REC(EM_RES(&self->base), 0x3D0);
                break;
            case 0x36D:
            case 0x377:
            case 0x378:
            case 0x3AA:
            case 0x3AB:
                start = EM_RES_REC(EM_RES(&self->base), 0x91C);
                end = EM_RES_REC(EM_RES(&self->base), 0x920);
                break;
            case 0x37B:
            case 0x390:
                start = EM_RES_REC(EM_RES(&self->base), 0x3CC);
                end = EM_RES_REC(EM_RES(&self->base), 0x3D0);
                if (GetField_68C_1D0C10((char *)self->sub698) != 0) {
                    start = EM_RES_REC(EM_RES(&self->base), 0x934);
                    end = EM_RES_REC(EM_RES(&self->base), 0x938);
                    self->base.stepArg = 1;
                }
                break;
            case 0x3AF:
                start = EM_RES_REC(EM_RES(&self->base), 0x8C0);
                end = EM_RES_REC(EM_RES(&self->base), 0x8C4);
                break;
            }
        }
        func_002A8578(self, start, end, 3, 0.0f, 0, 0);
        self->unk15B0 = 1;
        self->base.step++;
    }
        /* fall through */
    case 1:
        if (self->held != 0)
            self->unk648 = 0x14;
        InvokeVirtualAtField214AndForward_124E68((char *)self, 0.19634955f);
        if (moveMotion(self) != 0) {
            Obj0000_Clear_Fields_640_648_124E58((char *)self);
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
    if ((self->base.seqFlags & 1) && self->unk15B0 != 0) {
        int weapon;

        self->unk15B0 = 0;
        weapon = GetField_68C_1D0C10((char *)self->sub698);
        if (weapon != 0) {
            if (self->sub698->actorId == 0x390) {
                cGameObj *w = CreateObj(0x37C, 0xFFFF);

                if (w != 0) {
                    cVec heldPos;
                    cVec heldRot;

                    CVEC_ZERO(heldPos);
                    CVEC_ZERO(heldRot);
                    cGameObj_vt(w)->initial((char *)w + cGameObj_vt(w)->initialDelta);
                    cVec_copy3(w->pos, self->base.pos);
                    cVec_copy3(&w->posA, self->base.pos);
                    vec3_set(&w->rot.x, 0, 0, 0);
                    /* constructed zero, then set to zero: retail stores both */
                    vec3_set(&heldPos.x, 0, 0, 0);
                    vec3_set(&heldRot.x, 0, 0, 0);
                    cOmWeapon_setParent((cOmWeapon *)w, self->sub698, 2, &heldPos, &heldRot);
                    pl00_throwWeapon(self, (cOmWeapon *)w);
                    SetEffect(0, 0x67, (cObj *)self->sub698, 0, -1, EFFECT_FOLLOW_OWNER);
                }
            } else {
                pl00_throwWeapon(self, (cOmWeapon *)weapon);
                Obj0000_Set_Field_68C_Zero_1D0C18((int *)self->sub698);
                SetEffect(0, 0x67, (cObj *)self->sub698, 0, -1, EFFECT_FOLLOW_OWNER);
            }
        } else {
            func_0012AC98(self);
        }
    }
    if (self->base.stepArg != 0)
        self->unk15F4 |= 0x1000000;
    if (func_00123938(self, 1) != 0)
        Obj0000_Clear_Fields_640_648_124E58((char *)self);
}
