/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cCoreSave.h"
#include "godhand/player.h"
#include "godhand/motion.h"
#include "godhand/mtx.h"
#include "godhand/cCamera.h"
#include "godhand/rand.h"
#include "godhand/fpu.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/vu0.h"

/* Turn toward the player, hop away or toward him, then halve the push and hop again.
 * The wait after the hop is set by game level. */
__attribute__((section(".text.func_00248058")))
void func_00248058(cEm00 *self)
{
    float mtx[16];
    cVec ofs;
    CVEC_TEMPS;

    CVEC_ZERO(ofs);
    self->objFlags |= 0x40000;
    switch (self->step) {
    case 0: {
        int sel;

        self->unk1864 = 0;
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self) & 0xFFFF;
        if (self->stepArg == 0) {
            int res = EM_RES(self);

            func_002A8578(self, EM_RES_REC(res, 0x38B8), EM_RES_REC(res, 0x38BC),
                          0xA, 0.0f, sel, 0);
            self->stepArg = 1;
        }
        self->timer = 60.0f;
        self->step++;
    }
        /* fall through */
    case 1:
        /* (cGameObj *): cEm00 starts with cGameObj's fields. */
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * EM_TURN_RATE);
        moveMotion(self);
        /* (cObjBase *): cEm00 starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f) {
            if (self->playerDist > 16.0f && self->unk1768 <= 0.0f) {
                cEm00_setState(self, 0, 0x9F, 0);
            } else {
                self->step++;
            }
        } else {
            if (func_00262AA8(self) != 0)
                break;
            if (self->unk760 > 1.5707964f) {
                self->emFlags2 |= 1;
                cEm00_setState(self, 0, 8, 0);
            }
        }
        break;
    case 2:
        if (self->playerDist < 36.0f) {
            MtxInitRotY(mtx, Adjust_theta(self->rot.y + 3.1415927f + fRand1_1() * 0.5235988f));
            ofs.x = 0.0f;
            ofs.z = 1.0f;
            ofs.y = 0.0f;
            cVec_applyMatrix(&ofs, mtx);
            cVec_copy3(&self->unk580, &ofs);
            self->timer = 5.0f;
            self->stepArg = 1;
        } else {
            float len;

            /* FPU_SQRT_S: with __builtin_sqrtf, 446 for 439 instructions (0x2482FC to 0x248300). */
            FPU_SQRT_S(len, distSqXZ(Getplayer()->pos, self->pos));
            len -= 3.0f;
            if (len > 5.0f) {
                len = 5.0f;
                if (irand() & 1) {
                    float angle;
                    int side = irand() & 1;

                    len = 2.5f;
                    if (side)
                        angle = self->rot.y + 1.0471976f;
                    else
                        angle = self->rot.y - 1.0471976f;
                    MtxInitRotY(mtx, Adjust_theta(angle));
                } else {
                    MtxInitRotY(mtx, self->rot.y);
                }
            } else {
                MtxInitRotY(mtx, self->rot.y);
            }
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = len * 0.2f;
            cVec_applyMatrix(&ofs, mtx);
            cVec_copy3(&self->unk580, &ofs);
            self->timer = 5.0f;
            self->stepArg = 0;
        }
        self->step++;
        /* fall through */
    case 3:
        /* CVEC_INIT_MUL_S_COPY: retail forms &tmp_ (0x248414) after loading speedRate.
         * With CVEC_INIT_MUL_S, 20 words differ (of 439). */
        CVEC_INIT_MUL_S_COPY(ret_, tmp_, &self->unk580, self->speedRate);
        CVEC_ADD_TO(*self->pos, &ret_);
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f) {
            self->step++;
        }
        /* (cGameObj *): cEm00 starts with cGameObj's fields. */
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * 0.3926991f);
        moveMotion(self);
        /* (cObjBase *): cEm00 starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 4:
        {
            /* unit = &ret_: retail copies through 0x50($sp) (0x24854C). With CVEC_SET_UNIT,
             * 19 words differ (of 439); without the pointer, 437 for 439. */
            cVec *unit = &ret_;

            cVec_unitOf(&tmp_, &self->unk580);
            CVEC_COPY(*unit, &tmp_);
            cVec_copy3(&self->unk580, &ret_);
        }
        CVEC_MUL_SCALAR(self->unk580, 0.5f);
        self->timer = 10.0f;
        if (self->playerDist < 12.25f) {
            switch (cCoreSave_getGameLevel(&D_00569B70)) {
            case 1:
            default:
                self->timer = 30.0f;
                break;
            case 2:
                self->timer = 20.0f;
                break;
            /* Levels 3, 4 and 5 have the same body; retail has three arms (0x248604).
             * Shared as one arm, the compiler emits one jump table instead of two. */
            case 3:
                self->timer = 10.0f;
                break;
            case 4:
                self->timer = 10.0f;
                break;
            case 5:
                self->timer = 10.0f;
                break;
            }
        }
        self->step++;
        /* fall through */
    case 5:
        /* Same scale as case 3: retail forms &tmp_ at 0x248624. */
        CVEC_INIT_MUL_S_COPY(ret_, tmp_, &self->unk580, self->speedRate);
        CVEC_ADD_TO(*self->pos, &ret_);
        CVEC_MUL_SCALAR(self->unk580, 1.0f - self->speedRate * 0.15f);
        /* (cGameObj *): cEm00 starts with cGameObj's fields. */
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos, self->speedRate * 0.3926991f);
        moveMotion(self);
        /* (cObjBase *): cEm00 starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f) {
            if (func_00262AA8(self) == 0) {
                self->step = 0;
            }
        }
        break;
    }
}
