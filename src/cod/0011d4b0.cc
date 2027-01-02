/* sn-2.95.3-136 matched TU. */
/* C++: compiled without exceptions (-fno-exceptions); as plain C, 352 for 351 instructions. */
extern "C" {

#include "godhand/pl00.h"
#include "godhand/pl00Fn.h"
#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cSnd.h"
#include "godhand/gameWork.h"
#include "godhand/motion.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/cCamera.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/mtx.h"
#include "godhand/vu0.h"

/* Retail loads ofs.y after the other stores (0x11D750). With ofs.y, 4 words differ (of 351). */
static __inline__ float ofs_y(cVec *v)
{
    return v->y;
}

/* Reached through slot 0x3BD3A4 of the player step table; no jal.
 * The player's step while an enemy holds it. Step 0 places the player and
 * the holder, or calls func_001299F0 when the holder is null (0x11D74C).
 * A second enemy from unk560[0] is placed when it is alive; hp <= 0 clears
 * that pointer (0x11D4F0). Step 1 waits for the motion, then returns to play
 * or, when hp <= 0, starts the death path (0x11D890, 0x11D970). */
__attribute__((section(".text.pl00_stepHeld")))
void pl00_stepHeld(pl00 *self)
{
    /* (cEm00 *): unk560's entries are declared as cEmActor, a partial view of an enemy. stepArg is
     * stored at 0x11D814; mode, phase and step at 0x11D818, 0x11D820 and 0x11D830. */
    cEm00 *em2 = (cEm00 *)D_005864F0.unk560[0];
    cEm00 *holder = self->unk694;

    if (em2 != 0 && em2->hp <= 0)
        em2 = 0;
    self->base.objFlags |= 0x10000;
    self->unk15F4 |= 0x2000;
    self->base.hitFlash = 5.0f;
    cCollisionSolidManage_SetActive(&D_00462FC0, &self->base, 0);
    cEmManage_SetPlCatched(&D_005864F0);
    switch (self->base.step) {
    case 0:
        CallWithAndClearField698_12AC28(self);
        func_0012B928(self);
        if (holder != 0) {
            float mtx[16];
            cVec off;
            cVec add;
            cVec sum;
            cVec rot;
            cVec t;
            cVec *tp;
            cVec *addp;
            cVec *ppos;

            CVEC_ZERO(off);
            CVEC_ZERO(add);
            if (D_00747A50 == 0x103) {
                add.x = 5.5f;
                add.y = 0.0f;
                add.z = -94.5f;
                /* off.z in each arm, as retail stores it (0x11D5B0, 0x11D5C8). */
                off.z = 4.0f;
                /* x and y in both arms: once after the if, 4 words differ (of 351). */
                off.x = 0.0f;
                off.y = 0.0f;
            } else {
                add.x = 0.0f;
                add.y = 0.0f;
                add.z = 0.0f;
                off.z = 4.0f;
                off.x = 0.0f;
                off.y = 0.0f;
            }
            MtxInitRotY(mtx, self->base.rot.y);
            /* Retail forms &t after the call (0x11D5E8). */
            tp = &t;
            CVEC_COPY(t, &off);
            sceVu0ApplyMatrix(tp, mtx, tp);
            CVEC_COPY(rot, &t);
            /* Retail forms &add before the copy of rot (0x11D610). */
            addp = &add;
            CVEC_COPY(t, &rot);
            VU0_VADD_XYZ_IP(&t, 0, addp);
            CVEC_COPY(sum, &t);
            CVEC_PUT(self->base.pos, sum);
            off.x = -0.605f;
            off.y = 0.0f;
            off.z = -0.0731f;
            CVEC_COPY(t, &off);
            sceVu0ApplyMatrix(&t, mtx, &t);
            CVEC_COPY(rot, &t);
            /* Retail loads the player position before the copy of rot (0x11D6A0). */
            ppos = self->base.pos;
            CVEC_COPY(t, &rot);
            VU0_VADD_XYZ_IP(&t, 0, ppos);
            CVEC_COPY(sum, &t);
            CVEC_PUT(holder->pos, sum);
            holder->rot.y = self->base.rot.y + 3.1415927f;
            holder->rot.y = Adjust_theta(holder->rot.y);
        } else {
            cVec ofs;

            ofs.y = 0.0f;
            ofs.x = -0.605f;
            ofs.z = -0.0731f;
            ofs.w = 1.0f;
            func_001299F0(&self->base, holder, &ofs, 0, ofs_y(&ofs));
        }
        if (em2 != 0) {
            float mtx[16];
            cVec v;
            cVec sum;
            cVec t;
            cVec *vp;
            cVec *tp;

            CVEC_ZERO(v);
            MtxInitRotY(mtx, self->base.rot.y);
            v.x = -2.1514f;
            v.y = 0.0f;
            v.z = -4.1014f;
            cVec_applyMatrix(&v, mtx);
            /* Retail forms &v and &t before the player position (0x11D7A0). */
            vp = &v;
            tp = &t;
            CVEC_COPY(t, self->base.pos);
            VU0_VADD_XYZ_IP(&t, 0, vp);
            CVEC_COPY(sum, tp);
            CVEC_PUT(em2->pos, sum);
            em2->rot.y = self->base.rot.y + 1.5707964f;
            em2->stepArg = 0;
            em2->mode = 0;
            em2->step = 2;
            em2->phase = 0x52;
            cEm00_GetPlMotion(holder, 0x11, 0.0f, 0.0f);
            self->base.stepArg = 1;
        } else {
            cEm00_GetPlMotion(holder, 0x12, 0.0f, 0.0f);
            self->base.stepArg = 0;
        }
        cCoreSave_addGameLevelPoint(&D_00569B70, -0x140);
        self->unk15B0 = 1;
        self->base.step++;
        /* fallthrough */
    case 1:
        func_00124EC0(self);
        if (moveMotion(self) != 0) {
            if (self->base.hp > 0) {
                pl00_clearMotionCam(self, 0, 0);
                self->base.mode = 1;
                self->base.phase = 4;
                self->base.step = 0;
                self->base.stepArg = 0;
            } else {
                D_00747A24 |= 8;
            }
        }
        /* cGameObj starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if ((self->base.seqFlags & 1) != 0 && self->unk15B0 != 0) {
            self->unk15B0 = 0;
            if (holder != 0) {
                if (self->base.stepArg != 0)
                    /* cvt.w.s of the scaled unk76C (0x11D934). */
                    func_0012C0F8(self, (int)(holder->unk76C * 40.0f));
                else
                    /* cvt.w.s of the scaled unk76C (0x11D95C). */
                    func_0012C0F8(self, (int)(holder->unk76C * 25.0f));
            }
            if (self->base.hp <= 0) {
                cSnd *g = &D_005FEE00;

                self->base.hp = 0;
                /* cSnd_SeCall_2CBA48 takes a cObj. */
                cSnd_SeCall_2CBA48(g, 0, 0xD6, (cObj *)self, 0, 0, 0, 0);
                cSnd_DieDemoStart(g);
                cCoreSave_addGameLevelPoint(&D_00569B70, -0x3E8);
                self->base.motionFlags |= 8;
            } else {
                /* cSnd_SeCall_2CBA48 takes a cObj. */
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xD7, (cObj *)self, 0, 0, 0, 0);
            }
            func_0012C348(self, 2);
        }
        break;
    }
}

}
