/* sn-2.95.3-136 matched TU. */

#include "godhand/cSubScrWaza.h"
#include "godhand/cIDBase.h"
#include "godhand/cIDManager.h"
#include "godhand/cSubScr.h"
#include "godhand/gameWork.h"
#include "godhand/player.h"
#include "godhand/cWorldLight.h"
#include "godhand/cVec.h"
#include "godhand/globals.h"
#include "godhand/cCoreSave.h"
#include "godhand/cRecordIndex.h"
#include "godhand/cCamManager.h"

/* Opens the move list: loads "idsubscrwaza" and, when that gives a handle, sets up the three
 * displays. Takes the entries of the first two and restarts their animations, sets the message of
 * subEnt[21], reads the combo state, takes the sub-screen camera, saves and clears the player's
 * rot, and places the camera from the player's position. Then it resets the world light, sets the
 * screen's bits in flags5E0 and clears the inputs. */
__attribute__((section(".text.func_0016C260")))
void func_0016C260(cSubScrWaza *self)
{
    /* Set here: retail zeroes it in the first call's delay slot (0x16C294). Set in the first
     * loop instead, 83 words of 261 differ. */
    unsigned short i = 0;

    Obj0000_Set_Fields_68_6C_From_D_007474A0_1615D0(&self->obj);
    if (func_00161500(&self->obj, D_0041FEA0) != 0) {
        cIDManager_setIDData(*D_003C2384, WAZA_ID_KIND, self->obj.resHandle);
        cIDBase_initialize(&self->obj.base, WAZA_ID_KIND, 0);
        cIDBase_resetAnim(&self->obj.base);
        cIDBase_initialize(&self->subBase, WAZA_ID_KIND, 1);
        cIDBase_resetAnim(&self->subBase);
        cIDBase_initialize(&self->inputBase, WAZA_ID_KIND, 2);
        cIDBase_resetAnim(&self->inputBase);
        self->obj.state = 0;
        self->obj.result = 1;
        self->obj.step = 0;
        self->obj.unk5C = 0;
        self->obj.unk5D = 0;
    }
    for (; i < WAZA_ENT_NUM; i++) {
        self->ent[i] = cIDBase_getIDWork(&self->obj.base, i);
    }
    for (i = 0; i < WAZA_SUB_ENT_NUM; i++) {
        self->subEnt[i] = cIDBase_getIDWork(&self->subBase, i);
    }
    cIDBase_restartAnim(&self->obj.base);
    cIDBase_restartAnim(&self->subBase);
    func_002C8EF8(&D_005FEC58);
    self->subEnt[21]->msg = 0x30F9;
    self->unk25C = 0;
    self->comboST = cCoreSave_getComboST(&D_00569B70);
    self->player = Getplayer();
    cCamManager_setSubScrCamera(&D_00463050, 0);
    self->camera = &D_00463050.subScr;
    {
        /* Retail reads the rot's y and z through this pointer (0x16C434, 0x16C43C). Written in
         * place: 263 for 261 instructions. */
        cVec *rp = &self->player->rot;

        CVEC_ASSIGN_VEC(self->savedRot, *rp);
    }
    {
        cVec zero;

        CVEC_INIT_XYZ(zero, 0.0f, 0.0f, 0.0f);
        CVEC_ASSIGN_VEC(self->player->rot, zero);
    }
    {
        cVec pos;

        CVEC_COPY(pos, self->player->pos);
        {
            cVec res;
            cVec ofs;
            cVec sum;

            CVEC_INIT_XYZ(ofs, -1.74894f, 0.75f, 0.1001f);
            CVEC_COPY(sum, &pos);
            CVEC_ADD_TO(sum, &ofs);
            CVEC_COPY(res, &sum);
            CVEC_ASSIGN_ARG(self->camera->target, res);
        }
        {
            cVec res;
            cVec ofs;
            cVec sum;
            struct cCamera *cam;

            CVEC_INIT_XYZ(ofs, 2.49258f, 0.35f, 6.215f);
            /* Read after ofs is set, as at 0x16C514; at the top of the block 6 words differ. */
            cam = self->camera;
            CVEC_COPY(sum, &cam->target);
            CVEC_ADD_TO(sum, &ofs);
            CVEC_COPY(res, &sum);
            CVEC_ASSIGN_ARG(cam->eye, res);
        }
    }
    func_002D9778(&D_00604700);
    {
        /* flags5E0 is read once and stored once (0x16C598, 0x16C600). Changed in memory line by
         * line, 7 words differ. Both fields are reached from flags5E0's own address, flags5D8 at
         * -8 (0x16C5C4, 0x16C5CC); as plain members 259 for 261 instructions. */
        unsigned int f = GAMEWORK_AT(flags5E0);

        f |= 0x04000000;
        f |= 0x02000000;
        f |= FLAGS5E0_ENEMY_CLIP;
        f |= 0x20000000;
        f |= 0x10000000;
        f |= 0x08000000;
        GAMEWORK_AT(flags5D8) &= 0x7FFFFFFF;
        f &= ~0x00200000;
        f &= 0x7FFFFFFF;
        GAMEWORK_AT(flags5E0) = f;
    }
    self->player->drawKind = 6;
    self->unk300 = -1;
    self->unk262 = 0;
    for (i = 0; i < WAZA_INPUTS; i++) {
        self->inputTimer[i] = 0;
        self->input[i] = 0;
    }
    self->unk304 = 0;
}
