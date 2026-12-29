/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cCamera.h"
#include "godhand/cGameObj.h"
#include "godhand/cCoreSave.h"
#include "godhand/player.h"
#include "godhand/motion.h"
#include "godhand/angle.h"
#include "godhand/capVu0.h"
#include "godhand/rand.h"

#define EMFLAG_ATTACKING        0x400
#define EMMOVE_HIT_FRAME        0x10        /* the motion reached its hit frame */
#define EM_GRAB_TURN_RATE       0.3926991f  /* pi / 8 per frame at full speed */
#define EM_GRAB_ANGLE           0.5235988f  /* pi / 6 */
#define EM_GRAB_DIST_SQ         1.0f
#define PI_F                    3.1415927f
#define GAME_LEVEL_HARDEST      5

/* Plays one step of the enemy's grab attack: wind up while turning to the
 * player, lunge, and on a hit frame close enough in front of the player
 * catch it; otherwise recover. The (cGameObj *) and (cObjBase *)
 * casts on self are upcasts: cEm00 starts with their fields. */
__attribute__((section(".text.func_00216760")))
void func_00216760(cEm00 *self)
{
    int motA;
    int motB;
    unsigned short sel;
    float turn;
    cVec *target;

    self->emFlags |= EMFLAG_ATTACKING;
    switch (self->step) {
    case 0:
        self->unk17D0 = irand() % 5;
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1644),
                      EM_RES_REC(EM_RES(self), 0x1648), 3, 0.0f, sel,
                      0);
        self->step++;
        /* fallthrough */
    case 1:
        cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos,
                                self->speedRate * EM_GRAB_TURN_RATE);
        if (moveMotion(self) != 0) {
            self->step++;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 2:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        motA = EM_RES_REC(EM_RES(self), 0x164C);
        motB = EM_RES_REC(EM_RES(self), 0x1650);
        if (cCoreSave_getGameLevel(&D_00569B70) == GAME_LEVEL_HARDEST) {
            motB = EM_RES_REC(EM_RES(self), 0x1654);
        }
        func_002A8578(self, motA, motB, 3, 0.0f, sel, 0);
        self->timer = 3.0f;
        self->step++;
        /* fallthrough */
    case 3:
        if (self->timer > 0.0f) {
            self->timer -= self->speedRate;
            cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos,
                                self->speedRate * EM_GRAB_TURN_RATE);
        }
        self->motionFlags |= 8;
        if (moveMotion(self) != 0) {
            self->step = 6;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (self->seqFlags & EMMOVE_HIT_FRAME) {
            /* with the call written into Turn_dest, 3 words of 254 differ */
            target = Getplayer()->pos;
            turn = Turn_dest(&target->x, Getplayer()->rot.y, &self->pos->x, PI_F);
            /* absf on turn itself: folded into one statement with Turn_dest, 1 word of 254
             * differs. */
            turn = absf(turn);
            if (turn < EM_GRAB_ANGLE
                && capVu0MagnitudeSqXZ(&Getplayer()->pos->x, &self->pos->x) < EM_GRAB_DIST_SQ) {
                self->step = 4;
            }
        }
        break;
    case 4:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        motA = EM_RES_REC(EM_RES(self), 0x1658);
        motB = EM_RES_REC(EM_RES(self), 0x165C);
        StoreMotionParamsBoth_2609A8(self, 5, 0, 0x3D, 0, 0xF0);
        func_002A8578(self, motA, motB, 3, 0.0f, sel, 0);
        self->step++;
        /* fallthrough */
    case 5:
        if (moveMotion(self) != 0 || (self->seqFlags & EMMOVE_HIT_FRAME)) {
            self->step = 6;
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    case 6:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x15C4),
                      EM_RES_REC(EM_RES(self), 0x15C8), 3, 0.0f,
                      sel, 0);
        self->step++;
        /* fallthrough */
    case 7:
        if (moveMotion(self) != 0) {
            func_002705D8(self);
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
    func_00260B30(self);
}
