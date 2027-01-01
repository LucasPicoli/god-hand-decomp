/* sn-2.95.3-136 matched TU. */
/* SN C++: step and tmp_ are declared mid-function. Plain C with them at the top: 28 words differ
 * (of 205). */
extern "C" {
#include "godhand/cEm00.h"
#include "godhand/cObjBase.h"
#include "godhand/cCoreSave.h"
#include "godhand/cIDBase.h"
#include "godhand/DispMgr.h"
#include "godhand/gameWork.h"
#include "godhand/cGameObj.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/capVu0.h"
#include "godhand/vu0.h"

/* Draw the shadow, then ease barPos toward a point over the enemy and draw the HUD bar there.
 * No bar while the displays are hidden (0x28EDF4), while flags5E0 has FLAGS5E0_NO_ENEMY_BAR
 * (0x28EE0C), while bit 0 of the core save's state is set (0x28EE1C), or for an enemy with unk615
 * (0x28EE2C) or active (0x28EE38) set or no hpMax (0x28EE44). The first time, enemies 0x223, 0x209
 * and 0x220 to 0x222 get one of the cockpit's three own bars. func_0028F5B0 draws the bar when
 * unk614 is set, func_0028F108 otherwise. */
__attribute__((section(".text.cEm00_drawHudBar")))
void cEm00_drawHudBar(cEm00 *self)
{
    unsigned long sys;
    cVec pos;
    cVec ret_;                          /* the macros' return slot; also each matrix's position */
    float len;

    /* (cObjBase *): KageDraw takes the actor base. */
    cObjBase_KageDraw((cObjBase *)self);
    sys = GAMEWORK_AT(flags);
    /* unsigned long and == 1: retail tests the bit with dsrl and andi (0x28EDF4). */
    if (((sys >> GAMEWORK_HIDE_UI_BIT) & 1) == 1) {
        return;
    }
    if (GAMEWORK_AT(flags5E0) & FLAGS5E0_NO_ENEMY_BAR) {
        return;
    }
    if (cCoreSave_getStateBit0(&D_00569B70) != 0) {
        return;
    }
    if (self->unk615 != 0) {
        return;
    }
    if (self->active != 0) {
        return;
    }
    if (self->hpMax == 0) {
        return;
    }

    /* x and z from the enemy, y from child 4. */
    CVEC_ZERO(pos);
    cVec_set4(&ret_, self->mtx[12], self->mtx[13], self->mtx[14], 1.0f);
    pos.x = ret_.x;
    {
        /* The count's slot is reused by the step vector (0x28EE90, 0x28F040).
         * With one int, 204 for 205 instructions. */
        int frame[4];
        /* (cGameObj *): childAt takes the game object. */
        cParts *child = cGameObj_childAt((cGameObj *)self, frame, 4);

        /* Retail reads child's matrix with no test for a missing child 4 (0x28EEAC). */
        cVec_set4(&ret_, child->mtx[12], child->mtx[13], child->mtx[14], 1.0f);
        pos.y = ret_.y;
    }
    cVec step;
    cVec tmp_;                          /* the first subtraction's temporary (sp+0x30) */

    cVec_set4(&ret_, self->mtx[12], self->mtx[13], self->mtx[14], 1.0f);
    pos.z = ret_.z;

    if ((self->unk62C & 1) == 0) {
        switch (self->emNo) {
        case 0x223:
            self->barAnim = &Cockpit->emBar.part[0].base;
            break;
        case 0x209:
            self->barAnim = &Cockpit->emBar.part[1].base;
            break;
        case EM_NO_TWIN_A:
        case EM_NO_TWIN_B:
        case EM_NO_TWIN_C:
            self->barAnim = &Cockpit->emBar.base;
            break;
        }
        cIDBase_restartAnim(self->barAnim);
        cVec_copy3(&self->barPos, &pos);
        self->unk62C |= 1;
    }

    CVEC_SUB(&pos, &self->barPos);
    len = capVu0Length(&ret_.x);
    if (!(self->unk62C & 2) && len > 0.1f) {
        self->unk62C |= 2;
    }
    {
        /* Held and tested: retail loads unk62C once (0x28EFE4). Without it, 206 for 205. */
        unsigned short ease = self->unk62C;

        if (ease & 2) {
            cVec diff;
            cVec tmp_;                  /* this block's own temporary (sp+0x50) */

            CVEC_INIT_SUB_AT(diff, &pos, &self->barPos);
            CVEC_INIT_MUL_S(step, &diff, 0.3f);
            CVEC_ADD(&self->barPos, &step);
            cVec_copy3(&self->barPos, &ret_);
            if (len < 0.0001f) {
                self->unk62C &= ~2;
            }
        }
    }

    if (self->unk614 != 0) {
        CVEC_COPY(ret_, &self->barPos);
        func_0028F5B0(self, &ret_);
    } else {
        CVEC_COPY(ret_, &self->barPos);
        func_0028F108(self, &ret_);
    }
}

}
