/* sn-2.95.3-136 matched TU. */

#include "godhand/cSubScrShopMain.h"
#include "godhand/cIDManager.h"
#include "godhand/cSubScr.h"
#include "godhand/gameWork.h"
#include "godhand/player.h"
#include "godhand/cWorldLight.h"
#include "godhand/cVec.h"
#include "godhand/globals.h"

extern int cIDBase_initialize(cIDBaseObj *self, int resNo, int id);
extern int cIDBase_setPackedMessData(cIDBaseObj *self, int resNo, int arg);
extern void cIDBase_restartAnim(cIDBaseObj *self);
extern void cIDBase_resetAnim(cIDBaseObj *self);
extern void cCamManager_setSubScrCamera(char *a0, unsigned char a1);
extern cWorldLight D_00604700;

/* Opens the skill shop's main screen: loads its id resource the first time,
 * resets the three displays and their entries, takes the sub screen camera
 * and puts it at the player, saves and clears the player's rot, sets the
 * screen's bits in flags5E0, clears bit 31 of flags5D8 and resets the world
 * light. */
__attribute__((section(".text.cSubScrShopMain_open")))
void cSubScrShopMain_open(cSubScrShopMain *self)
{
    int i;

    Obj0000_Set_Fields_68_6C_From_D_007474A0_1615D0(&self->obj);
    if (func_00161500(&self->obj, D_0041FCD0) != 0) {
        cIDManager_setIDData(*D_003C2384, SHOP_ID_KIND, self->obj.resHandle);
        cIDBase_initialize(&self->obj.base, SHOP_ID_KIND, 1);
        cIDBase_setPackedMessData(&self->obj.base, SHOP_ID_KIND, 3);
        cIDBase_initialize(&self->subBase, SHOP_ID_KIND, 2);
        cIDBase_initialize(&self->inputBase, SHOP_ID_KIND, 4);
        cIDBase_resetAnim(&self->inputBase);
        cIDBase_restartAnim(&self->obj.base);
        cIDBase_restartAnim(&self->subBase);
        self->obj.result = 7;
    }
    self->obj.base.mode = 0;
    self->inputBase.mode = 6;
    for (i = 0; i < SHOP_ENT_NUM; i++) {
        self->ent[i] = cIDBase_getIDWork(&self->obj.base, i);
    }
    {
        /* Walked by pointer: indexing this loop as well, 6 words differ. */
        cIDBaseEnt **ent = self->subEnt;

        for (i = 0; i < SHOP_SUB_ENT_NUM; i++) {
            *ent++ = cIDBase_getIDWork(&self->subBase, i);
        }
    }
    switch (D_003BD930->mode) {
    case 0:
        self->ent[0]->flags |= IDENT_FLAG_NO_DRAW;
        break;
    case 1:
        self->ent[1]->flags |= IDENT_FLAG_NO_DRAW;
        break;
    }
    self->subEnt[0]->posX = self->subEnt[0]->src->posX - 350.0f;
    self->ent[3]->msg = 0x2000;
    self->ent[4]->msg = 0x2000;
    self->unk1B4 = 0;
    self->unk1D2 = 0;
    self->unk1D0 = 0;
    self->obj.state = 0;
    self->obj.step = 0;
    self->obj.unk5C = 0;
    self->obj.unk5D = 0;
    self->ent[6]->msg = 0x2003;
    self->ent[8]->msg = 0x2004;
    self->ent[7]->msg = 0x2003;
    self->ent[9]->msg = 0x2004;
    self->unk1D4 = 0;
    for (i = 0; i < SHOP_INPUTS; i++) {
        self->inputTimer[i] = 0;
        self->input[i] = 0;
    }
    self->unk282 = 0;
    self->player = Getplayer();
    self->jacket = GetJacket();
    /* char *: the parameter type in cod/camera/cCamManager.c; the cast changes no bytes. */
    cCamManager_setSubScrCamera((char *)&D_00463050, 0);
    self->camera = &D_00463050.subScr;
    cVec_copy3(&self->savedRot, &self->player->rot);
    {
        cVec zero;

        CVEC_INIT_XYZ(zero, 0.0f, 0.0f, 0.0f);
        CVEC_ASSIGN_VEC(self->player->rot, zero);
    }
    /* pos in its own block: declared at the top of the function it is 288
     * instructions for retail's 290. */
    {
        cVec pos __attribute__((aligned(16)));

        CVEC_COPY(pos, self->player->pos);
        /* Each block declares its own return slot and temporary (res, sum):
         * with CVEC_TEMPS once here 10 words differ; at the top of the
         * function it is 288 instructions, and CVEC_ADD for the copy, add
         * and copy 292 (retail 290). */
        {
            cVec res __attribute__((aligned(16)));
            cVec ofs __attribute__((aligned(16)));
            cVec sum __attribute__((aligned(16)));

            CVEC_INIT_XYZ(ofs, -1.42412f, 1.15232f, 1.27033f);
            CVEC_COPY(sum, &pos);
            CVEC_ADD_TO(sum, &ofs);
            CVEC_COPY(res, &sum);
            CVEC_ASSIGN_ARG(self->camera->target, res);
        }
        {
            cVec res __attribute__((aligned(16)));
            cVec ofs __attribute__((aligned(16)));
            cVec sum __attribute__((aligned(16)));
            struct cCamera *cam;

            CVEC_INIT_XYZ(ofs, 2.49258f, 0.35f, 6.215f);
            /* Bound after ofs: with no cam local it is 291 instructions
             * (retail 290); cam set at the top of the block, 6 words differ. */
            cam = self->camera;
            CVEC_COPY(sum, &cam->target);
            CVEC_ADD_TO(sum, &ofs);
            CVEC_COPY(res, &sum);
            CVEC_ASSIGN_ARG(cam->eye, res);
        }
    }
    /* Retail sets 0x40000000 and 0x10000000 twice: once each is 288
     * instructions for retail's 290. */
    GAME_FLAG_WORDS.flags5E0 |= 0x08000000;
    GAME_FLAG_WORDS.flags5E0 |= 0x04000000;
    GAME_FLAG_WORDS.flags5E0 |= 0x40000000;
    GAME_FLAG_WORDS.flags5E0 |= 0x10000000;
    GAME_FLAG_WORDS.flags5E0 |= 0x02000000;
    GAME_FLAG_WORDS.flags5D8 &= 0x7FFFFFFF;
    GAME_FLAG_WORDS.flags5E0 |= 0x40000000;
    GAME_FLAG_WORDS.flags5E0 |= 0x20000000;
    GAME_FLAG_WORDS.flags5E0 |= 0x10000000;
    GAME_FLAG_WORDS.flags5E0 |= 0x00800000;
    func_002D9778(&D_00604700);
    self->unk286 = 0;
    self->obj.state = 0;
    self->obj.step = 0;
    self->obj.unk5C = 0;
    self->obj.unk5D = 0;
}
