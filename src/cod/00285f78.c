/* sn-2.95.3-136 matched TU. */

/* cEma2_stepPatrolAttackDrop: a patrolling enemy. It walks to the player (steps 0 to 5),
 * then picks one of three attack motions (steps 6 and 7), and on the drop
 * steps (8 to 13) it spawns its drop item once and winds down. */
#include "godhand/cEmManage.h"
#include "godhand/rand.h"
#include "godhand/cGameObj.h"
#include "godhand/cEm00.h"
#include "godhand/cEma2.h"
#include "godhand/cSnd.h"
#include "godhand/vu0.h"
#include "godhand/motion.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/drawQueue.h"
#include "godhand/ColiseumBattle.h"
#include "godhand/cModelFn.h"
#include "godhand/player.h"

extern void cObj_setupAimStep2(void *a0, void *a1, int a2, void *a3, void *a4);

__attribute__((section(".text.cEma2_stepPatrolAttackDrop")))
void cEma2_stepPatrolAttackDrop(cEma2 *self)
{
    cVec fr[2] __attribute__((aligned(16)));
    int next;
    int item;
    cGameObj *player;

    if (self->base.step == 0 && (self->flags & 0x40) == 0 && self->playerDist < 100.0f) {
        float *q = (float *)self->base.pos;

        VU0_LQC2(4, q, 0);
        VU0_SQC2(4, fr, 0);
        if (func_00291010(&D_005864F0, fr, self->base.rot.y, 10.0f, 3.14159274f, 0, 1, 0) == 0) {
            if ((self->flags & 4) == 0) {
                self->base.step = 8;
            } else {
                self->base.step = 6;
            }
        }
    }
    if (self->unk15C4 != 0 && IsEntryActive_1C2490(self->unk15C4) != 0) {
        self->unk15C4 = 0;
        func_0028FB08((cEm00 *)self);
    }
    switch (self->base.step) {
    case 0: {
        int b = EM_RES(&self->base);

        func_002A8578(self, EM_RES_REC(b, 0x48), EM_RES_REC(b, 0x4C), 0xA, 0.0f, 0, 0);
        self->base.step = self->base.step + 1;
    }
    case 1:
        if (moveMotion(self) != 0) {
            self->base.step = self->base.step + 1;
        }
        cModel_calcNullPart((cModel *)self); /* (cModel *): cEma2 starts with cModel's fields */
        Add_nullspeed((cObjBase *)self);
        break;
    case 2: {
        int b = EM_RES(&self->base);

        func_002A8578(self, EM_RES_REC(b, 0x28), EM_RES_REC(b, 0x2C), 0xA, 0.0f, 0, 0);
        self->base.step = self->base.step + 1;
    }
    case 3:
        self->flags = self->flags | 1;
        if (0.0f < self->base.tint.w) {
            moveMotion(self);
            cModel_calcNullPart((cModel *)self); /* (cModel *): cEma2 starts with cModel's fields */
            Add_nullspeed((cObjBase *)self);
        }
        if ((self->flags & 0x40) != 0) {
            return;
        }
        if ((D_007476B0 & 7) != (self->base.unk2FC & 7)) {
            return;
        }
        if (!(self->playerDist < 100.0f)) {
            return;
        }
        {
            float *q = (float *)self->base.pos;

            VU0_LQC2(4, q, 0);
            VU0_SQC2(4, fr, 0);
        }
        if (func_00291010(&D_005864F0, fr, self->base.rot.y, 10.0f, 3.14159274f, 0, 1, 0) == 0) {
            self->base.step = self->base.step + 1;
        }
        break;
    case 4: {
        int b = EM_RES(&self->base);

        func_002A8578(self, EM_RES_REC(b, 0x30), EM_RES_REC(b, 0x34), 0xA, 0.0f, 0, 0);
        self->base.step = self->base.step + 1;
    }
    case 5:
        if ((self->base.seqFlags & 2) == 0) {
            player = Getplayer();
            cGameObj_SetTgtTurn(&self->base, player->pos, self->base.speedRate * 0.049087386f);
        }
        if (moveMotion(self) != 0) {
            if ((self->flags & 4) == 0) {
                self->base.step = 8;
            } else {
                self->base.step = 6;
            }
        }
        cModel_calcNullPart((cModel *)self); /* (cModel *): cEma2 starts with cModel's fields */
        Add_nullspeed((cObjBase *)self);
        break;
    case 6: {
        int rec;

        if (self->base.emNo == 0x2A7 || self->base.emNo == 0x2AB) {
            int b = EM_RES(&self->base);

            rec = *(int *)(b + 0xE0) + b;
        } else {
            switch (irand() % 3) {
            case 1: {
                int b = EM_RES(&self->base);

                rec = *(int *)(b + 0xE8) + b;
                break;
            }
            case 0: {
                int b = EM_RES(&self->base);

                rec = *(int *)(b + 0xE0) + b;
                break;
            }
            case 2: {
                int b = EM_RES(&self->base);

                rec = *(int *)(b + 0xF0) + b;
                break;
            }
            default: {
                int b = EM_RES(&self->base);

                rec = *(int *)(b + 0xE0) + b;
                break;
            }
            }
        }
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x5D, (cObj *)self, 0, 0, 0, 0);
        func_002A8578(self, rec, rec, 0xA, 0.0f, 0, 0);
        self->base.step = self->base.step + 1;
    }
    case 7:
        self->flags = self->flags | 1;
        player = Getplayer();
        cGameObj_SetTgtTurn(&self->base, player->pos, self->base.speedRate * 0.049087386f);
        if (400.0f < self->playerDist) {
            return;
        }
        moveMotion(self);
        cModel_calcNullPart((cModel *)self); /* (cModel *): cEma2 starts with cModel's fields */
        Add_nullspeed((cObjBase *)self);
        break;
    case 8: {
        int b = EM_RES(&self->base);

        func_002A8578(self, EM_RES_REC(b, 0xF8), EM_RES_REC(b, 0xFC), 0xA, 0.0f, 0, 0);
        self->base.step = self->base.step + 1;
    }
    case 9:
        player = Getplayer();
        cGameObj_SetTgtTurn(&self->base, player->pos, self->base.speedRate * 0.049087386f);
        if (moveMotion(self) != 0) {
            self->base.step = self->base.step + 1;
        }
        cModel_calcNullPart((cModel *)self); /* (cModel *): cEma2 starts with cModel's fields */
        Add_nullspeed((cObjBase *)self);
        if ((self->base.seqFlags & 1) == 0) {
            return;
        }
        if (self->unk15C4 != 0) {
            return;
        }
        /* (int): unk15C4 is an int in cEma2.h */
        item = (int)cEmManage_CreateItem(&D_005864F0, self->base.pos, self->base.dropItem, 0);
        self->unk15C4 = item;
        if (item != 0) {
            VU0_SQC2_VF0(fr, 0x0);
            VU0_SQC2_VF0(fr, 0x10);
            fr[0].x = 0.0f;
            fr[0].y = 0.0f;
            fr[0].z = 0.0f;
            fr[1].x = 0.0f;
            fr[1].y = 0.0f;
            fr[1].z = 0.0f;
            cObj_setupAimStep2((void *)item, self, 10, fr, &fr[1]);
        }
        self->flags = self->flags | 4;
        func_0028FB08((cEm00 *)self);
        return;
    case 10: {
        int b = EM_RES(&self->base);

        func_002A8578(self, EM_RES_REC(b, 0x100), EM_RES_REC(b, 0x104), 0xA, 0.0f, 0, 0);
        self->base.step = self->base.step + 1;
    }
    case 11:
        player = Getplayer();
        cGameObj_SetTgtTurn(&self->base, player->pos, self->base.speedRate * 0.049087386f);
        moveMotion(self);
        cModel_calcNullPart((cModel *)self); /* (cModel *): cEma2 starts with cModel's fields */
        Add_nullspeed((cObjBase *)self);
        if (self->unk15C4 != 0) {
            return;
        }
        self->base.step = self->base.step + 1;
        break;
    case 12: {
        int b = EM_RES(&self->base);

        func_002A8578(self, EM_RES_REC(b, 0x108), EM_RES_REC(b, 0x10C), 0xA, 0.0f, 0, 0);
        self->base.step = self->base.step + 1;
    }
    case 13:
        player = Getplayer();
        cGameObj_SetTgtTurn(&self->base, player->pos, self->base.speedRate * 0.049087386f);
        if (moveMotion(self) != 0) {
            self->base.step = 6;
        }
        cModel_calcNullPart((cModel *)self); /* (cModel *): cEma2 starts with cModel's fields */
        Add_nullspeed((cObjBase *)self);
        break;
    }
}
